# frozen_string_literal: true

require 'pathname'
require 'prism'
require_relative 'models'

module Leanfran
  module CLI
    class Scan < Prism::Visitor
      attr_reader :models

      SKIP = %w[.git .leanfran .lake vendor node_modules].freeze
      IMPORT = /^[ \t]*(?:public[ \t]+)?import[ \t]+LeanRubyEmbed\.([\w.]+)/
      MODELS = /^[ \t]*(?:public[ \t]+)?import[ \t]+LeanRubyModels?\b/

      def initialize(input)
        super()
        @root = Pathname(input.fetch('root')).realpath
        @scope = input.fetch('config', {}).fetch('paths', ['.']).map do |path|
          dir = (@root + path).cleanpath
          unless dir.directory? && inside?(dir) && inside?(dir.realpath)
            raise ContentError, "leanfran.toml:1:1: error: expected a project directory: #{path}"
          end

          dir.relative_path_from(@root).to_s
        end.uniq.sort
        @blocks = {}
        @models = Models.new
        @sources = []
        @generated = []
      end

      def inside?(path)
        path.relative_path_from(@root).each_filename.first != '..'
      end

      def collect(dir)
        dir.each_child do |child|
          next if child.symlink? || SKIP.include?(child.basename.to_s)

          if child.directory?
            collect(child)
          elsif child.extname == '.rb'
            list = child.dirname.basename.to_s == '_lean' ? @generated : @sources
            list << child.relative_path_from(@root).to_s
          end
        end
      end

      def run
        @scope.each { |dir| collect(@root + dir) }
        @sources.uniq.sort.each do |file|
          @file = file
          result = Prism.parse_file((@root + file).to_s)
          unless result.encoding == Encoding::UTF_8 && result.source.source.valid_encoding?
            raise ContentError, "#{file}:1:1: error: expected UTF-8 Ruby source"
          end

          result.errors.each { |e| fail_at(e.location, e.message) }
          @models.collect(result.value.statements, file)
          stack = [result.value]
          until stack.empty?
            node = stack.pop
            stack.concat(node.compact_child_nodes.reverse)
            visit_call_node(node) if node.is_a?(Prism::CallNode)
          end
        end
        blocks = @blocks.values
        blocks.each { |block| resolve(block) }
        inputs = blocks.reject { |b| b[:needs_models] }.map { |b| [b[:module], b[:hash]] }
        { format: 1, scope: @scope, inputs: '', proof_inputs: Digest::SHA256.hexdigest(RT::Json.write(inputs)),
          blocks: blocks, workspace: [], files: [], functions: @models.functions(inputs),
          stray: @generated.uniq.sort - blocks.map { |b| b[:output][:file] } }
      end

      def resolve(block)
        dir = Pathname(block[:output][:file]).dirname
        block[:job][:block_requires] = block[:uses].map do |name|
          dep = @blocks[name]
          unless dep
            origin = block[:origin]
            raise ContentError, "#{origin[:file]}:#{origin[:line]}:#{origin[:column]}: error: unknown block #{name}"
          end
          Pathname(dep[:output][:file]).relative_path_from(dir).to_s
        end
      end

      def fail_at(loc, message)
        raise ContentError, "#{@file}:#{loc.start_line}:#{loc.start_character_column + 1}: error: #{message}"
      end

      # Prism returns one part per dedented line, including empty lines. Ordinary
      # single-quoted strings can also shrink at escaped quotes and backslashes.
      def literal(node)
        unless (node.is_a?(Prism::StringNode) || node.is_a?(Prism::InterpolatedStringNode)) &&
               (node.opening == "'" || /\A<<[-~]?'[^']+'\z/.match?(node.opening))
          fail_at(node.location, 'expected a single-quoted string or heredoc')
        end
        parts = node.is_a?(Prism::StringNode) ? [node] : node.parts
        text = +''
        map = []
        parts.each do |part|
          fail_at(part.location, 'expected literal Lean source') unless part.is_a?(Prism::StringNode)

          loc = part.content_loc
          raw = part.content.gsub("\r\n", "\n")
          if node.opening == "'"
            line = loc.start_line
            col = loc.start_character_column + 1
            map << [0, line, col]
            raw.scan(/\\['\\]|./m) do |token|
              text << token[-1]
              if token == "\n"
                line += 1
                col = 1
              else
                col += token.length
              end
              map << [text.bytesize, line, col] if token.length == 2 || token == "\n"
            end
          else
            lines = raw.lines
            part.unescaped.lines.each_with_index do |line, i|
              map << [text.bytesize, loc.start_line + i, lines[i].length - line.length + 1]
              text << line
            end
          end
        end
        if node.opening != "'" && (text.empty? || text.end_with?("\n"))
          map << [text.bytesize, node.closing_loc.start_line, 1]
        end
        [text, map]
      end

      def visit_call_node(node)
        return unless node.name == :lean && %w[Leanfran ::Leanfran].include?(node.receiver&.slice)

        args = node.arguments&.arguments || []
        name, source = args
        unless args.size == 2 && !node.block && name.is_a?(Prism::StringNode) && Embed::NAME.match?(name.unescaped)
          fail_at(node.location, 'expected Leanfran.lean("name", source) with a literal snake_case name')
        end
        text, map = literal(source)
        file = Pathname(@file).dirname + "_lean/#{name.unescaped}.rb"
        # Preserve the project directory in the module name. Encode unusual
        # directory components so even a project path containing spaces works.
        components = Pathname(@file).dirname.each_filename.reject { |d| d == '.' } << name.unescaped
        id = components.map { |s| /\A[a-z]\w*\z/.match?(s) ? s : "X#{s.unpack1('H*')}" }.join('.')
        fail_at(node.location, "duplicate Lean block #{id}") if @blocks.key?(id)

        mod = "LeanRubyEmbed.#{id}"
        hash = Digest::SHA256.hexdigest(text)
        target = "Leanfran::Blocks::B#{Digest::SHA256.hexdigest(id)}"
        @blocks[id] = {
          name: id, module: mod, path: "#{mod.tr('.', '/')}.lean", prelude: '', text: text, postlude: '',
          map: map, origin: { file: @file, line: map.first[1], column: map.first[2] },
          uses: text.scan(IMPORT).flatten.uniq, needs_models: MODELS.match?(text), functions: [],
          hash: hash, job: { path: target, block_hash: hash, type_group: 'LeanRubyEmbed' },
          output: { file: file.to_s }
        }
      end
    end
  end
end
