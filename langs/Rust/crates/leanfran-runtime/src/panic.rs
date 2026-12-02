//! Panics (`lean_panic_fn`, internal panics) and `dbgTrace`, with the messages of the C runtime.

use crate::closure::lean_apply_1;
use crate::object::{lean_box, lean_dec, lean_inc, Obj};
#[cfg(not(leanfran_extracting))]
use crate::object::{lean_has_rc, lean_is_scalar};
use crate::string::lean_string_bytes;
use std::cell::{Cell, RefCell};
use std::io::Write;

thread_local! {
    static EXIT_ON_PANIC: Cell<bool> = const { Cell::new(false) };
    static PANIC_MESSAGES: Cell<bool> = const { Cell::new(true) };
    static SPEC: Cell<bool> = const { Cell::new(false) };
    static PENDING: RefCell<Option<String>> = const { RefCell::new(None) };
}

#[doc(hidden)]
pub fn with_lean_panics<T>(run: impl FnOnce() -> T) -> T {
    struct Restore(bool, Option<String>);
    impl Drop for Restore {
        fn drop(&mut self) {
            PENDING.replace(self.1.take());
            SPEC.set(self.0);
        }
    }
    let _restore = Restore(SPEC.replace(true), PENDING.take());
    let result = run();
    check_pending_panic();
    result
}

#[doc(hidden)]
#[inline]
pub fn spec_panics_enabled() -> bool {
    SPEC.get()
}

#[doc(hidden)]
#[inline]
pub fn check_pending_panic() {
    if spec_panics_enabled() {
        // A Rust extern can catch the unwind. Keep the failure pending for its caller.
        if let Some(message) = PENDING.with_borrow(Clone::clone) {
            std::panic::resume_unwind(Box::new(message));
        }
    }
}

/// The owned references of one generated frame, including multiple references to the same object.
#[doc(hidden)]
pub struct PanicFrame {
    #[cfg(not(leanfran_extracting))]
    owned: Option<Vec<Obj>>,
}

impl PanicFrame {
    #[inline]
    pub fn new() -> Self {
        Self {
            #[cfg(not(leanfran_extracting))]
            owned: spec_panics_enabled().then(Vec::new),
        }
    }

    /// Registers `count` references that the frame already owns.
    ///
    /// # Safety
    ///
    /// `obj` must be a live Lean value with at least `count` owned references to transfer.
    #[inline]
    pub unsafe fn own(&mut self, obj: Obj, count: usize) {
        #[cfg(leanfran_extracting)]
        let _ = (obj, count);
        #[cfg(not(leanfran_extracting))]
        if let Some(ref mut owned) = self.owned {
            if !lean_is_scalar(obj) && lean_has_rc(obj) {
                owned.resize(owned.len() + count, obj);
            }
        }
    }

    /// Unregisters a reference as it leaves the frame.
    #[inline]
    pub fn transfer(&mut self, obj: Obj) {
        #[cfg(leanfran_extracting)]
        let _ = obj;
        #[cfg(not(leanfran_extracting))]
        if let Some(ref mut owned) = self.owned {
            if let Some(i) = owned.iter().rposition(|&v| v == obj) {
                owned.swap_remove(i);
            }
        }
    }
}

impl Default for PanicFrame {
    fn default() -> Self {
        Self::new()
    }
}

// Model extraction does not execute specs, and Aeneas rejects calls that drop an owned frame.
#[cfg(not(leanfran_extracting))]
impl Drop for PanicFrame {
    fn drop(&mut self) {
        if std::thread::panicking() {
            if let Some(ref mut owned) = self.owned {
                while let Some(obj) = owned.pop() {
                    unsafe { lean_dec(obj) };
                }
            }
        }
    }
}

fn eprint_line(bytes: &[u8]) {
    let mut e = std::io::stderr().lock();
    let _ = e.write_all(bytes);
    let _ = e.write_all(b"\n");
    let _ = e.flush();
}

fn abort_on_panic() {
    if std::env::var_os("LEAN_ABORT_ON_PANIC").is_some() {
        std::process::abort();
    }
}

/// `lean_set_exit_on_panic`: exit with code 1 after a panic message.
pub unsafe fn lean_set_exit_on_panic(flag: bool) {
    EXIT_ON_PANIC.set(flag);
}

/// `lean_internal_set_exit_on_panic : Bool → BaseIO Unit`.
pub unsafe fn lean_internal_set_exit_on_panic(flag: u8) -> Obj {
    EXIT_ON_PANIC.set(flag != 0);
    lean_box(0)
}

/// `lean_set_panic_messages`: print panic messages or not.
pub unsafe fn lean_set_panic_messages(flag: bool) {
    PANIC_MESSAGES.set(flag);
}

fn panic_impl(msg: &[u8]) {
    if spec_panics_enabled() {
        PENDING.with_borrow_mut(|pending| {
            pending.get_or_insert_with(|| {
                let msg = String::from_utf8_lossy(msg);
                match msg
                    .strip_prefix("PANIC at ")
                    .and_then(|m| m.split_once(": "))
                {
                    Some((_, text)) => text.to_owned(),
                    None => msg.into_owned(),
                }
            });
        });
        return;
    }
    if PANIC_MESSAGES.get() {
        eprint_line(msg);
    }
    abort_on_panic();
    if EXIT_ON_PANIC.get() {
        std::process::exit(1);
    }
}

/// `lean_panic`: prints `msg` to stderr (and exits if `setExitOnPanic` was set).
pub unsafe fn lean_panic(msg: &str, _force_stderr: bool) {
    panic_impl(msg.as_bytes());
}

/// `panicCore`: prints the message `msg` (owned) and returns `default_val` (owned).
pub unsafe fn lean_panic_fn(default_val: Obj, msg: Obj) -> Obj {
    panic_impl(lean_string_bytes(msg));
    lean_dec(msg);
    default_val
}

/// `lean_panic_fn` with a borrowed default value.
pub unsafe fn lean_panic_fn_borrowed(default_val: Obj, msg: Obj) -> Obj {
    lean_inc(default_val);
    lean_panic_fn(default_val, msg)
}

/// Prints `INTERNAL PANIC: msg` and exits with code 1.
#[cold]
pub fn lean_internal_panic(msg: &str) -> ! {
    eprint_line(format!("INTERNAL PANIC: {msg}").as_bytes());
    abort_on_panic();
    std::process::exit(1)
}

#[cold]
pub fn lean_internal_panic_out_of_memory() -> ! {
    lean_internal_panic("out of memory")
}

#[cold]
pub fn lean_internal_panic_unreachable() -> ! {
    lean_internal_panic("unreachable code has been reached")
}

#[cold]
pub fn lean_internal_panic_rc_overflow() -> ! {
    lean_internal_panic("reference counter overflowed")
}

#[cold]
pub fn lean_internal_panic_overflow() -> ! {
    lean_internal_panic("integer overflow in runtime computation")
}

/// `sorry` at run time.
pub unsafe fn lean_sorry(_dummy: u8) -> Obj {
    if spec_panics_enabled() {
        panic_impl(b"executed 'sorry'");
        check_pending_panic();
    }
    lean_internal_panic("executed 'sorry'")
}

/// `dbgTrace`: prints `s` (owned) to stderr and applies `fn` (owned) to `()`.
pub unsafe fn lean_dbg_trace(s: Obj, f: Obj) -> Obj {
    eprint_line(lean_string_bytes(s));
    lean_dec(s);
    lean_apply_1(f, lean_box(0))
}

/// `dbgSleep`: sleeps `ms` milliseconds (not on a target without an OS) and applies `fn`
/// (owned) to `()`.
pub unsafe fn lean_dbg_sleep(ms: u32, f: Obj) -> Obj {
    #[cfg(unix)]
    std::thread::sleep(std::time::Duration::from_millis(ms as u64));
    #[cfg(not(unix))]
    let _ = ms;
    lean_apply_1(f, lean_box(0))
}

/// `dbgTraceIfShared`: prints `shared RC s` when `a` is shared; returns `a`.
pub unsafe fn lean_dbg_trace_if_shared(s: Obj, a: Obj) -> Obj {
    if !crate::object::lean_is_scalar(a) && !crate::object::lean_is_exclusive(a) {
        let mut line = b"shared RC ".to_vec();
        line.extend_from_slice(lean_string_bytes(s));
        eprint_line(&line);
    }
    a
}

/// `dbgStackTrace`: no stack traces are available; applies `fn` (owned) to `()`.
pub unsafe fn lean_dbg_stack_trace(f: Obj) -> Obj {
    lean_apply_1(f, lean_box(0))
}

#[cfg(test)]
mod tests {
    use super::*;
    use std::panic::catch_unwind;

    #[test]
    fn spec_scope_retains_the_first_panic_across_nested_scopes_and_catches() {
        let result = catch_unwind(|| {
            with_lean_panics(|| {
                panic_impl(b"PANIC at f M:1:2: first");
                assert_eq!(with_lean_panics(|| 4), 4);
                panic_impl(b"second");
                assert!(catch_unwind(check_pending_panic).is_err());
            })
        });
        assert_eq!(*result.unwrap_err().downcast::<String>().unwrap(), "first");
        assert_eq!(with_lean_panics(|| 5), 5);
        assert!(!spec_panics_enabled());
    }
}
