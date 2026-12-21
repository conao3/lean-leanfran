# frozen_string_literal: true

module Leanfran
  module Verify
    def model(name, **contract)
      (@leanfran_models ||= {})[name.to_sym] = contract
    end

    def self.host(id)
      path, name = id.split('.')
      owner = path.split('::').reduce(Object) do |parent, seg|
        raise NameError, "unloaded Ruby model #{id}" unless parent.const_defined?(seg, false) && !parent.autoload?(seg)

        parent.const_get(seg, false)
      end
      unless owner.singleton_class.public_instance_methods(false).include?(name.to_sym)
        raise NameError, "expected own public method #{id}"
      end

      method = owner.public_method(name)
      raise NameError, "expected own public method #{id}" unless method.owner == owner.singleton_class

      method
    end

    def self.check_model(owner, name = nil, **) # rubocop:disable Naming/PredicateMethod
      require_relative 'cli/model_tester'
      CLI::ModelTester.new(**).check?(owner, name)
    end

    def check_model(name = nil, **)
      Verify.check_model(self, name, **)
    end
  end

  module RT
    class << self
      def define_spec(owner, name, target, params, result)
        specs = owner.instance_variable_get(:@leanfran_specs) || {}
        specs[name] = [target, params, result]
        owner.instance_variable_set(:@leanfran_specs, specs)
        (@specs ||= {})[name] = specs[name]
      end

      def spec(name)
        (@specs || {}).fetch(name) { raise ArgumentError, "unloaded Lean spec #{name}" }
      end

      def bridge(id, original, params, result, raw)
        method = Verify.host(id)
        args = params.each_with_index.map { |(desc, _mode), i| decode(desc, raw[i]) }
        contract = method.receiver.instance_variable_get(:@leanfran_models)&.fetch(method.name, nil)
        if contract && contract.fetch(:params).values.zip(args).any? { |type, x| outside?(type, x) }
          forwarded = true
          return original.call(*raw)
        end
        encode(result, normalize(result, method.call(*args), '$result'))
      ensure
        params.each_with_index { |(_, mode), i| dec(raw[i]) if mode == :own } unless forwarded
      end

      def outside?(type, value)
        if type.is_a?(Array)
          if value.is_a?(Array)
            return value.each_with_index.any? do |x, i|
              outside?(type[type.first == :prod ? i + 1 : 1], x)
            end
          end

          case value
          when Option::Some, Except::Err
            return outside?(type[1], value.is_a?(Option::Some) ? value.value : value.error)
          when Except::Ok then return outside?(type[2], value.value)
          end
          return false
        end
        return value.negative? if type == :nat

        match = /\A(u?)int(8|16|32|64)\z/.match(type.to_s)
        match && !integer_range([match[1].empty? ? :sint : :uint, match[2].to_i]).cover?(value)
      end
    end
  end
end
