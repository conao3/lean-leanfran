# frozen_string_literal: true

module Leanfran
  class ValidationError < ArgumentError
    attr_reader :path

    def initialize(path, message)
      @path = path
      super("#{path}: #{message}")
    end
  end

  class IOError < ::IOError; end
  class StaleError < StandardError; end

  module JsonValue
    def to_json(_state = nil) = RT::Json.write(self)
  end

  UNIT = Object.new.extend(JsonValue).freeze

  module Option
    NONE = Object.new.extend(JsonValue).freeze
    Some = Data.define(:value) { include JsonValue }
  end

  module Except
    Ok = Data.define(:value) { include JsonValue }
    Err = Data.define(:error) { include JsonValue }
  end

  class Bytes
    include JsonValue

    def initialize(data)
      raise ValidationError.new('$', 'expected a binary string') unless data.is_a?(String)

      @data = data.b.freeze
      freeze
    end

    def to_s = @data.dup
    def to_base64 = [@data].pack('m0')
    def ==(other) = other.is_a?(Bytes) && @data == other.to_s
    alias eql? ==
    def hash = @data.hash

    def self.from_base64(s, path = '$')
      raise ArgumentError unless s.is_a?(String)

      bytes = new(s.unpack1('m0'))
      raise ArgumentError unless bytes.to_base64 == s

      bytes
    rescue ArgumentError
      raise ValidationError.new(path, 'invalid Base64')
    end
  end

  module RT
    Field = Data.define(:name, :key, :desc, :slot, :pos, :bounds)
    Variant = Data.define(:name, :tag, :objects, :scalars, :trivial, :fields, :proofs)
    Proof = Data.define(:target, :modes, :field, :message)

    class Value
      class << self
        attr_reader :kind, :variants, :variant, :root

        def setup(kind, variants, root, variant)
          @kind = kind
          @variants = variants.freeze
          @root = root
          @variant = variant
          variant&.fields&.each { |f| define_method(f.name) { @values.fetch(f.name) } }
        end

        def from_json(text)
          value = JsonInput.new.read([:named, -> { root }], Json.parse(text), '$')
          raise ValidationError.new('$', 'wrong constructor') unless value.is_a?(self)

          value
        end

        def json_schema(target = 'draft-2020-12')
          JsonSchema.new(target).render(self)
        end

        def construct(args, path)
          allocate.tap { |v| v.send(:build, args, path) }
        end
      end

      def initialize(**args)
        build(args, '$')
      end

      def to_h = @values
      def deconstruct = @values.values.freeze
      def deconstruct_keys(_keys) = @values
      def ==(other) = other.instance_of?(self.class) && @values == other.to_h
      alias eql? ==
      def hash = [self.class, @values].hash
      def to_json(_state = nil) = Json.write(Json.fields(self))

      private

      def build(args, path)
        variant = self.class.variant
        raise ValidationError.new(path, 'expected a concrete constructor') unless variant

        RT.check_keys(args, variant.fields.map(&:name), path)
        @values = variant.fields.to_h do |field|
          [field.name, RT.normalize(field.desc, args.fetch(field.name), "#{path}.#{field.key}")]
        end.freeze
        variant.proofs.each do |proof|
          RT.prove(proof, variant.fields.map(&:desc), @values.values, "#{path}.#{proof.field}")
        end
        freeze
      end
    end

    def self.define_type(owner, name, kind, variants)
      base = owner.const_set(name, Class.new(Value))
      base.setup(kind, variants, base, kind == :record ? variants.first : nil)
      return if kind == :record

      variants.each do |variant|
        child = base.const_set(variant.name, Class.new(base))
        child.setup(kind, variants, base, variant)
      end
    end
  end
end
