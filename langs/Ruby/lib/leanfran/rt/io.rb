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

    APPROX_ERRNO = [
      %i[ENOMSG ENODATA],
      %i[ENOEXEC EINVAL],
      %i[EDOM EINVAL],
      %i[ENOSTR EINVAL],
      %i[EBADMSG EPROTO],
      %i[ECHILD ESRCH],
      %i[EDEADLK EBUSY],
      %i[EIDRM EPIPE],
      %i[EINPROGRESS EISCONN],
      %i[ENETRESET ECONNRESET],
      %i[ENOLINK ECONNRESET],
      %i[ENOLCK EAGAIN],
      %i[ENOSR ENOBUFS],
      %i[ETIME ETIMEDOUT],
      %i[ENOTSUP EOPNOTSUPP]
    ].each_with_object({}) do |(src, dst), map|
      next unless Errno.const_defined?(src, false) && Errno.const_defined?(dst, false)

      src_code = Errno.const_get(src, false)::Errno
      dst_code = Errno.const_get(dst, false)::Errno
      map[src_code] = dst_code unless src_code == dst_code
    end.freeze

    ERRNO_TABLE = [
      [:E2BIG, 14, 'argument list too long'],
      [:EACCES, 13, 'permission denied'],
      [:EADDRINUSE, 2, 'address already in use'],
      [:EADDRNOTAVAIL, 4, 'address not available'],
      [:EAFNOSUPPORT, 4, 'address family not supported'],
      [:EAGAIN, 14, 'resource temporarily unavailable'],
      [:EWOULDBLOCK, 14, 'resource temporarily unavailable'],
      [:EBADF, 12, 'bad file descriptor'],
      [:EBUSY, 2, 'resource busy or locked'],
      [:ECONNABORTED, 13, 'software caused connection abort'],
      [:ECONNREFUSED, 16, 'connection refused'],
      [:ECONNRESET, 3, 'connection reset by peer'],
      [:EDESTADDRREQ, 12, 'destination address required'],
      [:EEXIST, 0, 'file already exists'],
      [:EFAULT, 1, 'bad address in system call argument'],
      [:EFBIG, 13, 'file too large'],
      [:EHOSTUNREACH, 16, 'host is unreachable'],
      [:EILSEQ, 12, 'illegal byte sequence'],
      [:EINTR, 10, 'interrupted system call'],
      [:EINVAL, 12, 'invalid argument'],
      [:EIO, 5, 'i/o error'],
      [:EISCONN, 0, 'socket is already connected'],
      [:EISDIR, 15, 'illegal operation on a directory'],
      [:ELOOP, 12, 'too many symbolic links encountered'],
      [:EMFILE, 14, 'too many open files'],
      [:EMLINK, 14, 'too many links'],
      [:EMSGSIZE, 14, 'message too long'],
      [:ENAMETOOLONG, 12, 'name too long'],
      [:ENETDOWN, 3, 'network is down'],
      [:ENETUNREACH, 16, 'network is unreachable'],
      [:ENFILE, 14, 'file table overflow'],
      [:ENOBUFS, 14, 'no buffer space available'],
      [:ENODATA, 16, 'no data available'],
      [:ENODEV, 4, 'no such device'],
      [:ENOENT, 11, 'no such file or directory'],
      [:ENOMEM, 14, 'not enough memory'],
      [:ENOPROTOOPT, 4, 'protocol not available'],
      [:ENOSPC, 14, 'no space left on device'],
      [:ENOSYS, 4, 'function not implemented'],
      [:ENOTCONN, 12, 'socket is not connected'],
      [:ENOTDIR, 15, 'not a directory'],
      [:ENOTEMPTY, 6, 'directory not empty'],
      [:ENOTSOCK, 12, 'socket operation on non-socket'],
      [:ENOTTY, 7, 'inappropriate ioctl for device'],
      [:ENXIO, 16, 'no such device or address'],
      [:EOPNOTSUPP, 4, 'operation not supported on socket'],
      [:EPERM, 13, 'operation not permitted'],
      [:EPIPE, 3, 'broken pipe'],
      [:EPROTO, 8, 'protocol error'],
      [:EPROTONOSUPPORT, 8, 'protocol not supported'],
      [:EPROTOTYPE, 8, 'protocol wrong type for socket'],
      [:ERANGE, 4, 'result too large'],
      [:EROFS, 13, 'read-only file system'],
      [:ESPIPE, 4, 'invalid seek'],
      [:ESRCH, 16, 'no such process'],
      [:ETIMEDOUT, 9, 'connection timed out'],
      [:ETXTBSY, 2, 'text file is busy'],
      [:EXDEV, 4, 'cross-device link not permitted']
    ].each_with_object({}) do |(name, tag, msg), table|
      next unless Errno.const_defined?(name, false)

      code = Errno.const_get(name, false)::Errno
      table[code] ||= [tag, msg].freeze
    end.freeze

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

      def make_io_error(tag, code, details, path = nil)
        raw_code = code & 0xffff_ffff
        if tag.zero? || (10..16).cover?(tag)
          file_field = if [10, 11].include?(tag)
                         string(path || '')
                       elsif path
                         Ctor.new(1, [string(path)])
                       else
                         0
                       end
          err = Ctor.new(tag, [file_field, string(details)])
          err.scalars[16] = raw_code
          return err
        end
        err = Ctor.new(tag, [string(details)])
        err.scalars[8] = raw_code
        err
      end

      def decode_errno(code, path = nil, details = nil)
        uv = APPROX_ERRNO.fetch(code, code)
        tag, default_msg = ERRNO_TABLE[uv]
        return make_io_error(tag, code, details || default_msg, path) if tag

        make_io_error(1, code, details || "Unknown system error #{-code}", nil)
      end

      def io_result(path = nil)
        if path&.b&.include?("\0")
          return Ctor.new(1, [make_io_error(12, Errno::EINVAL::Errno, 'string contains NUL bytes', path)])
        end

        Ctor.new(0, [yield])
      rescue SystemCallError => e
        Ctor.new(1, [decode_errno(e.errno || 0, path)])
      rescue ::IOError, ArgumentError => e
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
        io_result { string(handle.file.gets("\n").to_s.dup.force_encoding(Encoding::UTF_8).scrub) }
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
