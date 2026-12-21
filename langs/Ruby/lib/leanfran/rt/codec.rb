# frozen_string_literal: true

module Leanfran
  module RT
    class << self
      def check_keys(obj, keys, path)
        raise ValidationError.new(path, 'expected an object') unless obj.is_a?(Hash)

        missing = (keys - obj.keys).first
        raise ValidationError.new("#{path}.#{missing}", 'missing field') if missing

        extra = (obj.keys - keys).first
        raise ValidationError.new("#{path}.#{extra}", 'unexpected field') if extra
      end

      def integer_range(desc)
        kind, width = desc
        case kind
        when :nat then (0..)
        when :int then Range.new(nil, nil)
        when :fin then 0..(width - 1)
        when :uint then 0..((1 << width) - 1)
        when :sint then -(1 << (width - 1))..((1 << (width - 1)) - 1)
        end
      end

      def normalize(desc, x, path, active = {}.compare_by_identity)
        kind, a, b = desc
        case kind
        when :nat, :int, :uint, :sint, :fin
          return x if x.is_a?(Integer) && integer_range(desc).cover?(x)
        when :bool
          return x if x.equal?(true) || x.equal?(false)
        when :unit
          return UNIT if x.equal?(UNIT)
        when :string, :char
          if x.is_a?(String) && [Encoding::UTF_8, Encoding::US_ASCII].include?(x.encoding) &&
             x.valid_encoding? && (kind == :string || x.length == 1)
            return String.new(x, encoding: Encoding::UTF_8).freeze
          end
        when :float, :float32
          return kind == :float ? x : f32(x) if x.is_a?(Float)
        when :bytes
          return x if x.instance_of?(Bytes) && x.frozen?
        when :list, :array, :prod
          if x.is_a?(Array) && (kind != :prod || x.size == 2)
            raise ValidationError.new(path, 'cyclic array') if active[x]

            active[x] = true
            result = x.each_with_index.map do |item, i|
              normalize(kind == :prod ? desc[i + 1] : a, item, "#{path}[#{i}]", active)
            end
            active.delete(x)
            return result.freeze
          end
        when :option
          return x if x.equal?(Option::NONE)
          return Option::Some.new(normalize(a, x.value, "#{path}.value", active)) if x.is_a?(Option::Some)
        when :except
          return Except::Err.new(normalize(a, x.error, "#{path}.error", active)) if x.is_a?(Except::Err)
          return Except::Ok.new(normalize(b, x.value, "#{path}.value", active)) if x.is_a?(Except::Ok)
        when :named
          return x if x.is_a?(a.call) && x.frozen? && x.class.variant
        when :refined
          value = normalize(a, x, path, active)
          prove(b, [a], [value], path)
          return value
        end
        raise ValidationError.new(path, "invalid #{kind}")
      end

      def encode(desc, x)
        kind, a, b = desc
        case kind
        when :sint then x % (1 << a)
        when :string then string(x)
        when :char then x.ord
        when :bool then x ? 1 : 0
        when :unit then 0
        when :bytes then Buffer.new(x.to_s)
        when :option then x.equal?(Option::NONE) ? 0 : Ctor.new(1, [encode(a, x.value)])
        when :except
          x.is_a?(Except::Err) ? Ctor.new(0, [encode(a, x.error)]) : Ctor.new(1, [encode(b, x.value)])
        when :prod then Ctor.new(0, [encode(a, x[0]), encode(b, x[1])])
        when :array then Ref.new(x.map { |v| encode(a, v) })
        when :list then x.reverse_each.reduce(0) { |tail, item| Ctor.new(1, [encode(a, item), tail]) }
        when :refined then encode(a, x)
        when :named then encode_variant(x.class.variant, x.to_h)
        else x
        end
      end

      def encode_variant(v, values)
        if v.trivial
          field = v.fields.fetch(v.trivial)
          return encode(field.desc, values.fetch(field.name))
        end
        return v.tag if v.objects.zero? && v.scalars.zero?

        obj = Ctor.new(v.tag, Array.new(v.objects, 0))
        v.fields.each do |f|
          next if f.slot == :none

          storage = f.slot == :obj ? obj.fields : obj.scalars
          storage[f.pos] = encode(f.desc, values.fetch(f.name))
        end
        obj
      end

      def decode(desc, x)
        kind, a, b = desc
        case kind
        when :sint then x >= (1 << (a - 1)) ? x - (1 << a) : x
        when :string then x.data.dup.freeze
        when :char then x.chr(Encoding::UTF_8).freeze
        when :bool then !x.zero?
        when :unit then UNIT
        when :bytes then Bytes.new(x.data)
        when :option then tag(x).zero? ? Option::NONE : Option::Some.new(decode(a, x.fields.first))
        when :except
          tag(x).zero? ? Except::Err.new(decode(a, x.fields.first)) : Except::Ok.new(decode(b, x.fields.first))
        when :prod then [decode(a, x.fields[0]), decode(b, x.fields[1])].freeze
        when :array then x.fields.map { |v| decode(a, v) }.freeze
        when :list
          items = []
          until tag(x).zero?
            items << decode(a, x.fields.first)
            x = x.fields.last
          end
          items.freeze
        when :refined then normalize(desc, decode(a, x), '$')
        when :named then decode_variant(a.call, x)
        else x
        end
      end

      def decode_variant(base, x)
        v = base.variants.size == 1 ? base.variants.first : base.variants.fetch(tag(x))
        klass = base.kind == :record ? base : base.const_get(v.name, false)
        args = v.fields.each_with_index.to_h do |f, i|
          raw = if v.trivial == i then x
                elsif f.slot == :none then 0
                elsif f.slot == :obj then x.fields.fetch(f.pos)
                else
                  x.scalars.fetch(f.pos)
                end
          [f.name, decode(f.desc, raw)]
        end
        klass.new(**args)
      end

      def invoke(target, modes, descs, values)
        borrowed = []
        args = []
        modes.each_with_index do |mode, i|
          next if mode == :erased

          raw = descs[i] ? encode(descs[i], values[i]) : 0
          borrowed << raw if mode == :borrow
          args << raw
        end
        target.call(*args)
      ensure
        borrowed.each { |arg| dec(arg) }
      end

      def prove(proof, descs, values, path)
        return unless invoke(proof.target, proof.modes, descs, values).zero?

        raise ValidationError.new(path, proof.message)
      end

      def define_function(owner, name, target, params, result, est, error)
        owner.define_singleton_method(name) do |*args|
          RT.call_public(target, params, result, est, error, args)
        end
      end

      def call_public(target, params, result, est, error, args)
        expected = params.count { |name,| name }
        raise ArgumentError, "expected #{expected} arguments" unless args.size == expected

        values = params.map { |name, desc,| normalize(desc, args.shift, "$.#{name}") if name }
        raw = invoke(target, params.map(&:last), params.map { |p| p[1] }, values)
        if error && !tag(raw).zero?
          payload = raw.fields.first
          message = error.first.call(error.last ? payload : inc(payload))
          raise Leanfran::IOError, message.data.dup
        end
        decode(result, est ? raw.fields.first : raw)
      ensure
        dec(message)
        dec(raw)
      end
    end
  end
end
