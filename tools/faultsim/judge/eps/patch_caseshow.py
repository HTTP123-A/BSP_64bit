# patch_caseshow.py SRC_DIR (after patch_twin.py: o4fs41), s2a_s1 20.12: ON-DEMAND CASE SHOW. The judge's verdict names only the first different word ('case 17, 24 bit:
# memory this+1C ...'); the workers of 19.12 could not prove a C++ fix of 9 INIT rows (781740 7DA710 7F9290 7F9340 910480 929B80 A2B8F0 A2B950 7C18B0) because the made-up
# inputs of that case were nowhere. ORA_CASE_SHOW=VA[:K] (hex row, decimal case; no K = every compared case, at most 20) prints for that case of that row:
#   the registers and stack arguments it starts with; every made-up object (kind, address, size) and, of this / arguments / edx / globals' objects, the start word at every
#   offset the function or its near callees use (ORA_CASE_SHOW_ALL=1: every word up to +3FC); each callee answer per side (made-up answers and eax after real calls);
#   both call logs; how each side ended; EVERY word either side wrote (before / exe / C++, '*' where they differ, where() names it); the case's verdict text.
# Output: stderr, or the file ORA_CASE_SHOW_OUT. Run: judge test VA --n 40 (or --case K) with ORA_CASE_SHOW=VA:K. Checked by judge/case_show_check.py (sections, planted).
import sys
d = sys.argv[1]
p = d + '/cmp.cpp'; t = open(p).read()
def rep(a, b, what):
    global t
    assert t.count(a) == 1, 'cmp.cpp: anchor for ' + what
    t = t.replace(a, b)
rep('static std::vector<std::array<u32, 3>> g_ans_log, g_ans_prev;', 'static bool g_show_on = false; static u32 g_show_k = ~0u, g_shown = 0; static int g_show_side = 0; static std::vector<std::array<u32, 4>> g_show_ret;   /* patch_caseshow: side, callee, eax, 1 = made-up answer */\nstatic std::vector<std::array<u32, 3>> g_ans_log, g_ans_prev;', 'declarations')
rep("    c.eax = e; if (q.kept.find('c') == std::string::npos) c.ecx = 0xC1C1C1C1;", "    if (g_show_on && g_show_side && g_show_ret.size() < 400) g_show_ret.push_back({(u32)g_show_side, t, e, 1u});   /* patch_caseshow */\n    c.eax = e; if (q.kept.find('c') == std::string::npos) c.ecx = 0xC1C1C1C1;", 'answer')
rep('    go(c, t, fn);\n}', '    go(c, t, fn); if (g_show_on && g_show_side && g_depth == 0 && g_show_ret.size() < 400) g_show_ret.push_back({(u32)g_show_side, t, c.eax, 0u});   /* patch_caseshow: eax after a real call */\n}', 'hooked end')
rep('ori::fsg::side = 1; fs_giant_ask = false;', 'g_show_side = 1; if (g_show_on) g_show_ret.clear(); ori::fsg::side = 1; fs_giant_ask = false;', 'exe side')
rep('ori::fsg::side = 2; fs_stack_fill(k);', 'g_show_side = 2; ori::fsg::side = 2; fs_stack_fill(k);', 'C++ side')
# only the case's own two runs: the reruns of the comparison (fill_dep, poison) answer again and must not be listed
rep('fs_rep_check(va, k, 1); } ori::fsg::side = 0;', 'fs_rep_check(va, k, 1); } g_show_side = 0; ori::fsg::side = 0;', 'exe side end')
rep('const int s2 = run(body, b, BUDGET * 4); ori::fsg::side = 0; g_note_blocks = false; g_cpp = g_now;', 'const int s2 = run(body, b, BUDGET * 4); g_show_side = 0; ori::fsg::side = 0; g_note_blocks = false; g_cpp = g_now;', 'C++ side end')
SHOW = r'''static void case_show_(u32 va, u32 k, const End& A, const End& B, int s, int s2, const std::string& d) {   /* patch_caseshow: ORA_CASE_SHOW=VA[:K] */
    g_show_side = 0; if (!g_show_on || (g_show_k != ~0u && k != g_show_k) || g_shown >= 20) return; ++g_shown;
    static FILE* f = [] { const char* n = getenv("ORA_CASE_SHOW_OUT"); FILE* x = n ? fopen(n, "w") : nullptr; return x ? x : stderr; }(); static const bool all = getenv("ORA_CASE_SHOW_ALL") != nullptr;
    const Recipe& q = rec(va); fprintf(f, "=== case show fn %08X %s case %u%s, %d bit\n", va, nm(va).c_str(), k, g_flip ? " (second run)" : "", k & 1 ? 53 : 24);
    fprintf(f, "in    ecx %s  edx %s  esp %08X\n", val(g_c0.ecx).c_str(), val(g_c0.edx).c_str(), g_c0.esp);
    const int na = std::min(14, std::max(q.pops > 0 ? q.pops / 4 : 0, q.nargs)); for (int z = 1; z <= na; ++z) fprintf(f, "in    arg %d = %s\n", z, val(word(0, g_entry + 4 * z)).c_str());
    std::set<u32> offs; for (auto& x : q.own) offs.insert(x.first & ~3u); for (auto& x : dict(va).offs) offs.insert(x.first & ~3u); for (auto& a_ : q.args) for (auto& x : a_.second) offs.insert(x.first & ~3u);
    for (auto& o : g_obj) { static const char* K[] = {"pool", "this", "argument", "global's object", "caller local", "edx object", "setup", "container"}; fprintf(f, "obj   %-15s %08X size %X key %X\n", o.kind >= 0 && o.kind < 8 ? K[o.kind] : "?", o.va, o.size, o.key);
        if (o.kind == 0 || o.kind == 7) continue; if (all) { for (u32 z = 0; z < std::min(o.size, 0x400u); z += 4) fprintf(f, "in      +%-4X %s\n", z, val(word(0, o.va + z)).c_str()); } else for (u32 z : offs) if (z + 4 <= o.size) fprintf(f, "in      +%-4X %s\n", z, val(word(0, o.va + z)).c_str()); }
    for (auto& r : g_show_ret) fprintf(f, "ret   %s %s -> eax %s (%s)\n", r[0] == 1 ? "exe" : "C++", nm(r[1]).c_str(), val(r[2]).c_str(), r[3] ? "made-up answer" : "after the real call");
    for (auto& c_ : A.log) fprintf(f, "call  exe %s\n", call_text(c_).c_str()); for (auto& c_ : B.log) fprintf(f, "call  C++ %s\n", call_text(c_).c_str());
    fprintf(f, "end   exe %s, eax %s; C++ %s, eax %s\n", how(A, false).c_str(), val(A.c.eax).c_str(), how(B, true).c_str(), val(B.c.eax).c_str()); (void)s; (void)s2;
    u32 nw = 0; for (size_t i = 0; i < g_hot.size(); ++i) { const u32 p = g_hot[i].va; if (p >= STACK && p + 4096 <= g_entry) continue;
        for (u32 o = 0; o < 4096; o += 4) { const u32 a = p + o; if (a >= STACK && a < g_entry + 4 + own_args(va)) continue; const u32 b = word(0, a), x = word(1, a), y = word(2, a); if (b == x && b == y) continue;
            if (++nw <= 400 || x != y) fprintf(f, "write %c %08X %-34s before %s  exe %s  C++ %s\n", x != y ? '*' : ' ', a, where(a).c_str(), val(b).c_str(), val(x).c_str(), val(y).c_str()); } }
    if (!nw) fprintf(f, "write (no word written by either side)\n"); else if (nw > 400) fprintf(f, "write ... %u words in all (equal ones after the first 400 left out)\n", nw);
    fprintf(f, "verdict %s\n", d.empty() ? "equal" : d.c_str()); fflush(f); }
Verdict check(u32 va, Fn body, const Opt& o) {'''
rep('Verdict check(u32 va, Fn body, const Opt& o) {', SHOW, 'case_show_ function')
rep('case_dump(va, k, g_flip); std::string kind, d = compare(va, A, B, x.result, o.tol, false, kind);', 'case_dump(va, k, g_flip); std::string kind, d = compare(va, A, B, x.result, o.tol, false, kind); case_show_(va, k, A, B, s, s2, d);', 'show call')
rep('if (cv->va) f = cv->fn; g_va = va;', 'if (cv->va) f = cv->fn; g_va = va; { static const char* cs_ = getenv("ORA_CASE_SHOW"); g_show_on = false; g_shown = 0; if (cs_) { unsigned v_ = 0; long k_ = -1; if (sscanf(cs_, "%x:%ld", &v_, &k_) >= 1 && v_ == va) { g_show_on = true; g_show_k = k_ < 0 ? ~0u : (u32)k_; } } }   /* patch_caseshow */', 'check setup')
open(p, 'w').write(t); print('patched caseshow', d)
