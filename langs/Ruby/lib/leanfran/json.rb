# frozen_string_literal: true

module Leanfran
  module RT
    class Json
      ESCAPES = { '"' => '"', '\\' => '\\', '/' => '/', 'b' => "\b", 'f' => "\f",
                  'n' => "\n", 'r' => "\r", 't' => "\t" }.freeze
      SPECIAL = { 'Infinity' => Float::INFINITY, '-Infinity' => -Float::INFINITY, 'NaN' => Float::NAN }.freeze

      def self.parse(text)
        new(text).parse
      end

      def initialize(text)
        raise ValidationError.new('$', 'expected JSON text') unless text.is_a?(String)

        @text = text.b
        @pos = 0
      end

      def parse
        result = value('$', 0)
        space
        fail_at('$', 'trailing input') unless @pos == @text.bytesize
        result
      end

      def self.write(x)
        case x
        when nil, UNIT then 'null'
        when Option::NONE then '{}'
        when Option::Some, Except::Ok then write('value' => x.value)
        when Except::Err then write('error' => x.error)
        when Bytes then write(x.to_base64)
        when String
          escaped = x.gsub(/["\\\x00-\x1f]/) { |c| format('\\u%04x', c.ord) }
          %("#{escaped}")
        when Integer, true, false then x.to_s
        when Float then x.finite? ? x.to_s : write(x.to_s)
        when Array then "[#{x.map { |v| write(v) }.join(',')}]"
        when Hash
          fields = x.map { |k, v| "#{write(k.to_s)}:#{write(v)}" }
          "{#{fields.join(',')}}"
        when Value then x.to_json
        else raise ArgumentError, 'unsupported JSON value'
        end
      end

      def self.fields(value)
        variant = value.class.variant
        return variant.name if value.class.kind == :enum

        fields = variant.fields.to_h { |f| [f.key, output(f.desc, value.to_h.fetch(f.name))] }
        value.class.kind == :record ? fields : { 'ctor' => variant.name, 'fields' => fields }
      end

      def self.output(desc, x)
        kind, a, b = desc
        case kind
        when :unit then nil
        when :bytes then x.to_base64
        when :list, :array then x.map { |item| output(a, item) }
        when :prod then { 'fst' => output(a, x.first), 'snd' => output(b, x.last) }
        when :option then x.equal?(Option::NONE) ? {} : { 'value' => output(a, x.value) }
        when :except
          x.is_a?(Except::Err) ? { 'error' => output(a, x.error) } : { 'value' => output(b, x.value) }
        when :refined then output(a, x)
        else x
        end
      end

      private

      def fail_at(path, message)
        raise ValidationError.new(path, "#{message} at byte #{@pos}")
      end

      def scan(pattern)
        match = pattern.match(@text, @pos)
        return unless match

        @pos = match.end(0)
        match[0]
      end

      def space
        scan(/\G[ \r\n\t]*/)
      end

      def value(path, depth)
        fail_at(path, 'too deeply nested') if depth > 256
        space
        case @text.getbyte(@pos)
        when 34 then string(path)
        when 123 then object(path, depth)
        when 91 then array(path, depth)
        else
          token = scan(/\G(?:true|false|null|-?(?:0|[1-9]\d*)(?:\.\d+)?(?:[Ee][+-]?\d+)?)/)
          case token
          when nil then fail_at(path, 'expected a value')
          when 'true' then true
          when 'false' then false
          when 'null' then nil
          when /[.Ee]/
            number = Float(token)
            fail_at(path, 'number out of range') unless number.finite?
            number
          else Integer(token, 10)
          end
        end
      end

      def object(path, depth)
        @pos += 1
        space
        result = {}
        return result if scan(/\G\}/)

        while true
          key = string(path)
          child = "#{path}.#{key}"
          fail_at(child, 'duplicate field') if result.key?(key)
          space
          fail_at(child, 'expected colon') unless scan(/\G:/)
          result[key] = value(child, depth + 1)
          space
          return result if scan(/\G\}/)

          fail_at(path, 'expected comma') unless scan(/\G,/)
          space
        end
      end

      def array(path, depth)
        @pos += 1
        space
        result = []
        return result if scan(/\G\]/)

        while true
          result << value("#{path}[#{result.size}]", depth + 1)
          space
          return result if scan(/\G\]/)

          fail_at(path, 'expected comma') unless scan(/\G,/)
        end
      end

      def hex(path)
        digits = scan(/\G[0-9a-fA-F]{4}/)
        fail_at(path, 'invalid Unicode escape') unless digits
        digits.to_i(16)
      end

      def unicode(path)
        code = hex(path)
        if (0xd800..0xdbff).cover?(code)
          fail_at(path, 'missing low surrogate') unless scan(/\G\\u/)
          low = hex(path)
          fail_at(path, 'invalid low surrogate') unless (0xdc00..0xdfff).cover?(low)
          code = 0x10000 + ((code - 0xd800) << 10) + low - 0xdc00
        elsif (0xdc00..0xdfff).cover?(code)
          fail_at(path, 'isolated low surrogate')
        end
        code.chr(Encoding::UTF_8).b
      end

      def string(path)
        fail_at(path, 'expected string') unless scan(/\G"/)
        result = ''.b
        while true
          result << scan(/\G[^"\\\x00-\x1f]*/)
          break if scan(/\G"/)

          fail_at(path, 'invalid string') unless scan(/\G\\/)
          esc = scan(%r{\G["\\/bfnrtu]})
          fail_at(path, 'invalid escape') unless esc
          result << (esc == 'u' ? unicode(path) : ESCAPES.fetch(esc))
        end
        fail_at(path, 'invalid UTF-8') unless result.force_encoding(Encoding::UTF_8).valid_encoding?
        result
      end
    end

    class JsonInput
      def read(desc, x, path)
        kind, a, b = desc
        case kind
        when :unit
          raise ValidationError.new(path, 'expected null') unless x.nil?

          UNIT
        when :bytes then Bytes.from_base64(x, path)
        when :named then named(a.call, x, path)
        when :refined then RT.normalize(desc, read(a, x, path), path)
        when :list, :array
          raise ValidationError.new(path, 'expected array') unless x.is_a?(Array)

          x.each_with_index.map { |v, i| read(a, v, "#{path}[#{i}]") }
        when :prod
          RT.check_keys(x, %w[fst snd], path)
          [read(a, x['fst'], "#{path}.fst"), read(b, x['snd'], "#{path}.snd")]
        when :option
          return Option::NONE if x == {}

          RT.check_keys(x, ['value'], path)
          Option::Some.new(read(a, x['value'], "#{path}.value"))
        when :except
          if x.is_a?(Hash) && x.key?('error')
            RT.check_keys(x, ['error'], path)
            Except::Err.new(read(a, x['error'], "#{path}.error"))
          else
            RT.check_keys(x, ['value'], path)
            Except::Ok.new(read(b, x['value'], "#{path}.value"))
          end
        when :float, :float32
          return Json::SPECIAL.fetch(x) if Json::SPECIAL.key?(x)

          if x.is_a?(Numeric)
            number = RT.normalize(desc, x.to_f, path)
            return number if number.finite?
          end
          raise ValidationError.new(path, 'invalid floating point number')
        else RT.normalize(desc, x, path)
        end
      end

      def named(base, x, path)
        klass = base
        if base.kind != :record
          RT.check_keys(x, %w[ctor fields], path) if base.kind == :sum
          tag = base.kind == :sum ? x['ctor'] : x
          unless base.variants.any? { |v| v.name == tag }
            raise ValidationError.new(base.kind == :sum ? "#{path}.ctor" : path, 'unknown constructor')
          end

          klass = base.const_get(tag, false)
          return klass.new if base.kind == :enum

          x = x['fields']
          path = "#{path}.fields"
        end
        fields = klass.variant.fields
        RT.check_keys(x, fields.map(&:key), path)
        args = fields.to_h { |f| [f.name, read(f.desc, x[f.key], "#{path}.#{f.key}")] }
        klass.construct(args, path)
      end
    end
  end
end
