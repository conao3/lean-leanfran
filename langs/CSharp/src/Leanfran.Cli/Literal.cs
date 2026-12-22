using System;
using System.Collections.Generic;
using System.Globalization;
using System.Text;
using System.Text.Json.Nodes;
using Microsoft.CodeAnalysis;
using Microsoft.CodeAnalysis.CSharp;
using Microsoft.CodeAnalysis.CSharp.Syntax;
using Microsoft.CodeAnalysis.Text;

namespace Leanfran.Cli;

/// <summary>One source file. Lines and columns start at 1, and a column counts code points.</summary>
internal sealed class SourceFile(string path, SourceText text, SyntaxTree tree)
{
    internal string Path { get; } = path;
    internal SourceText Text { get; } = text;
    internal SyntaxTree Tree { get; } = tree;

    // Positions mostly come in order, so a long line is not counted again for each character.
    private (int Line, int Position, int Column) last = (-1, 0, 0);

    internal (int Line, int Column) Locate(int position)
    {
        TextLine line = Text.Lines.GetLineFromPosition(position);
        var (from, column) = last.Line == line.LineNumber && last.Position <= position
            ? (last.Position, last.Column) : (line.Start, 1);
        for (int i = from; i < position; i++)
            if (!(char.IsLowSurrogate(Text[i]) && i > line.Start && char.IsHighSurrogate(Text[i - 1]))) column++;
        last = (line.LineNumber, position, column);
        return (line.LineNumber + 1, column);
    }

    internal ExitException Error(int position, string message)
    {
        var (line, column) = Locate(position);
        return new(ExitException.Content, $"{Path}:{line}:{column}: error: {message}");
    }
}

/// <summary>The value of a string literal with the source position of each of its characters.</summary>
internal sealed class Literal
{
    private readonly StringBuilder value = new();
    private readonly List<int> positions = [];

    internal string Text { get; }

    /// <summary>
    /// The entries <c>[offset, line, column]</c>, where the offset counts the UTF-8 bytes of <see cref="Text"/>. Every
    /// line has one, and so has every character that does not follow the previous one in the source.
    /// </summary>
    internal JsonArray Map { get; } = [];

    /// <exception cref="ExitException">The expression is not a literal, or has an unpaired surrogate.</exception>
    internal Literal(SourceFile file, ExpressionSyntax expression)
    {
        if (!expression.IsKind(SyntaxKind.StringLiteralExpression))
            throw file.Error(expression.SpanStart, expression is InterpolatedStringExpressionSyntax
                ? "a Lean block cannot have an interpolated string" : "a Lean block needs a string literal");
        SyntaxToken token = ((LiteralExpressionSyntax)expression).Token;
        int end = token.Span.End - 1;
        switch (token.Kind())
        {
            case SyntaxKind.MultiLineRawStringLiteralToken:
                end = ReadRawLines(file.Text, token);
                break;
            case SyntaxKind.SingleLineRawStringLiteralToken:
                int quotes = 0;
                while (token.Text[quotes] == '"') quotes++;
                end = token.Span.End - quotes;
                for (int i = token.SpanStart + quotes; i < end; i++) Add(file.Text[i], i);
                break;
            default:
                if (token.Text[0] == '@') ReadVerbatim(token);
                else ReadEscaped(token);
                break;
        }
        if (value.ToString() != token.ValueText)
            throw new InvalidOperationException($"{file.Path}: the positions of a literal differ from its value");
        Text = Finish(file, end);
    }

    private void Add(char c, int position)
    {
        value.Append(c);
        positions.Add(position);
    }

    private void ReadVerbatim(SyntaxToken token)
    {
        for (int i = 2; i < token.Text.Length - 1; i++)
        {
            Add(token.Text[i], token.SpanStart + i);
            if (token.Text[i] == '"') i++;
        }
    }

    private void ReadEscaped(SyntaxToken token)
    {
        string text = token.Text;
        for (int i = 1; i < text.Length - 1; i++)
        {
            int start = token.SpanStart + i;
            if (text[i] != '\\')
            {
                Add(text[i], start);
                continue;
            }
            char escape = text[++i];
            int digits = escape switch { 'u' => 4, 'U' => 8, 'x' => 4, _ => 0 };
            if (digits == 0)
            {
                int simple = "0abfnrtve".IndexOf(escape);
                Add(simple < 0 ? escape : "\0\a\b\f\n\r\t\v\x1b"[simple], start);
                continue;
            }
            int code = 0;
            for (; digits > 0 && char.IsAsciiHexDigit(text[i + 1]); digits--)
                code = code * 16 + int.Parse(text.AsSpan(++i, 1), NumberStyles.HexNumber, CultureInfo.InvariantCulture);
            foreach (char c in code > 0xFFFF ? char.ConvertFromUtf32(code) : ((char)code).ToString()) Add(c, start);
        }
    }

    /// <summary>The last line has the closing quotes, and its white space is not a part of the other lines.</summary>
    private int ReadRawLines(SourceText text, SyntaxToken token)
    {
        int first = text.Lines.GetLineFromPosition(token.SpanStart).LineNumber + 1;
        TextLine closing = text.Lines.GetLineFromPosition(token.Span.End);
        int end = closing.Start;
        while (text[end] != '"') end++;
        string indent = text.ToString(TextSpan.FromBounds(closing.Start, end));
        for (int n = first; n < closing.LineNumber; n++)
        {
            TextLine line = text.Lines[n];
            // Only a line of white space can lack the indentation.
            int start = line.ToString().StartsWith(indent, StringComparison.Ordinal) ? line.Start + indent.Length : line.End;
            int stop = n + 1 == closing.LineNumber ? line.End : line.EndIncludingLineBreak;
            for (int i = start; i < stop; i++) Add(text[i], i);
        }
        return end;
    }

    private string Finish(SourceFile file, int end)
    {
        string text = value.ToString();
        StringBuilder normalized = new();
        int offset = 0;
        (int, int) next = default;
        void Entry((int Line, int Column) at) => Map.Add(new JsonArray(offset, at.Line, at.Column));
        for (int i = 0; i < text.Length;)
        {
            if (!Rune.TryGetRuneAt(text, i, out Rune rune))
                throw file.Error(positions[i], "a Lean block cannot have an unpaired surrogate");
            // BlockHash.Normalize
            if (rune.Value == '\r' && i + 1 < text.Length && text[i + 1] == '\n') rune = new Rune('\n');
            var at = file.Locate(positions[i]);
            if (at != next) Entry(at);
            next = rune.Value == '\n' ? default : (at.Line, at.Column + 1);
            i += rune.Value == '\n' && text[i] == '\r' ? 2 : rune.Utf16SequenceLength;
            offset += rune.Utf8SequenceLength;
            normalized.Append(rune.ToString());
        }
        Entry(file.Locate(end));
        return normalized.ToString();
    }
}
