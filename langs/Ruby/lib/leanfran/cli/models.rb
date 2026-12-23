# frozen_string_literal: true

module Leanfran
  module CLI
    class Models
      CONST_PATH = /\A(?:::)?[A-Z]\w*(?:::[A-Z]\w*)*\z/
      TAINT_CALLS = %i[
        define_singleton_method class_eval module_eval instance_eval
        define_method alias_method module_function remove_method undef_method
      ].freeze

      attr_reader :methods, :contracts, :edges

      def initialize
        @owners = {}
        @methods = {}
        @contracts = {}
        @origins = {}
        @edges = {}
        @invalid = {}
        @tainted = {}
      end

      def register_owners(root_body)
        stack = [[root_body, nil]]
        until stack.empty?
          node, owner = stack.pop
          next unless node

          if node.is_a?(Prism::ModuleNode) || node.is_a?(Prism::ClassNode)
            path = node.constant_path.slice
            if CONST_PATH.match?(path)
              next_owner = path.start_with?('::') ? path.delete_prefix('::') : [owner, path].compact.join('::')
              @owners[next_owner] = true
              stack << [node.body, next_owner] if node.body
              next
            end
          end
          node.compact_child_nodes.reverse_each { |child| stack << [child, owner] }
        end
      end

      def unwrap_parens(node)
        while node.is_a?(Prism::ParenthesesNode)
          inner = node.body
          if inner.is_a?(Prism::StatementsNode)
            break unless inner.body.one?

            node = inner.body.first
          elsif inner
            node = inner
          else
            break
          end
        end
        node
      end

      def resolve_const(node, lexical_owner)
        node = unwrap_parens(node)
        return nil unless node.is_a?(Prism::ConstantReadNode) || node.is_a?(Prism::ConstantPathNode)

        raw = node.slice
        return nil unless CONST_PATH.match?(raw)
        return raw.delete_prefix('::') if raw.start_with?('::')

        parts = lexical_owner ? lexical_owner.split('::') : []
        parts.length.downto(0) do |k|
          candidate = (parts[0...k] + [raw]).join('::')
          return candidate if @owners.key?(candidate)
        end
        [lexical_owner, raw].compact.join('::')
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

      def record_method(target_owner, name, node, refined:, conditional:)
        return unless target_owner

        id = "#{target_owner}.#{name}"
        @invalid[id] = 'ambiguous method' if @methods.key?(id) || conditional
        @invalid[id] = 'unsupported refinement' if refined
        @methods[id] ||= node
      end

      def taint_owner(target_owner, message)
        @tainted[target_owner] ||= message if target_owner
      end

      def call_target_owner(receiver, owner, singleton_owner)
        recv = unwrap_parens(receiver)
        return singleton_owner || owner if recv.nil? || recv.is_a?(Prism::SelfNode)

        if recv.is_a?(Prism::CallNode) && recv.name == :singleton_class &&
           (recv.arguments.nil? || recv.arguments.arguments.empty?)
          inner = unwrap_parens(recv.receiver)
          return singleton_owner || owner if inner.nil? || inner.is_a?(Prism::SelfNode)

          return resolve_const(inner, owner)
        end
        resolve_const(recv, owner)
      end

      def push_children(stack, node, owner, singleton_owner, refined)
        child_scope = { refined: refined, enabled: false }
        node.compact_child_nodes.reverse_each do |child|
          stack << [child, owner, singleton_owner, true, child_scope]
        end
      end

      def collect(root_body, file)
        return unless root_body.is_a?(Prism::StatementsNode)

        stack = [[root_body, nil, nil, false, { refined: false, enabled: false }]]
        until stack.empty?
          node, owner, singleton_owner, conditional, scope = stack.pop
          case node
          when Prism::StatementsNode
            sub_scope = { refined: scope[:refined], enabled: false }
            node.body.reverse_each { |stmt| stack << [stmt, owner, singleton_owner, conditional, sub_scope] }
          when Prism::ModuleNode, Prism::ClassNode
            path = node.constant_path.slice
            if CONST_PATH.match?(path)
              next_owner = path.start_with?('::') ? path.delete_prefix('::') : [owner, path].compact.join('::')
              if node.body
                stack << [node.body, next_owner, nil, conditional, { refined: scope[:refined], enabled: false }]
              end
            else
              taint_owner(singleton_owner || owner, 'unsupported dynamic module')
              push_children(stack, node, owner, singleton_owner, scope[:refined])
            end
          when Prism::SingletonClassNode
            target = resolve_singleton_target(node, owner, singleton_owner)
            stack << [node.body, owner, target, conditional, { refined: scope[:refined], enabled: false }] if node.body
          when Prism::DefNode
            record_def(node, owner, singleton_owner, refined: scope[:refined], conditional:)
            push_children(stack, node, owner, singleton_owner, scope[:refined])
          when Prism::AliasMethodNode, Prism::UndefNode
            taint_owner(singleton_owner || owner, 'unsupported dynamic definition')
          when Prism::CallNode
            handle_call(node, file, owner, singleton_owner, conditional, scope)
            push_children(stack, node, owner, singleton_owner, scope[:refined])
          else
            push_children(stack, node, owner, singleton_owner, scope[:refined])
          end
        end
      end

      def resolve_singleton_target(node, owner, singleton_owner)
        expr = unwrap_parens(node.expression)
        if expr.is_a?(Prism::SelfNode)
          return owner unless singleton_owner

          taint_owner(singleton_owner, 'unsupported singleton class')
          nil
        elsif (resolved = resolve_const(expr, owner))
          resolved
        else
          taint_owner(singleton_owner || owner, 'unsupported singleton class')
          nil
        end
      end

      def record_def(node, owner, singleton_owner, refined:, conditional:)
        recv = unwrap_parens(node.receiver)
        if recv.nil?
          record_method(singleton_owner, node.name, node, refined:, conditional:) if singleton_owner
        elsif recv.is_a?(Prism::SelfNode)
          record_method(owner, node.name, node, refined:, conditional:) if owner && !singleton_owner
        elsif (resolved = resolve_const(recv, owner))
          record_method(resolved, node.name, node, refined:, conditional:)
        else
          taint_owner(singleton_owner || owner, 'unsupported dynamic definition')
        end
      end

      def handle_call(node, file, owner, singleton_owner, conditional, scope)
        args = node.arguments&.arguments || []
        unless node.receiver
          scope[:refined] = true if node.name == :using
          if !singleton_owner && !conditional && node.name == :extend
            scope[:enabled] = true if %w[::Leanfran::Verify Leanfran::Verify].include?(args.first&.slice)
            taint_owner(owner, 'unsupported extend self') if args.any? { |a| unwrap_parens(a).is_a?(Prism::SelfNode) }
          end
        end
        if TAINT_CALLS.include?(node.name)
          target = call_target_owner(node.receiver, owner, singleton_owner)
          taint_owner(target, "unsupported #{node.name}")
        end
        return unless !node.receiver && !singleton_owner && scope[:enabled] && owner && node.name == :model

        record_contract(node, args, file, owner)
      end

      def record_contract(node, args, file, owner)
        location = node.location
        name, data = args.map { |a| literal(a) }
        raise ArgumentError unless args.size == 2 && name.is_a?(String) && data.is_a?(Hash)

        id = "#{owner}.#{name}"
        raise ArgumentError if @contracts.key?(id)

        @contracts[id] = data
        @origins[id] = { file: file, line: location.start_line, column: location.start_character_column + 1 }
      rescue ArgumentError
        raise ContentError, "#{file}:#{location.start_line}:1: error: expected a unique literal model declaration"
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

      def reachable(id)
        seen = {}
        pending = [id]
        until pending.empty?
          cur = pending.pop
          next if seen[cur]

          seen[cur] = true
          (@edges[cur] ||= calls(cur)).each { |child| pending << child unless seen[child] }
        end
        seen.keys.sort
      end

      def reason(id)
        @invalid[id] || @tainted[id.split('.').first]
      end

      def functions(inputs)
        @contracts.sort.map do |id, data|
          sources = reachable(id).map { |key| [key, @methods[key]&.slice, @contracts[key], reason(key)] }
          labels = data.key?('refines') ? ['refines'] : []
          labels += data['ensures'].keys if data['ensures'].is_a?(Hash)
          labels = ['model'] if labels.empty? || labels.any? { |l| !Embed::NAME.match?(l) }
          hash = Digest::SHA256.hexdigest(RT::Json.write([sources, inputs.sort]))
          { id: id, data: data, origin: @origins[id], labels: labels, hash: hash }
        end
      end

      def fetch(id)
        err = reason(id)
        raise ArgumentError, err if err

        @methods.fetch(id) { raise ArgumentError, 'expected def self.method' }
      end
    end
  end
end
