using System;
using System.Collections.Generic;
using System.Text;
using System.Text.RegularExpressions;

public class VCEntry {
    public int Id;
    public int Start;      // offset of entry key (in original text)
    public int BodyStart;  // offset of '{'
    public int BodyEnd;    // offset of matching '}'
    public string HeaderComment = "";
    public Dictionary<string,string> Fields = new Dictionary<string,string>();
    public string Body(string text) { return text.Substring(BodyStart, BodyEnd - BodyStart + 1); }
}

public static class LuaVC {
    // Replace comments with spaces, keep offsets and newlines.
    public static string StripComments(string s) {
        var sb = new StringBuilder(s);
        int i = 0, n = s.Length;
        while (i < n) {
            char c = s[i];
            if (c == '"' || c == '\'') {
                char q = c; i++;
                while (i < n && s[i] != q) { if (s[i] == '\\') i++; i++; }
                i++; continue;
            }
            if (c == '[' && i + 1 < n && (s[i+1] == '[' || s[i+1] == '=')) {
                // long string [[...]] or [=[...]=]
                int j = i + 1, eq = 0;
                while (j < n && s[j] == '=') { eq++; j++; }
                if (j < n && s[j] == '[') {
                    string close = "]" + new string('=', eq) + "]";
                    int e = s.IndexOf(close, j + 1);
                    i = (e < 0) ? n : e + close.Length; continue;
                }
            }
            if (c == '-' && i + 1 < n && s[i+1] == '-') {
                int st = i; i += 2;
                if (i < n && s[i] == '[') {
                    int j = i + 1, eq = 0;
                    while (j < n && s[j] == '=') { eq++; j++; }
                    if (j < n && s[j] == '[') {
                        string close = "]" + new string('=', eq) + "]";
                        int e = s.IndexOf(close, j + 1);
                        int end = (e < 0) ? n : e + close.Length;
                        for (int k = st; k < end; k++) if (sb[k] != '\n' && sb[k] != '\r') sb[k] = ' ';
                        i = end; continue;
                    }
                }
                while (i < n && s[i] != '\n') i++;
                for (int k = st; k < i; k++) if (sb[k] != '\r') sb[k] = ' ';
                continue;
            }
            i++;
        }
        return sb.ToString();
    }

    static int MatchBrace(string s, int open) {
        int depth = 0, n = s.Length;
        for (int i = open; i < n; i++) {
            char c = s[i];
            if (c == '"' || c == '\'') { char q = c; i++; while (i < n && s[i] != q) { if (s[i]=='\\') i++; i++; } continue; }
            if (c == '{') depth++;
            else if (c == '}') { depth--; if (depth == 0) return i; }
        }
        return -1;
    }

    static readonly Regex FieldRx = new Regex("\\[\"(\\w+)\"\\]\\s*=\\s*", RegexOptions.Compiled);

    static void FillFields(string clean, VCEntry e) {
        // direct children only
        int depth = 0; int i = e.BodyStart; int end = e.BodyEnd;
        while (i <= end) {
            char c = clean[i];
            if (c == '"') { i++; while (i <= end && clean[i] != '"') { if (clean[i]=='\\') i++; i++; } i++; continue; }
            if (c == '{') { depth++; i++; continue; }
            if (c == '}') { depth--; i++; continue; }
            if (depth == 1 && c == '[') {
                var m = FieldRx.Match(clean, i);
                if (m.Success && m.Index == i) {
                    int v = m.Index + m.Length;
                    string key = m.Groups[1].Value;
                    if (clean[v] == '{') { e.Fields[key] = "{table}"; i = v; continue; }
                    int ve = v;
                    if (clean[v] == '"') { ve = v + 1; while (ve <= end && clean[ve] != '"') { if (clean[ve]=='\\') ve++; ve++; } ve++; }
                    else { while (ve <= end && clean[ve] != ',' && clean[ve] != '\n' && clean[ve] != '}') ve++; }
                    e.Fields[key] = clean.Substring(v, ve - v).Trim().Trim('"');
                    i = ve; continue;
                }
            }
            i++;
        }
    }

    public static List<VCEntry> Parse(string text, string tableName) {
        string clean = StripComments(text);
        var list = new List<VCEntry>();
        // Format A: Table[ID] = { ... } at top level
        var rxA = new Regex("(?m)^\\s*" + Regex.Escape(tableName) + "\\[(\\d+)\\]\\s*=\\s*");
        foreach (Match m in rxA.Matches(clean)) {
            int b = clean.IndexOf('{', m.Index + m.Length);
            if (b < 0) continue;
            int e = MatchBrace(clean, b); if (e < 0) continue;
            var en = new VCEntry { Id = int.Parse(m.Groups[1].Value), Start = m.Index, BodyStart = b, BodyEnd = e };
            int nl = text.IndexOf('\n', m.Index);
            string line = text.Substring(m.Index, (nl < 0 ? text.Length : nl) - m.Index);
            int cc = line.IndexOf("--"); if (cc >= 0) en.HeaderComment = line.Substring(cc + 2).Trim();
            FillFields(clean, en); list.Add(en);
        }
        // Format B: Table = { [ID] = {...}, ... }
        var rxB = new Regex("(?m)^\\s*" + Regex.Escape(tableName) + "\\s*=\\s*\\{");
        foreach (Match m in rxB.Matches(clean)) {
            int b = m.Index + m.Length - 1;
            int e = MatchBrace(clean, b); if (e < 0) continue;
            int depth = 0;
            for (int i = b; i <= e; i++) {
                char c = clean[i];
                if (c == '"') { i++; while (i <= e && clean[i] != '"') { if (clean[i]=='\\') i++; i++; } continue; }
                if (c == '{') { depth++; continue; }
                if (c == '}') { depth--; continue; }
                if (depth == 1 && c == '[') {
                    var km = Regex.Match(clean.Substring(i, Math.Min(40, e - i)), "^\\[(\\d+)\\]\\s*=\\s*\\{");
                    if (km.Success) {
                        int bb = i + km.Length - 1; int ee = MatchBrace(clean, bb);
                        var en = new VCEntry { Id = int.Parse(km.Groups[1].Value), Start = i, BodyStart = bb, BodyEnd = ee };
                        FillFields(clean, en); list.Add(en);
                        i = ee; continue;
                    }
                }
            }
        }
        return list;
    }
}
