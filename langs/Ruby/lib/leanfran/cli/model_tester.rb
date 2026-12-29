# frozen_string_literal: true

module Leanfran
  module CLI
    class ModelTester
      def initialize(runs: ENV.fetch('LEANFRAN_RUNS', 200), seed: ENV.fetch('LEANFRAN_SEED', 1))
        @runs = Integer(runs)
        @seed = Integer(seed)
        raise ArgumentError, 'expected a positive run count' unless @runs.positive?
      end

      def check?(owner, name)
        models = owner.instance_variable_get(:@leanfran_models)
        if !models || models.empty?
          warn "#{owner.name} has no models"
          return false
        end

        models = { name => models.fetch(name) } if name
        models.map do |key, contract|
          @id = "#{owner.name}.#{key}"
          @contract = contract
          @random = Random.new(@seed)
          @method = Verify.host(@id)
          test?
        rescue StandardError => e
          warn "#{@id} failed: #{e.message}"
          false
        end.all?
      end

      def sample(desc, index, depth = 0)
        kind, a, b = desc
        raise ArgumentError, 'recursive model input' if depth > 12

        case kind
        when :int, :nat, :sint, :uint, :fin
          range = RT.integer_range(desc)
          lo = range.begin || -(1 << 64)
          hi = range.end || (1 << 64)
          [0, 1, -1, lo, hi, 2, -2].select { |n| range.cover?(n) }.fetch(index) { @random.rand(lo..hi) }
        when :bool then index < 2 ? index.zero? : @random.rand(2).zero?
        when :string then ['', 'a', 'é', "a\0😀"].fetch(index) do
          Array.new(@random.rand(8)) do
            sample([:char], index)
          end.join
        end
        when :char then ['a', '😀', 'é', "\0"].sample(random: @random)
        when :list, :array then Array.new(index.zero? ? 0 : @random.rand(5)) { sample(a, index, depth + 1) }
        when :prod then [sample(a, index, depth + 1), sample(b, index, depth + 1)]
        when :option then index.even? ? Option::NONE : Option::Some.new(sample(a, index, depth + 1))
        when :except
          if index.even?
            Except::Ok.new(sample(b, index, depth + 1))
          else
            Except::Err.new(sample(a, index, depth + 1))
          end
        when :named
          base = a.call
          variant = base.variants.sample(random: @random)
          klass = base.variant ? base : base.const_get(variant.name, false)
          klass.new(**variant.fields.to_h { |f| [f.name, sample(f.desc, index, depth + 1)] })
        else raise ArgumentError, "unsupported input #{kind}"
        end
      end

      def lean(name, args)
        target, params, result = RT.spec(name)
        RT.call_public(target, params, result, false, nil, args.dup)
      end

      def predicate(name, args)
        value = lean(name, args)
        raise TypeError, "#{name} must return Bool" unless value.equal?(true) || value.equal?(false)

        value
      end

      def evaluate(args)
        return :reject if @contract[:requires] && !predicate(@contract[:requires], args)

        label = :refines
        spec = @contract[:refines]
        expected = lean(spec, args) if spec
        begin
          got = @method.call(*args)
          raise RangeError, 'result out of range' if RT.outside?(@contract[:returns], got)

          detail = got.inspect
        rescue StandardError => e
          detail = "failed: #{e.message}"
          failed = true
        end
        if spec && (failed || expected != got)
          return [:refines, 'mismatch', "expected: #{expected.inspect}, got: #{detail}"]
        end

        @contract.fetch(:ensures, {}).each do |key, pred|
          label = key
          return [label, "#{pred} does not hold", "got: #{detail}"] if failed || !predicate(pred, args + [got])
        end
        nil
      rescue StandardError => e
        [label || :requires, 'the spec failed', "error: #{e.message}"]
      end

      def shrink(args, failure)
        args.each_with_index do |x, i|
          candidates = case x
                       when Integer
                         steps = x.abs.bit_length.downto(0).map { |p| 1 << p }
                         steps.map { |step| [step, x.abs].min }
                       when String, Array then (0...x.size).to_a
                       else []
                       end
          candidates.each do |step|
            trial = args.dup
            trial[i] = if x.is_a?(Integer)
                         next if step > args[i].abs

                         args[i] - ((x <=> 0) * step)
                       else
                         x[0, step]
                       end
            issue = evaluate(trial)
            next unless issue.is_a?(Array) && issue.take(2) == failure.take(2)

            args = trial
            failure = issue
            break unless x.is_a?(Integer)
          end
        end
        [args, failure]
      end

      def test?
        ref = @contract[:refines] || @contract.fetch(:ensures).values.first
        _, params, = RT.spec(ref)
        names = @contract.fetch(:params).keys
        run = 0
        discarded = 0
        while run < @runs
          args = params.take(names.size).map { |_, desc,| sample(desc, run + discarded) }
          issue = evaluate(args)
          if issue == :reject
            discarded += 1
            break if discarded > @runs * 100

            next
          end

          if issue
            args, (label, reason, detail) = shrink(args, issue)
            warn "#{@id} [#{label}]: #{reason} (seed #{@seed}, run #{run})"
            warn "  input: #{names.zip(args).map { |k, v| "#{k}=#{v.inspect}" }.join(', ')}"
            warn "  #{detail}"
            return false
          end
          run += 1
        end
        return true if run == @runs

        warn "#{@id} failed: too many rejected inputs (seed #{@seed}, run #{run})"
        false
      end
    end
  end
end
