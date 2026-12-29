//! JSON syntax, conversions and Draft 2020-12 schemas for generated Lean types.
use crate::{Int, Nat};
use std::collections::{BTreeMap, BTreeSet};
use std::fmt::{self, Write};

#[derive(Debug, Clone, PartialEq, Eq)]
pub struct ValidationError(pub &'static str);

#[derive(Debug, Clone, PartialEq, Eq)]
pub struct JsonError(pub &'static str);

impl fmt::Display for ValidationError {
    fn fmt(&self, f: &mut fmt::Formatter<'_>) -> fmt::Result {
        f.write_str(self.0)
    }
}
impl std::error::Error for ValidationError {}
impl fmt::Display for JsonError {
    fn fmt(&self, f: &mut fmt::Formatter<'_>) -> fmt::Result {
        f.write_str(self.0)
    }
}
impl std::error::Error for JsonError {}
impl From<ValidationError> for JsonError {
    fn from(e: ValidationError) -> Self {
        Self(e.0)
    }
}

const SYNTAX: JsonError = JsonError("invalid JSON");
const TYPE: JsonError = JsonError("unexpected JSON value");
const DEPTH: usize = 128;
const DIGITS: usize = 4096;

#[derive(Debug, Clone, PartialEq)]
pub enum Value {
    Null,
    Bool(bool),
    Number(String),
    Text(String),
    Array(Vec<Value>),
    Object(Vec<(String, Value)>),
}

struct Parser<'a>(&'a str);

impl Parser<'_> {
    fn take(&mut self, s: &str) -> bool {
        if let Some(rest) = self.0.strip_prefix(s) {
            self.0 = rest;
            true
        } else {
            false
        }
    }
    fn ws(&mut self) {
        self.0 = self.0.trim_start_matches([' ', '\n', '\r', '\t']);
    }
    fn hex(&mut self) -> Result<u16, JsonError> {
        let h = self.0.get(..4).ok_or(SYNTAX)?;
        if !h.bytes().all(|b| b.is_ascii_hexdigit()) {
            return Err(SYNTAX);
        }
        self.0 = &self.0[4..];
        u16::from_str_radix(h, 16).map_err(|_| SYNTAX)
    }
    fn next(&mut self) -> Result<char, JsonError> {
        let c = self.0.chars().next().ok_or(SYNTAX)?;
        self.0 = &self.0[c.len_utf8()..];
        Ok(c)
    }
    fn string(&mut self) -> Result<String, JsonError> {
        if !self.take("\"") {
            return Err(SYNTAX);
        }
        let mut s = String::new();
        loop {
            s.push(match self.next()? {
                '"' => return Ok(s),
                '\\' => match self.next()? {
                    c @ ('"' | '\\' | '/') => c,
                    'b' => '\x08',
                    'f' => '\x0c',
                    'n' => '\n',
                    'r' => '\r',
                    't' => '\t',
                    'u' => {
                        let hi = self.hex()?;
                        if (0xd800..=0xdbff).contains(&hi) {
                            if !self.take("\\u") {
                                return Err(SYNTAX);
                            }
                            let lo = self.hex()?;
                            char::decode_utf16([hi, lo])
                                .next()
                                .unwrap()
                                .map_err(|_| SYNTAX)?
                        } else {
                            char::from_u32(hi.into()).ok_or(SYNTAX)?
                        }
                    }
                    _ => return Err(SYNTAX),
                },
                c if c < ' ' => return Err(SYNTAX),
                c => c,
            });
        }
    }
    fn digits(&mut self) -> Result<usize, JsonError> {
        let n = self.0.bytes().take_while(u8::is_ascii_digit).count();
        if n == 0 {
            return Err(SYNTAX);
        }
        self.0 = &self.0[n..];
        Ok(n)
    }
    fn number(&mut self) -> Result<Value, JsonError> {
        let start = self.0;
        self.take("-");
        let mut n = if self.take("0") { 1 } else { self.digits()? };
        if self.take(".") {
            n += self.digits()?;
        }
        if self.take("e") || self.take("E") {
            if !self.take("+") {
                self.take("-");
            }
            n += self.digits()?;
        }
        if n > DIGITS {
            return Err(JsonError("too many number digits"));
        }
        Ok(Value::Number(start[..start.len() - self.0.len()].into()))
    }
    fn value(&mut self, depth: usize) -> Result<Value, JsonError> {
        self.ws();
        if self.take("true") {
            return Ok(Value::Bool(true));
        }
        if self.take("false") {
            return Ok(Value::Bool(false));
        }
        if self.take("null") {
            return Ok(Value::Null);
        }
        if self.0.starts_with('"') {
            return self.string().map(Value::Text);
        }
        if depth == DEPTH && self.0.starts_with(['[', '{']) {
            return Err(JsonError("JSON nesting limit"));
        }
        if self.take("[") {
            self.ws();
            let mut a = Vec::new();
            if !self.take("]") {
                loop {
                    a.push(self.value(depth + 1)?);
                    self.ws();
                    if self.take("]") {
                        break;
                    }
                    if !self.take(",") {
                        return Err(SYNTAX);
                    }
                }
            }
            return Ok(Value::Array(a));
        }
        if self.take("{") {
            self.ws();
            let mut seen = BTreeSet::new();
            let mut a = Vec::new();
            if !self.take("}") {
                loop {
                    self.ws();
                    let k = self.string()?;
                    if !seen.insert(k.clone()) {
                        return Err(JsonError("duplicate JSON key"));
                    }
                    self.ws();
                    if !self.take(":") {
                        return Err(SYNTAX);
                    }
                    a.push((k, self.value(depth + 1)?));
                    self.ws();
                    if self.take("}") {
                        break;
                    }
                    if !self.take(",") {
                        return Err(SYNTAX);
                    }
                }
            }
            return Ok(Value::Object(a));
        }
        self.number()
    }
}

fn quote(s: &str, out: &mut String) {
    out.push('"');
    for c in s.chars() {
        match c {
            '"' | '\\' => {
                out.push('\\');
                out.push(c)
            }
            '\n' => out.push_str("\\n"),
            '\r' => out.push_str("\\r"),
            '\t' => out.push_str("\\t"),
            c if c < ' ' => write!(out, "\\u{:04x}", c as u32).unwrap(),
            c => out.push(c),
        }
    }
    out.push('"');
}

impl Value {
    pub fn parse(s: &str) -> Result<Self, JsonError> {
        let mut p = Parser(s);
        let v = p.value(0)?;
        p.ws();
        if p.0.is_empty() {
            Ok(v)
        } else {
            Err(SYNTAX)
        }
    }
    pub fn object<const N: usize>(fields: [(&str, Self); N]) -> Self {
        Self::Object(fields.into_iter().map(|(k, v)| (k.into(), v)).collect())
    }
    pub fn fields<const N: usize>(&self, names: [&str; N]) -> Result<[&Self; N], JsonError> {
        let Self::Object(fields) = self else {
            return Err(TYPE);
        };
        if fields.len() != N {
            return Err(TYPE);
        }
        let mut a = [self; N];
        for (i, key) in names.iter().enumerate() {
            a[i] = &fields.iter().find(|(k, _)| k == key).ok_or(TYPE)?.1;
        }
        Ok(a)
    }
    pub fn tuple<const N: usize>(&self) -> Result<&[Self; N], JsonError> {
        let Self::Array(items) = self else {
            return Err(TYPE);
        };
        items.as_slice().try_into().map_err(|_| TYPE)
    }
    pub fn tag(&self) -> Result<(&str, Option<&Self>), JsonError> {
        match self {
            Self::Text(s) => Ok((s, None)),
            Self::Object(fields) if fields.len() == 1 => Ok((&fields[0].0, Some(&fields[0].1))),
            _ => Err(TYPE),
        }
    }
    fn write(&self, out: &mut String, depth: usize) -> Result<(), JsonError> {
        if depth == DEPTH && matches!(self, Self::Array(_) | Self::Object(_)) {
            return Err(JsonError("JSON nesting limit"));
        }
        match self {
            Self::Null => out.push_str("null"),
            Self::Bool(b) => out.push_str(if *b { "true" } else { "false" }),
            Self::Number(n) => {
                let mut p = Parser(n);
                p.number()?;
                if !p.0.is_empty() {
                    return Err(SYNTAX);
                }
                out.push_str(n);
            }
            Self::Text(s) => quote(s, out),
            Self::Array(a) => {
                out.push('[');
                for (i, v) in a.iter().enumerate() {
                    if i > 0 {
                        out.push(',')
                    }
                    v.write(out, depth + 1)?;
                }
                out.push(']');
            }
            Self::Object(a) => {
                out.push('{');
                let mut seen = BTreeSet::new();
                for (i, (k, v)) in a.iter().enumerate() {
                    if !seen.insert(k) {
                        return Err(JsonError("duplicate JSON key"));
                    }
                    if i > 0 {
                        out.push(',')
                    }
                    quote(k, out);
                    out.push(':');
                    v.write(out, depth + 1)?;
                }
                out.push('}');
            }
        }
        Ok(())
    }
    pub fn render(&self) -> Result<String, JsonError> {
        let mut out = String::new();
        self.write(&mut out, 0)?;
        Ok(out)
    }
}

pub type Definitions = BTreeMap<String, Value>;

pub fn reference<T>(
    defs: &mut Definitions,
    build: impl FnOnce(&mut Definitions) -> Value,
) -> Value {
    let name = std::any::type_name::<T>();
    if !defs.contains_key(name) {
        defs.insert(name.into(), Value::Null);
        let schema = build(defs);
        defs.insert(name.into(), schema);
    }
    Value::object([("$ref", Value::Text(format!("#/$defs/{name}")))])
}
pub fn record<const N: usize>(fields: [(&str, Value); N]) -> Value {
    let keys = fields
        .iter()
        .map(|(s, _)| Value::Text((*s).into()))
        .collect();
    Value::object([
        ("type", Value::Text("object".into())),
        ("properties", Value::object(fields)),
        ("required", Value::Array(keys)),
        ("additionalProperties", Value::Bool(false)),
    ])
}
pub fn tuple(items: Vec<Value>) -> Value {
    let len = Value::Number(items.len().to_string());
    Value::object([
        ("type", Value::Text("array".into())),
        ("minItems", len.clone()),
        ("maxItems", len),
        ("prefixItems", Value::Array(items)),
    ])
}
pub fn bounded(schema: Value, key: &str, n: &str) -> Value {
    Value::object([(
        "allOf",
        Value::Array(vec![
            schema,
            Value::object([(key, Value::Number(n.into()))]),
        ]),
    )])
}
fn kind(name: &str) -> Value {
    Value::object([("type", Value::Text(name.into()))])
}

pub trait LeanJson: Sized {
    fn encode(&self) -> Value;
    fn decode(value: &Value) -> Result<Self, JsonError>;
    fn schema(defs: &mut Definitions) -> Value;

    fn try_to_json(&self) -> Result<String, JsonError> {
        self.encode().render()
    }
    fn to_json(&self) -> String {
        self.try_to_json().expect("value outside JSON limits")
    }
    fn from_json(s: &str) -> Result<Self, JsonError> {
        Self::decode(&Value::parse(s)?)
    }
    fn json_schema() -> String {
        let mut defs = Definitions::new();
        let root = Self::schema(&mut defs);
        Value::object([
            (
                "$schema",
                Value::Text("https://json-schema.org/draft/2020-12/schema".into()),
            ),
            ("$defs", Value::Object(defs.into_iter().collect())),
            ("allOf", Value::Array(vec![root])),
        ])
        .render()
        .expect("schema outside JSON limits")
    }
}
macro_rules! number {
    ($t:ty,$schema:expr,$valid:expr) => {
        impl LeanJson for $t {
            fn encode(&self) -> Value {
                Value::Number(self.to_string())
            }
            fn decode(value: &Value) -> Result<Self, JsonError> {
                let Value::Number(n) = value else {
                    return Err(TYPE);
                };
                let v: Self = n.parse().map_err(|_| TYPE)?;
                if ($valid)(&v) {
                    Ok(v)
                } else {
                    Err(TYPE)
                }
            }
            fn schema(_: &mut Definitions) -> Value {
                $schema
            }
        }
    };
}
macro_rules! integers {
    ($($t:ty),*) => {$(
        number!($t, Value::object([
            ("type", Value::Text("integer".into())),
            ("minimum", Self::MIN.encode()),
            ("maximum", Self::MAX.encode()),
        ]), |_| true);
    )*}
}
integers!(u8, u16, u32, u64, usize, i8, i16, i32, i64, isize);
number!(Nat, bounded(kind("integer"), "minimum", "0"), |_| true);
number!(Int, kind("integer"), |_| true);
number!(f32, kind("number"), |n: &f32| n.is_finite());
number!(f64, kind("number"), |n: &f64| n.is_finite());

impl LeanJson for bool {
    fn encode(&self) -> Value {
        Value::Bool(*self)
    }
    fn decode(v: &Value) -> Result<Self, JsonError> {
        if let Value::Bool(b) = v {
            Ok(*b)
        } else {
            Err(TYPE)
        }
    }
    fn schema(_: &mut Definitions) -> Value {
        kind("boolean")
    }
}
impl LeanJson for String {
    fn encode(&self) -> Value {
        Value::Text(self.clone())
    }
    fn decode(v: &Value) -> Result<Self, JsonError> {
        if let Value::Text(s) = v {
            Ok(s.clone())
        } else {
            Err(TYPE)
        }
    }
    fn schema(_: &mut Definitions) -> Value {
        kind("string")
    }
}
impl LeanJson for char {
    fn encode(&self) -> Value {
        Value::Text(self.to_string())
    }
    fn decode(v: &Value) -> Result<Self, JsonError> {
        String::decode(v)?.parse().map_err(|_| TYPE)
    }
    fn schema(_: &mut Definitions) -> Value {
        Value::object([
            ("type", Value::Text("string".into())),
            ("minLength", 1u8.encode()),
            ("maxLength", 1u8.encode()),
        ])
    }
}
impl LeanJson for () {
    fn encode(&self) -> Value {
        Value::object([])
    }
    fn decode(v: &Value) -> Result<Self, JsonError> {
        if *v == Value::object([]) {
            Ok(())
        } else {
            Err(TYPE)
        }
    }
    fn schema(_: &mut Definitions) -> Value {
        record([])
    }
}
impl<T: LeanJson> LeanJson for Box<T> {
    fn encode(&self) -> Value {
        (**self).encode()
    }
    fn decode(v: &Value) -> Result<Self, JsonError> {
        T::decode(v).map(Box::new)
    }
    fn schema(d: &mut Definitions) -> Value {
        T::schema(d)
    }
}
impl<T: LeanJson> LeanJson for Vec<T> {
    fn encode(&self) -> Value {
        Value::Array(self.iter().map(T::encode).collect())
    }
    fn decode(v: &Value) -> Result<Self, JsonError> {
        let Value::Array(a) = v else { return Err(TYPE) };
        a.iter().map(T::decode).collect()
    }
    fn schema(d: &mut Definitions) -> Value {
        Value::object([
            ("type", Value::Text("array".into())),
            ("items", T::schema(d)),
        ])
    }
}
impl<T: LeanJson> LeanJson for Option<T> {
    fn encode(&self) -> Value {
        self.as_ref().map_or(Value::Null, T::encode)
    }
    fn decode(v: &Value) -> Result<Self, JsonError> {
        if *v == Value::Null {
            Ok(None)
        } else {
            T::decode(v).map(Some)
        }
    }
    fn schema(d: &mut Definitions) -> Value {
        Value::object([("anyOf", Value::Array(vec![kind("null"), T::schema(d)]))])
    }
}
impl<A: LeanJson, B: LeanJson> LeanJson for (A, B) {
    fn encode(&self) -> Value {
        Value::Array(vec![self.0.encode(), self.1.encode()])
    }
    fn decode(v: &Value) -> Result<Self, JsonError> {
        let [a, b] = v.tuple()?;
        Ok((A::decode(a)?, B::decode(b)?))
    }
    fn schema(d: &mut Definitions) -> Value {
        tuple(vec![A::schema(d), B::schema(d)])
    }
}
impl<A: LeanJson, B: LeanJson> LeanJson for Result<A, B> {
    fn encode(&self) -> Value {
        match self {
            Ok(a) => Value::object([("ok", a.encode())]),
            Err(b) => Value::object([("error", b.encode())]),
        }
    }
    fn decode(v: &Value) -> Result<Self, JsonError> {
        match v.tag()? {
            ("ok", Some(a)) => Ok(Ok(A::decode(a)?)),
            ("error", Some(b)) => Ok(Err(B::decode(b)?)),
            _ => Err(TYPE),
        }
    }
    fn schema(d: &mut Definitions) -> Value {
        Value::object([(
            "oneOf",
            Value::Array(vec![
                record([("ok", A::schema(d))]),
                record([("error", B::schema(d))]),
            ]),
        )])
    }
}
