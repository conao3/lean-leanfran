defmodule Leanfran.RT.System do
  @moduledoc false
  # Panics, reference cells, files, streams and the clock. An IO result is `{0, value}` or `{1, error}`.
  alias Leanfran.{PanicError, RT}

  def lean_sorry(_), do: raise(PanicError, message: "executed 'sorry'")
  def lean_panic_fn(_, message), do: raise(PanicError, message: message)
  def lean_panic_fn_borrowed(_, message), do: raise(PanicError, message: message)
  def lean_system_platform_nbits(_), do: 64
  def lean_obj_tag_nat(x), do: RT.tag(x)
  def lean_runtime_mark_persistent(x), do: x
  def lean_void_mk(_), do: 0
  def lean_strict_and(x, y), do: Bitwise.band(x, y)
  def lean_strict_or(x, y), do: Bitwise.bor(x, y)
  def lean_name_eq(x, y), do: if(x == y, do: 1, else: 0)

  # A cell stays in the process that made it. An empty cell has no entry in the process dictionary.
  def lean_st_mk_ref(value) do
    cell = {:cell, make_ref()}
    Process.put(cell, value)
    RT.register(fn -> Process.delete(cell) end)
    RT.created_cell()
    cell
  end

  def lean_st_ref_get(cell), do: Process.get(cell)

  def lean_st_ref_put(cell, value) do
    Process.put(cell, value)
    0
  end

  def lean_st_ref_swap(cell, value), do: Process.put(cell, value)
  def lean_st_ref_take(cell), do: Process.delete(cell)
  def lean_st_ref_ptr_eq(x, y), do: if(x === y, do: 1, else: 0)

  # The time since the VM started, since the clock of the BEAM can be negative.
  def lean_io_mono_ms_now, do: elapsed(:millisecond)
  def lean_io_mono_nanos_now, do: elapsed(:nanosecond)

  defp elapsed(unit) do
    :erlang.convert_time_unit(
      :erlang.monotonic_time() - :erlang.system_info(:start_time),
      :native,
      unit
    )
  end

  def lean_io_getenv(name) do
    value = if valid_name?(name), do: System.get_env(name)
    if value, do: {1, value}, else: 0
  end

  defp valid_name?(name), do: name != "" and not String.contains?(name, ["\0", "="])

  def lean_io_metadata(path) do
    case :file.read_file_info(path, [:raw, time: :posix]) do
      {:ok, info} ->
        {:file_info, size, type, _, accessed, modified, _, _, links, _, _, _, _, _} = info

        kind =
          case type do
            :directory -> 0
            :regular -> 1
            :symlink -> 2
            _ -> 3
          end

        {0,
         {0, time(accessed), time(modified), size, 0, 0, 0, 0, 0, 0, 0, links, 0, 0, 0, 0, 0, 0,
          0, kind}}

      {:error, reason} ->
        failure(reason, path)
    end
  end

  # The BEAM reports whole seconds.
  defp time(seconds), do: {0, seconds, 0, 0, 0, 0}

  # The order of IO.FS.Mode: read, write, writeNew, readWrite and append.
  def lean_io_prim_handle_mk(path, mode) do
    with :ok <- existing(path, mode),
         {:ok, file} <- :file.open(path, [:raw, :binary | mode(mode)]) do
      RT.register(fn -> :file.close(file) end)
      {0, {:handle, file}}
    else
      {:error, reason} -> failure(reason, path)
    end
  end

  defp mode(0), do: [:read]
  defp mode(1), do: [:write]
  defp mode(2), do: [:write, :exclusive]
  defp mode(3), do: [:read, :write]
  defp mode(4), do: [:append]

  # The BEAM would create a missing file for reading and writing.
  defp existing(path, 3) do
    with {:ok, _} <- :file.read_file_info(path, [:raw]), do: :ok
  end

  defp existing(_, _), do: :ok

  @chunk 0x10000

  def lean_io_prim_handle_read(_, 0), do: failure(:einval, nil)
  def lean_io_prim_handle_read({:handle, file}, size), do: read(file, size, [])

  defp read(file, size, acc) do
    case size > 0 && :file.read(file, min(size, @chunk)) do
      {:ok, data} -> read(file, size - byte_size(data), [acc | data])
      {:error, reason} -> failure(reason, nil)
      _ -> {0, IO.iodata_to_binary(acc)}
    end
  end

  # `:file.read_line/1` would turn "\r\n" into "\n".
  def lean_io_prim_handle_get_line({:handle, file}) do
    seekable = match?({:ok, _}, :file.position(file, {:cur, 0}))
    line(file, if(seekable, do: 4096, else: 1), [])
  end

  defp line(file, size, acc) do
    case :file.read(file, size) do
      {:ok, data} ->
        case :binary.match(data, "\n") do
          {i, 1} ->
            rest = byte_size(data) - i - 1
            if rest > 0, do: {:ok, _} = :file.position(file, {:cur, -rest})
            {0, text([acc | binary_part(data, 0, i + 1)])}

          :nomatch ->
            line(file, size, [acc | data])
        end

      :eof ->
        {0, text(acc)}

      {:error, reason} ->
        failure(reason, nil)
    end
  end

  defp text(data), do: data |> IO.iodata_to_binary() |> String.replace_invalid()

  def lean_io_prim_handle_write({:handle, file}, data) do
    case :file.write(file, data) do
      :ok -> {0, 0}
      {:error, reason} -> failure(reason, nil)
    end
  end

  def lean_io_prim_handle_put_str(handle, text), do: lean_io_prim_handle_write(handle, text)

  # A raw file has no buffer.
  def lean_io_prim_handle_flush(_), do: {0, 0}

  def lean_get_stdout, do: stream(:standard_io, :stdout)
  def lean_get_stderr, do: stream(:standard_error, :stderr)

  # The fields of IO.FS.Stream: flush, read, write, getLine, putStr and isTty.
  defp stream(device, name) do
    write = {:closure, &__MODULE__.write_stream/3, 3, [device]}

    {0, {:closure, &__MODULE__.flush_stream/1, 1, []},
     {:closure, &__MODULE__.unreadable/2, 2, []}, write,
     {:closure, &__MODULE__.unreadable/1, 1, []}, write,
     {:closure, &__MODULE__.terminal/3, 3, [device, name]}}
  end

  @doc false
  def flush_stream(_), do: {0, 0}

  @doc false
  def unreadable(_), do: failure(:ebadf, nil)
  @doc false
  def unreadable(_, _), do: failure(:ebadf, nil)

  @doc false
  def write_stream(device, data, _) do
    if String.valid?(data), do: IO.write(device, data), else: write_bytes(device, data)
    {0, 0}
  end

  # A device that encodes text as UTF-8 would encode each byte.
  defp write_bytes(device, data) do
    encoding = Keyword.get(:io.getopts(device), :encoding, :latin1)
    :io.setopts(device, encoding: :latin1)
    IO.binwrite(device, data)
    :io.setopts(device, encoding: encoding)
  end

  @doc false
  def terminal(device, name, _) do
    options = :io.getopts(device)
    if Keyword.get(options, name, options[:terminal]) == true, do: 1, else: 0
  end

  # The position of the constructor in IO.Error, the fields before the details, and errno. Other
  # errors have numbers that depend on the system.
  @errors %{
    eexist: {0, :optional, 17},
    ebusy: {2, :none, 16},
    etxtbsy: {2, :none, 26},
    epipe: {3, :none, 32},
    enodev: {4, :none, 19},
    espipe: {4, :none, 29},
    exdev: {4, :none, 18},
    eio: {5, :none, 5},
    enotty: {7, :none, 25},
    eintr: {10, :required, 4},
    enoent: {11, :required, 2},
    ebadf: {12, :optional, 9},
    einval: {12, :optional, 22},
    eacces: {13, :optional, 13},
    efbig: {13, :optional, 27},
    eperm: {13, :optional, 1},
    erofs: {13, :optional, 30},
    emfile: {14, :optional, 24},
    emlink: {14, :optional, 31},
    enfile: {14, :optional, 23},
    enomem: {14, :optional, 12},
    enospc: {14, :optional, 28},
    eisdir: {15, :optional, 21},
    enotdir: {15, :optional, 20},
    enxio: {16, :optional, 6}
  }

  # A path with a NUL is not an argument that the BEAM accepts.
  defp failure(:badarg, path), do: failure(:einval, path)

  defp failure(reason, path) do
    details = reason |> :file.format_error() |> List.to_string()

    error =
      case @errors[reason] do
        {tag, :none, code} -> {tag, details, code, 0, 0, 0}
        {tag, :optional, code} -> {tag, if(path, do: {1, path}, else: 0), details, code, 0, 0, 0}
        {tag, :required, code} -> {tag, path || "", details, code, 0, 0, 0}
        nil -> {18, if(path, do: "#{path}: #{details}", else: details)}
      end

    {1, error}
  end
end
