# frozen_string_literal: true

module Leanfran
  module CLI
    class Models
      attr_reader :methods, :contracts, :edges

      def initialize
        @methods = {}
        @contracts = {}
        @origins = {}
        @edges = {}
        @invalid = {}
      end

      def literal(node)
        case node
        when Prism::SymbolNode, Prism::StringNode then node.unescaped
        when Prism::ArrayNode then node.elements.map { |n| literal(n) }
        when Prism::HashNode, Prism::KeywordHashNode
          node.elements.to_h do |pair|
            raise ArgumentError unless pair.is_a?(Prism::AssocNode)

            [literal(pair.key), literal(pair.value)]
          end
        else raise ArgumentError
        end
      end

      def collect(body, file, owner = nil, refined: false)
        return unless body.is_a?(Prism::StatementsNode)

        enabled = false
        body.body.each do |node|
          case node
          when Prism::ModuleNode, Prism::ClassNode
            path = node.constant_path.slice
            next unless /\A(?:::)?[A-Z]\w*(?:::[A-Z]\w*)*\z/.match?(path)

            collect(node.body, file, path.include?('::') ? path.delete_prefix('::') : [owner, path].compact.join('::'),
                    refined:)
          when Prism::DefNode
            next unless owner && node.receiver.is_a?(Prism::SelfNode)

            id = "#{owner}.#{node.name}"
            @invalid[id] = 'ambiguous method' if @methods.key?(id)
            @invalid[id] = 'unsupported refinement' if refined
            @methods[id] = node
          when Prism::CallNode
            next if node.receiver

            refined = true if node.name == :using
            args = node.arguments&.arguments || []
            if node.name == :extend && %w[::Leanfran::Verify Leanfran::Verify].include?(args.first&.slice)
              enabled = true
            end
            next unless enabled && owner && node.name == :model

            location = node.location
            begin
              name, data = args.map { |a| literal(a) }
              raise ArgumentError unless args.size == 2 && name.is_a?(String) && data.is_a?(Hash)

              id = "#{owner}.#{name}"
              raise ArgumentError if @contracts.key?(id)

              @contracts[id] = data
              @origins[id] = { file: file, line: location.start_line, column: location.start_character_column + 1 }
            rescue ArgumentError
              raise ContentError, "#{file}:#{location.start_line}:1: error: expected a unique literal model declaration"
            end
          end
        end
      end

      def calls(id)
        owner = id.split('.').first
        stack = [@methods[id]].compact
        result = []
        until stack.empty?
          node = stack.pop
          stack.concat(node.compact_child_nodes)
          next unless node.is_a?(Prism::CallNode) && (!node.receiver || node.receiver.is_a?(Prism::SelfNode))

          child = "#{owner}.#{node.name}"
          result << child if @methods.key?(child)
        end
        result.uniq.sort
      end

      def reachable(id, seen = {})
        return if seen[id]

        seen[id] = true
        (@edges[id] ||= calls(id)).each { |child| reachable(child, seen) }
        seen.keys.sort
      end

      def functions(inputs)
        @contracts.sort.map do |id, data|
          sources = reachable(id).map { |key| [key, @methods[key]&.slice, @contracts[key], @invalid[key]] }
          labels = data.key?('refines') ? ['refines'] : []
          labels += data['ensures'].keys if data['ensures'].is_a?(Hash)
          labels = ['model'] if labels.empty? || labels.any? { |l| !Embed::NAME.match?(l) }
          hash = Digest::SHA256.hexdigest(RT::Json.write([sources, inputs.sort]))
          { id: id, data: data, origin: @origins[id], labels: labels, hash: hash }
        end
      end

      def fetch(id)
        raise ArgumentError, @invalid[id] if @invalid[id]

        @methods.fetch(id) { raise ArgumentError, 'expected def self.method' }
      end
    end
  end
end
