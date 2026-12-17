package io.github.conao3.leanfran.rt;

import java.io.IOException;
import java.io.PrintStream;
import java.math.BigInteger;
import java.nio.ByteBuffer;
import java.nio.channels.FileChannel;
import java.nio.channels.NonReadableChannelException;
import java.nio.channels.NonWritableChannelException;
import java.nio.file.*;
import java.nio.file.attribute.BasicFileAttributes;
import java.nio.file.attribute.FileTime;
import static java.nio.file.StandardOpenOption.*;

abstract class RtIO extends RtStrings {
    // ST.Out has a single live field. EST.Out owns one field in either constructor.
    private static Object ok(Object value) { return construct(0, value); }
    private static Object failure(String message) { return construct(1, construct(18, string(message))); }

    private static Object fileError(String path, Exception e) {
        if (e instanceof NoSuchFileException) {
            Ctor error = ctor(11, 2, 4);
            setObj(error, 0, string(path));
            setObj(error, 1, string("no such file or directory"));
            setScalar32(error, 0, 2);
            return construct(1, error);
        }
        return failure(path + ": " + e);
    }

    private static final long START = System.nanoTime();

    public static Object lean_io_mono_ms_now() {
        return box(1 + (System.nanoTime() - START) / 1_000_000);
    }

    public static Object lean_io_getenv(Object key) {
        String name = asString(key);
        String value = name.indexOf(0) < 0 ? System.getenv(name) : null;
        return value == null ? ZERO : construct(1, string(value));
    }

    public static Object lean_st_mk_ref(Object value) { return construct(0, value); }
    public static Object lean_st_ref_get(Object ref) { return own(getObj(ref, 0)); }
    public static Object lean_st_ref_swap(Object ref, Object value) {
        Object old = getObj(ref, 0);
        setObj(ref, 0, value);
        return old;
    }
    public static Object lean_st_ref_put(Object ref, Object value) {
        dec(lean_st_ref_swap(ref, value));
        return ZERO;
    }
    public static Object lean_st_ref_take(Object ref) { return lean_st_ref_swap(ref, ZERO); }

    private static Object print(PrintStream stream, Object value) {
        try {
            if (value instanceof LByteArray b) stream.write(b.data, 0, b.size);
            else {
                LString s = (LString) value;
                stream.write(s.data, 0, s.size);
            }
            return stream.checkError() ? failure("stream write failed") : ok(ZERO);
        } finally {
            dec(value);
        }
    }

    private static Object output(PrintStream stream) {
        return construct(0,
                closure(args -> stream.checkError() ? failure("stream flush failed") : ok(ZERO), 1),
                closure(args -> failure("output stream is not readable"), 2),
                closure(args -> print(stream, args[0]), 2),
                closure(args -> failure("output stream is not readable"), 1),
                closure(args -> print(stream, args[0]), 2),
                closure(args -> box(bool(stream == System.out && System.console() != null)), 1));
    }

    public static Object lean_get_stdout() { return output(System.out); }
    public static Object lean_get_stderr() { return output(System.err); }

    private static Object time(FileTime t) {
        var instant = t.toInstant();
        Ctor result = ctor(0, 1, 4);
        setObj(result, 0, integer(BigInteger.valueOf(instant.getEpochSecond())));
        setScalar32(result, 0, instant.getNano());
        return result;
    }

    public static Object lean_io_metadata(Object name) {
        String path = asString(name);
        try {
            Path file = Path.of(path);
            var attrs = Files.readAttributes(file, BasicFileAttributes.class);
            long links = file.getFileSystem().supportedFileAttributeViews().contains("unix")
                    ? ((Number) Files.getAttribute(file, "unix:nlink")).longValue() : 1;
            Ctor result = ctor(0, 2, 17);
            setObj(result, 0, time(attrs.lastAccessTime()));
            setObj(result, 1, time(attrs.lastModifiedTime()));
            setScalar64(result, 0, attrs.size());
            setScalar64(result, 8, links);
            setScalar8(result, 16, attrs.isDirectory() ? 0 : attrs.isRegularFile() ? 1 : 3);
            return ok(result);
        } catch (IOException | InvalidPathException e) {
            return fileError(path, e);
        }
    }

    private static final class Handle extends RC {
        final FileChannel file;
        Handle(FileChannel file) { this.file = file; }
        @Override
        void release() {
            try {
                file.close();
            } catch (IOException ignored) {
                // Lean finalizers have no result channel.
            }
        }
    }

    public static Object lean_io_prim_handle_mk(Object name, int mode) {
        String path = asString(name);
        try {
            Path file = Path.of(path);
            return ok(new Handle(switch (mode) {
                case 0 -> FileChannel.open(file, READ);
                case 1 -> FileChannel.open(file, WRITE, CREATE, TRUNCATE_EXISTING);
                case 2 -> FileChannel.open(file, WRITE, CREATE_NEW);
                case 3 -> FileChannel.open(file, READ, WRITE);
                default -> FileChannel.open(file, CREATE, APPEND);
            }));
        } catch (IOException | InvalidPathException e) {
            return fileError(path, e);
        }
    }

    public static Object lean_io_prim_handle_read(Object handle, long count) {
        byte[] data = new byte[Long.compareUnsigned(count, 1 << 20) > 0 ? 1 << 20 : (int) count];
        try {
            int n = ((Handle) handle).file.read(ByteBuffer.wrap(data));
            return ok(new LByteArray(data, Math.max(0, n)));
        } catch (IOException | NonReadableChannelException e) {
            return failure(e.toString());
        }
    }

    private static Object write(Object handle, byte[] data, int size) {
        try {
            ByteBuffer buffer = ByteBuffer.wrap(data, 0, size);
            while (buffer.hasRemaining()) ((Handle) handle).file.write(buffer);
            return ok(ZERO);
        } catch (IOException | NonWritableChannelException e) {
            return failure(e.toString());
        }
    }

    public static Object lean_io_prim_handle_write(Object handle, Object bytes) {
        LByteArray value = (LByteArray) bytes;
        return write(handle, value.data, value.size);
    }

    public static Object lean_io_prim_handle_put_str(Object handle, Object text) {
        LString value = (LString) text;
        return write(handle, value.data, value.size);
    }

    public static Object lean_io_prim_handle_flush(Object handle) { return ok(ZERO); }
}
