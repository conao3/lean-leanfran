// Parts of the runtime that a comparison with native code does not reach.

#include "leanfran/rt.hpp"

#include <cstdio>
#include <cstdlib>
#include <string>

#include <sys/wait.h>
#include <unistd.h>

namespace {

namespace rt = ::leanfran::rt;

void check(bool ok, const char *what) {
    if (!ok) {
        ::std::fprintf(stderr, "failed: %s\n", what);
        ::std::exit(1);
    }
}
#define CHECK(e) check((e), #e)

struct Outcome {
    int status;
    ::std::string error;
};

// Runs `f` in a child process and returns its exit code and its stderr.
template <class F> Outcome outcome(F f) {
    int ends[2];
    CHECK(::pipe(ends) == 0);
    const ::pid_t child = ::fork();
    CHECK(child >= 0);
    if (child == 0) {
        ::dup2(ends[1], 2);
        ::close(ends[0]);
        ::close(ends[1]);
        f();
        ::_exit(0);
    }
    ::close(ends[1]);
    ::std::string text;
    char buffer[256];
    for (::ssize_t n = 0; (n = ::read(ends[0], buffer, sizeof(buffer))) > 0;) {
        text.append(buffer, static_cast<::std::size_t>(n));
    }
    ::close(ends[0]);
    int status = 0;
    CHECK(::waitpid(child, &status, 0) == child);
    return {WIFEXITED(status) ? WEXITSTATUS(status) : -1, text};
}

rt::Obj panic(const char *message) {
    return rt::lean_panic_fn(rt::lean_box(7), rt::mk_string(message));
}

void panics() {
    {
        const rt::PanicCapture outer;
        {
            const rt::PanicCapture inner;
            CHECK(!inner.panicked());
            CHECK(rt::same(panic("first"), rt::lean_box(7)));
            static_cast<void>(panic("second"));
            CHECK(inner.message() == "first");
        }
        CHECK(!outer.panicked());
    }
    const Outcome printed =
        outcome([] { static_cast<void>(panic("not captured")); });
    CHECK(printed.status == 0 && printed.error == "not captured\n");
}

void stops() {
    const Outcome sorry = outcome([] {
        const rt::PanicCapture capture;
        static_cast<void>(rt::lean_sorry(0));
    });
    CHECK(sorry.status == 1);
    CHECK(sorry.error == "INTERNAL PANIC: executed 'sorry'\n");
    const Outcome task = outcome([] {
        static_cast<void>(
            rt::lean_task_spawn(rt::lean_box(0), rt::lean_box(0)));
    });
    CHECK(task.status == 1);
    CHECK(task.error.find("Task.spawn") != ::std::string::npos);
}

void owners() {
    rt::Owned a(rt::mk_string("text"));
    const rt::Obj object = a.get();
    CHECK(rt::lean_is_exclusive(object));
    rt::lean_inc(object);
    rt::Owned b(object);
    CHECK(!rt::lean_is_exclusive(object));
    a = ::std::move(b);
    CHECK(rt::lean_is_exclusive(object) && rt::lean_is_scalar(b.get()));

    // A static graph is neither freed nor updated in place.
    const rt::Obj list =
        rt::persistent(rt::mk_ctor2(1, rt::mk_string("head"), rt::lean_box(0)));
    static rt::Obj keep;
    keep = list;
    rt::lean_dec(list);
    rt::lean_dec(rt::lean_ctor_get(list, 0));
    CHECK(!rt::lean_is_exclusive(list) && rt::rc_load(keep) == 0);
    CHECK(rt::rc_load(rt::lean_ctor_get(list, 0)) == 0);
}

} // namespace

int main() {
    panics();
    stops();
    owners();
    return 0;
}
