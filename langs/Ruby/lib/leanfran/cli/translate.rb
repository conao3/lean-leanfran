# frozen_string_literal: true

require_relative 'scan'

module Leanfran
  module CLI
    class Translate
      NAME = /\A[A-Za-z_]\w*(?:\.[A-Za-z_]\w*)*\z/
      TYPES = %w[int nat bool string char int8 int16 int32 int64 uint8 uint16 uint32 uint64].to_h do |name|
        [name, name.capitalize.sub('Uint', 'UInt')]
      end.freeze

      def initialize(input)
        @input = input
        @definitions = {}
        @errors = {}
        @active = {}
      end

      def model(id)
        "LeanRubyModel.#{id.gsub('::', '.')}"
      end

      def type(t)
        case t
        when Array
          head, *args = t
          return identifier(args.fetch(0)) if head == 'named'

          arity = { 'array' => 1, 'list' => 1, 'option' => 1, 'prod' => 2, 'except' => 2 }.fetch(head)
          raise ArgumentError, 'invalid type arguments' unless args.size == arity

          "(#{head.capitalize} #{args.map { |x| type(x) }.join(' ')})"
        when String then TYPES.fetch(t) { identifier(t) }
        else raise ArgumentError, 'invalid model type'
        end
      end

      def identifier(name)
        raise ArgumentError, 'invalid Lean identifier' unless name.is_a?(String) && NAME.match?(name)

        name
      end

      def define(id)
        return if @definitions.key?(id) || @errors.key?(id)
        raise ArgumentError, 'recursive call' if @active[id]

        @active[id] = true
        begin
          node = @models.fetch(id)
          @models.edges.fetch(id).each do |dep|
            define(dep)
            raise ArgumentError, "calls #{dep}, which is unextracted" if @errors.key?(dep)
          end
          @definitions[id] = definition(id, node)
        rescue SystemStackError
          @errors[id] = 'RangeError: expression too deep'
        rescue ArgumentError, KeyError, TypeError, NoMethodError => e
          @errors[id] = e.message
        ensure
          @active.delete(id)
        end
      end

      def definition(id, node)
        @owner = id.split('.').first
        params = node.parameters
        names = params ? params.requireds.map { |p| p.name.to_s } : []
        if params && params.compact_child_nodes != params.requireds
          raise ArgumentError,
                'expected positional parameters'
        end

        contract = @models.contracts[id]
        if contract
          extra = contract.keys - %w[params returns refines requires ensures]
          raise ArgumentError, 'unsupported model option' unless extra.empty?
          raise ArgumentError, 'missing contract' unless contract['refines'] || contract['ensures']&.any?
        end
        @types = contract ? contract.fetch('params') : names.to_h { |name| [name, 'int'] }
        raise ArgumentError, 'parameters do not match' unless @types.keys == names

        result = contract ? contract.fetch('returns') : 'int'
        name = identifier(model(id))
        sig = @types.map { |n, t| "(v_#{identifier(n)} : #{type(t)})" }.join(' ')
        args = names.map { |n| "v_#{n}" }.join(' ')
        @locals = @types.transform_values.with_index { |t, i| unpack(t, "v_#{names[i]}") }
        @bindings = []
        body = statements(node.body)
        output = pack(result, body)
        code = (@bindings + [output]).join("\n  ")
        text = "def #{name} #{sig} : Ruby.M #{type(result)} := do\n  #{code}\n\n"
        return text unless contract

        prefix = names.empty? ? '' : "∀ #{sig}, "
        prefix += "(_root_.#{identifier(contract['requires'])} #{args}) = true → " if contract['requires']
        if contract['refines']
          text += "def #{name}.obligation.refines : Prop :=\n  " \
                  "#{prefix}(#{name} #{args}) = Except.ok (_root_.#{identifier(contract['refines'])} #{args})\n\n"
        end
        contract.fetch('ensures', {}).each do |label, pred|
          raise ArgumentError, 'invalid label' unless Embed::NAME.match?(label) && label != 'refines'

          text += "def #{name}.obligation.#{label} : Prop :=\n  " \
                  "#{prefix}Ruby.Ensures (#{name} #{args}) (_root_.#{identifier(pred)} #{args})\n\n"
        end
        text
      end

      def unpack(t, value)
        case t
        when /\Aint\d+\z/ then "(#{value}).toInt"
        when /\Auint\d+\z/, 'nat' then "(Int.ofNat (#{value})#{'.toNat' unless t == 'nat'})"
        else value
        end
      end

      def pack(t, value)
        /\A(?:u?int\d+|nat)\z/.match?(t.to_s) ? "Ruby.#{t} (#{value})" : "pure (#{value})"
      end

      # Evaluate assignments once, even if their result is unused. Exceptions
      # in a binding must still prevent the method from returning successfully.
      def statements(node)
        *before, last = node.body
        before.each do |stmt|
          case stmt
          when Prism::LocalVariableWriteNode
            key = stmt.name.to_s
            value = expr(stmt.value)
            @locals[key] = "local_#{identifier(key)}"
            @bindings << "let #{@locals[key]} := #{value}"
          when Prism::WhileNode then loop_statement(stmt)
          else raise ArgumentError, 'expected assignment or while loop'
          end
        end
        expr(last)
      end

      def loop_statement(node)
        raise ArgumentError, 'unsupported modifier loop' if node.begin_modifier?

        writes = node.statements.body
        unless writes.all? { |w| w.is_a?(Prism::LocalVariableWriteNode) }
          raise ArgumentError, 'expected assignments in while loop'
        end

        keys = writes.map { |w| w.name.to_s }.uniq
        initial = keys.map { |k| @locals.fetch(k) }.join(', ')
        keys.each { |k| @locals[k] = "local_#{identifier(k)}" }
        state = keys.map { |k| @locals[k] }.join(', ')
        condition = expr(node.predicate)
        body = writes.map { |w| "let #{@locals[w.name.to_s]} := #{expr(w.value)}" }.join('; ')
        @bindings << "let (#{state}) ← Ruby.loop (fun (#{state}) => do " \
                     "if (#{condition} : Bool) then do { #{body}; pure (.inl (#{state})) } " \
                     "else pure (.inr (#{state}))) 100000 (#{initial})"
      end

      def expr(node)
        case node
        when Prism::StatementsNode
          raise ArgumentError, 'expected a single expression' unless node.body.one?

          expr(node.body.first)
        when Prism::LocalVariableReadNode then @locals.fetch(node.name.to_s)
        when Prism::IntegerNode then "(#{node.value} : Int)"
        when Prism::TrueNode then 'true'
        when Prism::FalseNode then 'false'
        when Prism::StringNode
          codes = node.unescaped.codepoints.map { |x| "Char.ofNat #{x}" }
          "(String.ofList [#{codes.join(', ')}])"
        when Prism::ArrayNode then "#[#{node.elements.map { |n| expr(n) }.join(', ')}]"
        when Prism::ParenthesesNode then expr(node.body)
        when Prism::ElseNode then expr(node.statements)
        when Prism::IfNode
          predicate = expr(node.predicate)
          yes = expr(node.statements)
          no = expr(node.subsequent)
          if yes.include?('←') || no.include?('←')
            "(← Ruby.branch #{predicate} (fun _ => do pure #{yes}) (fun _ => do pure #{no}))"
          else
            "(if (#{predicate} : Bool) then #{yes} else #{no})"
          end
        when Prism::CallNode then call(node)
        else raise ArgumentError, 'unsupported Ruby expression'
        end
      end

      def call(node)
        raise ArgumentError, 'dynamic dispatch' if node.block || node.safe_navigation?

        args = (node.arguments&.arguments || []).map { |n| expr(n) }
        receiver = node.receiver
        if !receiver || receiver.is_a?(Prism::SelfNode)
          id = "#{@owner}.#{node.name}"
          contract = @models.contracts[id]
          @models.fetch(id)
          types = contract ? contract.fetch('params').values : Array.new(args.size, 'int')
          actual = args.zip(types).map { |x, t| "(← #{pack(t, x)})" }
          return unpack(contract&.fetch('returns'), "(← #{model(id)} #{actual.join(' ')})")
        end
        left = expr(receiver)
        right = args.first
        kind = @types[receiver.name.to_s] if receiver.is_a?(Prism::LocalVariableReadNode)
        case [node.name, args.size]
        when [:length, 0], [:size, 0]
          return "(Ruby.length #{left})" if kind == 'string'

          return "(Int.ofNat (#{left}).size)"
        when [:[], 1], [:fetch, 1]
          return "(← Ruby.atChar #{left} #{right})" if kind == 'string'

          return unpack(kind&.[](1), "(← Ruby.get #{left} #{right})")
        when [:[], 2] then return "(← Ruby.slice #{left} #{args.join(' ')})"
        when [:-@, 0] then return "(-#{left})"
        when [:!, 0] then return "(!#{left})"
        end
        raise ArgumentError, 'unsupported arguments' unless args.size == 1

        case node.name
        when :/, :% then "(← Ruby.#{node.name == :/ ? 'div' : 'rem'} #{left} #{right})"
        when :+, :-, :*
          op = kind == 'string' && node.name == :+ ? '++' : node.name
          "(#{left} #{op} #{right})"
        when :<, :>, :<=, :>= then "(decide (#{left} #{node.name} #{right}))"
        when :==, :!= then "(#{left} #{node.name} #{right})"
        else raise ArgumentError, "unsupported call #{node.name}"
        end
      end

      def run
        scan = Scan.new(@input)
        functions = scan.run[:functions]
        return { format: 1, modules: [], aggregates: [], functions: [] } if functions.empty?

        @models = scan.models
        users = Hash.new { |h, k| h[k] = [] }
        rows = functions.map do |f|
          id = f[:id]
          define(id)
          deps = @models.reachable(id)
          row = { id: id, model: model(id), dependencies: (deps - [id]) & @models.contracts.keys }
          if @errors[id]
            row[:error] = f[:origin].merge(message: @errors[id])
          else
            deps.each { |d| users[d] << id }
            data = f[:data]
            if data['refines'] && !data['requires'] && !data['params'].empty?
              row[:csimp] = [{ label: 'refines', spec: data['refines'], extern: "ruby:#{id}" }]
            end
          end
          row
        end
        parts = @definitions.filter_map { |id, text| { text: text, functions: users[id] } if users.key?(id) }
        imports = @input.fetch('blocks').values.map { |b| "import #{b.fetch('module')}\n" }.sort.join
        mod = { module: 'LeanRubyModel.Project', path: 'LeanRubyModel/Project.lean',
                text: "import LeanRubyLib.Ruby\n#{imports}\n",
                functions: @models.contracts.keys.sort, parts: parts }
        aggregate = { module: 'LeanRubyModels', path: 'LeanRubyModels.lean', text: "import LeanRubyModel.Project\n" }
        { format: 1, modules: [mod], aggregates: [aggregate], functions: rows }
      end
    end
  end
end
