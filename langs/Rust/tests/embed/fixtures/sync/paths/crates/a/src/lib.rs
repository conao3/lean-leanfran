pub mod geometry {
    leanfran::lean! {
        pub mod shapes;
        r#"
        structure Point where
          x : UInt32
          y : UInt32

        def diagonal (n : UInt32) : Point := ⟨n, n + 1⟩
        "#
    }

    leanfran::lean! {
        #[lean(uses = [super::geometry::shapes])]
        pub mod area;
        r#"
        def area (p : Point) : UInt32 := p.x * p.y
        "#
    }
}
