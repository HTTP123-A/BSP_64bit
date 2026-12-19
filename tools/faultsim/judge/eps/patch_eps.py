# patch_eps.py SRC_DIR: ora_fs18 -> ora_fs19 (faultsim 17.12, lane E requests)
# (1) float rule: next to the relative rule, two float words are equal when both are tiny (|x| <= ORA_ABS_EPS, default 1e-20)
#     and differ by at most that. Only normal floats, 0 and negative denormals; never positive denormals (small ints) nor bit patterns that are guest addresses.
# (2) ORA_CASE_DUMP=FILE [ORA_CASE_DUMP_RANGE=lo-hi]: after every case, the touched words: before / exe / C++, '*' where exe != C++.
#     Without a range only words that changed on a side; with a range every hot word in it. The dead stack below the entry and the function's own argument slots are left out (as compare() does).
import sys, re
d = sys.argv[1]; p = d + '/cmp.cpp'; t = open(p).read()
def rep(old, new, n=1):
    global t
    assert t.count(old) == n, (old[:60], t.count(old)); t = t.replace(old, new)
helpers = r'''
static double eps_abs() { static const double e = getenv("ORA_ABS_EPS") ? atof(getenv("ORA_ABS_EPS")) : 1e-20; return e; }   // fs19: absolute float rule
static bool addr_like(u32 b) { return (b >= 0x400000 && b < IMAGE_END) || (b >= STACK && b < STACK + STACKN) || (b >= HEAP && b < HEAP + HEAPN) || (b >= ARENA && b < ARENA + ARENAN) || (b >= 0x10000000 && b < 0x11000000); }
static bool tiny_f(u32 x) { const u32 m = x & 0x7FFFFFFFu; if (m == 0) return true; if ((m < 0x00800000u && !(x >> 31)) || m >= 0x7F800000u || addr_like(x)) return false;   /* a positive denormal is a small int; a negative one (80000001..807FFFFF) is no int anyone uses */ float f; memcpy(&f, &x, 4); return std::fabs(f) <= eps_abs(); }
static bool tiny_eq(u32 x, u32 y) { if (eps_abs() <= 0 || !tiny_f(x) || !tiny_f(y)) return false; float u, v; memcpy(&u, &x, 4); memcpy(&v, &y, 4); return std::fabs((double)u - v) <= eps_abs(); }
'''
i = t.index('static bool real_(double x)'); j = t.index('\n', i) + 1; t = t[:j] + helpers + t[j:]
rep('if (tol > 0) { float u, v; memcpy(&u, &x, 4);', 'if (tol > 0 && tiny_eq(x, y)) continue; if (tol > 0) { float u, v; memcpy(&u, &x, 4);')
rep('float f, g; memcpy(&f, &v, 4); memcpy(&g, &w, 4); if (tol > 0 && real_(f)', 'if (tol > 0 && tiny_eq(v, w)) continue; float f, g; memcpy(&f, &v, 4); memcpy(&g, &w, 4); if (tol > 0 && real_(f)')
rep('!(tol > 0 && std::fabs(x - y) <= tol * std::max(std::fabs(x), std::fabs(y)))) return fmt("result st0',
    '!(tol > 0 && std::fabs(x - y) <= tol * std::max(std::fabs(x), std::fabs(y))) && !(tol > 0 && eps_abs() > 0 && std::fabs(x) <= eps_abs() && std::fabs(y) <= eps_abs())) return fmt("result st0')
dump = r'''
static void case_dump(u32 va, u32 k, bool again) {   // fs19: ORA_CASE_DUMP=FILE [ORA_CASE_DUMP_RANGE=lo-hi]
    static FILE* f = [] { const char* n = getenv("ORA_CASE_DUMP"); return n ? fopen(n, "w") : (FILE*)nullptr; }(); if (!f) return;
    static u32 lo = 0, hi = 0xFFFFFFFFu; static bool rng = false, rd = false; if (!rd) { rd = true; if (const char* r = getenv("ORA_CASE_DUMP_RANGE")) rng = sscanf(r, "%x-%x", &lo, &hi) == 2; }
    fprintf(f, "case %u%s fn %08X\n", k, again ? " again" : "", va);
    for (size_t i = 0; i < g_hot.size(); ++i) { const u32 p = g_hot[i].va; if (p + 4096 <= lo || p > hi || (p >= STACK && p + 4096 <= g_entry)) continue;
        for (u32 o = 0; o < 4096; o += 4) { const u32 q = p + o; if (q < lo || q > hi || (q >= STACK && q < g_entry + 4 + own_args(va))) continue; const u32 b = word(0, q), x = word(1, q), y = word(2, q); if (!rng && b == x && b == y) continue; fprintf(f, "%c %08X %08X %08X %08X\n", x != y ? '*' : ' ', q, b, x, y); } }
    fflush(f);
}
'''
i = t.index('static u32 word(int which, u32 a)'); j = t.index('\n', i) + 1; t = t[:j] + dump + t[j:]
rep('std::string kind, d = compare(va, A, B, x.result, o.tol, false, kind); if (!d.empty() && s == OK && !g_flip)',
    'case_dump(va, k, g_flip); std::string kind, d = compare(va, A, B, x.result, o.tol, false, kind); if (!d.empty() && s == OK && !g_flip)')

# (3) the same float rules for words handed to callees (bytes behind an argument, memory given to it, float arguments): exact before.
rep('static std::string cmp_calls(const std::vector<Call>& a, const std::vector<Call>& b, bool virt) {',
    'static double g_ctol = 0; static bool fnear(u32 x, u32 y) { if (g_ctol <= 0) return false; if (tiny_eq(x, y)) return true; float u, v; memcpy(&u, &x, 4); memcpy(&v, &y, 4); return real_(u) && real_(v) && std::fabs((double)u - v) <= g_ctol * std::max({std::fabs((double)u), std::fabs((double)v), 1e-2}); }   // fs19\nstatic std::string cmp_calls(const std::vector<Call>& a, const std::vector<Call>& b, bool virt) {')
rep('if (x.behind[i][z] == 0xEEEEEEEEu) continue; /* stack', 'if (x.behind[i][z] == 0xEEEEEEEEu || fnear(x.behind[i][z], y.behind[i][z])) continue; /* stack')
rep('if (x.in[k] != y.in[k] && !rubbish(x.in[k], y.in[k]))', 'if (x.in[k] != y.in[k] && !rubbish(x.in[k], y.in[k]) && !fnear(x.in[k], y.in[k]))')
rep('if (!same(x.a[k] & m, y.a[k] & m, x.at[k + 1], y.at[k + 1])) return w + fmt("argument %u exe "', 'if (!same(x.a[k] & m, y.a[k] & m, x.at[k + 1], y.at[k + 1]) && !(ty == 102 /* f */ && fnear(x.a[k], y.a[k]))) return w + fmt("argument %u exe "')
rep('if (!strict) { const std::string s = cmp_calls(A.log, B.log, g_mode == DEEP);', 'if (!strict) { g_ctol = tol; const std::string s = cmp_calls(A.log, B.log, g_mode == DEEP);')
open(p, 'w').write(t); print('patched', p)
