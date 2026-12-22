defmodule Leanfran.CLI.Scan do
  @moduledoc false
  # Finds the Lean blocks of a project in the syntax trees of its sources.
  alias Leanfran.CLI.{ContentError, Source}
  alias Leanfran.Embed
  alias Leanfran.Embed.Literal
  alias Leanfran.{Json, Sha256}

  @skip ~w(_build deps .git .leanfran .lake node_modules)
  @library "LeanElixirEmbed"

  @spec run(map()) :: map()
  def run(%{"root" => root} = input) do
    paths = paths(root, input["config"] || %{})
    present = Enum.filter(paths, &directory?(root, &1))
    {sources, generated} = Enum.reduce(present, {[], []}, &collect(root, &1, &2))
    files = sources |> Enum.uniq() |> Enum.sort() |> Enum.map(&read(root, &1))
    blocks = Enum.flat_map(files, & &1.blocks)
    unique(blocks, Enum.flat_map(files, & &1.modules))
    resolve(blocks)
    inputs = for b <- blocks, not b.json.needs_models, do: [b.json.module, b.json.hash]

    %{
      format: 1,
      scope: paths,
      inputs: "",
      proof_inputs: Sha256.hexdigest(Json.encode(inputs)),
      blocks: Enum.map(blocks, & &1.json),
      workspace: [],
      files: [],
      functions: Enum.flat_map(files, &functions/1),
      stray: Enum.sort(Enum.uniq(generated)) -- Enum.map(blocks, & &1.json.output.file),
      data: %{}
    }
  end

  # The directories to read. A project without `lib` has no blocks, but a path of the settings must exist.
  defp paths(root, %{"paths" => paths}) when is_list(paths) do
    paths
    |> Enum.map(fn path ->
      with true <- is_binary(path),
           {:ok, relative} <- Path.safe_relative(path, root),
           relative = if(relative == "", do: ".", else: relative),
           true <- directory?(root, relative) do
        relative
      else
        _ ->
          path = if is_binary(path), do: path, else: Json.encode(path)
          ContentError.at("leanfran.toml", 1, 1, "expected a directory of the project: #{path}")
      end
    end)
    |> Enum.uniq()
    |> Enum.sort()
  end

  defp paths(_, _), do: ["lib"]

  # A link could lead out of the project.
  defp directory?(root, relative) do
    relative
    |> Path.split()
    |> Enum.scan(&Path.join(&2, &1))
    |> Enum.all?(&(type(Path.join(root, &1)) == :directory))
  end

  defp type(path) do
    case File.lstat(path) do
      {:ok, %{type: type}} -> type
      _ -> nil
    end
  end

  defp collect(root, directory, found) do
    generated? = Path.basename(directory) == "_lean"

    root
    |> Path.join(directory)
    |> File.ls!()
    |> Enum.reduce(found, fn name, {sources, generated} = found ->
      path = if directory == ".", do: name, else: Path.join(directory, name)
      type = if name in @skip, do: nil, else: type(Path.join(root, path))

      cond do
        type == :directory and not generated? -> collect(root, path, found)
        type != :regular or Path.extname(name) != ".ex" -> found
        generated? -> {sources, [path | generated]}
        true -> {[path | sources], generated}
      end
    end)
  end

  defp read(root, path) do
    source = File.read!(Path.join(root, path))
    tree = Source.parse(source, path)
    lines = source |> String.split("\n") |> Enum.map(&String.trim_trailing(&1, "\r"))

    file = %{
      path: path,
      source: source,
      lines: List.to_tuple(lines),
      blocks: [],
      modules: []
    }

    file = statements([tree], %{module: nil, enabled: false}, file)
    %{file | blocks: Enum.reverse(file.blocks), modules: Enum.reverse(file.modules)}
  end

  # The statements of the file or of the body of a module. `enabled` tells whether `lean` is the macro.
  defp statements(nodes, scope, file) do
    nodes
    |> Enum.flat_map(fn
      {:__block__, _, nodes} -> nodes
      node -> [node]
    end)
    |> Enum.reduce({scope, file}, fn node, {scope, file} ->
      cond do
        enables?(node) -> {%{scope | enabled: true}, file}
        scope.module != nil and call?(node, scope) -> {scope, block(node, scope.module, file)}
        true -> {scope, nested(node, scope, file)}
      end
    end)
    |> elem(1)
  end

  defp enables?({name, _, [{:__aliases__, _, [:Leanfran]} | _]}), do: name in [:use, :import]
  defp enables?(_), do: false

  defp call?({:lean, _, arguments}, scope), do: scope.enabled and arity?(arguments)

  defp call?({{:., _, [{:__aliases__, _, [:Leanfran]}, :lean]}, _, arguments}, _),
    do: arity?(arguments)

  defp call?(_, _), do: false

  defp arity?(arguments), do: is_list(arguments) and length(arguments) in 2..3

  # Everything else. A module can be inside of another expression, but a block cannot.
  defp nested({:defmodule, meta, [name, [{:do, body} | _]]} = node, scope, file) do
    module = module(name, scope.module)
    file = %{file | modules: [%{name: module, meta: meta, tree: node} | file.modules]}
    statements([body], %{scope | module: module}, file)
  end

  defp nested({name, _, arguments} = node, scope, file) do
    if call?(node, scope), do: fail(file, node, Literal.placement())
    nested(arguments, scope, nested(name, scope, file))
  end

  defp nested({a, b}, scope, file), do: nested(b, scope, nested(a, scope, file))

  defp nested(nodes, scope, file) when is_list(nodes),
    do: Enum.reduce(nodes, file, &nested(&1, scope, &2))

  defp nested(_, _, file), do: file

  # The full name, or :unknown without a literal name.
  defp module({:__aliases__, _, [head | rest] = parts}, parent) do
    names = if is_atom(head), do: parts, else: rest

    cond do
      not Enum.all?(names, &is_atom/1) -> :unknown
      head == :"Elixir" -> Enum.join(rest, ".")
      is_atom(head) and parent == nil -> Enum.join(parts, ".")
      parent in [nil, :unknown] -> :unknown
      is_atom(head) or match?({:__MODULE__, _, _}, head) -> Enum.join([parent | names], ".")
      true -> :unknown
    end
  end

  defp module(_, _), do: :unknown

  defp block({_, _, arguments} = node, module, file) do
    if module == :unknown,
      do: fail(file, node, "the module of a Lean block must have a literal name")

    {line, column} = position(node)

    block =
      case Literal.block(arguments) do
        {:ok, block} ->
          block

        {:error, {:node, meta}, message} ->
          {line, column} = Source.position(meta)
          ContentError.at(file.path, line, column, message)

        {:error, {:argument, index}, message} ->
          {line, column} = Source.argument(file.source, call_position(node), index)
          ContentError.at(file.path, line, column, message)
      end

    map =
      case Literal.map(block, file.lines) do
        {:ok, map} -> map
        {:error, line, column, message} -> ContentError.at(file.path, line, column, message)
      end

    directory = Path.dirname(file.path)
    id = Embed.id(directory, block.name)
    lean = "#{@library}.#{id}"
    hash = Sha256.hexdigest(block.text)
    imports = imports(block.text)

    output =
      if directory == ".", do: "_lean/#{block.name}.ex", else: Embed.output(directory, block.name)

    json = %{
      name: id,
      module: lean,
      path: String.replace(lean, ".", "/") <> ".lean",
      prelude: "",
      text: block.text,
      postlude: "",
      map: map,
      origin: %{file: file.path, line: line, column: column},
      uses: Enum.uniq(for {@library <> "." <> id, _} <- imports, do: id),
      needs_models:
        Enum.any?(imports, fn {name, _} -> name =~ ~r/\ALeanElixirModels?(\.|\z)/ end),
      hash: hash,
      job: %{path: Embed.target(module, block.name), block_hash: hash},
      output: %{file: output}
    }

    %{file | blocks: [%{json: json, imports: imports, caller: module} | file.blocks]}
  end

  # A remote call has the position of its dot.
  defp position({{:., _, [{:__aliases__, meta, _}, _]}, _, _}), do: Source.position(meta)
  defp position({_, meta, _}), do: Source.position(meta)

  defp call_position({_, meta, _}), do: Source.position(meta)

  @spec fail(map(), Macro.t(), String.t()) :: no_return()
  defp fail(file, node, message) do
    {line, column} = position(node)
    ContentError.at(file.path, line, column, message)
  end

  defp unique(blocks, modules) do
    modules = MapSet.new(modules, & &1.name)

    Enum.reduce(blocks, {MapSet.new(), MapSet.new()}, fn %{json: json}, {ids, targets} ->
      cond do
        json.name in ids ->
          reject(json, "duplicate Lean block #{json.name}")

        json.job.path in targets ->
          reject(json, "another Lean block generates the module #{json.job.path}")

        json.job.path in modules ->
          reject(
            json,
            "the Lean block generates the module #{json.job.path}, which a source defines"
          )

        true ->
          {MapSet.put(ids, json.name), MapSet.put(targets, json.job.path)}
      end
    end)
  end

  defp reject(%{origin: origin}, message),
    do: ContentError.at(origin.file, origin.line, origin.column, message)

  # Every import must name a block, and no block may reach itself.
  defp resolve(blocks) do
    known = Map.new(blocks, &{&1.json.name, &1})

    for block <- blocks, id <- block.json.uses, not is_map_key(known, id) do
      reject_import(block, id, "unknown Lean block #{id}")
    end

    Enum.reduce(blocks, MapSet.new(), &visit(&1, [], &2, known))
  end

  defp visit(block, path, done, known) do
    name = block.json.name

    if name in done do
      done
    else
      block.json.uses
      |> Enum.reduce(done, fn id, done ->
        if id in [name | path] do
          cycle = Enum.reverse([id, name | Enum.take_while(path, &(&1 != id))])
          cycle = if id == name, do: cycle, else: [id | cycle]

          reject_import(
            block,
            id,
            "the Lean blocks import each other: #{Enum.join(cycle, " -> ")}"
          )
        end

        visit(known[id], [name | path], done, known)
      end)
      |> MapSet.put(name)
    end
  end

  defp reject_import(%{json: json, imports: imports}, id, message) do
    {_, offset} = List.keyfind(imports, "#{@library}.#{id}", 0)
    [start, line, column] = json.map |> Enum.filter(&(hd(&1) <= offset)) |> List.last()
    text = binary_part(json.text, start, offset - start)
    ContentError.at(json.origin.file, line, column + length(String.codepoints(text)), message)
  end

  # The names of the imports at the start of a Lean module, with their offsets in bytes.
  defp imports(text), do: imports(text, byte_size(text), [])

  defp imports(rest, size, found) do
    rest = skip(rest)

    case Regex.run(~r/\A((?:(?:public|private|meta)\s+)*import\s+(?:all\s+)?)([^\s]+)/u, rest) do
      [all, keyword, name] ->
        offset = size - byte_size(rest) + byte_size(keyword)
        rest = binary_part(rest, byte_size(all), byte_size(rest) - byte_size(all))
        imports(rest, size, [{String.replace(name, ["«", "»"], ""), offset} | found])

      nil ->
        case Regex.run(~r/\A(?:module|prelude)(?=\s)/, rest) do
          [keyword] -> rest |> String.replace_prefix(keyword, "") |> imports(size, found)
          nil -> Enum.reverse(found)
        end
    end
  end

  defp skip(<<c, rest::binary>>) when c in ~c" \t\r\n", do: skip(rest)

  defp skip("--" <> rest) do
    case String.split(rest, "\n", parts: 2) do
      [_, rest] -> skip(rest)
      _ -> ""
    end
  end

  defp skip("/-" <> rest), do: rest |> comment(1) |> skip()
  defp skip(rest), do: rest

  defp comment(rest, 0), do: rest
  defp comment("/-" <> rest, depth), do: comment(rest, depth + 1)
  defp comment("-/" <> rest, depth), do: comment(rest, depth - 1)
  defp comment(<<_, rest::binary>>, depth), do: comment(rest, depth)
  defp comment("", _), do: ""

  # The functions to verify, which `Leanfran.CLI.Models` reads from the syntax tree of each module.
  defp functions(file) do
    if Code.ensure_loaded?(Leanfran.CLI.Models) and
         function_exported?(Leanfran.CLI.Models, :scan_module, 4) do
      for %{name: name, meta: meta, tree: tree} <- file.modules, name != :unknown do
        {line, column} = Source.position(meta)
        blocks = for b <- file.blocks, b.caller == name, do: b.json
        info = %{module: name, line: line, column: column, blocks: blocks}
        apply(Leanfran.CLI.Models, :scan_module, [info, tree, file.source, file.path])
      end
      |> Enum.concat()
    else
      []
    end
  end
end
