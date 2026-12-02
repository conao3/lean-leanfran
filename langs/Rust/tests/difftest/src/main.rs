//! Runs `LeanRustTest.Vectors.report` through the generated Rust (diff test against the C backend oracle).

use leanfran_runtime as rt;

mod generated {
    include!(concat!(
        env!("CARGO_MANIFEST_DIR"),
        "/../../test-out/vectors.rs"
    ));
}

fn run() {
    unsafe {
        let s = generated::l_LeanRustTest_Vectors_report(rt::lean_box(0));
        println!("{}", rt::lean_string_to_str(s));
        rt::lean_dec(s);
    }
}

fn main() {
    if std::env::args().any(|arg| arg == "--spec") {
        rt::panic::with_lean_panics(run);
    } else {
        run();
    }
}
