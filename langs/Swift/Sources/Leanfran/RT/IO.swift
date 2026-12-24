import Dispatch
import Foundation

#if os(Linux)
  import Glibc
#else
  import Darwin
#endif

// A borrowed LeanVal can remain in a generated frame after the final Lean dec.
// Handles own POSIX descriptors: FileHandle.close, read(upToCount:) and
// write(contentsOf:) need macOS 10.15 or later.
private final class Handle {
  let fd: Int32
  var buffer = [UInt8]()
  var offset = 0
  init(_ fd: Int32) { self.fd = fd }
  deinit { _ = close(fd) }

  func getLine() throws -> [UInt8] {
    var line = [UInt8]()
    while true {
      if offset < buffer.count {
        if let nl = buffer[offset...].firstIndex(of: 10) {
          line.append(contentsOf: buffer[offset...nl])
          offset = nl + 1
          if offset == buffer.count {
            buffer.removeAll(keepingCapacity: true)
            offset = 0
          }
          return line
        }
        line.append(contentsOf: buffer[offset...])
        buffer.removeAll(keepingCapacity: true)
        offset = 0
      }
      let chunk = try readFd(fd, 4096)
      if chunk.isEmpty { return line }
      buffer = chunk
      offset = 0
    }
  }

  func read(_ count: Int) throws -> [UInt8] {
    if count <= 0 { return [] }
    var out = [UInt8]()
    if offset < buffer.count {
      let take = min(count, buffer.count - offset)
      out.append(contentsOf: buffer[offset..<(offset + take)])
      offset += take
      if offset == buffer.count {
        buffer.removeAll(keepingCapacity: true)
        offset = 0
      }
      if out.count == count { return out }
    }
    while out.count < count {
      let chunk = try readFd(fd, count - out.count)
      if chunk.isEmpty { break }
      out.append(contentsOf: chunk)
    }
    return out
  }

  func write(_ bytes: [UInt8]) throws {
    let unread = buffer.count - offset
    if unread > 0 {
      if lseek(fd, -off_t(unread), SEEK_CUR) < 0 && errno != ESPIPE {
        throw osError()
      }
      buffer.removeAll(keepingCapacity: true)
      offset = 0
    }
    try writeFd(fd, bytes)
  }
}

private struct OSError: Error {
  let code: Int32
  let path: String?
  let details: String?
}

private func osError(path: String? = nil, code: Int32 = errno, details: String? = nil) -> OSError {
  OSError(code: code, path: path, details: details)
}

private func checkPath(_ path: String) throws {
  if path.utf8.contains(0) {
    throw OSError(code: EINVAL, path: path, details: "string contains NUL bytes")
  }
}

private func approximateErrno(_ code: Int32) -> Int32 {
  if code == ENOMSG { return ENODATA }
  if code == ENOEXEC || code == EDOM || code == ENOSTR { return EINVAL }
  if code == EBADMSG { return EPROTO }
  if code == ECHILD { return ESRCH }
  if code == EDEADLK { return EBUSY }
  if code == EIDRM { return EPIPE }
  if code == EINPROGRESS { return EISCONN }
  if code == ENETRESET || code == ENOLINK { return ECONNRESET }
  if code == ENOLCK { return EAGAIN }
  if code == ENOSR { return ENOBUFS }
  if code == ETIME { return ETIMEDOUT }
  if code == ENOTSUP { return EOPNOTSUPP }
  return code
}

private let errnoTable: [(Int32, UInt64, String)] = [
  (E2BIG, 14, "argument list too long"),
  (EACCES, 13, "permission denied"),
  (EADDRINUSE, 2, "address already in use"),
  (EADDRNOTAVAIL, 4, "address not available"),
  (EAFNOSUPPORT, 4, "address family not supported"),
  (EAGAIN, 14, "resource temporarily unavailable"),
  (EBADF, 12, "bad file descriptor"),
  (EBUSY, 2, "resource busy or locked"),
  (ECONNABORTED, 13, "software caused connection abort"),
  (ECONNREFUSED, 16, "connection refused"),
  (ECONNRESET, 3, "connection reset by peer"),
  (EDESTADDRREQ, 12, "destination address required"),
  (EEXIST, 0, "file already exists"),
  (EFAULT, 1, "bad address in system call argument"),
  (EFBIG, 13, "file too large"),
  (EHOSTUNREACH, 16, "host is unreachable"),
  (EILSEQ, 12, "illegal byte sequence"),
  (EINTR, 10, "interrupted system call"),
  (EINVAL, 12, "invalid argument"),
  (EIO, 5, "i/o error"),
  (EISCONN, 0, "socket is already connected"),
  (EISDIR, 15, "illegal operation on a directory"),
  (ELOOP, 12, "too many symbolic links encountered"),
  (EMFILE, 14, "too many open files"),
  (EMLINK, 14, "too many links"),
  (EMSGSIZE, 14, "message too long"),
  (ENAMETOOLONG, 12, "name too long"),
  (ENETDOWN, 3, "network is down"),
  (ENETUNREACH, 16, "network is unreachable"),
  (ENFILE, 14, "file table overflow"),
  (ENOBUFS, 14, "no buffer space available"),
  (ENODATA, 16, "no data available"),
  (ENODEV, 4, "no such device"),
  (ENOENT, 11, "no such file or directory"),
  (ENOMEM, 14, "not enough memory"),
  (ENOPROTOOPT, 4, "protocol not available"),
  (ENOSPC, 14, "no space left on device"),
  (ENOSYS, 4, "function not implemented"),
  (ENOTCONN, 12, "socket is not connected"),
  (ENOTDIR, 15, "not a directory"),
  (ENOTEMPTY, 6, "directory not empty"),
  (ENOTSOCK, 12, "socket operation on non-socket"),
  (ENOTTY, 7, "inappropriate ioctl for device"),
  (ENXIO, 16, "no such device or address"),
  (EOPNOTSUPP, 4, "operation not supported on socket"),
  (EPERM, 13, "operation not permitted"),
  (EPIPE, 3, "broken pipe"),
  (EPROTO, 8, "protocol error"),
  (EPROTONOSUPPORT, 8, "protocol not supported"),
  (EPROTOTYPE, 8, "protocol wrong type for socket"),
  (ERANGE, 4, "result too large"),
  (EROFS, 13, "read-only file system"),
  (ESPIPE, 4, "invalid seek"),
  (ESRCH, 16, "no such process"),
  (ETIMEDOUT, 9, "connection timed out"),
  (ETXTBSY, 2, "text file is busy"),
  (EXDEV, 4, "cross-device link not permitted"),
]

private func readFd(_ fd: Int32, _ count: Int) throws -> [UInt8] {
  if count <= 0 { return [] }
  var buffer = [UInt8](repeating: 0, count: count)
  while true {
    let n = buffer.withUnsafeMutableBytes { read(fd, $0.baseAddress, count) }
    if n >= 0 { return Array(buffer[..<n]) }
    if errno != EINTR { throw osError() }
  }
}

private func writeFd(_ fd: Int32, _ bytes: [UInt8]) throws {
  var offset = 0
  while offset < bytes.count {
    let n = bytes.withUnsafeBytes { write(fd, $0.baseAddress! + offset, bytes.count - offset) }
    if n >= 0 {
      offset += n
    } else if errno != EINTR {
      throw osError()
    }
  }
}

private func pipeFds() throws -> (read: Int32, write: Int32) {
  var fds: [Int32] = [0, 0]
  guard pipe(&fds) == 0 else { throw osError() }
  for fd in fds { _ = fcntl(fd, F_SETFD, FD_CLOEXEC) }
  return (fds[0], fds[1])
}

extension RT {
  private static func handle(_ fd: Int32) -> LeanVal {
    let o = LeanObj()
    o.resource = Handle(fd)
    return LeanVal(o)
  }
  private static func handleObj(_ x: LeanVal) -> Handle { x.obj!.resource as! Handle }

  private static func makeIOError(
    tag: UInt64, code: Int32, details: String, path: String?
  ) -> LeanVal {
    let rawCode = LeanVal(UInt64(UInt32(bitPattern: code)))
    if tag == 0 || (10...16).contains(tag) {
      let fileField: LeanVal
      if tag == 10 || tag == 11 {
        fileField = string(path ?? "")
      } else if let path {
        fileField = ctor(1, [string(path)])
      } else {
        fileField = LeanVal()
      }
      let err = ctor(tag, [fileField, string(details)])
      err.obj!.scalars[16] = rawCode
      return err
    }
    let err = ctor(tag, [string(details)])
    err.obj!.scalars[8] = rawCode
    return err
  }

  private static func decodeErrno(
    _ code: Int32, path: String? = nil, details: String? = nil
  ) -> LeanVal {
    let uv = approximateErrno(code)
    if let (_, tag, defaultMsg) = errnoTable.first(where: { $0.0 == uv }) {
      return makeIOError(tag: tag, code: code, details: details ?? defaultMsg, path: path)
    }
    return makeIOError(
      tag: 1, code: code, details: details ?? "Unknown system error \(-Int64(code))", path: nil)
  }

  private static func io(_ defaultPath: String? = nil, _ body: () throws -> LeanVal) -> LeanVal {
    do {
      return ctor(0, [try body()])
    } catch let e as OSError {
      return ctor(1, [decodeErrno(e.code, path: e.path ?? defaultPath, details: e.details)])
    } catch let e as POSIXError {
      return ctor(1, [decodeErrno(e.code.rawValue, path: defaultPath)])
    } catch {
      let ns = error as NSError
      if ns.domain == NSPOSIXErrorDomain {
        return ctor(1, [decodeErrno(Int32(ns.code), path: defaultPath)])
      }
      if let under = ns.userInfo[NSUnderlyingErrorKey] as? NSError,
        under.domain == NSPOSIXErrorDomain
      {
        return ctor(1, [decodeErrno(Int32(under.code), path: defaultPath)])
      }
      return ctor(1, [makeIOError(tag: 1, code: 0, details: error.localizedDescription, path: nil)])
    }
  }

  public static func lean_io_mono_ms_now(_ a: [LeanVal]) -> LeanVal {
    LeanVal(DispatchTime.now().uptimeNanoseconds / 1_000_000)
  }
  public static func lean_io_mono_nanos_now(_ a: [LeanVal]) -> LeanVal {
    LeanVal(DispatchTime.now().uptimeNanoseconds)
  }
  public static func lean_io_getenv(_ a: [LeanVal]) -> LeanVal {
    let key = a[0].text
    if key.utf8.contains(0) { return LeanVal() }
    guard let v = ProcessInfo.processInfo.environment[key] else { return LeanVal() }
    return ctor(1, [string(v)])
  }
  public static func lean_st_mk_ref(_ a: [LeanVal]) -> LeanVal { ctor(0, [a[0]]) }
  // A reference that a task shares is persistent. Its value is persistent too, so that no thread
  // changes a reference count of it, and the condition orders the reads and writes of the field.
  // `modify` takes the value and puts another: until then, the other threads wait, as in Lean.
  public static func lean_st_ref_get(_ a: [LeanVal]) -> LeanVal {
    let ref = a[0].obj!
    guard ref.rc == 0 else { return inc(ref.fields[0]) }
    return sharedRef(ref) { ref.fields[0] }
  }
  public static func lean_st_ref_swap(_ a: [LeanVal]) -> LeanVal {
    let ref = a[0].obj!
    guard ref.rc == 0 else { return exchange(ref, a[1]) }
    let value = persistent(a[1])
    return sharedRef(ref) { exchange(ref, value) }
  }
  public static func lean_st_ref_take(_ a: [LeanVal]) -> LeanVal {
    let ref = a[0].obj!
    guard ref.rc == 0 else { return exchange(ref, LeanVal()) }
    return sharedRef(ref) {
      ref.resource = TakenRef.shared
      return exchange(ref, LeanVal())
    }
  }
  public static func lean_st_ref_put(_ a: [LeanVal]) -> LeanVal {
    let ref = a[0].obj!
    guard ref.rc == 0 else {
      dec(exchange(ref, a[1]))
      return LeanVal()
    }
    let value = persistent(a[1])
    sharedRefs.lock()
    defer { sharedRefs.unlock() }
    _ = exchange(ref, value)
    ref.resource = nil
    sharedRefs.broadcast()
    return LeanVal()
  }
  private static func exchange(_ ref: LeanObj, _ value: LeanVal) -> LeanVal {
    let old = ref.fields[0]
    ref.fields[0] = value
    return old
  }
  private static func sharedRef(_ ref: LeanObj, _ body: () -> LeanVal) -> LeanVal {
    sharedRefs.lock()
    defer { sharedRefs.unlock() }
    while ref.resource != nil { sharedRefs.wait() }
    return body()
  }

  public static func lean_io_prim_handle_mk(_ a: [LeanVal]) -> LeanVal {
    let flags = [
      O_RDONLY, O_WRONLY | O_CREAT | O_TRUNC, O_WRONLY | O_CREAT | O_EXCL, O_RDWR,
      O_WRONLY | O_CREAT | O_APPEND,
    ]
    let path = a[0].text
    return io(path) {
      try checkPath(path)
      let fd = open(path, flags[Int(a[1].scalar)] | O_CLOEXEC, 0o666)
      guard fd >= 0 else { throw osError(path: path) }
      return handle(fd)
    }
  }
  public static func lean_io_prim_handle_read(_ a: [LeanVal]) -> LeanVal {
    io { bytes(try handleObj(a[0]).read(Int(min(a[1].scalar, 1 << 20)))) }
  }
  public static func lean_io_prim_handle_write(_ a: [LeanVal]) -> LeanVal {
    io {
      try handleObj(a[0]).write(a[1].obj!.bytes); return LeanVal()
    }
  }
  public static func lean_io_prim_handle_put_str(_ a: [LeanVal]) -> LeanVal {
    io {
      try handleObj(a[0]).write(a[1].obj!.utf8); return LeanVal()
    }
  }
  public static func lean_io_prim_handle_flush(_ a: [LeanVal]) -> LeanVal {
    // Writes go directly to the descriptor without a userspace write buffer.
    io { LeanVal() }
  }
  public static func lean_io_prim_handle_get_line(_ a: [LeanVal]) -> LeanVal {
    io {
      let line = try handleObj(a[0]).getLine()
      return string(String(decoding: line, as: UTF8.self))
    }
  }
  public static func lean_io_metadata(_ a: [LeanVal]) -> LeanVal {
    let path = a[0].text
    return io(path) {
      try checkPath(path)
      var info = stat()
      guard stat(path, &info) == 0 else {
        throw osError(path: path)
      }
      func time(_ ts: timespec) -> LeanVal {
        let result = ctor(0, [LeanVal(UInt64(bitPattern: Int64(ts.tv_sec)))])
        result.obj!.scalars[8] = LeanVal(UInt64(ts.tv_nsec))
        return result
      }
      #if os(Linux)
        let times = [time(info.st_atim), time(info.st_mtim)]
      #else
        let times = [time(info.st_atimespec), time(info.st_mtimespec)]
      #endif
      let result = ctor(0, times)
      let mode = info.st_mode & S_IFMT
      result.obj!.scalars = [
        16: LeanVal(UInt64(info.st_size)), 24: LeanVal(UInt64(info.st_nlink)),
        32: LeanVal(mode == S_IFDIR ? 0 : mode == S_IFREG ? 1 : 3),
      ]
      return result
    }
  }
  private static func stream(_ fd: Int32) -> LeanVal {
    let write: Entry = { args in
      defer { dec(args[0]) }
      let o = args[0].obj!
      return .value(
        io {
          try writeFd(fd, o.bytes.isEmpty ? o.utf8 : o.bytes)
          return LeanVal()
        })
    }
    let read: Entry = { _ in .value(io { throw osError(code: EBADF) }) }
    return ctor(
      0,
      [
        closure({ _ in .value(io { LeanVal() }) }, 1, []), closure(read, 2, []),
        closure(write, 2, []), closure(read, 1, []), closure(write, 2, []),
        closure({ _ in .value(LeanVal(isatty(fd) == 1 ? 1 : 0)) }, 1, []),
      ])
  }
  public static func lean_get_stdout(_ a: [LeanVal]) -> LeanVal { stream(1) }
  public static func lean_get_stderr(_ a: [LeanVal]) -> LeanVal { stream(2) }

  public static func lean_io_process_spawn(_ a: [LeanVal]) -> LeanVal {
    defer { dec(a[0]) }
    let args = a[0].obj!, fields = args.fields
    let command = fields[1].text
    return io(command) {
      try checkPath(command)
      let process = Process()
      let argv = fields[2].obj!.fields.map { $0.text }
      for arg in argv { try checkPath(arg) }
      let direct = command.contains("/")
      process.executableURL = URL(fileURLWithPath: direct ? command : "/usr/bin/env")
      process.arguments = direct ? argv : [command] + argv
      if let cwd = fields[3].obj {
        let dir = cwd.fields[0].text
        try checkPath(dir)
        process.currentDirectoryURL = URL(fileURLWithPath: dir)
      }
      var env = args.scalars[40]?.scalar == 0 ? [:] : ProcessInfo.processInfo.environment
      for pair in fields[4].obj!.fields {
        let p = pair.obj!.fields
        let key = p[0].text
        try checkPath(key)
        if let val = p[1].obj?.fields[0].text {
          try checkPath(val)
          env[key] = val
        } else {
          env[key] = nil
        }
      }
      process.environment = env
      // The parent keeps its pipe ends as Handles and closes the child ends
      // after the launch, so the child sees EOF when the parent closes stdin.
      var parent = [Int32](), childEnds = [Int32]()
      defer { for fd in childEnds { _ = close(fd) } }
      do {
        for i in 0..<3 {
          let mode = fields[0].obj!.scalars[i]!.scalar
          if mode == 1 { parent.append(-1); continue }
          var endpoint: Any = FileHandle.nullDevice
          if mode == 0 {
            let fds = try pipeFds()
            parent.append(i == 0 ? fds.write : fds.read)
            childEnds.append(i == 0 ? fds.read : fds.write)
            endpoint = FileHandle(fileDescriptor: childEnds.last!, closeOnDealloc: false)
          } else {
            parent.append(-1)
          }
          if i == 0 { process.standardInput = endpoint }
          if i == 1 { process.standardOutput = endpoint }
          if i == 2 { process.standardError = endpoint }
        }
        try process.run()
      } catch {
        for fd in parent where fd >= 0 { _ = close(fd) }
        throw error
      }
      let handles = parent.map { $0 >= 0 ? handle($0) : LeanVal() }
      let child = ctor(0, handles)
      child.obj!.resource = process
      child.obj!.scalars = [
        24: LeanVal(UInt64(process.processIdentifier)), 28: args.scalars[41] ?? LeanVal(),
      ]
      return child
    }
  }
  private static func process(_ a: [LeanVal]) -> Process { a.last!.obj!.resource as! Process }
  private static func status(_ p: Process) -> LeanVal {
    LeanVal(UInt64(p.terminationStatus) + (p.terminationReason == .exit ? 0 : 128))
  }
  public static func lean_io_process_child_wait(_ a: [LeanVal]) -> LeanVal {
    io {
      let p = process(a); p.waitUntilExit(); return status(p)
    }
  }
  public static func lean_io_process_child_try_wait(_ a: [LeanVal]) -> LeanVal {
    io {
      let p = process(a); return p.isRunning ? LeanVal() : ctor(1, [status(p)])
    }
  }
  public static func lean_io_process_child_pid(_ a: [LeanVal]) -> LeanVal {
    defer { dec(a.last!) }
    return LeanVal(UInt64(process(a).processIdentifier))
  }
  public static func lean_io_process_child_kill(_ a: [LeanVal]) -> LeanVal {
    io {
      let p = process(a)
      guard p.isRunning, kill(p.processIdentifier, SIGKILL) == 0 else {
        throw osError(code: p.isRunning ? errno : ESRCH)
      }
      return LeanVal()
    }
  }
  public static func lean_io_process_child_take_stdin(_ a: [LeanVal]) -> LeanVal {
    let v = a.last!, o = v.obj!
    let rest = ctor(0, [LeanVal(), inc(o.fields[1]), inc(o.fields[2])])
    rest.obj!.resource = o.resource; rest.obj!.scalars = o.scalars
    defer { dec(v) }
    return io { ctor(0, [inc(o.fields[0]), rest]) }
  }
}

private let sharedRefs = NSCondition()

/// The `resource` of a shared reference between `take` and `put`.
private final class TakenRef: Sendable { static let shared = TakenRef() }

// Process.output drains stdout on a dedicated task while the caller reads stderr.
// Publish an immutable graph at both ends of the handoff. The condition orders the action,
// the single result write and all consumers, including repeated Task.get calls.
private final class IOJob: @unchecked Sendable {
  private let condition = NSCondition()
  private var action: LeanVal
  private var result: LeanVal?

  init(action: LeanVal) {
    self.action = RT.persistent(action)
    condition.lock()
    defer { condition.unlock() }
    DispatchQueue.global().async { self.run() }
  }

  private func run() {
    condition.lock()
    let action = self.action
    self.action = LeanVal()
    condition.unlock()
    let value = RT.persistent(RT.apply(action, [LeanVal()]))
    condition.lock()
    result = value
    condition.broadcast()
    condition.unlock()
  }

  func get() -> LeanVal {
    condition.lock()
    defer { condition.unlock() }
    while true {
      if let result { return result }
      condition.wait()
    }
  }
}

extension RT {
  public static func lean_io_as_task(_ a: [LeanVal]) -> LeanVal {
    let o = LeanObj()
    o.resource = IOJob(action: a[0])
    dec(a[1])
    return LeanVal(o)
  }

  public static func lean_task_get_own(_ a: [LeanVal]) -> LeanVal {
    defer { dec(a[0]) }
    return (a[0].obj!.resource as! IOJob).get()
  }
}
