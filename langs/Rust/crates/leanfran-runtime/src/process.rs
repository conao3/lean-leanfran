//! Child processes (`IO.Process.spawn` and `IO.Process.Child`), with `fork` and `execve`. The
//! child sends the error of a command that cannot be started to the parent, which returns it.

#[cfg(unix)]
use crate::array::{lean_array_get_core, lean_array_size};
#[cfg(not(unix))]
use crate::io::io_result_unsupported;
use crate::io::lean_io_result_mk_ok;
#[cfg(unix)]
use crate::io::{io_result_of_error, lean_io_result_mk_error, wrap_file};
#[cfg(unix)]
use crate::io_error::{embedded_nul_error, lean_decode_uv_error};
#[cfg(unix)]
use crate::model::scalar_offset;
use crate::object::*;
#[cfg(unix)]
use crate::string::lean_string_bytes;
#[cfg(unix)]
use core::ffi::c_void;
#[cfg(unix)]
use std::collections::BTreeMap;
#[cfg(unix)]
use std::ffi::CString;
#[cfg(unix)]
use std::io::{Read, Write};
#[cfg(unix)]
use std::os::fd::{AsRawFd, FromRawFd, OwnedFd};
#[cfg(unix)]
use std::os::unix::ffi::OsStringExt;
#[cfg(unix)]
use std::sync::{Mutex, PoisonError};

/// `IO.Process.Stdio`: `piped`, `inherit`, `null`.
#[cfg(unix)]
const PIPED: u8 = 0;
#[cfg(unix)]
const NUL: u8 = 2;

/// The last field of a `Child`, after its three handles.
#[cfg(unix)]
struct Process {
    pid: i32,
    setsid: bool,
    /// The exit code, once the child has been reaped.
    code: Mutex<Option<u32>>,
}

#[cfg(unix)]
impl Process {
    /// The exit code of a child that has exited.
    fn poll(&self) -> std::io::Result<Option<u32>> {
        let mut code = self.code.lock().unwrap_or_else(PoisonError::into_inner);
        if code.is_none() {
            let mut status = 0;
            match unsafe { libc::waitpid(self.pid, &mut status, libc::WNOHANG) } {
                -1 => return Err(std::io::Error::last_os_error()),
                0 => {}
                _ => *code = Some(exit_code(status)),
            }
        }
        Ok(*code)
    }

    /// Waits without the lock and without reaping, so that several threads can wait and the child
    /// can be killed meanwhile.
    fn wait(&self) -> std::io::Result<u32> {
        loop {
            if let Some(code) = self.poll()? {
                return Ok(code);
            }
            unsafe {
                let mut info: libc::siginfo_t = core::mem::zeroed();
                let options = libc::WEXITED | libc::WNOWAIT;
                libc::waitid(libc::P_PID, self.pid as libc::id_t, &mut info, options);
            }
        }
    }

    /// Does nothing if the child has exited.
    fn kill(&self, signal: i32) -> std::io::Result<()> {
        let code = self.code.lock().unwrap_or_else(PoisonError::into_inner);
        let r = if self.setsid {
            unsafe { libc::killpg(self.pid, signal) }
        } else if code.is_none() {
            unsafe { libc::kill(self.pid, signal) }
        } else {
            0
        };
        match std::io::Error::last_os_error() {
            e if r == -1 && e.raw_os_error() != Some(libc::ESRCH) => Err(e),
            _ => Ok(()),
        }
    }
}

#[cfg(unix)]
unsafe fn process_finalize(p: *mut c_void) {
    let _ = Box::from_raw(p as *mut Process).poll();
}

#[cfg(unix)]
unsafe fn process_foreach(_p: *mut c_void, _f: Obj) {}

#[cfg(unix)]
static PROCESS_CLASS: ExternalClass = ExternalClass {
    m_finalize: process_finalize,
    m_foreach: process_foreach,
};

#[cfg(unix)]
unsafe fn process<'a>(child: Obj) -> &'a Process {
    &*(lean_get_external_data(lean_ctor_get(child, 3)) as *const Process)
}

/// A pipe whose ends are closed on `exec`: `(read, write)`.
#[cfg(unix)]
fn pipe() -> std::io::Result<(OwnedFd, OwnedFd)> {
    let mut fds = [0i32; 2];
    #[cfg(target_os = "linux")]
    let r = unsafe { libc::pipe2(fds.as_mut_ptr(), libc::O_CLOEXEC) };
    #[cfg(not(target_os = "linux"))]
    let r = unsafe {
        let r = libc::pipe(fds.as_mut_ptr());
        if r == 0 {
            libc::fcntl(fds[0], libc::F_SETFD, libc::FD_CLOEXEC);
            libc::fcntl(fds[1], libc::F_SETFD, libc::FD_CLOEXEC);
        }
        r
    };
    if r == -1 {
        return Err(std::io::Error::last_os_error());
    }
    Ok(unsafe { (OwnedFd::from_raw_fd(fds[0]), OwnedFd::from_raw_fd(fds[1])) })
}

#[cfg(unix)]
fn errno() -> i32 {
    std::io::Error::last_os_error().raw_os_error().unwrap_or(0)
}

/// What the child needs after `fork`, where it must not allocate.
#[cfg(unix)]
struct Command {
    modes: [u8; 3],
    cwd: Option<CString>,
    setsid: bool,
    /// The paths that `execvp` tries.
    candidates: Vec<CString>,
    argv: Vec<*const libc::c_char>,
    /// The arguments of `/bin/sh` for a file without a `#!` line; the path goes to index 1.
    shell_argv: Vec<*const libc::c_char>,
    envp: Vec<*const libc::c_char>,
}

#[cfg(unix)]
impl Command {
    /// Turns the forked child into the command. Returns the error code on failure.
    unsafe fn run(&mut self, pipes: &[Option<(OwnedFd, OwnedFd)>; 3]) -> i32 {
        if self.setsid && libc::setsid() == -1 {
            return errno();
        }
        for (target, (mode, pipe)) in self.modes.iter().zip(pipes).enumerate() {
            let fd = match pipe {
                Some((r, _)) if target == 0 => r.as_raw_fd(),
                Some((_, w)) => w.as_raw_fd(),
                None if *mode != NUL => continue,
                None => {
                    let read_only = target == 0;
                    let flags = if read_only {
                        libc::O_RDONLY
                    } else {
                        libc::O_RDWR
                    };
                    libc::open(c"/dev/null".as_ptr(), flags)
                }
            };
            if fd == -1 || libc::dup2(fd, target as i32) == -1 {
                return errno();
            }
        }
        if let Some(c) = &self.cwd {
            if libc::chdir(c.as_ptr()) == -1 {
                return errno();
            }
        }
        for signal in 1..32 {
            libc::signal(signal, libc::SIG_DFL);
        }
        let mut none: libc::sigset_t = core::mem::zeroed();
        libc::sigemptyset(&mut none);
        libc::pthread_sigmask(libc::SIG_SETMASK, &none, core::ptr::null_mut());
        self.exec()
    }

    /// Runs the first candidate that can be executed. Returns the error code if there is none.
    unsafe fn exec(&mut self) -> i32 {
        let mut last = libc::ENOENT;
        for path in &self.candidates {
            libc::execve(path.as_ptr(), self.argv.as_ptr(), self.envp.as_ptr());
            let code = errno();
            if code == libc::ENOEXEC {
                self.shell_argv[1] = path.as_ptr();
                let shell = self.shell_argv[0];
                libc::execve(shell, self.shell_argv.as_ptr(), self.envp.as_ptr());
                return errno();
            }
            if self.candidates.len() == 1 {
                return code;
            }
            match code {
                libc::EACCES => last = code,
                libc::ENOENT | libc::ENOTDIR => {}
                _ => return code,
            }
        }
        last
    }
}

/// `IO.Process.spawn : SpawnArgs → IO (Child args.toStdioConfig)` (consumes `args`).
#[cfg(unix)]
pub unsafe fn lean_io_process_spawn(args: Obj) -> Obj {
    let r = match spawn(args) {
        Ok(child) => lean_io_result_mk_ok(child),
        Err(e) => lean_io_result_mk_error(e),
    };
    lean_dec(args);
    r
}

#[cfg(not(unix))]
pub unsafe fn lean_io_process_spawn(args: Obj) -> Obj {
    lean_dec(args);
    io_result_unsupported("spawning a process")
}

#[cfg(unix)]
unsafe fn c_string(s: Obj) -> Result<CString, Obj> {
    CString::new(lean_string_bytes(s)).map_err(|_| embedded_nul_error(s))
}

/// The environment of the child as `NAME=VALUE` strings, and its `PATH`.
#[cfg(unix)]
unsafe fn environment(edits: Obj, inherit: bool) -> Result<(Vec<CString>, Vec<u8>), Obj> {
    let mut vars = BTreeMap::new();
    if inherit {
        vars.extend(std::env::vars_os().map(|(k, v)| (k.into_vec(), v.into_vec())));
    }
    for i in 0..lean_array_size(edits) {
        let edit = lean_array_get_core(edits, i);
        let name = c_string(lean_ctor_get(edit, 0))?.into_bytes();
        let value = lean_ctor_get(edit, 1);
        let value = match lean_is_scalar(value) {
            true => None,
            false => Some(c_string(lean_ctor_get(value, 0))?.into_bytes()),
        };
        // As an entry, such a name would set a different variable or none.
        if name.is_empty() || name.contains(&b'=') {
            continue;
        }
        match value {
            Some(value) => vars.insert(name, value),
            None => vars.remove(&name),
        };
    }
    let path = vars.get(&b"PATH"[..]).cloned();
    let entries = vars
        .into_iter()
        .map(|(name, value)| CString::new([name, value].join(&b'=')).unwrap())
        .collect();
    Ok((entries, path.unwrap_or_else(|| b"/usr/bin:/bin".to_vec())))
}

/// The paths that `execvp` tries for `cmd`.
#[cfg(unix)]
fn candidates(cmd: &CString, path: &[u8]) -> Vec<CString> {
    let name = cmd.as_bytes();
    if name.contains(&b'/') {
        return vec![cmd.clone()];
    }
    path.split(|&c| c == b':')
        .map(|dir| if dir.is_empty() { b"." } else { dir })
        .map(|dir| CString::new([dir, name].join(&b'/')).unwrap())
        .collect()
}

/// The error names the working directory if that is what is missing.
#[cfg(unix)]
unsafe fn spawn_error(code: i32, cmd: Obj, cwd: Option<Obj>) -> Obj {
    if let Some(cwd) = cwd {
        let path = std::ffi::OsString::from_vec(lean_string_bytes(cwd).to_vec());
        match std::fs::metadata(path) {
            Ok(m) if m.is_dir() => {}
            Ok(_) => return lean_decode_uv_error(-libc::ENOTDIR, cwd),
            Err(e) => return lean_decode_uv_error(-e.raw_os_error().unwrap_or(0), cwd),
        }
    }
    lean_decode_uv_error(-code, cmd)
}

#[cfg(unix)]
unsafe fn spawn(args: Obj) -> Result<Obj, Obj> {
    let cfg = lean_ctor_get(args, 0);
    let modes = [0, 1, 2].map(|i| lean_ctor_get_uint8(cfg, i));
    let cmd_obj = lean_ctor_get(args, 1);
    let cmd = c_string(cmd_obj)?;
    let argv_arr = lean_ctor_get(args, 2);
    let mut arguments = vec![];
    for i in 0..lean_array_size(argv_arr) {
        arguments.push(c_string(lean_array_get_core(argv_arr, i))?);
    }
    let cwd = lean_ctor_get(args, 3);
    let cwd = (!lean_is_scalar(cwd)).then(|| lean_ctor_get(cwd, 0));
    let cwd_c = cwd.map(|c| c_string(c)).transpose()?;
    let inherit_env = lean_ctor_get_uint8(args, scalar_offset(5, 0)) != 0;
    let setsid = lean_ctor_get_uint8(args, scalar_offset(5, 1)) != 0;
    let (env, path) = environment(lean_ctor_get(args, 4), inherit_env)?;
    if modes[0] == 1 {
        let _ = std::io::stdout().flush();
    }

    let pointers = |first: &[*const libc::c_char], rest: &[CString]| {
        let mut p = first.to_vec();
        p.extend(rest.iter().map(|s| s.as_ptr()));
        p.push(core::ptr::null());
        p
    };
    let mut command = Command {
        modes,
        cwd: cwd_c,
        setsid,
        candidates: candidates(&cmd, &path),
        argv: pointers(&[cmd.as_ptr()], &arguments),
        shell_argv: pointers(&[c"/bin/sh".as_ptr(), core::ptr::null()], &arguments),
        envp: pointers(&[], &env),
    };

    let os_error =
        |e: std::io::Error| lean_decode_uv_error(-e.raw_os_error().unwrap_or(0), cmd_obj);
    let mut pipes = [None, None, None];
    for i in 0..3 {
        if modes[i] == PIPED {
            pipes[i] = Some(pipe().map_err(os_error)?);
        }
    }
    // The child writes the code of its error here. The pipe closes when the command starts.
    let (status_r, status_w) = pipe().map_err(os_error)?;

    let pid = libc::fork();
    if pid == 0 {
        let code = command.run(&pipes).to_ne_bytes();
        libc::write(status_w.as_raw_fd(), code.as_ptr() as *const c_void, 4);
        libc::_exit(127);
    } else if pid == -1 {
        return Err(os_error(std::io::Error::last_os_error()));
    }
    drop(status_w);
    let mut code = [0; 4];
    if std::fs::File::from(status_r).read_exact(&mut code).is_ok() {
        libc::waitpid(pid, core::ptr::null_mut(), 0);
        return Err(spawn_error(i32::from_ne_bytes(code), cmd_obj, cwd));
    }

    let child = lean_alloc_ctor(0, 4, 0);
    for (i, p) in pipes.into_iter().enumerate() {
        let h = match p {
            Some((r, w)) => wrap_file(if i == 0 { w } else { r }.into()),
            None => lean_box(0),
        };
        lean_ctor_set(child, i as u32, h);
    }
    let process = Process {
        pid,
        setsid,
        code: Mutex::new(None),
    };
    let process = Box::into_raw(Box::new(process)) as *mut c_void;
    lean_ctor_set(child, 3, lean_alloc_external(&PROCESS_CLASS, process));
    Ok(child)
}

/// The exit code of a `waitpid` status: the signal number plus 128 for a signal (bash's
/// convention).
#[cfg(unix)]
fn exit_code(status: i32) -> u32 {
    if libc::WIFEXITED(status) {
        libc::WEXITSTATUS(status) as u32
    } else {
        128 + libc::WTERMSIG(status) as u32
    }
}

/// `Child.wait : (@& Child cfg) → IO UInt32`.
#[cfg(unix)]
pub unsafe fn lean_io_process_child_wait(_cfg: Obj, child: Obj) -> Obj {
    match process(child).wait() {
        Ok(code) => lean_io_result_mk_ok(lean_box_uint32(code)),
        Err(e) => io_result_of_error(&e),
    }
}

/// `Child.tryWait : (@& Child cfg) → IO (Option UInt32)`.
#[cfg(unix)]
pub unsafe fn lean_io_process_child_try_wait(_cfg: Obj, child: Obj) -> Obj {
    match process(child).poll() {
        Ok(None) => lean_io_result_mk_ok(lean_box(0)),
        Ok(Some(code)) => {
            let s = lean_alloc_ctor(1, 1, 0);
            lean_ctor_set(s, 0, lean_box_uint32(code));
            lean_io_result_mk_ok(s)
        }
        Err(e) => io_result_of_error(&e),
    }
}

/// `Child.kill : (@& Child cfg) → Bool → IO Unit`: `SIGKILL`, or `SIGTERM` without `force`, to
/// the process, or to its process group when it was spawned with `setsid`.
#[cfg(unix)]
pub unsafe fn lean_io_process_child_kill(_cfg: Obj, child: Obj, force: u8) -> Obj {
    let signal = if force != 0 {
        libc::SIGKILL
    } else {
        libc::SIGTERM
    };
    match process(child).kill(signal) {
        Ok(()) => lean_io_result_mk_ok(lean_box(0)),
        Err(e) => io_result_of_error(&e),
    }
}

/// `Child.pid : (@& Child cfg) → UInt32`.
#[cfg(unix)]
pub unsafe fn lean_io_process_child_pid(_cfg: Obj, child: Obj) -> u32 {
    process(child).pid as u32
}

#[cfg(not(unix))]
pub unsafe fn lean_io_process_child_wait(_cfg: Obj, _child: Obj) -> Obj {
    io_result_unsupported("waiting for a process")
}

#[cfg(not(unix))]
pub unsafe fn lean_io_process_child_try_wait(_cfg: Obj, _child: Obj) -> Obj {
    io_result_unsupported("waiting for a process")
}

#[cfg(not(unix))]
pub unsafe fn lean_io_process_child_kill(_cfg: Obj, _child: Obj, _force: u8) -> Obj {
    io_result_unsupported("killing a process")
}

#[cfg(not(unix))]
pub unsafe fn lean_io_process_child_pid(_cfg: Obj, _child: Obj) -> u32 {
    0
}

/// `Child.takeStdin : Child cfg → IO (cfg.stdin.toHandleType × Child ..)` (consumes `child`):
/// the stdin handle, and the child without it.
pub unsafe fn lean_io_process_child_take_stdin(_cfg: Obj, child: Obj) -> Obj {
    let rest = lean_alloc_ctor(0, 4, 0);
    lean_ctor_set(rest, 0, lean_box(0));
    for i in 1..4 {
        let h = lean_ctor_get(child, i);
        lean_inc(h);
        lean_ctor_set(rest, i, h);
    }
    let stdin = lean_ctor_get(child, 0);
    lean_inc(stdin);
    lean_dec(child);
    let pair = lean_alloc_ctor(0, 2, 0);
    lean_ctor_set(pair, 0, stdin);
    lean_ctor_set(pair, 1, rest);
    lean_io_result_mk_ok(pair)
}
