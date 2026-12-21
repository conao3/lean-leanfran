# frozen_string_literal: true

module Leanfran
  module RT
    class JsonSchema
      DIALECTS = {
        'draft-2020-12' => 'https://json-schema.org/draft/2020-12/schema',
        'draft-07' => 'http://json-schema.org/draft-07/schema#',
        'openapi-3.0' => nil
      }.freeze
      BASE64 = '^(?:[A-Za-z0-9+/]{4})*(?:[A-Za-z0-9+/][AQgw]==|[A-Za-z0-9+/]{2}[AEIMQUYcgkosw048]=)?(?![\s\S])'

      def initialize(target)
        raise ArgumentError, "unknown schema target #{target}" unless DIALECTS.key?(target)

        @dialect = DIALECTS[target]
        @openapi = @dialect.nil?
        @key = target == 'draft-2020-12' ? '$defs' : 'definitions'
        @definitions = {}
        @active = {}
      end

      def render(klass)
        schema = named(klass)
        schema = { 'allOf' => [schema] } if schema.key?('$ref') && @key == 'definitions'
        schema['$schema'] = @dialect if @dialect
        schema[@key] = @definitions unless @definitions.empty?
        Json.write(schema)
      end

      private

      def object(fields)
        result = { 'type' => 'object', 'properties' => fields, 'additionalProperties' => false }
        result['required'] = fields.keys unless fields.empty?
        result
      end

      def bounded(schema, bounds)
        bounds.each do |key, limit|
          exclusive = key.start_with?('exclusive')
          key = key.delete_prefix('exclusive').downcase if exclusive && @openapi
          if schema.key?(key)
            old = schema[key]
            next if key.start_with?('max', 'exclusiveMax') ? old < limit : old > limit
          end
          if @openapi && %w[minimum maximum].include?(key)
            flag = "exclusive#{key.capitalize}"
            schema.delete(flag) if schema[key] != limit
            schema[flag] = true if exclusive
          end
          schema[key] = limit
        end
        schema
      end

      def describe(desc)
        kind, a, b = desc
        case kind
        when :nat, :int, :sint, :uint, :fin
          range = RT.integer_range(desc)
          { 'type' => 'integer', 'minimum' => range.begin, 'maximum' => range.end }.compact
        when :string then { 'type' => 'string' }
        when :char then { 'type' => 'string', 'minLength' => 1, 'maxLength' => 1 }
        when :bool then { 'type' => 'boolean' }
        when :float, :float32
          limit = kind == :float ? Float::MAX : 3.4028234663852886e38
          { 'oneOf' => [{ 'type' => 'number', 'minimum' => -limit, 'maximum' => limit }, { 'enum' => Json::SPECIAL.keys }] }
        when :unit
          @openapi ? { 'type' => 'string', 'nullable' => true, 'enum' => [nil] } : { 'type' => 'null' }
        when :bytes
          encoding = @openapi ? { 'format' => 'byte' } : { 'contentEncoding' => 'base64' }
          encoding.merge('type' => 'string', 'pattern' => BASE64)
        when :list, :array then { 'type' => 'array', 'items' => describe(a) }
        when :prod then object('fst' => describe(a), 'snd' => describe(b))
        when :option then { 'oneOf' => [object({}), object('value' => describe(a))] }
        when :except then { 'oneOf' => [object('error' => describe(a)), object('value' => describe(b))] }
        when :named then named(a.call)
        when :refined then bounded(describe(a), desc.last)
        end
      end

      def variant_schema(kind, variant)
        tag = { 'type' => 'string', 'enum' => [variant.name] }
        return tag if kind == :enum

        fields = object(variant.fields.to_h { |f| [f.key, bounded(describe(f.desc), f.bounds)] })
        kind == :record ? fields : object('ctor' => tag, 'fields' => fields)
      end

      def named(klass)
        key = klass.name
        if @active[key] || @definitions.key?(key)
          @definitions[key] ||= {}
          return { '$ref' => "#/#{@key}/#{key}" }
        end

        @active[key] = true
        variants = klass.variant ? [klass.variant] : klass.variants
        choices = variants.map { |v| variant_schema(klass.kind, v) }
        result = choices.size == 1 ? choices.first : { 'oneOf' => choices }
        @active.delete(key)
        return result unless @definitions.key?(key)

        @definitions[key] = result
        { '$ref' => "#/#{@key}/#{key}" }
      end
    end
  end
end
