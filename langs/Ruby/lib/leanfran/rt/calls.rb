# frozen_string_literal: true

module Leanfran
  module RT
    class Closure < Ref
      attr_reader :target, :arity

      def initialize(target, arity, captured)
        super(captured)
        @target = target
        @arity = arity
      end
    end

    TailCall = Struct.new(:target, :args, :release)

    class << self
      def lean_sorry(_synthetic)
        raise "executed 'sorry'"
      end

      # A borrowed closure parameter stays alive through the entire tail chain.
      def run(value)
        pending = []
        while value.is_a?(TailCall)
          pending.concat(value.release) if value.release
          value = value.target.call(*value.args)
        end
        value
      ensure
        pending.reverse_each { |x| dec(x) }
      end

      def tail_apply(fn, args)
        while true
          all = fn.fields.map { |x| inc(x) }.concat(args)
          dec(fn)
          return Closure.new(fn.target, fn.arity, all) if all.size < fn.arity

          value = TailCall.new(fn.target, all.shift(fn.arity))
          return value if all.empty?

          fn = run(value)
          args = all
        end
      end

      def apply(fn, args) = run(tail_apply(fn, args))

      # ST.Out is the value itself. EST.Out is an owned tagged result.
      def unwrap(result)
        payload = result.fields.fetch(0)
        raise IOError, yield(payload) unless result.tag.zero?

        inc(payload)
      ensure
        dec(result)
      end
    end
  end
end
