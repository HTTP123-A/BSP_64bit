# patch_callmatch.py SRC_DIR (JUDGE1219 20.12, o4fs42 = o4fs40 + this): three places where the judge treated the same made-up call differently on the two sides.
# (1) ST0 OF A CALL TO NO-CODE: a virtual call of our C++ has no known call site, so "does the callee leave a value in st0, how much does it pop" is taken from the same call
#     of the exe, found by counting the calls to t >= T1. A vtable word that is a small number (0, 8 ...: t < T0) was not counted, so the exe's made-up callee returned a float
#     and the C++'s none: 'x87 stack: the exe leaves 0 values, C++ 7' (7B9080, 9E6A90) or NaN / another float. Now every answered target counts, below T0 as well.
# (2) TEXT ARGUMENTS OF WINDOWS: CreateFileA(path) with the path in a stack buffer (exe, sprintf) or in a std::string (C++) was compared by pointer. For the functions below the
#     TEXT is the argument: the text is read at the call on both sides and compared - equal text = equal, another text = a difference also when both are locals (stricter).
# (3) OWN POPS of three forwarders ending in jmp [vtable + n]: recipes.txt had a guess. Proof = `ret N` of the real targets of that slot in the class tables:
#     71D550 slot +18 = 71EDA0 (tables CFD99C+A4, D0BD98+10): ret, 0 bytes (recipe 4); A18570 slot +24 = A1E210 / A1F310 (11 planner tables): ret 4 (recipe ?);
#     AB6A70 slot +80 = AB7200 (table D5C6C8): ret 4 (recipe ?).
# (4) OUT VECTORS NOBODY WROTE: `callVirtual(target, +34, {&room})` with room never set: the exe's room holds whatever older calls left on its stack, ours FEFEFEFE
#     (-ftrivial-auto-var-init=pattern) : 'behind argument 1, +0: exe 443E0722, C++ FEFEFEFE' (87FEC0 9D1360 ...). The rule for 0 / EEEEEEEE there (counted as stale, not a
#     difference) now knows the third pattern of a place our C++ never wrote.
# ORA_CALLMATCH=0 gives the o4fs40 behaviour back (the plant).
import sys
d = sys.argv[1]; p = d + '/cmp.cpp'; t = open(p).read()
def sub(a, b, what):
    global t
    assert t.count(a) == 1, 'cmp.cpp: ' + what + ' anchor %d' % t.count(a); t = t.replace(a, b)
sub('struct Call { u32 t,', '''static bool callmatch_() { static const bool on = !getenv("ORA_CALLMATCH") || atoi(getenv("ORA_CALLMATCH")) != 0; return on; }   /* JUDGE1219 patch_callmatch.py */
static u32 text_args_(u32 t) {   /* bit k = argument k + 1 is a text that Windows reads */
    if (t < STUB || t >= STUB + 0x10000) return 0; const std::string& n = stub_name(t);
    if (n == "MoveFileA" || n == "CopyFileA") return 3;
    return n == "CreateFileA" || n == "CreateDirectoryA" || n == "DeleteFileA" || n == "RemoveDirectoryA" || n == "FindFirstFileA" || n == "GetFileAttributesA" || n == "SetFileAttributesA" ? 1 : 0; }
static u64 text_sum_(u32 a) { if (a < 0x10000) return 1; u64 h = 14695981039346656037ull; for (u32 i = 0; i < 4096; ++i) { if (!readable(a + i)) return 2; const u8 x = m8(a + i); if (!x) return h | 4; h = (h ^ x) * 1099511628211ull; } return 3; }
struct Call { u64 txt[2]; u32 t,''', 'struct Call')
sub('for (auto& x : g_log) k += x.t >= T1; for (; i < g_ref->size(); ++i) if ((*g_ref)[i].t >= T1 && !k--) break;',
    'const auto made = [](u32 q) { return q >= T1 || (q < T0 && callmatch_()); }; for (auto& x : g_log) k += made(x.t); for (; i < g_ref->size(); ++i) if (made((*g_ref)[i].t) && !k--) break;', 'call matching')
sub('k.at[i + 1] = peek(k.a[i]); }\n', 'k.at[i + 1] = peek(k.a[i]); }\n    if (const u32 w = callmatch_() ? text_args_(t) : 0) for (u32 i = 0; i < 2 && i < k.n; ++i) if (w >> i & 1) k.txt[i] = text_sum_(k.a[i]);\n', 'note args')
sub("char ty = v ? 'i' : 0;", "if (k < 2 && x.txt[k] && y.txt[k]) { if (x.txt[k] != y.txt[k]) return w + fmt(\"argument %u: another text: exe \", k + 1) + val(x.a[k]) + \", C++ \" + val(y.a[k]); continue; } char ty = v ? 'i' : 0;", 'argument compare')
sub('for (u32 i = 0; i <= k.n; ++i) { const u32 v = i ? k.a[i - 1] : k.ecx; k.words[i] = 0;', 'for (u32 i = 0; i <= k.n; ++i) { const u32 v = i ? k.a[i - 1] : k.ecx; k.words[i] = 0; if (i && i < 3 && k.txt[i - 1]) continue;', 'words behind')
sub('if (!y.behind[i][z] || y.behind[i][z] == 0xEEEEEEEEu)', 'if (!y.behind[i][z] || y.behind[i][z] == 0xEEEEEEEEu || (y.behind[i][z] == 0xFEFEFEFEu && callmatch_()))', 'stale words')
open(p, 'w').write(t)
p = d + '/world.cpp'; t = open(p).read()
sub('r.pops = atoi(t[1].c_str());', 'r.pops = atoi(t[1].c_str()); if (!getenv("ORA_CALLMATCH") || atoi(getenv("ORA_CALLMATCH")) != 0) { if (va == 0x71D550) r.pops = 0; if (va == 0xA18570 || va == 0xAB6A70) r.pops = 4; }', 'own pops')
open(p, 'w').write(t); print('patched callmatch', d)
