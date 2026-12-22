using System;
using System.Collections.Generic;
using System.Security.Cryptography;
using System.Text;

namespace Leanfran;

/// <summary>The hash of a Lean block. The runtime and <c>Leanfran.Cli</c> both compile this file.</summary>
internal static class BlockHash
{
    /// <summary>A checkout with CRLF has the block of one with LF.</summary>
    internal static string Normalize(string source) => source.Replace("\r\n", "\n");

    /// <param name="space">The namespace of the call, which is that of the generated class.</param>
    internal static string Of(string space, string name, IEnumerable<string> uses, string source)
    {
        StringBuilder text = new();
        foreach (string part in (IEnumerable<string>)[space, name, .. uses, Normalize(source)])
            text.Append(Encoding.UTF8.GetByteCount(part)).Append(':').Append(part);
        return Convert.ToHexStringLower(SHA256.HashData(Encoding.UTF8.GetBytes(text.ToString())));
    }
}
