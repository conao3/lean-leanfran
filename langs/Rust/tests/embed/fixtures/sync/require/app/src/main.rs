leanfran::lean! {
    #[lean(imports = ["Extra"])]
    pub mod twice;
    r#"
    def twice (n : Nat) : Nat := Extra.twice n
    "#
}

fn main() {
    println!("{}", twice::twice(21u32.into()));
}
