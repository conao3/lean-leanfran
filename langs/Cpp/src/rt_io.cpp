// `IO`: results, errors, files, streams, references, clocks and the process.

#ifndef _GNU_SOURCE
#define _GNU_SOURCE 1
#endif

#include "leanfran/detail/io.hpp"

#include "leanfran/detail/array.hpp"
#include "leanfran/detail/nat.hpp"
#include "leanfran/detail/string.hpp"

#include <cctype>
#include <cerrno>
#include <charconv>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <thread>

#include <dirent.h>
#include <fcntl.h>
#include <sys/file.h>
#include <sys/stat.h>
#include <unistd.h>
#if defined(__APPLE__)
#include <mach-o/dyld.h>
#include <pthread.h>
#elif defined(__linux__)
#include <sys/syscall.h>
#endif

namespace leanfran {
inline namespace abi1 {
namespace rt {

/* Results */

Obj lean_io_result_take_value(Obj r) noexcept {
    const Obj v = lean_ctor_get(r, 0);
    lean_inc(v);
    lean_dec(r);
    return v;
}

void lean_io_result_show_error(Obj r) noexcept {
    const ::std::string text =
        "uncaught exception: " + io_error_to_string(lean_ctor_get(r, 0)) + "\n";
    ::std::fflush(stdout);
    ::std::fwrite(text.data(), 1, text.size(), stderr);
    ::std::fflush(stderr);
}

Obj init_value(Obj r) noexcept {
    if (!lean_io_result_is_ok(r)) {
        lean_io_result_show_error(r);
        ::std::_Exit(1);
    }
    return lean_io_result_take_value(r);
}

/* Errors */

namespace {

// The constructors of `IO.Error`.
enum ErrorTag : ::std::uint8_t {
    kAlreadyExists,
    kOtherError,
    kResourceBusy,
    kResourceVanished,
    kUnsupportedOperation,
    kHardwareFault,
    kUnsatisfiedConstraints,
    kIllegalOperation,
    kProtocolError,
    kTimeExpired,
    kInterrupted,
    kNoFileOrDirectory,
    kInvalidArgument,
    kPermissionDenied,
    kResourceExhausted,
    kInappropriateType,
    kNoSuchThing,
    kUnexpectedEof,
    kUserError,
};

// The constructors with a file name before the details. `kInterrupted` and
// `kNoFileOrDirectory` have a `String`, the others an `Option String`.
bool has_file(::std::uint32_t tag) noexcept {
    return tag == kAlreadyExists ||
           (tag >= kInterrupted && tag <= kNoSuchThing);
}
bool requires_file(::std::uint32_t tag) noexcept {
    return tag == kInterrupted || tag == kNoFileOrDirectory;
}

// `file` is borrowed or null; `details` is consumed.
Obj mk_error(ErrorTag tag, Obj file, int code, Obj details) noexcept {
    const auto os_code = static_cast<::std::uint32_t>(code);
    if (!has_file(tag)) {
        const Obj r = lean_alloc_ctor(tag, 1, sizeof(os_code));
        lean_ctor_set(r, 0, details);
        set_ctor_scalar<::std::uint32_t>(r, sizeof(Obj), os_code);
        return r;
    }
    Obj name = file;
    if (is_null(file)) {
        name = requires_file(tag) ? mk_string("", 0) : lean_box(0);
    } else {
        lean_inc(file);
        if (!requires_file(tag)) {
            name = mk_ctor1(1, file);
        }
    }
    const Obj r = lean_alloc_ctor(tag, 2, sizeof(os_code));
    lean_ctor_set(r, 0, name);
    lean_ctor_set(r, 1, details);
    set_ctor_scalar<::std::uint32_t>(r, 2 * sizeof(Obj), os_code);
    return r;
}

struct OsError {
    int code;
    ErrorTag tag;
    const char *message;
};

// The errors that libuv knows, with its messages.
constexpr OsError kOsErrors[] = {
    {E2BIG, kResourceExhausted, "argument list too long"},
    {EACCES, kPermissionDenied, "permission denied"},
    {EADDRINUSE, kResourceBusy, "address already in use"},
    {EADDRNOTAVAIL, kUnsupportedOperation, "address not available"},
    {EAFNOSUPPORT, kUnsupportedOperation, "address family not supported"},
    {EAGAIN, kResourceExhausted, "resource temporarily unavailable"},
    {EBADF, kInvalidArgument, "bad file descriptor"},
    {EBUSY, kResourceBusy, "resource busy or locked"},
    {ECONNABORTED, kPermissionDenied, "software caused connection abort"},
    {ECONNREFUSED, kNoSuchThing, "connection refused"},
    {ECONNRESET, kResourceVanished, "connection reset by peer"},
    {EDESTADDRREQ, kInvalidArgument, "destination address required"},
    {EEXIST, kAlreadyExists, "file already exists"},
    {EFAULT, kOtherError, "bad address in system call argument"},
    {EFBIG, kPermissionDenied, "file too large"},
    {EHOSTUNREACH, kNoSuchThing, "host is unreachable"},
    {EILSEQ, kInvalidArgument, "illegal byte sequence"},
    {EINTR, kInterrupted, "interrupted system call"},
    {EINVAL, kInvalidArgument, "invalid argument"},
    {EIO, kHardwareFault, "i/o error"},
    {EISCONN, kAlreadyExists, "socket is already connected"},
    {EISDIR, kInappropriateType, "illegal operation on a directory"},
    {ELOOP, kInvalidArgument, "too many symbolic links encountered"},
    {EMFILE, kResourceExhausted, "too many open files"},
    {EMLINK, kResourceExhausted, "too many links"},
    {EMSGSIZE, kResourceExhausted, "message too long"},
    {ENAMETOOLONG, kInvalidArgument, "name too long"},
    {ENETDOWN, kResourceVanished, "network is down"},
    {ENETUNREACH, kNoSuchThing, "network is unreachable"},
    {ENFILE, kResourceExhausted, "file table overflow"},
    {ENOBUFS, kResourceExhausted, "no buffer space available"},
    {ENODEV, kUnsupportedOperation, "no such device"},
    {ENOENT, kNoFileOrDirectory, "no such file or directory"},
    {ENOMEM, kResourceExhausted, "not enough memory"},
    {ENOPROTOOPT, kUnsupportedOperation, "protocol not available"},
    {ENOSPC, kResourceExhausted, "no space left on device"},
    {ENOSYS, kUnsupportedOperation, "function not implemented"},
    {ENOTCONN, kInvalidArgument, "socket is not connected"},
    {ENOTDIR, kInappropriateType, "not a directory"},
    {ENOTEMPTY, kUnsatisfiedConstraints, "directory not empty"},
    {ENOTSOCK, kInvalidArgument, "socket operation on non-socket"},
    {ENOTTY, kIllegalOperation, "inappropriate ioctl for device"},
    {ENXIO, kNoSuchThing, "no such device or address"},
    {EOPNOTSUPP, kUnsupportedOperation, "operation not supported on socket"},
    {EPERM, kPermissionDenied, "operation not permitted"},
    {EPIPE, kResourceVanished, "broken pipe"},
    {EPROTO, kProtocolError, "protocol error"},
    {EPROTONOSUPPORT, kProtocolError, "protocol not supported"},
    {EPROTOTYPE, kProtocolError, "protocol wrong type for socket"},
    {ERANGE, kUnsupportedOperation, "result too large"},
    {EROFS, kPermissionDenied, "read-only file system"},
    {ESPIPE, kUnsupportedOperation, "invalid seek"},
    {ESRCH, kNoSuchThing, "no such process"},
    {ETIMEDOUT, kTimeExpired, "connection timed out"},
    {ETXTBSY, kResourceBusy, "text file is busy"},
    {EXDEV, kUnsupportedOperation, "cross-device link not permitted"},
    {ENODATA, kNoSuchThing, "no data available"},
};

// The closest error that libuv knows, for the errors that it does not know.
constexpr int kApproximations[][2] = {
    {ENOMSG, ENODATA},       {ENOEXEC, EINVAL},     {EDOM, EINVAL},
    {ENOSTR, EINVAL},        {EBADMSG, EPROTO},     {ECHILD, ESRCH},
    {EDEADLK, EBUSY},        {EIDRM, EPIPE},        {EINPROGRESS, EISCONN},
    {ENETRESET, ECONNRESET}, {ENOLINK, ECONNRESET}, {ENOLCK, EAGAIN},
    {ENOSR, ENOBUFS},        {ETIME, ETIMEDOUT},
};

Obj mk_decimal_message(::std::string_view prefix, int code) noexcept {
    char buffer[64];
    ::std::memcpy(buffer, prefix.data(), prefix.size());
    const ::std::to_chars_result r =
        ::std::to_chars(buffer + prefix.size(), buffer + sizeof(buffer), code);
    return mk_string({buffer, static_cast<::std::size_t>(r.ptr - buffer)});
}

Obj io_error(int code, Obj file) noexcept {
    return lean_io_result_mk_error(lean_decode_io_error(code, file));
}
// The error of the last call. Read `errno` before anything can change it.
Obj last_error(Obj file = kNull) noexcept { return io_error(errno, file); }
Obj last_uv_error(Obj file = kNull) noexcept {
    return lean_io_result_mk_error(decode_uv_error(errno, file));
}
Obj ok_unit() noexcept { return lean_io_result_mk_ok(lean_box(0)); }
Obj user_error(::std::string_view message) noexcept {
    return lean_io_result_mk_error(lean_mk_io_user_error(mk_string(message)));
}

} // namespace

Obj lean_mk_io_user_error(Obj message) noexcept {
    return mk_ctor1(kUserError, message);
}

Obj decode_uv_error(int code, Obj file) noexcept {
    for (const OsError &e : kOsErrors) {
        if (e.code == code) {
            return mk_error(e.tag, file, code, mk_string(e.message));
        }
    }
    return mk_error(kOtherError, file, code,
                    mk_decimal_message("Unknown system error ", -code));
}

Obj lean_decode_io_error(int code, Obj file) noexcept {
    int known = code;
    for (const auto &[from, to] : kApproximations) {
        if (from == code) {
            known = to;
        }
    }
    for (const OsError &e : kOsErrors) {
        if (e.code == known) {
            return mk_error(e.tag, file, code, mk_string(e.message));
        }
    }
    return decode_uv_error(code, file);
}

::std::string io_error_to_string(Obj e) noexcept {
    if (lean_is_scalar(e)) {
        return "end of file";
    }
    const ::std::uint32_t tag = lean_obj_tag(e);
    const auto text = [](Obj s) { return ::std::string(string_view_of(s)); };
    const auto lower = [](::std::string s) {
        if (!s.empty() && s[0] >= 'A' && s[0] <= 'Z') {
            s[0] = static_cast<char>(s[0] - 'A' + 'a');
        }
        return s;
    };
    if (tag == kUserError) {
        return text(lean_ctor_get(e, 0));
    }
    const ::std::uint32_t fields = has_file(tag) ? 2 : 1;
    const ::std::string details = lower(text(lean_ctor_get(e, fields - 1)));
    ::std::string file;
    if (requires_file(tag)) {
        file = "\n  file: " + text(lean_ctor_get(e, 0));
    } else if (has_file(tag) && !lean_is_scalar(lean_ctor_get(e, 0))) {
        file = "\n  file: " + text(lean_ctor_get(lean_ctor_get(e, 0), 0));
    }
    const char *gist = "";
    bool show_details = true;
    switch (tag) {
    case kAlreadyExists:
        gist = "already exists";
        break;
    case kOtherError:
    case kPermissionDenied:
        gist = details.c_str();
        show_details = false;
        break;
    case kResourceBusy:
        gist = "resource busy";
        break;
    case kResourceVanished:
        gist = "resource vanished";
        break;
    case kUnsupportedOperation:
        gist = "unsupported operation";
        break;
    case kHardwareFault:
        gist = "hardware fault";
        show_details = false;
        break;
    case kUnsatisfiedConstraints:
        gist = "directory not empty";
        show_details = false;
        break;
    case kIllegalOperation:
        gist = "illegal operation";
        break;
    case kProtocolError:
        gist = "protocol error";
        break;
    case kTimeExpired:
        gist = "time expired";
        break;
    case kInterrupted:
        gist = "interrupted system call";
        break;
    case kNoFileOrDirectory:
        gist = "no such file or directory";
        show_details = false;
        break;
    case kInvalidArgument:
        gist = "invalid argument";
        break;
    case kResourceExhausted:
        gist = "resource exhausted";
        break;
    case kInappropriateType:
        gist = "inappropriate type";
        break;
    case kNoSuchThing:
        gist = "no such thing";
        break;
    default:
        break;
    }
    char code[16];
    const ::std::to_chars_result end =
        ::std::to_chars(code, code + sizeof(code),
                        ctor_scalar<::std::uint32_t>(e, fields * sizeof(Obj)));
    ::std::string r = gist;
    r += " (error code: ";
    r.append(code, end.ptr);
    if (show_details) {
        r += ", " + details;
    }
    return r + ")" + file;
}

/* Files */

namespace {

void close_file(void *f) noexcept {
    // The standard streams belong to the process.
    if (f != stdin && f != stdout && f != stderr) {
        ::std::fclose(static_cast<::std::FILE *>(f));
    }
}

constexpr ExternalClass kFileClass{close_file};

Obj wrap_file(::std::FILE *f) noexcept {
    return lean_alloc_external(&kFileClass, f);
}
::std::FILE *file_of(Obj h) noexcept {
    return static_cast<::std::FILE *>(lean_get_external_data(h));
}

// A path as a C string. A path with a NUL byte names no file.
class Path {
  public:
    explicit Path(Obj s) : text_(string_view_of(s)), source_(s) {}

    [[nodiscard]] bool valid() const noexcept {
        return text_.find('\0') == ::std::string::npos;
    }
    [[nodiscard]] const char *c_str() const noexcept { return text_.c_str(); }
    [[nodiscard]] Obj error() const noexcept {
        return lean_io_result_mk_error(
            mk_error(kInvalidArgument, source_, EINVAL,
                     mk_string("string contains NUL bytes")));
    }

  private:
    ::std::string text_;
    Obj source_;
};

// `ok ()` when `status`, the result of a system call, is 0.
Obj check(int status, Obj file = kNull) noexcept {
    return status == 0 ? ok_unit() : last_error(file);
}
Obj check_uv(int status, Obj file) noexcept {
    return status == 0 ? ok_unit() : last_uv_error(file);
}

Obj write_bytes(Obj h, ::std::string_view bytes) noexcept {
    return ::std::fwrite(bytes.data(), 1, bytes.size(), file_of(h)) ==
                   bytes.size()
               ? ok_unit()
               : last_error();
}

} // namespace

Obj lean_io_prim_handle_mk(Obj path, ::std::uint8_t mode) noexcept {
    const Path p(path);
    if (!p.valid()) {
        return p.error();
    }
    // The constructors of `IO.FS.Mode`.
    constexpr const char *kModes[] = {"r", "w", "wx", "r+", "a"};
    ::std::FILE *const f = ::std::fopen(p.c_str(), kModes[mode]);
    if (f == nullptr) {
        return last_error(path);
    }
    // Child processes of the host program do not inherit the file.
    ::fcntl(::fileno(f), F_SETFD, FD_CLOEXEC);
    return lean_io_result_mk_ok(wrap_file(f));
}
Obj lean_io_prim_handle_flush(Obj h) noexcept {
    return check(::std::fflush(file_of(h)));
}
Obj lean_io_prim_handle_put_str(Obj h, Obj s) noexcept {
    return write_bytes(h, string_view_of(s));
}
Obj lean_io_prim_handle_write(Obj h, Obj bytes) noexcept {
    return write_bytes(h, bytes_view(bytes));
}
Obj lean_io_prim_handle_get_line(Obj h) noexcept {
    ::std::FILE *const f = file_of(h);
    char *line = nullptr;
    ::std::size_t capacity = 0;
    const ::ssize_t n = ::getline(&line, &capacity, f);
    Obj r = kNull;
    if (n >= 0) {
        r = lean_io_result_mk_ok(
            mk_string_lossy({line, static_cast<::std::size_t>(n)}));
    } else if (::std::feof(f) != 0) {
        ::std::clearerr(f);
        r = lean_io_result_mk_ok(mk_string("", 0));
    } else {
        r = last_error();
    }
    ::std::free(line);
    return r;
}
Obj lean_io_prim_handle_read(Obj h, ::std::size_t n) noexcept {
    ::std::FILE *const f = file_of(h);
    const Obj r = alloc_sarray(1, 0, n);
    if (n != 0) {
        const ::std::size_t got = ::std::fread(byte_data(r), 1, n, f);
        if (got == 0) {
            if (::std::feof(f) == 0) {
                const Obj error = last_error();
                lean_dec(r);
                return error;
            }
            ::std::clearerr(f);
        }
        as<ArrayObject>(r)->size = got;
    }
    return lean_io_result_mk_ok(r);
}
::std::uint8_t lean_io_prim_handle_is_tty(Obj h) noexcept {
    return ::isatty(::fileno(file_of(h))) != 0 ? 1 : 0;
}
Obj lean_io_prim_handle_rewind(Obj h) noexcept {
    return check(::fseeko(file_of(h), 0, SEEK_SET));
}
Obj lean_io_prim_handle_truncate(Obj h) noexcept {
    ::std::FILE *const f = file_of(h);
    const ::off_t at = ::ftello(f);
    return check(at < 0 ? -1 : ::ftruncate(::fileno(f), at));
}

namespace {

int lock_file(Obj h, int operation) noexcept {
    return ::flock(::fileno(file_of(h)), operation);
}

} // namespace

Obj lean_io_prim_handle_lock(Obj h, ::std::uint8_t exclusive) noexcept {
    return check(lock_file(h, exclusive != 0 ? LOCK_EX : LOCK_SH));
}
Obj lean_io_prim_handle_try_lock(Obj h, ::std::uint8_t exclusive) noexcept {
    if (lock_file(h, (exclusive != 0 ? LOCK_EX : LOCK_SH) | LOCK_NB) == 0) {
        return lean_io_result_mk_ok(lean_box(1));
    }
    return errno == EWOULDBLOCK ? lean_io_result_mk_ok(lean_box(0))
                                : last_error();
}
Obj lean_io_prim_handle_unlock(Obj h) noexcept {
    return check(lock_file(h, LOCK_UN));
}

Obj lean_io_read_dir(Obj path) noexcept {
    const Path p(path);
    if (!p.valid()) {
        return p.error();
    }
    ::DIR *const dir = ::opendir(p.c_str());
    if (dir == nullptr) {
        return last_error(path);
    }
    Obj entries = alloc_array(0, 0);
    while (const ::dirent *const entry = ::readdir(dir)) {
        const ::std::string_view name = entry->d_name;
        if (name != "." && name != "..") {
            lean_inc(path);
            entries = lean_array_push(entries,
                                      mk_ctor2(0, path, mk_string_lossy(name)));
        }
    }
    ::closedir(dir);
    return lean_io_result_mk_ok(entries);
}

namespace {

// `IO.FS.SystemTime`: seconds and nanoseconds.
Obj system_time(const ::timespec &t) noexcept {
    const Obj r = lean_alloc_ctor(0, 1, sizeof(::std::uint32_t));
    lean_ctor_set(r, 0, int64_to_int(t.tv_sec));
    set_ctor_scalar<::std::uint32_t>(r, sizeof(Obj),
                                     static_cast<::std::uint32_t>(t.tv_nsec));
    return r;
}

// `IO.FS.Metadata`.
Obj metadata(const struct ::stat &s) noexcept {
#if defined(__APPLE__)
    const ::timespec &accessed = s.st_atimespec;
    const ::timespec &modified = s.st_mtimespec;
#else
    const ::timespec &accessed = s.st_atim;
    const ::timespec &modified = s.st_mtim;
#endif
    constexpr ::std::size_t kScalars = 2 * sizeof(Obj);
    const Obj r = lean_alloc_ctor(0, 2, 17);
    lean_ctor_set(r, 0, system_time(accessed));
    lean_ctor_set(r, 1, system_time(modified));
    set_ctor_scalar<::std::uint64_t>(r, kScalars,
                                     static_cast<::std::uint64_t>(s.st_size));
    set_ctor_scalar<::std::uint64_t>(r, kScalars + 8,
                                     ::std::uint64_t{s.st_nlink});
    const auto type = s.st_mode & S_IFMT;
    set_ctor_scalar<::std::uint8_t>(r, kScalars + 16,
                                    type == S_IFDIR   ? ::std::uint8_t{0}
                                    : type == S_IFREG ? ::std::uint8_t{1}
                                    : type == S_IFLNK ? ::std::uint8_t{2}
                                                      : ::std::uint8_t{3});
    return r;
}

template <class F> Obj with_path(Obj path, F f) noexcept {
    const Path p(path);
    return p.valid() ? f(p.c_str()) : p.error();
}

Obj read_metadata(Obj path, bool follow) noexcept {
    return with_path(path, [&](const char *p) {
        struct ::stat s{};
        return (follow ? ::stat(p, &s) : ::lstat(p, &s)) == 0
                   ? lean_io_result_mk_ok(metadata(s))
                   : last_uv_error(path);
    });
}

} // namespace

Obj lean_io_metadata(Obj path) noexcept { return read_metadata(path, true); }
Obj lean_io_symlink_metadata(Obj path) noexcept {
    return read_metadata(path, false);
}
Obj lean_io_create_dir(Obj path) noexcept {
    return with_path(
        path, [&](const char *p) { return check(::mkdir(p, 0777), path); });
}
Obj lean_io_remove_dir(Obj path) noexcept {
    return with_path(path,
                     [&](const char *p) { return check(::rmdir(p), path); });
}
Obj lean_io_remove_file(Obj path) noexcept {
    return with_path(
        path, [&](const char *p) { return check_uv(::unlink(p), path); });
}
Obj lean_chmod(Obj path, ::std::uint32_t mode) noexcept {
    return with_path(path, [&](const char *p) {
        return check(::chmod(p, static_cast<::mode_t>(mode)), path);
    });
}
Obj lean_io_rename(Obj from, Obj to) noexcept {
    return with_path(from, [&](const char *source) {
        return with_path(to, [&](const char *target) {
            if (::std::rename(source, target) == 0) {
                return ok_unit();
            }
            const int code = errno;
            ::std::string both(string_view_of(from));
            both += " and/or ";
            both += string_view_of(to);
            const Obj name = mk_string(both);
            const Obj r = io_error(code, name);
            lean_dec(name);
            return r;
        });
    });
}
Obj lean_io_hard_link(Obj file, Obj link) noexcept {
    return with_path(file, [&](const char *source) {
        return with_path(link, [&](const char *target) {
            return check_uv(::link(source, target), file);
        });
    });
}
Obj lean_io_realpath(Obj path) noexcept {
    const Obj r = with_path(path, [&](const char *p) {
        char *const real = ::realpath(p, nullptr);
        if (real == nullptr) {
            return lean_io_result_mk_error(
                mk_error(kNoFileOrDirectory, path, ENOENT, mk_string("", 0)));
        }
        const Obj text = mk_string_lossy(real);
        ::std::free(real);
        return lean_io_result_mk_ok(text);
    });
    lean_dec(path);
    return r;
}

namespace {

// The template of a new name in the directory for temporary files, which libuv
// finds in the same way.
::std::string temp_template() noexcept {
    ::std::string dir = "/tmp";
    for (const char *const name : {"TMPDIR", "TMP", "TEMP", "TEMPDIR"}) {
        const char *const value = ::std::getenv(name);
        if (value != nullptr && *value != '\0') {
            dir = value;
            break;
        }
    }
    if (dir.size() > 1 && dir.back() == '/') {
        dir.pop_back();
    }
    return dir + "/tmp.XXXXXXXX";
}

} // namespace

Obj lean_io_create_tempfile() noexcept {
    ::std::string name = temp_template();
    const int fd = ::mkstemp(name.data());
    if (fd < 0) {
        return last_uv_error();
    }
    ::fcntl(fd, F_SETFD, FD_CLOEXEC);
    ::std::FILE *const f = ::fdopen(fd, "r+");
    if (f == nullptr) {
        const Obj error = last_error();
        ::close(fd);
        return error;
    }
    return lean_io_result_mk_ok(
        mk_ctor2(0, wrap_file(f), mk_string_lossy(name)));
}
Obj lean_io_create_tempdir() noexcept {
    ::std::string name = temp_template();
    return ::mkdtemp(name.data()) == nullptr
               ? last_uv_error()
               : lean_io_result_mk_ok(mk_string_lossy(name));
}

/* Streams */

namespace {

// The steps of the closures in an `IO.FS.Stream`. The first argument is the
// file, and the last one the world token.
template <Obj (*Action)(Obj) noexcept> void file_step(TailCall &call) noexcept {
    const Owned h(arg<Obj>(call, 0));
    finish(call, Action(h.get()));
}
template <Obj (*Action)(Obj, Obj) noexcept>
void file_step2(TailCall &call) noexcept {
    const Owned h(arg<Obj>(call, 0));
    const Owned v(arg<Obj>(call, 1));
    finish(call, Action(h.get(), v.get()));
}
Obj read_boxed(Obj h, Obj n) noexcept {
    return lean_io_prim_handle_read(h, lean_unbox_usize(n));
}
Obj is_tty_boxed(Obj h) noexcept {
    return lean_box(lean_io_prim_handle_is_tty(h));
}

// `IO.FS.Stream.ofHandle`.
Obj stream_of(::std::FILE *f) noexcept {
    const Obj h = wrap_file(f);
    const auto method = [h](TailCall::Step step, ::std::uint32_t arity) {
        const Obj c = alloc_closure(step, arity, 1);
        lean_inc(h);
        lean_closure_set(c, 0, h);
        return c;
    };
    const Obj s = lean_alloc_ctor(0, 6, 0);
    lean_ctor_set(s, 0, method(file_step<lean_io_prim_handle_flush>, 2));
    lean_ctor_set(s, 1, method(file_step2<read_boxed>, 3));
    lean_ctor_set(s, 2, method(file_step2<lean_io_prim_handle_write>, 3));
    lean_ctor_set(s, 3, method(file_step<lean_io_prim_handle_get_line>, 2));
    lean_ctor_set(s, 4, method(file_step2<lean_io_prim_handle_put_str>, 3));
    lean_ctor_set(s, 5, method(file_step<is_tty_boxed>, 2));
    lean_dec(h);
    return s;
}

// The stream that a thread set in place of the one of the process.
struct ThreadStream {
    Obj stream = kNull;

    ThreadStream() noexcept = default;
    ThreadStream(const ThreadStream &) = delete;
    ThreadStream &operator=(const ThreadStream &) = delete;
    ~ThreadStream() {
        if (!is_null(stream)) {
            lean_dec(stream);
        }
    }

    [[nodiscard]] Obj get(Obj process_stream) const noexcept {
        const Obj s = is_null(stream) ? process_stream : stream;
        lean_inc(s);
        return s;
    }
    [[nodiscard]] Obj set(Obj process_stream, Obj s) noexcept {
        const Obj old = ::std::exchange(stream, s);
        return is_null(old) ? process_stream : old;
    }
};

thread_local ThreadStream thread_stdin;
thread_local ThreadStream thread_stdout;
thread_local ThreadStream thread_stderr;

Obj process_stdin() noexcept {
    static const Obj s = persistent(stream_of(stdin));
    return s;
}
Obj process_stdout() noexcept {
    static const Obj s = persistent(stream_of(stdout));
    return s;
}
Obj process_stderr() noexcept {
    static const Obj s = persistent(stream_of(stderr));
    return s;
}

} // namespace

Obj lean_get_stdin() noexcept { return thread_stdin.get(process_stdin()); }
Obj lean_get_stdout() noexcept { return thread_stdout.get(process_stdout()); }
Obj lean_get_stderr() noexcept { return thread_stderr.get(process_stderr()); }
Obj lean_get_set_stdin(Obj s) noexcept {
    return thread_stdin.set(process_stdin(), s);
}
Obj lean_get_set_stdout(Obj s) noexcept {
    return thread_stdout.set(process_stdout(), s);
}
Obj lean_get_set_stderr(Obj s) noexcept {
    return thread_stderr.set(process_stderr(), s);
}

/* References. The value is null after `take` until the next `put`. Other
   threads can use a reference that is not owned by one thread: they exchange
   the value, and wait while it is null. */

namespace {

::std::uintptr_t *ref_word(Obj r) noexcept {
    return &as<RefObject>(r)->value.bits;
}

Obj take_shared(Obj r) noexcept {
    for (;;) {
        const Obj v{__atomic_exchange_n(ref_word(r), 0U, __ATOMIC_ACQUIRE)};
        if (!is_null(v)) {
            return v;
        }
        ::std::this_thread::yield();
    }
}

Obj checked(Obj v) noexcept {
    if (is_null(v)) {
        internal_panic("null reference read");
    }
    return v;
}

} // namespace

Obj lean_st_mk_ref(Obj v) noexcept {
    const Obj r = alloc_object(sizeof(RefObject), kTagRef, 0);
    as<RefObject>(r)->value = v;
    return r;
}
Obj lean_st_ref_get(Obj r) noexcept {
    if (is_single_threaded(r)) {
        const Obj v = checked(as<RefObject>(r)->value);
        lean_inc(v);
        return v;
    }
    const Obj v = take_shared(r);
    lean_inc(v);
    __atomic_store_n(ref_word(r), v.bits, __ATOMIC_RELEASE);
    return v;
}
Obj lean_st_ref_take(Obj r) noexcept {
    return is_single_threaded(r)
               ? checked(::std::exchange(as<RefObject>(r)->value, kNull))
               : take_shared(r);
}
Obj lean_st_ref_put(Obj r, Obj v) noexcept {
    Obj old = kNull;
    if (is_single_threaded(r)) {
        old = ::std::exchange(as<RefObject>(r)->value, v);
    } else {
        lean_mark_mt(v);
        old.bits = __atomic_exchange_n(ref_word(r), v.bits, __ATOMIC_ACQ_REL);
    }
    if (!is_null(old)) {
        lean_dec(old);
    }
    return lean_box(0);
}
Obj lean_st_ref_swap(Obj r, Obj v) noexcept {
    if (is_single_threaded(r)) {
        return checked(::std::exchange(as<RefObject>(r)->value, v));
    }
    lean_mark_mt(v);
    const Obj old = take_shared(r);
    __atomic_store_n(ref_word(r), v.bits, __ATOMIC_RELEASE);
    return old;
}
::std::uint8_t lean_st_ref_ptr_eq(Obj a, Obj b) noexcept {
    return same(a, b) ? 1 : 0;
}

/* Clocks and the process */

namespace {

template <class Unit> Obj monotonic() noexcept {
    const auto now = ::std::chrono::steady_clock::now().time_since_epoch();
    return lean_uint64_to_nat(static_cast<::std::uint64_t>(
        ::std::chrono::duration_cast<Unit>(now).count()));
}

} // namespace

Obj lean_io_mono_ms_now() noexcept {
    return monotonic<::std::chrono::milliseconds>();
}
Obj lean_io_mono_nanos_now() noexcept {
    return monotonic<::std::chrono::nanoseconds>();
}
Obj lean_get_current_time() noexcept {
    constexpr ::std::int64_t kNanos = 1'000'000'000;
    const ::std::int64_t now =
        ::std::chrono::duration_cast<::std::chrono::nanoseconds>(
            ::std::chrono::system_clock::now().time_since_epoch())
            .count();
    return lean_io_result_mk_ok(
        mk_ctor2(0, int64_to_int(now / kNanos), int64_to_int(now % kNanos)));
}

Obj lean_io_getenv(Obj name) noexcept {
    const Path p(name);
    const char *const value = p.valid() ? ::std::getenv(p.c_str()) : nullptr;
    return value == nullptr ? lean_box(0) : mk_ctor1(1, mk_string_lossy(value));
}

Obj lean_io_app_path() noexcept {
    ::std::string raw = "/proc/self/exe";
#if defined(__APPLE__)
    ::std::uint32_t size = 0;
    ::_NSGetExecutablePath(nullptr, &size);
    raw.assign(size, '\0');
    if (::_NSGetExecutablePath(raw.data(), &size) != 0) {
        return user_error("failed to locate application");
    }
#endif
    char *const real = ::realpath(raw.c_str(), nullptr);
    if (real == nullptr) {
        return user_error("failed to locate application");
    }
    const Obj r = lean_io_result_mk_ok(mk_string_lossy(real));
    ::std::free(real);
    return r;
}

Obj lean_io_current_dir() noexcept {
    ::std::string buffer(256, '\0');
    while (::getcwd(buffer.data(), buffer.size()) == nullptr) {
        if (errno != ERANGE) {
            return user_error("failed to retrieve current working directory");
        }
        buffer.resize(2 * buffer.size());
    }
    return lean_io_result_mk_ok(mk_string_lossy(buffer.c_str()));
}

::std::uint64_t lean_io_get_tid() noexcept {
#if defined(__APPLE__)
    ::std::uint64_t id = 0;
    ::pthread_threadid_np(nullptr, &id);
    return id;
#elif defined(__linux__)
    return static_cast<::std::uint64_t>(::syscall(SYS_gettid));
#else
    return 0;
#endif
}

Obj lean_io_get_random_bytes(::std::size_t n) noexcept {
    const Obj r = alloc_sarray(1, n, n);
    if (n == 0) {
        return lean_io_result_mk_ok(r);
    }
    constexpr const char *kSource = "/dev/urandom";
    ::std::FILE *const f = ::std::fopen(kSource, "r");
    if (f == nullptr) {
        const int code = errno;
        lean_dec(r);
        const Owned name(mk_string(kSource));
        return io_error(code, name.get());
    }
    const bool complete = ::std::fread(byte_data(r), 1, n, f) == n;
    const int code = errno;
    ::std::fclose(f);
    if (!complete) {
        lean_dec(r);
        return io_error(code, kNull);
    }
    return lean_io_result_mk_ok(r);
}

Obj lean_io_exit(::std::uint8_t code) noexcept { ::std::exit(code); }
Obj lean_io_force_exit(::std::uint8_t code) noexcept { ::std::_Exit(code); }

namespace {

// Prints a line on the error stream of the thread, as `IO.eprintln` does.
void print_error_line(::std::string text) noexcept {
    text += '\n';
    const Owned s(lean_get_stderr());
    const Obj put_str = lean_ctor_get(s.get(), 4);
    lean_inc(put_str);
    lean_dec(apply(put_str, {mk_string(text), lean_box(0)}));
}

} // namespace

Obj lean_io_timeit(Obj message, Obj action) noexcept {
    const auto start = ::std::chrono::steady_clock::now();
    const Obj r = apply(action, {lean_box(0)});
    const ::std::chrono::duration<double> elapsed =
        ::std::chrono::steady_clock::now() - start;
    const bool short_time = elapsed.count() < 1;
    char buffer[32];
    const ::std::to_chars_result end =
        ::std::to_chars(buffer, buffer + sizeof(buffer),
                        short_time ? elapsed.count() * 1000 : elapsed.count(),
                        ::std::chars_format::general, 3);
    ::std::string line(string_view_of(message));
    line += ' ';
    line.append(buffer, end.ptr);
    print_error_line(line + (short_time ? "ms" : "s"));
    return r;
}
Obj lean_io_allocprof(Obj, Obj action) noexcept {
    // This runtime counts no allocations.
    const Obj r = apply(action, {lean_box(0)});
    print_error_line("");
    return r;
}

namespace {

// This runtime counts no heartbeats and returns the number that was set.
thread_local ::std::uint64_t heartbeats = 0;

} // namespace

Obj lean_io_get_num_heartbeats() noexcept {
    return lean_uint64_to_nat(heartbeats);
}
Obj lean_io_set_heartbeats(Obj n) noexcept {
    heartbeats = nat_low_word(n);
    lean_dec(n);
    return lean_box(0);
}

} // namespace rt
} // namespace abi1
} // namespace leanfran
