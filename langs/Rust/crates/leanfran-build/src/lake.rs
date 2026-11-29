//! The messages of `lake build`.

use crate::syntax::normalize_path;
use std::path::Path;

/// A message of `lake build`: `<severity>: <file>:<line>:<column>: <text>`, or
/// `<severity>: <text>`.
#[derive(Debug, Clone, PartialEq)]
pub struct Message {
    pub severity: &'static str,
    /// The Lean file, relative to the package.
    pub file: Option<String>,
    /// The line and the column.
    pub at: Option<(usize, usize)>,
    /// The text and its further lines.
    pub text: String,
}

impl Message {
    /// `<dir>/<file>:<line>:<column>: <severity>: <text>`, or `<severity>: <text>` without a
    /// position.
    pub fn render(&self, dir: &str) -> String {
        match (&self.file, self.at) {
            (Some(file), Some((line, column))) => {
                let file = if Path::new(file).is_absolute() {
                    file.clone()
                } else {
                    format!("{dir}/{file}")
                };
                format!("{file}:{line}:{column}: {}: {}", self.severity, self.text)
            }
            _ => format!("{}: {}", self.severity, self.text),
        }
    }
}

fn relative(file: &str, package: &Path) -> String {
    let canonical = package.canonicalize();
    let path = Path::new(file);
    let path = canonical
        .ok()
        .and_then(|c| path.strip_prefix(c).ok())
        .or_else(|| path.strip_prefix(package).ok())
        .unwrap_or(path);
    let mut out = normalize_path(path);
    while let Some(rest) = out.strip_prefix("./") {
        out = rest.to_string();
    }
    out
}

fn message(severity: &'static str, rest: &str, package: &Path) -> Message {
    let unplaced = Message {
        severity,
        file: None,
        at: None,
        text: rest.trim().to_string(),
    };
    let Some(end) = rest.find(".lean:") else {
        return unplaced;
    };
    let (file, after) = rest.split_at(end + ".lean".len());
    if file.contains(char::is_whitespace) && !Path::new(file).is_absolute() {
        return unplaced;
    }
    let file = Some(relative(file, package));
    let mut parts = after[1..].splitn(3, ':');
    let number = |p: Option<&str>| p.and_then(|p| p.parse::<usize>().ok());
    match (number(parts.next()), number(parts.next()), parts.next()) {
        (Some(line), Some(column), Some(text)) => Message {
            file,
            at: Some((line, column)),
            text: text.trim().to_string(),
            ..unplaced
        },
        _ => Message { file, ..unplaced },
    }
}

/// The messages in `log`, the output of `lake build` in the directory `package`.
pub fn messages(log: &str, package: &Path) -> Vec<Message> {
    let mut out: Vec<Message> = Vec::new();
    let mut open = false;
    for line in log.lines() {
        let severity = ["error", "warning", "info"]
            .into_iter()
            .find_map(|s| Some((s, line.strip_prefix(s)?.strip_prefix(": ")?)));
        if let Some((severity, rest)) = severity {
            out.push(message(severity, rest, package));
            open = true;
            continue;
        }
        let ends = ["✖", "✔", "⚠", "ℹ", "trace:", "Some required", "- "]
            .iter()
            .any(|p| line.trim_start().starts_with(p));
        if ends {
            open = false;
        } else if open {
            if let Some(m) = out.last_mut() {
                m.text.push('\n');
                m.text.push_str(line);
            }
        }
    }
    for m in &mut out {
        m.text.truncate(m.text.trim_end().len());
    }
    out
}

/// The errors in `log` as diagnostics with the files of the package below `dir`, or `log`
/// without any.
pub fn errors(log: &str, package: &Path, dir: &str) -> String {
    let all: Vec<Message> = messages(log, package)
        .into_iter()
        .filter(|m| m.severity == "error")
        .collect();
    let placed: Vec<String> = all
        .iter()
        .filter(|m| m.at.is_some())
        .map(|m| m.render(dir))
        .collect();
    if !placed.is_empty() {
        return placed.join("\n");
    }
    if all.is_empty() {
        return log.to_string();
    }
    all.iter()
        .map(|m| m.render(dir))
        .collect::<Vec<_>>()
        .join("\n")
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn errors_are_diagnostics() {
        let log = "✖ [3/4] Building Proofs.Add (120ms)\n\
                   trace: .> lean Proofs/Add.lean\n\
                   warning: Proofs/Add.lean:1:0: unused\n\
                   error: ./Proofs/Add.lean:3:2: unsolved goals\n\
                   case a\n\
                   ⊢ False\n\
                   error: /p/lean/Proofs/Add.lean:9:4: Type mismatch: a\n\
                   error: Lean exited with code 1\n\
                   Some required targets logged failures:\n\
                   - Proofs.Add\n\
                   error: build failed\n";
        assert_eq!(
            errors(log, Path::new("/p/lean"), "lean"),
            "lean/Proofs/Add.lean:3:2: error: unsolved goals\ncase a\n⊢ False\n\
             lean/Proofs/Add.lean:9:4: error: Type mismatch: a"
        );
        let all = messages(log, Path::new("/p/lean"));
        assert_eq!(all[0].severity, "warning");
        assert_eq!(all[1].file.as_deref(), Some("Proofs/Add.lean"));
        assert_eq!(all[2].at, Some((9, 4)));
        assert_eq!(all[3].file, None);
    }

    #[test]
    fn errors_without_positions() {
        let log = "error: /p/lean/Proofs/Add.lean: bad import 'Missing'\nerror: build failed\n";
        let all = messages(log, Path::new("/p/lean"));
        assert_eq!(all[0].file.as_deref(), Some("Proofs/Add.lean"));
        assert_eq!(all[0].at, None);
        assert_eq!(
            errors(log, Path::new("/p/lean"), "lean"),
            "error: /p/lean/Proofs/Add.lean: bad import 'Missing'\nerror: build failed"
        );
        assert_eq!(
            errors("no lake\n", Path::new("/p/lean"), "lean"),
            "no lake\n"
        );
    }
}
