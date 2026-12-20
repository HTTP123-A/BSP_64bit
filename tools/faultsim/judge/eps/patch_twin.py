# patch_twin.py SRC_DIR (o4fs41 = o4fs40 + patch_twin.py + patch_caseshow.py), s2a_s1 20.12: the TWIN judge (Buoc 2a S1, docs/arch/test_tools.md "Twin judge").
# A row whose object lives in a 64-bit owner (own/native64/marshal.h; type table tools/native64/types/<Type>.tsv -> generated own/native64/marshal_<type>.h) registers a
# twin row in the tree (extern "C" fs_twin_find, own/native64/twin.cpp). For such a row the judge runs the C++ side as
#     import(Legacy32 shell at `this` -> owner)  ->  the row's C++ body  ->  export(owner -> shell)
# and compares the shell bytes with the exe's run like any other memory: moved_fields.tsv is NOT used for a twin row (its moved words are compared again).
# Before a case runs, the tree's check_shell(): (a) every pointer the import follows must lie in a block the judge knows (fs_twin_known: made-up objects, the exe image,
# stubs, the stack, heap handed out) - else the case is INVALID-INPUT: the exe's run is recorded ('|invalid-input N (exe returned in R, stopped in S; first case K: why)'),
# the C++ is not run and nothing is compared, so it is no real case
# for U3z (zero-case) or U6 (branch bits come only from compared cases); (b) export(import(shell)) == shell on every byte the type table does not mark ignore(reason)
# (the round trip) - else the case is a diff 'twin round trip'. ignore reasons and the row's mask (a dying object's last exe words) are printed in every verdict of the row.
# ORA_TWIN=0 = the old rule (moved_fields.tsv, no marshaller; plant 4). ORA_TWIN_ACCEPT=1 = every pointer counts as known (plant 2: garbage pointers are judged as cases).
import sys
d = sys.argv[1]
p = d + '/cmp.cpp'; t = open(p).read()
def rep(a, b, what):
    global t
    assert t.count(a) == 1, 'cmp.cpp: anchor for ' + what
    t = t.replace(a, b)
DECL = r'''/* s2a_s1 patch_twin.py: the twin judge (see judge/eps/patch_twin.py). FsTwinRow = own/native64/marshal.h (same fields, same order; test_rules compares the two texts). */
extern "C" { struct FsTwinRow { u32 va, mode, mask_off, mask_size, self_arg; const char* type; const char* name; const char* notes; const char* mask_why;
    int (*import_shell)(u32 self, int (*known)(u32, u32), char* why, u32 why_n); void (*export_shell)(u32 self); int (*check_shell)(u32 self, int (*known)(u32, u32), char* why, u32 why_n); const FsTwinRow* next; };
  const FsTwinRow* fs_twin_find(u32 va) __attribute__((weak)); }
static const FsTwinRow* g_twin = nullptr; static Fn g_twin_body = nullptr; static u32 g_twin_self = 0, g_twin_invalid = 0, g_twin_ran = 0, g_twin_masked = 0; static std::string g_twin_first;
static bool twin_on_() { static const bool on = !getenv("ORA_TWIN") || atoi(getenv("ORA_TWIN")) != 0; return on; }   /* twin is the rule; ORA_TWIN=0 only for the plant */
extern "C" int fs_twin_known(u32 a, u32 n) {   /* a block the judge knows: made-up objects (pools, this, arguments, globals' objects, caller locals), the exe image, stubs / fake vtables, the stack, heap handed out */
    static const bool accept = getenv("ORA_TWIN_ACCEPT") && atoi(getenv("ORA_TWIN_ACCEPT")) != 0; if (accept) return 1;   /* plant 2 */
    const u64 e = (u64)a + (n ? n : 1);
    for (auto& o : g_obj) if (a >= o.va && e <= (u64)o.va + o.size) return 1;
    if ((a >= 0x400000 && e <= IMAGE_END) || (a >= STUB && e <= (u64)STUB + 0x40000) || (a >= STACK && e <= (u64)STACK + STACKN)) return 1;
    if (a >= HEAP + 16 && e <= (u64)(u32)m32(HEAP)) return 1;
    return 0; }
static u32 twin_self_(const Cpu& c) { return g_twin->self_arg ? (u32)m32(c.esp + 4 * g_twin->self_arg) : c.ecx; }
static void twin_body_(Cpu& c) {   /* the C++ side of a twin row: import, the row's body, export */
    const u32 self = twin_self_(c);
    if (g_twin->mode & 1) { char why[240] = ""; if (!g_twin->import_shell(self, fs_twin_known, why, sizeof why)) { g_note = std::string("(twin: invalid input: ") + why + ")"; stop(WILD); } }
    g_twin_body(c); if (g_twin->mode & 2) g_twin->export_shell(self); }
static bool twin_masked_(u32 w) { return g_twin && g_twin->mask_size && w + 4 > g_twin_self + g_twin->mask_off && w < g_twin_self + g_twin->mask_off + g_twin->mask_size; }
static u32 case_ecx_();'''
rep('static u32 case_ecx_();', DECL, 'declarations')
rep('static bool moved_word_(u32 w) { if (!moved_at_(w, 4)) return false;', 'static bool moved_word_(u32 w) { if (g_twin) return false; /* twin: the moved words are exported and compared */ if (!moved_at_(w, 4)) return false;', 'moved_word_')
rep('if (!skip && moved_word_(w)) skip = true;', 'if (!skip && moved_word_(w)) skip = true; if (!skip && twin_masked_(w)) { skip = true; ++g_twin_masked; }   /* twin row mask (type table, with its reason) */', 'compare skip')
rep('if (cv->va) f = cv->fn; g_va = va;', 'if (cv->va) f = cv->fn; g_va = va; g_twin = nullptr; g_twin_invalid = g_twin_ran = g_twin_masked = 0; g_twin_first.clear(); if (twin_on_() && fs_twin_find && (g_twin = fs_twin_find(va))) { g_twin_body = body; body = twin_body_; }   /* patch_twin */', 'check setup')
rep('fs_replay(va, k, c); fs_cmp_apply(va, k, c);', 'fs_replay(va, k, c); fs_cmp_apply(va, k, c); int twin_ck_ = 1; char twin_why_[240] = ""; if (g_twin) { g_twin_self = twin_self_(c); if (g_twin->mode & 1) twin_ck_ = g_twin->check_shell(g_twin_self, fs_twin_known, twin_why_, sizeof twin_why_); }   /* patch_twin: validity and round trip of the made-up start state */', 'case precheck')
# the exe runs EVERY case, also an INVALID-INPUT one: its behaviour on garbage is recorded (returned / stopped), and the judge makes the odd case k+1 from the compares the exe
# run of case k recorded (fs_cmp_begin / fs_cmp_end): a case left out before the exe run changed the inputs of the next one (20.12: endQuery cases 5 45 65 69 89 123)
rep('const End A = take(c, s); snap_end(h0);\n        if (fs_giant_ask) {', 'const End A = take(c, s); snap_end(h0);\n        if (twin_ck_ != 1 && !fs_giant_ask) { work += BUDGET - std::max(x32::g_budget, 0); if (twin_ck_ == 0) { if (s == OK) ++g_twin_ran; if (!g_twin_invalid++) g_twin_first = fmt("case %u: ", k) + twin_why_; continue; }\n            ++v.compared; if (!v.bad++) { v.verdict = "diff"; v.detail = fmt("case %u: twin round trip export(import(shell)) != shell: ", k) + twin_why_; } continue; }   /* patch_twin */\n        if (fs_giant_ask) {', 'invalid case after the exe run')
rep('if (g_exepoison) v.detail += fmt(" |exepoison %u", g_exepoison); g_exepoison = 0;', 'if (g_exepoison) v.detail += fmt(" |exepoison %u", g_exepoison); g_exepoison = 0; if (g_twin) { v.detail += std::string(" |twin ") + g_twin->type + (g_twin->notes && *g_twin->notes ? std::string(" (") + g_twin->notes + ")" : std::string()); if (g_twin->mask_size) v.detail += fmt(" |twin mask +%X..+%X (%u words): ", g_twin->mask_off, g_twin->mask_off + g_twin->mask_size - 1, g_twin_masked) + (g_twin->mask_why ? g_twin->mask_why : "?"); } if (g_twin_invalid) v.detail += fmt(" |invalid-input %u (exe returned in %u, stopped in %u; first ", g_twin_invalid, g_twin_ran, g_twin_invalid - g_twin_ran) + g_twin_first + ")";   /* patch_twin */', 'detail')
rep('return v;\n}\nVerdict check_unicorn(', 'g_twin = nullptr; return v;\n}\nVerdict check_unicorn(', 'check end')
open(p, 'w').write(t); print('patched twin', d)
