//! What the output of Aeneas does not show of the code that Charon compiled.

use crate::gen::{Place, Pos};
use leanfran_build::Error;
use serde_json::Value;
use std::collections::{BTreeMap, BTreeSet};
use std::path::Path;

/// An implementation of `Clone` or `PartialEq` that no `derive` wrote.
pub struct Written {
    pub place: Place,
    pub trait_name: String,
    /// `true` when it has `clone_from` or `ne`.
    pub second: bool,
}

#[derive(Default)]
pub struct Llbc {
    /// `true` when Charon compiled the crate with the checks of overflow.
    pub overflow_checks: bool,
    /// The target.
    pub target: String,
    /// The functions that drop a value of a type with code to run, and the type.
    pub drops: Vec<(Place, String)>,
    pub written: Vec<Written>,
}

const TYPES: &[&str] = &[
    "Adt",
    "Array",
    "DynTrait",
    "FnDef",
    "FnPtr",
    "Pattern",
    "RawPtr",
    "Ref",
    "Scalar",
    "Slice",
    "TraitType",
    "TypeVar",
];

const STD: &[&str] = &["alloc", "core", "std"];

/// Calls `f` with the objects of `v`, without those below an object for which it is false.
fn visit<'a>(v: &'a Value, f: &mut dyn FnMut(&'a serde_json::Map<String, Value>) -> bool) {
    match v {
        Value::Object(o) => {
            if f(o) {
                o.values().for_each(|v| visit(v, f));
            }
        }
        Value::Array(a) => a.iter().for_each(|v| visit(v, f)),
        _ => {}
    }
}

fn local(item: &Value) -> bool {
    item["item_meta"]["is_local"] == true
}

/// The value of `v`, which Charon writes once and then refers to by its number in `table`.
fn shared<'b>(table: &BTreeMap<u64, &'b Value>, v: &'b Value) -> &'b Value {
    if let Some(v) = v.get("Value") {
        return &v[1];
    }
    let found = v.get("Deduplicated").and_then(Value::as_u64);
    found.and_then(|id| table.get(&id).copied()).unwrap_or(v)
}

struct Reader<'a> {
    translated: &'a Value,
    files: BTreeMap<u64, &'a str>,
    types: BTreeMap<u64, &'a Value>,
    names: BTreeMap<u64, &'a Value>,
    spans: BTreeMap<u64, &'a Value>,
    /// The types with a `Drop` in the crate, and those of other crates whose values run code.
    dropped: BTreeSet<u64>,
}

impl<'a> Reader<'a> {
    fn new(translated: &'a Value) -> Reader<'a> {
        let files = translated["files"].as_array().into_iter().flatten();
        let files = files.filter_map(|f| Some((f["id"].as_u64()?, f["name"]["Local"].as_str()?)));
        let mut types = BTreeMap::new();
        let mut names = BTreeMap::new();
        let mut spans = BTreeMap::new();
        visit(translated, &mut |o| {
            if let Some(Value::Array(v)) = o.get("Value") {
                if let [Value::Number(id), Value::Object(t)] = v.as_slice() {
                    let table = if t.keys().any(|k| TYPES.contains(&k.as_str())) {
                        Some(&mut types)
                    } else if t.contains_key("parent") && t.contains_key("elem") {
                        Some(&mut names)
                    } else if t.contains_key("data") && t.contains_key("generated_from_span") {
                        Some(&mut spans)
                    } else {
                        None
                    };
                    if let (Some(table), Some(id)) = (table, id.as_u64()) {
                        table.insert(id, &v[1]);
                    }
                }
            }
            true
        });
        Reader {
            translated,
            files: files.collect(),
            types,
            names,
            spans,
            dropped: BTreeSet::new(),
        }
    }

    /// The items that Charon translated.
    fn items(&self, kind: &str) -> impl Iterator<Item = &'a Value> {
        let items = self.translated[kind].as_array();
        items.into_iter().flatten().filter_map(|i| i.get("Ok"))
    }

    /// Fails on an output that this reader does not know, in which it would miss a `Drop`.
    fn check(&self) -> Result<(), String> {
        for kind in ["type_decls", "fun_decls", "trait_decls", "trait_impls"] {
            let items = self.translated[kind].as_array();
            let items = items.ok_or_else(|| format!("the output of Charon has no {kind}"))?;
            let known = |i: &&Value| i.is_null() || i.get("Ok").is_some() || i.get("Err").is_some();
            if !items.iter().all(|i| known(&i)) {
                return Err(format!(
                    "the output of Charon has an unknown item in {kind}"
                ));
            }
            let name = |i: &'a Value| shared(&self.names, &i["item_meta"]["name"]);
            if self.items(kind).any(|i| name(i).get("elem").is_none()) {
                return Err(format!(
                    "the output of Charon has an item without a name in {kind}"
                ));
            }
        }
        Ok(())
    }

    /// The path of an item.
    fn path(&self, item: &'a Value) -> Vec<&'a str> {
        let mut path = Vec::new();
        let mut name = shared(&self.names, &item["item_meta"]["name"]);
        while let Some(elem) = name.get("elem") {
            path.extend(elem["Ident"][0].as_str());
            name = shared(&self.names, &name["parent"]);
        }
        path.reverse();
        path
    }

    fn item(&self, kind: &str, id: &Value) -> Option<&'a Value> {
        let id = id.as_u64()?;
        let item = self.translated[kind].get(id as usize)?.get("Ok")?;
        (item["def_id"].as_u64() == Some(id)).then_some(item)
    }

    fn place(&self, item: &Value) -> Option<Place> {
        let span = &item["item_meta"]["span"];
        let data = match span.get("Untagged") {
            Some(v) => &v["data"],
            None => &shared(&self.spans, span)["data"],
        };
        let pos = |v: &Value| -> Option<Pos> {
            Some((v["line"].as_u64()? as usize, v["col"].as_u64()? as usize))
        };
        let file = self.files.get(&data["file_id"].as_u64()?)?;
        Some((file.to_string(), pos(&data["beg"])?, pos(&data["end"])?))
    }

    fn resolve<'b>(&'b self, t: &'b Value) -> &'b Value {
        shared(&self.types, t)
    }

    /// The type in `t` whose values run code when they are dropped, outside references.
    fn droppable(&self, t: &Value, seen: &mut BTreeSet<u64>) -> Option<String> {
        let t = self.resolve(t);
        if let Some(adt) = t.get("Adt") {
            let types = adt["generics"]["types"].as_array();
            let mut types = types.into_iter().flatten();
            if let Some(found) = types.find_map(|t| self.droppable(t, seen)) {
                return Some(found);
            }
            let id = adt["id"].as_u64()?;
            let item = self.item("type_decls", &adt["id"])?;
            if self.dropped.contains(&id) {
                return Some(self.path(item).join("::"));
            }
            if !seen.insert(id) || !local(item) {
                return None;
            }
            let mut fields: Vec<&Value> = Vec::new();
            visit(&item["kind"], &mut |o| {
                fields.extend(o.get("ty"));
                !o.contains_key("ty")
            });
            return fields.into_iter().find_map(|t| self.droppable(t, seen));
        }
        let element = t.get("Array").or_else(|| t.get("Slice"))?;
        self.droppable(&element[0], seen)
    }

    /// The trait of an implementation, when it is of the crate `core`.
    fn core_trait(&self, i: &Value) -> Option<&'a str> {
        let path = self.path(self.item("trait_decls", &i["impl_trait"]["id"])?);
        (path.first() == Some(&"core")).then(|| path.last().copied())?
    }

    fn find_dropped(&mut self) {
        let mut dropped = BTreeSet::new();
        for i in self.items("trait_impls") {
            let trait_name = self.core_trait(i);
            let adt = self.resolve(&i["impl_trait"]["generics"]["types"][0]);
            let Some(id) = adt["Adt"]["id"].as_u64() else {
                continue;
            };
            let Some(item) = self.item("type_decls", &adt["Adt"]["id"]) else {
                continue;
            };
            let other = !local(item) && self.path(item).first().is_some_and(|c| !STD.contains(c));
            if trait_name == Some("Drop") && !STD.contains(self.path(i).first().unwrap_or(&""))
                || trait_name == Some("Destruct") && other
            {
                dropped.insert(id);
            }
        }
        self.dropped = dropped;
    }

    /// The type of which the body of a function drops a value, or passes one to a generic function.
    fn drop_in(&self, f: &Value) -> Option<String> {
        let mut types: Vec<&Value> = Vec::new();
        let mut rest = vec![&f["body"]];
        while let Some(v) = rest.pop() {
            match v {
                Value::Array(a) => rest.extend(a),
                Value::Object(o) => {
                    types.extend(o.get("Drop").and_then(|d| d["place"].get("ty")));
                    if let Some(call) = o.get("Call") {
                        visit(&call["call"]["func"], &mut |o| {
                            let generics = o.get("generics").and_then(|g| g["types"].as_array());
                            types.extend(generics.into_iter().flatten());
                            true
                        });
                    }
                    rest.extend(o.iter().filter(|(k, _)| *k != "on_unwind").map(|(_, v)| v));
                }
                _ => {}
            }
        }
        let mut types = types.into_iter();
        types.find_map(|t| self.droppable(t, &mut BTreeSet::new()))
    }

    fn written(&self, i: &Value) -> Option<Written> {
        let trait_name = self.core_trait(i)?;
        let attributes = i["item_meta"]["attr_info"]["attributes"].as_array()?;
        let derived = attributes
            .iter()
            .any(|a| a["Builtin"] == "AutomaticallyDerived");
        if !local(i) || derived || !["Clone", "PartialEq"].contains(&trait_name) {
            return None;
        }
        let second = &i["methods"][1]["skip_binder"]["id"];
        let second = self.item("fun_decls", second);
        Some(Written {
            place: self.place(i)?,
            trait_name: trait_name.to_string(),
            second: second.is_some_and(|f| f["src"].get("TraitImpl").is_some()),
        })
    }
}

fn read(text: &str) -> Result<Llbc, String> {
    let mut de = serde_json::Deserializer::from_str(text);
    de.disable_recursion_limit();
    let value = de
        .into_iter::<Value>()
        .next()
        .transpose()
        .map_err(|e| e.to_string())?
        .unwrap_or_default();
    let mut r = Reader::new(&value["translated"]);
    r.check()?;
    r.find_dropped();
    let mut out = Llbc {
        overflow_checks: value["translated"]["runtime_checks"]["overflow_checks"] == true,
        target: value["translated"]["target_information"][0]["key"]
            .as_str()
            .unwrap_or_default()
            .to_string(),
        ..Llbc::default()
    };
    for f in r.items("fun_decls").filter(|f| local(f)) {
        if let (Some(t), Some(place)) = (r.drop_in(f), r.place(f)) {
            out.drops.push((place, t));
        }
    }
    out.written = r
        .items("trait_impls")
        .filter_map(|i| r.written(i))
        .collect();
    Ok(out)
}

impl Llbc {
    pub fn read(file: &Path) -> Result<Llbc, Error> {
        let text = std::fs::read_to_string(file)?;
        let thread = std::thread::Builder::new().stack_size(1 << 29);
        let read = thread.spawn(move || read(&text))?;
        match read.join() {
            Ok(Ok(llbc)) => Ok(llbc),
            Ok(Err(e)) => Err(Error::content(format!("{}: {e}", file.display()))),
            Err(_) => Err(Error::content(format!("could not read {}", file.display()))),
        }
    }
}
