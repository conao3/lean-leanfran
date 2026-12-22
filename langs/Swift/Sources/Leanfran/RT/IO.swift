import Foundation
import Dispatch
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
  init(_ fd: Int32) { self.fd = fd }
  deinit { _ = close(fd) }
}
private func posixError() -> POSIXError { POSIXError(POSIXErrorCode(rawValue: errno) ?? .EIO) }
private func readFd(_ fd: Int32, _ count: Int) throws -> [UInt8] {
  var buffer = [UInt8](repeating: 0, count: count)
  while true {
    let n = buffer.withUnsafeMutableBytes { read(fd, $0.baseAddress, count) }
    if n >= 0 { return Array(buffer[..<n]) }
    if errno != EINTR { throw posixError() }
  }
}
private func writeFd(_ fd: Int32, _ bytes: [UInt8]) throws {
  var offset = 0
  while offset < bytes.count {
    let n = bytes.withUnsafeBytes { write(fd, $0.baseAddress! + offset, bytes.count - offset) }
    if n >= 0 {
      offset += n
    } else if errno != EINTR {
      throw posixError()
    }
  }
}
private func pipeFds() throws -> (read: Int32, write: Int32) {
  var fds: [Int32] = [0, 0]
  guard pipe(&fds) == 0 else { throw posixError() }
  for fd in fds { _ = fcntl(fd, F_SETFD, FD_CLOEXEC) }
  return (fds[0], fds[1])
}
extension RT {
  private static func handle(_ fd: Int32) -> LeanVal {
    let o = LeanObj()
    o.resource = Handle(fd)
    return LeanVal(o)
  }
  private static func file(_ x: LeanVal) -> Int32 { (x.obj!.resource as! Handle).fd }
  private static func io(_ body: () throws -> LeanVal) -> LeanVal {
    do { return ctor(0, [try body()]) } catch {
      return ctor(1, [ctor(18, [string(error.localizedDescription)])])
    }
  }
  public static func lean_io_mono_ms_now(_ a: [LeanVal]) -> LeanVal {
    LeanVal(DispatchTime.now().uptimeNanoseconds / 1_000_000)
  }
  public static func lean_io_mono_nanos_now(_ a: [LeanVal]) -> LeanVal {
    LeanVal(DispatchTime.now().uptimeNanoseconds)
  }
  public static func lean_io_getenv(_ a: [LeanVal]) -> LeanVal {
    guard let v = ProcessInfo.processInfo.environment[a[0].text] else { return LeanVal() }
    return ctor(1, [string(v)])
  }
  public static func lean_st_mk_ref(_ a: [LeanVal]) -> LeanVal { ctor(0, [a[0]]) }
  public static func lean_st_ref_get(_ a: [LeanVal]) -> LeanVal { inc(a[0].obj!.fields[0]) }
  public static func lean_st_ref_swap(_ a: [LeanVal]) -> LeanVal {
    let old = a[0].obj!.fields[0]
    a[0].obj!.fields[0] = a[1]
    return old
  }
  public static func lean_st_ref_take(_ a: [LeanVal]) -> LeanVal {
    lean_st_ref_swap([a[0], LeanVal()])
  }
  public static func lean_st_ref_put(_ a: [LeanVal]) -> LeanVal {
    dec(lean_st_ref_swap(a)); return LeanVal()
  }

  public static func lean_io_prim_handle_mk(_ a: [LeanVal]) -> LeanVal {
    let flags = [
      O_RDONLY, O_WRONLY | O_CREAT | O_TRUNC, O_WRONLY | O_CREAT | O_EXCL, O_RDWR,
      O_WRONLY | O_CREAT | O_APPEND,
    ]
    return io {
      let fd = open(a[0].text, flags[Int(a[1].scalar)] | O_CLOEXEC, 0o666)
      guard fd >= 0 else { throw posixError() }
      return handle(fd)
    }
  }
  public static func lean_io_prim_handle_read(_ a: [LeanVal]) -> LeanVal {
    io { bytes(try readFd(file(a[0]), Int(min(a[1].scalar, 1 << 20)))) }
  }
  public static func lean_io_prim_handle_write(_ a: [LeanVal]) -> LeanVal {
    io {
      try writeFd(file(a[0]), a[1].obj!.bytes); return LeanVal()
    }
  }
  public static func lean_io_prim_handle_put_str(_ a: [LeanVal]) -> LeanVal {
    io {
      try writeFd(file(a[0]), a[1].obj!.utf8); return LeanVal()
    }
  }
  public static func lean_io_prim_handle_flush(_ a: [LeanVal]) -> LeanVal {
    // Writes go directly to the descriptor without a userspace buffer.
    io { LeanVal() }
  }
  public static func lean_io_prim_handle_get_line(_ a: [LeanVal]) -> LeanVal {
    io {
      let fd = file(a[0])
      var line = [UInt8]()
      while let byte = try readFd(fd, 1).first {
        line.append(byte); if byte == 10 { break }
      }
      return string(String(decoding: line, as: UTF8.self))
    }
  }
  public static func lean_io_metadata(_ a: [LeanVal]) -> LeanVal {
    io {
      var info = stat()
      guard stat(a[0].text, &info) == 0 else {
        throw posixError()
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
    let read: Entry = { _ in .value(io { throw POSIXError(.EBADF) }) }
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
    return io {
      let args = a[0].obj!, fields = args.fields
      let process = Process()
      let command = fields[1].text
      let argv = fields[2].obj!.fields.map { $0.text }
      let direct = command.contains("/")
      process.executableURL = URL(fileURLWithPath: direct ? command : "/usr/bin/env")
      process.arguments = direct ? argv : [command] + argv
      if let cwd = fields[3].obj {
        process.currentDirectoryURL = URL(fileURLWithPath: cwd.fields[0].text)
      }
      var env = args.scalars[40]?.scalar == 0 ? [:] : ProcessInfo.processInfo.environment
      for pair in fields[4].obj!.fields {
        let p = pair.obj!.fields
        env[p[0].text] = p[1].obj?.fields[0].text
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
      guard p.isRunning, kill(p.processIdentifier, SIGKILL) == 0 else { throw POSIXError(.ESRCH) }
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

// Process.output drains stdout on a dedicated task while the caller reads stderr.
// Publish an immutable graph at both ends of the handoff. The group synchronizes
// the single result write with all consumers, including repeated Task.get calls.
private final class IOJob: @unchecked Sendable {
  private let done = DispatchGroup()
  private var result = LeanVal()

  init(action: LeanVal) {
    let shared = RT.persistent(action)
    done.enter()
    DispatchQueue.global().async {
      self.result = RT.persistent(RT.apply(shared, [LeanVal()]))
      self.done.leave()
    }
  }

  func get() -> LeanVal {
    done.wait()
    return result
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
