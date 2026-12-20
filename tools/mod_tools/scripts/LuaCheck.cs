using System;
using System.Collections.Generic;
using System.Text;

// Minimal Lua 5.1 syntax checker: tokenizer + recursive-descent parser (no evaluation).
public class LuaSyntaxError : Exception { public int Line; public LuaSyntaxError(string m, int l) : base("line " + l + ": " + m) { Line = l; } }

public class LuaCheck {
    enum T { Name, Number, String, Op, Eof }
    struct Tok { public T Type; public string V; public int Line; }
    List<Tok> toks = new List<Tok>(); int p = 0;
    static readonly HashSet<string> Kw = new HashSet<string> { "and","break","do","else","elseif","end","false","for","function","if","in","local","nil","not","or","repeat","return","then","true","until","while" };

    public static string Check(string src) {
        try { var c = new LuaCheck(); c.Lex(src); c.Chunk(); if (c.Cur.Type != T.Eof) throw new LuaSyntaxError("'<eof>' expected near '" + c.Cur.V + "'", c.Cur.Line); return null; }
        catch (LuaSyntaxError e) { return e.Message; }
    }

    // ---------------- lexer
    void Lex(string s) {
        int i = 0, n = s.Length, line = 1;
        while (i < n) {
            char c = s[i];
            if (c == '\n') { line++; i++; continue; }
            if (char.IsWhiteSpace(c)) { i++; continue; }
            if (c == '-' && i + 1 < n && s[i + 1] == '-') {
                i += 2;
                int lvl = LongOpen(s, i);
                if (lvl >= 0) { i = LongSkip(s, i, lvl, ref line); continue; }
                while (i < n && s[i] != '\n') i++;
                continue;
            }
            if (c == '[') { int lvl = LongOpen(s, i); if (lvl >= 0) { int l0 = line; i = LongSkip(s, i, lvl, ref line); Add(T.String, "<long>", l0); continue; } }
            if (c == '"' || c == '\'') {
                int l0 = line; char q = c; i++;
                while (true) {
                    if (i >= n) throw new LuaSyntaxError("unfinished string", l0);
                    char d = s[i];
                    if (d == '\n') throw new LuaSyntaxError("unfinished string", l0);
                    if (d == '\\') { if (i + 1 < n && s[i + 1] == '\n') line++; i += 2; continue; }
                    if (d == q) { i++; break; }
                    i++;
                }
                Add(T.String, "<str>", l0); continue;
            }
            if (char.IsDigit(c) || (c == '.' && i + 1 < n && char.IsDigit(s[i + 1]))) {
                int st = i;
                if (c == '0' && i + 1 < n && (s[i + 1] == 'x' || s[i + 1] == 'X')) { i += 2; while (i < n && Uri.IsHexDigit(s[i])) i++; }
                else {
                    while (i < n && (char.IsDigit(s[i]) || s[i] == '.')) i++;
                    if (i < n && (s[i] == 'e' || s[i] == 'E')) { i++; if (i < n && (s[i] == '+' || s[i] == '-')) i++; while (i < n && char.IsDigit(s[i])) i++; }
                }
                if (i < n && (char.IsLetter(s[i]) || s[i] == '_')) throw new LuaSyntaxError("malformed number near '" + s.Substring(st, i - st + 1) + "'", line);
                string num = s.Substring(st, i - st);
                if (num.IndexOf('.') != num.LastIndexOf('.')) throw new LuaSyntaxError("malformed number near '" + num + "'", line);
                Add(T.Number, num, line); continue;
            }
            if (char.IsLetter(c) || c == '_') {
                int st = i; while (i < n && (char.IsLetterOrDigit(s[i]) || s[i] == '_')) i++;
                string w = s.Substring(st, i - st);
                Add(Kw.Contains(w) ? T.Op : T.Name, w, line); continue;
            }
            string[] ops = { "...", "..", "==", "~=", "<=", ">=", "+", "-", "*", "/", "%", "^", "#", "<", ">", "=", "(", ")", "{", "}", "[", "]", ";", ":", ",", "." };
            bool ok = false;
            foreach (var o in ops) if (string.CompareOrdinal(s, i, o, 0, o.Length) == 0) { Add(T.Op, o, line); i += o.Length; ok = true; break; }
            if (!ok) throw new LuaSyntaxError("unexpected symbol '" + c + "' (0x" + ((int)c).ToString("X2") + ")", line);
        }
        Add(T.Eof, "<eof>", line);
    }
    static int LongOpen(string s, int i) { if (i >= s.Length || s[i] != '[') return -1; int j = i + 1, lvl = 0; while (j < s.Length && s[j] == '=') { lvl++; j++; } return (j < s.Length && s[j] == '[') ? lvl : -1; }
    // Lua 5.1 with LUA_COMPAT_LSTR == 2: nested [[ ]] (level 0) are counted
    static int LongSkip(string s, int i, int lvl, ref int line) {
        string close = "]" + new string('=', lvl) + "]"; int k = i + lvl + 2, depth = 0, l0 = line;
        while (k < s.Length) {
            if (s[k] == '\n') line++;
            if (lvl == 0 && s[k] == '[' && k + 1 < s.Length && s[k + 1] == '[') { depth++; k += 2; continue; }
            if (string.CompareOrdinal(s, k, close, 0, close.Length) == 0) {
                if (lvl == 0 && depth > 0) { depth--; k += 2; continue; }
                return k + close.Length;
            }
            k++;
        }
        throw new LuaSyntaxError("unfinished long string/comment", l0);
    }
    void Add(T t, string v, int l) { toks.Add(new Tok { Type = t, V = v, Line = l }); }

    // ---------------- parser
    Tok Cur { get { return toks[p]; } }
    bool Is(string op) { return Cur.Type == T.Op && Cur.V == op; }
    bool Accept(string op) { if (Is(op)) { p++; return true; } return false; }
    void Expect(string op) { if (!Accept(op)) throw new LuaSyntaxError("'" + op + "' expected near '" + Cur.V + "'", Cur.Line); }
    void ExpectName() { if (Cur.Type != T.Name) throw new LuaSyntaxError("<name> expected near '" + Cur.V + "'", Cur.Line); p++; }
    bool BlockEnd() { return Cur.Type == T.Eof || Is("end") || Is("else") || Is("elseif") || Is("until"); }

    void Chunk() { while (!BlockEnd()) { if (Is("return") || Is("break")) { Last(); break; } Statement(); Accept(";"); } }
    void Last() { if (Accept("break")) { Accept(";"); return; } Expect("return"); if (!BlockEnd() && !Is(";")) ExpList(); Accept(";"); }
    void Block() { Chunk(); }
    void Statement() {
        int line = Cur.Line;
        if (Accept("do")) { Block(); Expect("end"); return; }
        if (Accept("while")) { Exp(); Expect("do"); Block(); Expect("end"); return; }
        if (Accept("repeat")) { Block(); Expect("until"); Exp(); return; }
        if (Accept("if")) { Exp(); Expect("then"); Block(); while (Accept("elseif")) { Exp(); Expect("then"); Block(); } if (Accept("else")) Block(); Expect("end"); return; }
        if (Accept("for")) {
            ExpectName();
            if (Accept("=")) { Exp(); Expect(","); Exp(); if (Accept(",")) Exp(); }
            else { while (Accept(",")) ExpectName(); Expect("in"); ExpList(); }
            Expect("do"); Block(); Expect("end"); return;
        }
        if (Accept("function")) { ExpectName(); while (Accept(".")) ExpectName(); if (Accept(":")) ExpectName(); FuncBody(); return; }
        if (Accept("local")) {
            if (Accept("function")) { ExpectName(); FuncBody(); return; }
            ExpectName(); while (Accept(",")) ExpectName(); if (Accept("=")) ExpList(); return;
        }
        // exprstat: assignment or call
        bool isCall;
        SuffixedExp(out isCall);
        if (Is("=") || Is(",")) { while (Accept(",")) { bool c2; SuffixedExp(out c2); if (c2) throw new LuaSyntaxError("syntax error (cannot assign to call)", line); } Expect("="); ExpList(); return; }
        if (!isCall) throw new LuaSyntaxError("syntax error near '" + Cur.V + "'", Cur.Line);
    }
    void FuncBody() { Expect("("); if (!Is(")")) { do { if (Accept("...")) break; ExpectName(); } while (Accept(",")); } Expect(")"); Block(); Expect("end"); }
    void ExpList() { Exp(); while (Accept(",")) Exp(); }
    void PrimaryExp() {
        if (Cur.Type == T.Name) { p++; return; }
        if (Accept("(")) { Exp(); Expect(")"); return; }
        throw new LuaSyntaxError("unexpected symbol near '" + Cur.V + "'", Cur.Line);
    }
    void SuffixedExp(out bool isCall) {
        PrimaryExp(); isCall = false;
        while (true) {
            if (Accept(".")) { ExpectName(); isCall = false; }
            else if (Accept("[")) { Exp(); Expect("]"); isCall = false; }
            else if (Accept(":")) { ExpectName(); Args(); isCall = true; }
            else if (Is("(") || Is("{") || Cur.Type == T.String) { Args(); isCall = true; }
            else return;
        }
    }
    void Args() {
        if (Cur.Type == T.String) { p++; return; }
        if (Is("{")) { Table(); return; }
        Expect("("); if (!Is(")")) ExpList(); Expect(")");
    }
    void Table() {
        Expect("{");
        while (!Is("}")) {
            if (Accept("[")) { Exp(); Expect("]"); Expect("="); Exp(); }
            else if (Cur.Type == T.Name && toks[p + 1].Type == T.Op && toks[p + 1].V == "=") { p += 2; Exp(); }
            else Exp();
            if (!Accept(",") && !Accept(";")) break;
        }
        Expect("}");
    }
    static readonly Dictionary<string, int[]> Bin = new Dictionary<string, int[]> {
        {"or",new[]{1,1}},{"and",new[]{2,2}},{"<",new[]{3,3}},{">",new[]{3,3}},{"<=",new[]{3,3}},{">=",new[]{3,3}},{"~=",new[]{3,3}},{"==",new[]{3,3}},
        {"..",new[]{5,4}},{"+",new[]{6,6}},{"-",new[]{6,6}},{"*",new[]{7,7}},{"/",new[]{7,7}},{"%",new[]{7,7}},{"^",new[]{10,9}} };
    void Exp() { SubExp(0); }
    void SubExp(int limit) {
        if (Is("not") || Is("-") || Is("#")) { p++; SubExp(8); }
        else SimpleExp();
        while (Cur.Type == T.Op && Bin.ContainsKey(Cur.V) && Bin[Cur.V][0] > limit) { int r = Bin[Cur.V][1]; p++; SubExp(r); }
    }
    void SimpleExp() {
        if (Cur.Type == T.Number || Cur.Type == T.String) { p++; return; }
        if (Accept("nil") || Accept("true") || Accept("false") || Accept("...")) return;
        if (Is("{")) { Table(); return; }
        if (Accept("function")) { FuncBody(); return; }
        bool c; SuffixedExp(out c);
    }
}
