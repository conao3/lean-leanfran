//! Cache keys, file hashes and the files of a build.

use leanfran_build::syntax::file_hash;
use leanfran_build::{cache_keys, Block, Builder};
use std::fs;
use std::path::PathBuf;

fn block(name: &str, source: &str, uses: Vec<Vec<String>>) -> Block {
    Block {
        file: "src/lib.rs".into(),
        file_hash: file_hash("src/lib.rs"),
        name: name.into(),
        path: vec![name.into()],
        imports: vec![],
        uses,
        source: source.into(),
        line: 3,
        column: 1,
    }
}

#[test]
fn file_hash_is_16_hex_digits_of_sha256() {
    assert_eq!(file_hash("src/lib.rs").len(), 16);
    assert_eq!(file_hash(""), "e3b0c44298fc1c14");
}

#[test]
fn cache_keys_follow_sources_and_uses() {
    let a = block("a", "def x := 1", vec![]);
    let b = block("b", "def y := x", vec![vec!["a".into()]]);
    let k1 = cache_keys("c", &[a.clone(), b.clone()], "").unwrap();
    let a2 = block("a", "def x := 2", vec![]);
    let k2 = cache_keys("c", &[a2, b.clone()], "").unwrap();
    assert_ne!(k1[0], k2[0]);
    assert_ne!(k1[1], k2[1]);
    assert_ne!(
        cache_keys("d", &[a.clone(), b.clone()], "").unwrap()[0],
        k1[0]
    );
    assert_eq!(cache_keys("c", &[a.clone(), b.clone()], "x/").unwrap(), k1);
    let cyclic = block("a", "", vec![vec!["b".into()]]);
    assert!(cache_keys("c", &[cyclic, b], "").is_err());
    assert!(cache_keys("c", &[block("z", "", vec![vec!["nope".into()]])], "").is_err());
}

fn crate_dir(name: &str, source: &str) -> PathBuf {
    let dir = PathBuf::from(env!("CARGO_TARGET_TMPDIR")).join(name);
    let _ = fs::remove_dir_all(&dir);
    fs::create_dir_all(dir.join("src")).unwrap();
    fs::write(dir.join("src/lib.rs"), source).unwrap();
    dir
}

#[test]
fn a_build_scans_a_long_expression() {
    let source = format!("pub fn sum(x: u32) -> u32 {{ {}x }}", "x + ".repeat(2999));
    let dir = crate_dir("long-expression", &source);
    Builder::with_dirs(&dir, dir.join("out"), "long-expression")
        .compile()
        .unwrap();
}

#[test]
fn a_build_copies_the_cache_and_stops_without_an_entry() {
    let dir = crate_dir(
        "copies",
        "leanfran::lean! { pub mod arith; r#\"def one := 1\"# }\n#[leanfran::opaque]\npub fn f(x: u32) -> u32 { x }\n",
    );
    let out = dir.join("out");
    let b = Builder::with_dirs(&dir, &out, "my-crate");
    assert_eq!(
        b.compile().unwrap_err().to_string(),
        "leanfran: the Lean block my_crate::arith is out of date; run 'leanfran --lang rust sync'"
    );
    let (blocks, _) = b.scan().unwrap();
    fs::create_dir_all(b.cache_dir()).unwrap();
    let key = &b.block_keys(&blocks).unwrap()[0];
    fs::write(b.cache_dir().join(format!("{key}.rs")), "// block").unwrap();
    assert_eq!(
        b.compile().unwrap_err().to_string(),
        "leanfran: the Lean block my_crate::f [opaque] is out of date; run 'leanfran --lang rust sync'"
    );
    let items = b.scan_items().unwrap();
    let model = b.opaque_key(&items.opaque[0]);
    fs::write(b.cache_dir().join(format!("{model}.rs")), "// model").unwrap();
    b.compile().unwrap();
    let copied = |file: PathBuf| fs::read_to_string(out.join(file)).unwrap();
    assert_eq!(copied(blocks[0].out_file()), "// block");
    assert_eq!(copied(items.opaque[0].out_file()), "// model");
}
