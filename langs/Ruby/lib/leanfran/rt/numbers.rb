# frozen_string_literal: true

module Leanfran
  module RT
    HASH_MULTIPLIER = 0xc6a4a7935bd1e995
    MASK64 = (1 << 64) - 1

    class << self
      def lean_uint64_mix_hash(h, k)
        k = (k * HASH_MULTIPLIER) & MASK64
        ((h ^ k ^ (k >> 47) ^ HASH_MULTIPLIER) * HASH_MULTIPLIER) & MASK64
      end

      def lean_uint32_mix_hash(h, k)
        k = (k * 0xcc9e2d51) & 0xffffffff
        h ^= ((k ^ (k >> 15)) * 0x1b873593) & 0xffffffff
        ((((h << 13) | (h >> 19)) * 5) + 0xe6546b64) & 0xffffffff
      end

      def lean_uint64_mul_mod(x, y, m) = m.zero? ? (x * y) & MASK64 : (x * y) % m

      # Lean hashes the UTF-8 bytes with MurmurHash64A, seed 11.
      def lean_string_hash(value)
        bytes = value.data
        m = HASH_MULTIPLIER
        h = (11 ^ (bytes.bytesize * m)) & MASK64
        bytes.unpack('Q<*') do |word|
          k = (word * m) & MASK64
          h = ((h ^ ((k ^ (k >> 47)) * m)) * m) & MASK64
        end
        tail = bytes.bytesize % 8
        unless tail.zero?
          last = bytes.byteslice(-tail, tail).b.ljust(8, "\0").unpack1('Q<')
          h = ((h ^ last) * m) & MASK64
        end
        h = ((h ^ (h >> 47)) * m) & MASK64
        h ^ (h >> 47)
      end

      def lean_int_div(x, y)
        return 0 if y.zero?

        q = x.abs / y.abs
        x.negative? == y.negative? ? q : -q
      end

      def lean_int_mod(x, y) = x - (y * lean_int_div(x, y))
      def lean_int_emod(x, y) = y.zero? ? x : x % y.abs
      def lean_int_ediv(x, y) = y.zero? ? 0 : (x - lean_int_emod(x, y)) / y
      def lean_int_neg(x) = -x
      def lean_int_neg_succ_of_nat(x) = -x - 1
      def lean_int_dec_nonneg(x) = x.negative? ? 0 : 1
      def lean_nat_abs(x) = x.abs
      def lean_nat_to_int(x) = x
      def lean_int_to_nat(x) = x
      def lean_nat_succ(x) = x + 1
      def lean_nat_pred(x) = [0, x - 1].max
      def lean_nat_sub(x, y) = [0, x - y].max
      def lean_int_sub(x, y) = x - y
      def lean_nat_div(x, y) = y.zero? ? 0 : x / y
      def lean_nat_mod(x, y) = y.zero? ? x : x % y
      def lean_nat_gcd(x, y) = x.gcd(y)
      def lean_nat_log2(x) = [0, x.bit_length - 1].max
      def lean_nat_trailing_zeros(x) = x.zero? ? 0 : (x & -x).bit_length - 1
      alias lean_int_trailing_zeros lean_nat_trailing_zeros

      # Each row is a remainder with its coefficients.
      def lean_nat_extended_gcd(x, y)
        row = [x, 1, 0]
        last = [y, 0, 1]
        until row[0].zero?
          quotient = last[0] / row[0]
          row, last = last.zip(row).map { |a, b| a - (quotient * b) }, row
        end
        Ctor.new(0, last)
      end

      def lean_nat_shiftl(x, y) = x << y
      def lean_nat_shiftr(x, y) = x >> y
      def lean_nat_lxor(x, y) = x ^ y
      def lean_int_xor(x, y) = x ^ y

      %w[nat int].each do |type|
        { add: :+, mul: :*, land: :&, lor: :|, pow: :** }.each do |op, method|
          define_method("lean_#{type}_#{op}") { |x, y| x.public_send(method, y) }
        end
        { eq: :==, le: :<=, lt: :< }.each do |op, method|
          define_method("lean_#{type}_dec_#{op}") { |x, y| x.public_send(method, y) ? 1 : 0 }
        end
        define_method("lean_#{type}_repr") { |x| string(x.to_s) }
      end

      # Signed words cross the IR boundary as unsigned bit patterns.
      %w[uint8 uint16 uint32 uint64 usize int8 int16 int32 int64 isize].each do |type|
        width = type.end_with?('size') ? 64 : type[/\d+/].to_i
        mask = (1 << width) - 1
        sign = type.start_with?('i') ? 1 << (width - 1) : 0
        read = ->(x) { (x ^ sign) - sign }
        prefix = "lean_#{type}_"
        define_method("#{prefix}of_nat") { |x| x & mask }
        if sign.zero?
          define_method("#{prefix}of_nat_mk") { |x| x & mask }
          define_method("#{prefix}to_nat") { |x| x }
        else
          define_method("#{prefix}of_int") { |x| x & mask }
          define_method("#{prefix}to_int") { |x| read.call(x) }
          define_method("#{prefix}abs") { |x| read.call(x).abs & mask }
        end
        define_method("#{prefix}neg") { |x| -x & mask }
        define_method("#{prefix}complement") { |x| ~x & mask }
        define_method("#{prefix}shift_left") { |x, y| (x << (y % width)) & mask }
        define_method("#{prefix}shift_right") { |x, y| (read.call(x) >> (y % width)) & mask }
        define_method("#{prefix}div") { |x, y| lean_int_div(read.call(x), read.call(y)) & mask }
        define_method("#{prefix}mod") { |x, y| lean_int_mod(read.call(x), read.call(y)) & mask }
        { add: :+, sub: :-, mul: :*, land: :&, lor: :|, xor: :^ }.each do |op, method|
          define_method("#{prefix}#{op}") { |x, y| x.public_send(method, y) & mask }
        end
        { eq: :==, le: :<=, lt: :< }.each do |op, method|
          define_method("#{prefix}dec_#{op}") { |x, y| read.call(x).public_send(method, read.call(y)) ? 1 : 0 }
        end
        # Conversions between words extend with the sign of their source, or truncate.
        (sign.zero? ? %w[uint8 uint16 uint32 uint64 usize] : %w[int8 int16 int32 int64 isize]).each do |target|
          next if target == type

          target_mask = (1 << (target.end_with?('size') ? 64 : target[/\d+/].to_i)) - 1
          define_method("#{prefix}to_#{target}") { |x| read.call(x) & target_mask }
        end
        define_method("lean_bool_to_#{type}") { |x| x }
        define_method("#{prefix}to_float") { |x| read.call(x).to_f }
        define_method("#{prefix}to_float32") { |x| f32(read.call(x)) }
      end

      def lean_int64_to_int_sint(x) = lean_int64_to_int(x)
      def f32(x) = [x].pack('e').unpack1('e')
      def lean_float32_to_bits(x) = [x].pack('e').unpack1('L<')
      def lean_float32_of_bits(x) = [x].pack('L<').unpack1('e')
      def lean_float_to_float32(x) = f32(x)
      def lean_float32_to_float(x) = x
      def lean_float32_negate(x) = -x
      def lean_float_negate(x) = -x

      %w[float float32].each do |type|
        { add: :+, sub: :-, mul: :*, div: :/ }.each do |op, method|
          define_method("lean_#{type}_#{op}") do |x, y|
            value = x.public_send(method, y)
            type == 'float32' ? f32(value) : value
          end
        end
        { minimum: -1, maximum: 1 }.each do |op, sign|
          define_method("lean_#{type}_#{op}") do |x, y|
            next Float::NAN if x.nan? || y.nan?

            # The quotient by a zero tells its sign.
            order = x == y && x.zero? ? (1 / x) <=> (1 / y) : x <=> y
            order == sign ? x : y
          end
          define_method("lean_#{type}_#{op}_number") do |x, y|
            next y if x.nan?

            y.nan? ? x : public_send("lean_#{type}_#{op}", x, y)
          end
        end
        { beq: :==, decLe: :<=, decLt: :< }.each do |op, method|
          define_method("lean_#{type}_#{op}") { |x, y| x.public_send(method, y) ? 1 : 0 }
        end
      end
    end
  end
end
