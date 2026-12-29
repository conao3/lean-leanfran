# frozen_string_literal: true

module Leanfran
  module RT
    class Buffer < Ref
      attr_reader :data

      def initialize(data)
        super([])
        @data = data
      end
    end

    class << self
      def lean_system_platform_nbits(_unit) = 64
      def lean_string_of_usize(value) = string(value.to_s)

      def lean_array_mk(list)
        items = []
        node = list
        until tag(node).zero?
          items << inc(node.fields.first)
          node = node.fields.last
        end
        dec(list)
        Ref.new(items)
      end

      def lean_string_mk(list)
        chars = lean_array_mk(list)
        string(chars.fields.pack('U*'))
      ensure
        dec(chars)
      end

      def lean_string_utf8_set(text, index, char)
        return text if index >= text.data.bytesize || lean_string_is_valid_pos(text, index).zero?

        result = writable(text)
        result.data.bytesplice(index...lean_string_utf8_next(result, index), char.chr(Encoding::UTF_8))
        result
      end

      def lean_string_validate_utf8(bytes)
        bytes.data.dup.force_encoding(Encoding::UTF_8).valid_encoding? ? 1 : 0
      end

      def lean_string_from_utf8_unchecked(bytes)
        result = writable(bytes)
        result.data.force_encoding(Encoding::UTF_8)
        result
      end

      def lean_byte_array_copy_slice(src, offset, dst, start, length, _exact)
        return dst if offset >= src.data.bytesize || length.zero?

        slice = src.data.byteslice(offset, [length, src.data.bytesize].min)
        result = writable(dst)
        result.data[[start, result.data.bytesize].min, slice.bytesize] = slice
        result
      end

      def writable(x)
        return x if x.rc == 1

        copy = x.is_a?(Buffer) ? Buffer.new(x.data.dup) : Ref.new(x.fields.map { |item| inc(item) })
        dec(x)
        copy
      end

      def lean_mk_empty_array = Ref.new([])
      def lean_mk_empty_array_with_capacity(_capacity) = lean_mk_empty_array
      def lean_array_get_size(x) = x.fields.size
      alias lean_array_size lean_array_get_size

      def lean_array_sz(x)
        dec(x)
        x.fields.size
      end

      def lean_array_push(x, item)
        a = writable(x)
        a.fields << item
        a
      end

      def lean_array_fget_borrowed(x, i) = x.fields.fetch(i)
      def lean_array_fget(x, i) = inc(x.fields.fetch(i))
      alias lean_array_uget lean_array_fget
      alias lean_array_uget_borrowed lean_array_fget_borrowed

      def lean_array_fset(x, i, item)
        a = writable(x)
        dec(a.fields.fetch(i))
        a.fields[i] = item
        a
      end
      alias lean_array_uset lean_array_fset

      def string(s)
        Buffer.new(String.new(encoding: Encoding::UTF_8) << s)
      end

      def lean_string_push(x, code)
        s = writable(x)
        s.data << code
        s
      end

      def lean_string_append(x, y)
        s = writable(x)
        s.data << y.data
        s
      end

      def lean_string_length(x) = x.data.length
      def lean_string_utf8_byte_size(x) = x.data.bytesize
      def lean_string_utf8_at_end(x, i) = i >= x.data.bytesize ? 1 : 0
      def lean_string_get_byte_fast(x, i) = x.data.getbyte(i)
      alias lean_string_uget_byte_fast lean_string_get_byte_fast

      def lean_string_utf8_next(x, i)
        return i + 1 if i >= x.data.bytesize

        case x.data.getbyte(i)
        when 0xc0..0xdf then i + 2
        when 0xe0..0xef then i + 3
        when 0xf0..0xf4 then i + 4
        else i + 1
        end
      end
      alias lean_string_utf8_next_fast lean_string_utf8_next

      def lean_string_utf8_prev(x, i)
        return 0 if i.zero?
        return i - 1 if i > x.data.bytesize

        i -= 1
        i -= 1 while i.positive? && (x.data.getbyte(i) & 0xc0) == 0x80
        i
      end

      def lean_string_utf8_get(x, i)
        return 'A'.ord unless i < x.data.bytesize && lean_string_is_valid_pos(x, i) == 1

        x.data.byteslice(i...lean_string_utf8_next(x, i)).ord
      end
      alias lean_string_utf8_get_fast lean_string_utf8_get

      def lean_string_is_valid_pos(x, i)
        return 1 if i == x.data.bytesize

        i < x.data.bytesize && (x.data.getbyte(i) & 0xc0) != 0x80 ? 1 : 0
      end

      def lean_string_utf8_extract(x, i, j)
        return string('') if lean_string_is_valid_pos(x, i).zero?

        j = x.data.bytesize if lean_string_is_valid_pos(x, j).zero?
        string(x.data.byteslice(i...j))
      end
      alias lean_string_utf8_extract_fast lean_string_utf8_extract
      def lean_string_dec_eq(x, y) = x.data == y.data ? 1 : 0
      def lean_string_dec_lt(x, y) = x.data < y.data ? 1 : 0
      def lean_string_memcmp_lt(x, y, i, j, size) = lean_string_memcmp_compare(x, y, i, j, size).zero? ? 1 : 0

      def lean_string_memcmp_compare(x, y, i, j, size)
        (x.data.byteslice(i, size).b <=> y.data.byteslice(j, size).b) + 1
      end

      def lean_mk_empty_byte_array(_capacity) = Buffer.new(String.new(encoding: Encoding::BINARY))
      def lean_byte_array_size(x) = x.data.bytesize
      def lean_byte_array_dec_lt(x, y) = x.data < y.data ? 1 : 0
      def lean_byte_array_compare(x, y) = (x.data <=> y.data) + 1
      def lean_byte_array_fget(x, i) = x.data.getbyte(i)
      alias lean_byte_array_uget lean_byte_array_fget
      def lean_byte_array_push(x, byte) = lean_string_push(x, byte)

      def lean_string_to_utf8(x)
        bytes = Buffer.new(x.data.b)
        dec(x)
        bytes
      end
    end
  end
end
