# frozen_string_literal: true

module Leanfran
  module RT
    # Ruby owns the storage. Lean's count determines whether an update may
    # consume that storage. Zero is reserved for persistent module constants.
    class Ref
      attr_accessor :rc
      attr_reader :fields

      def initialize(fields)
        @rc = 1
        @fields = fields
      end
    end

    class Ctor < Ref
      attr_accessor :tag
      attr_reader :scalars

      def initialize(tag, fields)
        super(fields)
        @tag = tag
        @scalars = {}
      end
    end

    class << self
      def tag(x) = x.is_a?(Ctor) ? x.tag : x
      def lean_obj_tag_nat(x) = tag(x)
      def shared(x) = x.is_a?(Ref) && x.rc == 1 ? 0 : 1

      def inc(x, n = 1)
        x.rc += n if x.is_a?(Ref) && x.rc.positive?
        x
      end

      def dec(x, n = 1)
        return unless x.is_a?(Ref) && x.rc.positive?

        pending = [x]
        until pending.empty?
          obj = pending.pop
          next unless obj.is_a?(Ref) && obj.rc.positive?

          obj.rc -= n
          n = 1
          raise 'reference count underflow' if obj.rc.negative?

          next unless obj.rc.zero?

          obj.release if obj.is_a?(Handle)
          pending.concat(obj.fields)
        end
      end

      def persistent(x)
        pending = [x]
        until pending.empty?
          obj = pending.pop
          next unless obj.is_a?(Ref) && obj.rc.positive?

          obj.rc = 0
          pending.concat(obj.fields)
        end
        x
      end

      def reset(x, n)
        if shared(x).zero?
          n.times { |i| dec(x.fields[i]) }
          x.fields.clear
          x
        else
          dec(x)
          0
        end
      end

      def reuse(x, tag, fields)
        return Ctor.new(tag, fields) unless x.is_a?(Ctor) && x.rc == 1

        x.tag = tag
        x.fields.replace(fields)
        x.scalars.clear
        x
      end
    end
  end
end
