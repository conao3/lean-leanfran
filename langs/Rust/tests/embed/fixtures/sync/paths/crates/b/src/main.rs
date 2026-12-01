pub mod geometry {
    leanfran::lean! {
        pub mod shapes;
        r#"def corners : UInt32 := 4"#
    }
}

fn main() {
    let p = a::geometry::shapes::diagonal(2);
    println!(
        "{} {}",
        a::geometry::area::area(p),
        geometry::shapes::corners()
    );
}
