# frozen_string_literal: true

module Leanfran
  module RT
    class Handle < Ref
      attr_reader :file

      def initialize(file)
        super([])
        @file = file
      end

      def release
        @file.close
      rescue ::IOError, SystemCallError
        # A Lean finalizer has no result channel.
      end
    end

    class << self
      def lean_panic_fn(_fallback, message) = raise("panic: #{message.data.sub(/\APANIC at .*?:\d+:\d+: /, '')}")
      alias lean_panic_fn_borrowed lean_panic_fn

      def lean_io_mono_ms_now = Process.clock_gettime(Process::CLOCK_MONOTONIC, :millisecond)
      def lean_io_mono_nanos_now = Process.clock_gettime(Process::CLOCK_MONOTONIC, :nanosecond)

      def lean_io_getenv(key)
        value = ENV.fetch(key.data, nil) unless key.data.include?("\0")
        value ? Ctor.new(1, [string(value)]) : 0
      end

      def lean_st_mk_ref(value) = Ref.new([value])
      def lean_st_ref_get(ref) = inc(ref.fields.first)

      def lean_st_ref_swap(ref, value)
        old = ref.fields.first
        ref.fields[0] = value
        old
      end

      def lean_st_ref_take(ref) = lean_st_ref_swap(ref, 0)

      def lean_st_ref_put(ref, value)
        dec(lean_st_ref_swap(ref, value))
        0
      end

      def io_result(path = '')
        Ctor.new(0, [yield])
      rescue Errno::ENOENT
        error = Ctor.new(11, [string(path), string('no such file or directory')])
        error.scalars[16] = 2
        Ctor.new(1, [error])
      rescue ::IOError, SystemCallError, ArgumentError => e
        Ctor.new(1, [Ctor.new(18, [string(e.message)])])
      end

      def lean_io_metadata(name)
        io_result(name.data) do
          stat = File.stat(name.data)
          times = [stat.atime, stat.mtime].map do |t|
            Ctor.new(0, [t.to_i]).tap { |x| x.scalars[8] = t.nsec }
          end
          result = Ctor.new(0, times)
          result.scalars[16] = stat.size
          result.scalars[24] = stat.nlink
          result.scalars[32] = if stat.directory?
                                 0
                               else
                                 (stat.file? ? 1 : 3)
                               end
          result
        end
      end

      def lean_io_prim_handle_mk(name, mode)
        io_result(name.data) { Handle.new(File.open(name.data, %w[rb wb wbx r+b ab].fetch(mode))) }
      end

      def lean_io_prim_handle_read(handle, count)
        io_result { Buffer.new(handle.file.read([count, 1 << 20].min) || ''.b) }
      end

      def lean_io_prim_handle_write(handle, data)
        io_result do
          handle.file.write(data.data)
          0
        end
      end
      alias lean_io_prim_handle_put_str lean_io_prim_handle_write

      def lean_io_prim_handle_get_line(handle)
        io_result { string(handle.file.gets.to_s.dup.force_encoding(Encoding::UTF_8).scrub) }
      end

      def lean_io_prim_handle_flush(handle)
        io_result do
          handle.file.flush
          0
        end
      end

      def output_stream(stream)
        flush = Closure.new(lambda { |_|
          io_result do
            stream.flush
            0
          end
        }, 1, [])
        write = lambda do |value, _|
          io_result do
            stream.write(value.data)
            0
          end
        ensure
          dec(value)
        end
        read = ->(*) { io_result { raise ::IOError, 'stream is not readable' } }
        tty = ->(_) { stream.tty? ? 1 : 0 }
        Ctor.new(0, [flush, Closure.new(read, 2, []), Closure.new(write, 2, []),
                     Closure.new(read, 1, []), Closure.new(write, 2, []), Closure.new(tty, 1, [])])
      end

      def lean_get_stdout = output_stream($stdout)
      def lean_get_stderr = output_stream($stderr)
    end
  end
end
