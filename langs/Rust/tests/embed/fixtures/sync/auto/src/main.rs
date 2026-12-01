pub mod spec {
    leanfran::lean! {
        pub mod plain;
        r#"
        def value : UInt32 := 1
        "#
    }
}

fn main() {
    println!("{}", spec::plain::value());
}
