# patch_f16giant.py SRC_DIR (ora_fs20 -> ora_fs21), faultsim 17.12, asked by lane F:
# (1) D3DXFloat16To32Array / D3DXFloat32To16Array are modelled like d3dx9: write exactly COUNT values to the out pointer, return it
#     (before: a made-up answer left the caller's stack local half written; 70FDB0 z, 7100A0 y).
# (2) OFF unless ORA_GIANT=N: a made-up state that makes the EXE ask the heap for a giant block (>= N bytes) cannot exist in the 32-bit game
#     (a String/std::string of that length would not fit): the case is dropped and counted as "|giant N" (7FC2C0: name length 0x7FFFFFFE).
import sys
d = sys.argv[1]
def patch(fn, pairs):
    p = d + '/' + fn; t = open(p).read()
    for old, new in pairs:
        assert t.count(old) == 1, (fn, old[:70], t.count(old)); t = t.replace(old, new)
    open(p, 'w').write(t)
patch('cmp.cpp', [
 ('void fs_read_reset() { g_read_at = 0; }',
  'extern "C" bool fs_giant_ask;\n'
  'static float fs_h2f(u16 h) { const u32 s = (u32)(h >> 15) << 31, e = h >> 10 & 31, m = h & 1023; u32 b;   // d3dx9 half: no inf/NaN (exponent 31 = big numbers)\n'
  '    if (e == 0) { if (!m) b = s; else { float f = (float)m * (1.0f / 16777216.0f); memcpy(&b, &f, 4); b |= s; } } else b = s | (e + 112) << 23 | m << 13; float f; memcpy(&f, &b, 4); return f; }\n'
  'static u16 fs_f2h(float f) { u32 b; memcpy(&b, &f, 4); const u16 s = (u16)(b >> 16 & 0x8000); const float a = fabsf(f); if (!(a == a)) return s | 0x7FFF; if (a >= 131008.0f) return s | 0x7FFF;   // d3dx9: clamps to the largest half\n'
  '    if (a < 6.1035156e-05f) return s | (u16)lrintf(a * 16777216.0f); u32 x; memcpy(&x, &a, 4); u32 m = x & 0x7FFFFF, e = (x >> 23) - 112; u32 r = e << 10 | m >> 13; const u32 rest = m & 0x1FFF; if (rest > 0x1000 || (rest == 0x1000 && (r & 1))) ++r; return s | (u16)r; }\n'
  'bool fs_f16_serve(const std::string& n, u32 out, u32 in, u32 count) {   // D3DXFloat16To32Array(out, in, count) / D3DXFloat32To16Array: exactly count values\n'
  '    if (count > 0x100000) return false; const bool to32 = n == "D3DXFloat16To32Array"; if (!to32 && n != "D3DXFloat32To16Array") return false;\n'
  '    if (count) { touch(out, count * (to32 ? 4 : 2)); } for (u32 i = 0; i < count; ++i) { if (to32) { const float f = fs_h2f(m16(in + 2 * i)); memcpy(&m32(out + 4 * i), &f, 4); } else { float f; const u32 w = m32(in + 4 * i); memcpy(&f, &w, 4); m16(out + 2 * i) = fs_f2h(f); } } return true; }\n'
  'void fs_read_reset() { g_read_at = 0; }'),
 ("    long flip_k = -1; std::string first_d, first_kind; u32 first_watch = 0;",
  "    long flip_k = -1; std::string first_d, first_kind; u32 first_watch = 0; u32 giants = 0;"),
 ("ori::fsg::side = 1; fs_cmp_begin(c.esp);", "ori::fsg::side = 1; fs_giant_ask = false; fs_cmp_begin(c.esp);"),
 ("        if (o.trace && !g_flip) { printf(\"case %u: ecx",
  "        if (fs_giant_ask) { fs_giant_ask = false; ++giants; work += BUDGET - std::max(x32::g_budget, 0); continue; }   /* fs21: the exe asked for a giant block: a state the game cannot have */\n"
  "        if (o.trace && !g_flip) { printf(\"case %u: ecx"),
 ('if (wraps) v.detail += fmt(" |wraps %u", wraps);', 'if (wraps) v.detail += fmt(" |wraps %u", wraps); if (giants) v.detail += fmt(" |giant %u", giants);'),
])
patch('rt.cpp', [
 ('static void heap_take(Cpu& c) { const u32 ask = m32(c.esp + 4);',
  'extern "C" { bool fs_giant_ask = false; }\n'
  'static void giant_(u32 ask) { static const u32 lim = getenv("ORA_GIANT") ? (u32)strtoul(getenv("ORA_GIANT"), nullptr, 0) : 0u; if (lim && fsg::side == 1 && ask >= lim) fs_giant_ask = true; }   /* off by default (A/B 17.12: it turns 745A60/80/A0 throw-stop diffs into nocase); ORA_GIANT=0x10000000 on */\n'
  'static void heap_take(Cpu& c) { const u32 ask = m32(c.esp + 4); giant_(ask);'),
 ('    if (n == "HeapAlloc") { fsg::who', '    if (n == "HeapAlloc") { giant_(a(2)); fsg::who'),
 ('    if (n == "HeapReAlloc") { fsg::who', '    if (n == "HeapReAlloc") { giant_(a(3)); fsg::who'),
 ('    if (n == "#5030") return ret(0, 1);',
  '    if (n.rfind("D3DXFloat", 0) == 0) { bool fs_f16_serve(const std::string&, u32, u32, u32); if (fs_f16_serve(n, a(0), a(1), a(2))) return ret(a(0), 3); }   // fs21: d3dx9 half conversions write exactly count values\n'
  '    if (n == "#5030") return ret(0, 1);'),
])
print('patched', d)
# (3) container size limits (max_size: 0xFFFFFFFF / s and one less, s = 1..64, >= 16 M) that a CALLEE compares with are not planted as made-up
#     data words: a String/std::string/vector of that length cannot exist in the game (7FC2C0: 41DD40's 0x7FFFFFFE as the length of a name).
#     The row's own compares keep them (a row that tests max_size itself still reaches that side).
patch('world.cpp', [
 ('    for (u32 f : N) { const Dict& d = dict(f); for (u32 x : d.vals) if (seen.insert(x).second)',
  '    const auto limit = [](u32 x) { if (x < 0x01000000u) return false; for (u32 s = 1; s <= 64; ++s) if (x == 0xFFFFFFFFu / s || x + 1 == 0xFFFFFFFFu / s) return true; return false; };   // fs21\n'
  '    for (u32 f : N) { const Dict& d = dict(f); for (u32 x : d.vals) if (!(f != va && limit(x)) && seen.insert(x).second)'),
])
print('patched world', d)
# (1b) in CALLS mode a direct callee is answered from a made-up log, so the model above was never reached from 70FDB0/7100A0 (they call the
#      import thunk A4C2AE = jmp [IAT D3DXFloat16To32Array]). Import thunks to the modelled d3dx9 functions run for real on both sides, like REAL.
patch('cmp.cpp', [
 ('        if (REAL.count(t)) { const int h = g_hook;',
  '        if (REAL.count(t) || d3dx_thunk_(t)) { const int h = g_hook;'),
 ('void hooked(Cpu& c, u32 t, Fn fn) {\n',
  'static bool d3dx_thunk_(u32 t) {   // fs21: jmp [IAT] to D3DXFloat16To32Array / D3DXFloat32To16Array (modelled exactly in rt.cpp import())\n'
  '    static std::unordered_map<u32, bool> k; auto i = k.find(t); if (i != k.end()) return i->second; bool y = false;\n'
  '    if (t >= 0x401000 && t < ori::T1 && m8(t) == 0xFF && m8(t + 1) == 0x25) { const u32 slot = m32(t + 2); if (slot >= 0x400000 && slot < 0x400000 + ori::IMAGEN) { const std::string& n = ori::stub_name(m32(slot)); y = n == "D3DXFloat16To32Array" || n == "D3DXFloat32To16Array"; } }\n'
  '    return k[t] = y; }\n'
  'void hooked(Cpu& c, u32 t, Fn fn) {\n'),
])
print('patched thunks', d)
# (2b) the compare-guided edges (ORA_CMP_EDGE) planted 41DD40's max_size compare (0x7FFFFFFE) into the length of a made-up String (7FC2C0 case 1207):
#      a record whose other operand is a container size limit (as in (3)) is not planted; the next record is tried instead.
patch('cmp.cpp', [
 ('        u32 a = e.addr;\n        if (!a) {   // register compare',
  '        { const auto limit = [](u32 x) { if (x < 0x01000000u) return false; for (u32 s = 1; s <= 64; ++s) if (x == 0xFFFFFFFFu / s || x + 1 == 0xFFFFFFFFu / s) return true; return false; }; if (limit(e.other) || limit(e.other + 1)) continue; }   // fs21: no size of max_size\n'
  '        u32 a = e.addr;\n        if (!a) {   // register compare'),
])
print('patched cmp-edge limit', d)
# (4) lane F ask: the global constructors ran only from CE2FE8; the exe's _cinit (BFBC70) runs _initterm(CE2734, CE36E4). The first 610 entries
#     (CE2734..CE2FE4, e.g. CD2280 = world up F8758C (0,1,0) for 7C18B0) never ran, so those globals kept file bytes / made-up values.
patch('rt.cpp', [
 ('t = t == 0xCE3704 ? 0xCE2FE8 : t + 4)', 't = t == 0xCE3704 ? 0xCE2734 : t + 4)'),
])
print('patched cinit range', d)
# (5) gate speed: a row line may carry its own case count, "VA@N" (fastlist.py gives the impact rows fewer cases); orabatch passes it through
patch('batch.cpp', [
 ('Rep* r = nth(va, h ? atoi(h + 1) : 0);',
  'Rep* r = nth(va, h ? atoi(h + 1) : 0); const u32 n_all = o.n; if (const char* q = strchr(l, \'@\')) if (const int k = atoi(q + 1); k > 0) o.n = (u32)k;   /* fs22: VA@N */\n'
  '            struct NBack_ { Opt& o; u32 n; ~NBack_() { o.n = n; } } nback_{o, n_all};'),
])
print('patched per-row n', d)
# (6) lane E step 2 (approved 17.12): fields of fully-ours types move into 64-bit owners; the exe still writes them, our C++ no more.
#     FS_DATA/moved_fields.tsv (or ORA_MOVED=file): "type<TAB>offset<TAB>size<TAB>reason" (hex offset/size, # comments). A differing word inside
#     `this` of a row whose class (recipes K line) is such a type, at a listed offset, is not compared; the verdict says "|moved N bytes" (all cases).
patch('world.cpp', [
 ('Recipe& rec(u32 va) {', 'std::string row_class(u32 va);\nRecipe& rec(u32 va) {'),
])
patch('world.cpp', [('Recipe& rec(u32 va) {', 'std::string row_class(u32 va) { const Recipe& q = rec(va); return q.cls >= 0 && q.cls < (int)g_cls.size() ? g_cls[q.cls].name : std::string(); }   /* fs22: moved_fields.tsv */\nRecipe& rec(u32 va) {')])
patch('cmp.cpp', [
 ('static bool first_diff(u32& at, u32 args, double tol) {',
  'std::string row_class(u32 va); static u64 g_moved_bytes = 0;\n'
  'struct MovedF_ { std::string type; u32 off, size; std::set<u32> fns; };\n'
  'static const std::vector<const MovedF_*>& moved_rows_() {   // fs25: lane E format "type class_table offset size functions reason" (offset/size hex or 0x..)\n'
  '    static const std::vector<MovedF_> M = [] { std::vector<MovedF_> m;\n'
  '        std::string p = getenv("ORA_MOVED") ? getenv("ORA_MOVED") : std::string(getenv("FS_DATA") ? getenv("FS_DATA") : ".") + "/moved_fields.tsv";\n'
  '        if (FILE* f = fopen(p.c_str(), "r")) { char l[2048]; while (fgets(l, sizeof l, f)) { if (l[0] == \'#\' || l[0] == \'\\n\') continue; std::vector<std::string> c; { std::string s(l); size_t a = 0; while (a <= s.size()) { size_t b = s.find(\'\\t\', a); if (b == std::string::npos) b = s.size(); c.push_back(s.substr(a, b - a)); a = b + 1; } }\n'
  '            if (c.size() < 4 || c[0] == "type") continue; MovedF_ r; r.type = c[0]; r.off = (u32)strtoul(c[2].c_str(), nullptr, 16); r.size = (u32)strtoul(c[3].c_str(), nullptr, 16); if (!r.size) continue;\n'
  '            if (c.size() > 4) { const char* q = c[4].c_str(); while (*q) { char* n; const u32 v = (u32)strtoul(q, &n, 16); if (n == q) { ++q; continue; } r.fns.insert(v); q = n; } } m.push_back(r); } fclose(f); } return m; }();\n'
  '    static u32 of = ~0u; static std::vector<const MovedF_*> R; if (of != g_va) { of = g_va; R.clear(); std::string cls; bool got = false;\n'
  '        for (auto& r : M) if (r.fns.empty() ? ((got ? 0 : (cls = row_class(g_va), got = true)), cls == r.type) : r.fns.count(g_va) != 0) R.push_back(&r); }\n'
  '    return R; }\n'
  'static u32 case_ecx_();\n'
  'static bool moved_at_(u32 w, u32 n) {   // the bytes w..w+n touch a moved field of `this` (or, with no `this` object, of ecx at the start)\n'
  '    const auto& R = moved_rows_(); if (R.empty()) return false;\n'
  '    bool any = false; for (auto& o : g_obj) if (o.kind == 1) { any = true; if (w + n > o.va && w < o.va + o.size) { const u32 d = w - o.va; for (auto* r : R) if (d + n > r->off && d < r->off + r->size) return true; } }\n'
  '    if (!any) { const u32 b = case_ecx_(); if (w + n > b && w < b + 0x1000) { const u32 d = w - b; for (auto* r : R) if (d + n > r->off && d < r->off + r->size) return true; } }\n'
  '    return false; }\n'
  'static bool moved_word_(u32 w) { if (!moved_at_(w, 4)) return false; g_moved_bytes += 4; return true; }   // fs22/25: a field lane E moved to a 64-bit owner\n'
  'static bool first_diff(u32& at, u32 args, double tol) {'),
 ('        if (!skip && x != y && fill_dep(w, x, y, false)) skip = true;',
  '        if (!skip && moved_word_(w)) skip = true;   /* fs22: moved_fields.tsv */\n'
  '        if (!skip && x != y && fill_dep(w, x, y, false)) skip = true;'),
 ('if (giants) v.detail += fmt(" |giant %u", giants);', 'if (giants) v.detail += fmt(" |giant %u", giants); if (g_moved_bytes) v.detail += fmt(" |moved %llu bytes", (unsigned long long)g_moved_bytes); g_moved_bytes = 0;'),
])
print('patched moved fields', d)
# (7) rep_came_from (clean.h): weapon_groups.cpp calls it in a static initializer (row 545410 keeps the auto_ai switch). The judge had no body, so
#     --defsym sent it to fs_unlinked and EVERY judge built from a tree where weapon_groups.cpp compiles aborted at start (g_bb89be98f: 0 rows).
#     Same meaning as replace.cpp: the switch lookup also tries the module the row came from.
patch('rt.cpp', [
 ('void replace_install() {}',
  'static std::map<u32, std::string>& came_from_() { static std::map<u32, std::string> m; return m; }\n'
  'void rep_came_from(u32 va, const char* module) { came_from_()[va] = module ? module : ""; }   /* fs22: clean.h, replace.cpp */\n'
  'void replace_install() {}'),
 ('for (const char* key : {(const char*)one, (const char*)h, r->module, "all"}) { auto i = sw.find(key); if (i != sw.end()) return i->second != 0; } return false; };',
  'for (const char* key : {(const char*)one, (const char*)h, r->module}) { auto i = sw.find(key); if (i != sw.end()) return i->second != 0; }\n'
  '        if (auto c = came_from_().find(r->va); c != came_from_().end()) { char o2[200]; snprintf(o2, sizeof o2, "%s:%s", h, c->second.c_str()); for (const char* key : {(const char*)o2, c->second.c_str()}) { auto i = sw.find(key); if (i != sw.end()) return i->second != 0; } }\n'
  '        { auto i = sw.find("all"); if (i != sw.end()) return i->second != 0; } return false; };'),
])
print('patched rep_came_from', d)
# (8) fresh-memory poison (coordinator 17.12, B10.71 particle readers): a constructor that "keeps the memory's old words" passes when exe and C++ get
#     the same fresh bytes, but in the game our allocator's fresh memory differs. For the first ORA_POISON (default 12) cases of a row that compare EQUAL,
#     the C++ runs once more from the same start with every never-set heap byte (0xEE) changed to 0x5A. Fails if the C++ then stops differently, returns
#     another eax, or ends with another word where the exe (re-run with the same other fill, fill_rerun) ends the same: "C++ depends on fresh memory".
patch('cmp.cpp', [
 ('static u64 now_ns() {',
  'extern "C" int fs_low_fill;   /* fs25: rt.cpp enter(): fill of the C++ stack (LOW) before a run, -1 = the usual 0xEE */\n'
  'static void fresh_fill_(u8 heapv, int lowv) { restore_start(); const u32 top = HEAP + HEAPN; const u32 from = std::max<u32>(HEAP + 16, m32(HEAP)); for (u32 z = from; z < top; ++z) if (m8(z) == 0xEE) m8(z) = heapv; fs_low_fill = lowv; }   /* fs27: only above the heap top of the start: blocks the run allocates; below it lie made-up / captured blocks and their unknown slack */\n'
  'static bool same_beh_(int sa, u32 ea, const std::vector<Call>& la, int sb, u32 eb, const std::vector<Call>& lb, std::string& why, const char* what) {   // fs25: status, result, calls\n'
  '    if (sa != sb) { why = fmt("C++ status %d with %s, %d with zeros", sb, what, sa); return false; }\n'
  '    const std::string& r = rec(g_va).res; if (sa == OK && (r == "eax" ? ea != eb : r == "al" ? ((ea ^ eb) & 255) != 0 : false)) { why = fmt("C++ returns %08X with %s, %08X with zeros", eb, what, ea); return false; }\n'
  '    for (size_t i = 0; i < std::min(la.size(), lb.size()); ++i) { const Call& x = la[i]; const Call& y = lb[i]; if (x.t != y.t) { why = fmt("C++ call %u goes to %X with %s, to %X with zeros", (u32)i + 1, y.t, what, x.t); return false; }\n'
  '        for (u32 k = 0; k < std::min(std::min(x.n, y.n), 14u); ++k) if (x.a[k] != y.a[k]) { why = fmt("C++ call %u (%X) argument %u is %08X with %s, %08X with zeros", (u32)i + 1, x.t, k + 1, y.a[k], what, x.a[k]); return false; } }\n'
  '    if (la.size() != lb.size()) { why = fmt("C++ makes %u calls with %s, %u with zeros", (u32)lb.size(), what, (u32)la.size()); return false; } return true; }\n'
  'static std::string poison_check(Fn body, const End& A, int s2) {   // fs24/25: see patch_f16giant.py (8)\n'
  '    static const int lim = getenv("ORA_POISON") ? atoi(getenv("ORA_POISON")) : 12; static u32 of = ~0u; static int done = 0; if (of != g_va) { of = g_va; done = 0; } if (lim <= 0 || done >= lim) return ""; ++done;\n'
  '    const bool alt = fill_rerun();   /* the exe with the other fill: g_fill_alt / g_fill_eax; memory back at the C++ end */\n'
  '    std::vector<std::pair<u32, std::vector<u8>>> c1; for (auto& h : g_hot) c1.push_back({h.va, std::vector<u8>(&m8(h.va), &m8(h.va) + 4096)});\n'
  '    const auto log = g_log; const auto pool = g_pool; const auto nw = g_now; const bool nb = g_note_blocks; const int sd = fsg::side; const u32 watch = g_watch;\n'
  '    std::string why; g_note_blocks = false; fsg::side = 0;\n'
  '    fresh_fill_(0x5A, 0x5A); Cpu b = g_c0; g_ref = &A.log; const int s3 = run(body, b, BUDGET * 4); g_ref = nullptr; const u32 eax3 = b.eax; const auto log3 = g_log;   /* run P: old memory 0x5A in fresh heap blocks and on the C++ stack */\n'
  '    if (s3 != s2) why = fmt("C++ status %d with old memory 0x5A in fresh blocks / on its stack instead of %d (fault %X)", s3, s2, g_fault);\n'
  '    else { for (size_t i = 0; i < c1.size() && why.empty(); ++i) { const u32 pg = c1[i].first; if (pg >= STACK && pg + 4096 <= g_entry) continue; for (u32 o = 0; o < 4096; o += 4) { u32 v1, v3; memcpy(&v1, c1[i].second.data() + o, 4); v3 = m32(pg + o); if (v1 == v3) continue; if (pg + o >= STACK && pg + o < g_entry) continue;   /* fs27: the dead stack below the entry (frames of callees that returned) */\n'
  '            u32 e1 = word(1, pg + o), e2 = e1; if (alt) for (auto& p : g_fill_alt) if (p.first == pg) { memcpy(&e2, p.second.data() + o, 4); break; }\n'
  '            bool byte_ = false; for (int b_ = 0; b_ < 32; b_ += 8) if (((v1 ^ v3) >> b_ & 255) && !((e1 ^ e2) >> b_ & 255)) byte_ = true;   /* fs28: per byte (a dropped isNil byte shares its word with padding the exe also leaves) */\n'
  '            if (byte_) { why = fmt("C++ ends with %08X instead of %08X at %s when fresh blocks / its stack hold 0x5A; the exe ends the same with both fills", v3, v1, where(pg + o).c_str()); break; } } } }\n'
  '    if (why.empty()) { fresh_fill_(0x00, 0x00); Cpu z = g_c0; g_ref = &A.log; const int s4 = run(body, z, BUDGET * 4); g_ref = nullptr;   /* run Z: zeroed fresh blocks and stack (what a clean game heap gives the exe) */\n'
  '        if (!same_beh_(s4, z.eax, g_log, s3, eax3, log3, why, "old memory 0x5A in fresh blocks / on its stack")) why += " (the C++ reads memory nobody wrote: the exe gets zeroed blocks from a clean heap, our allocator gives old words)"; }\n'
  '    fs_low_fill = -1; restore_start();\n'
  '    for (size_t i = 0; i < c1.size(); ++i) memcpy(&m8(c1[i].first), c1[i].second.data(), 4096);\n'
  '    g_log = log; g_pool = pool; g_now = nw; g_note_blocks = nb; fsg::side = sd; g_watch = watch; return why; }\n'
  'static u64 now_ns() {'),
 ('if (d.empty()) continue;',
  'if (d.empty() && s == OK && s2 == OK && !g_flip) { const std::string pw = poison_check(body, A, s2); if (!pw.empty()) { d = "fresh memory: " + pw; kind = "diff"; } }\n'
  '        if (d.empty()) continue;'),
])
print('patched poison', d)
# (9) fs25 (17.12 evening):
#     - coordinator (B10.72 lane G): the C++ stack (LOW) is filled with 0xEE before each run (rt.cpp enter) and a C++ local written with 16 of
#       32 bits leaves EE bytes the compare treats as "never set"; the poison runs above now also fill the C++ stack: 0x5A (run P) and 0 (run Z);
#       run Z vs run P: any change of status / result / calls is a C++ read of memory nobody wrote (fresh heap or its own stack) -> diff.
#     - lane E moved_fields.tsv (96bea2a00): bsp_owners_reset() before each run (restore_start), linked from build_judge's fs_owners.cpp when the
#       tree has own/shared/handles.h (weak: absent = nothing); a call argument that points at a moved field (exe: this+off) may be a word of
#       the C++ stack (host) instead.
patch('rt.cpp', [
 ('int enter(Fn f, Cpu& c, int budget) {', 'extern "C" { int fs_low_fill = -1; }   /* fs25 */\nint enter(Fn f, Cpu& c, int budget) {'),
 ('memset(P(LOW + LOWN - 0x8000), empty_, 0x8000);', 'memset(P(LOW + LOWN - 0x8000), fs_low_fill >= 0 ? fs_low_fill : empty_, 0x8000);'),
])
patch('cmp.cpp', [
 ('static Cpu g_c0;', 'static Cpu g_c0; static u32 case_ecx_() { return g_c0.ecx; }   /* fs25 */'),
 ('static void restore_start() {', 'extern "C" void fs_owners_reset_hook() __attribute__((weak));   /* fs25: lane E handles.h owners, forgotten before every run */\nstatic void restore_start() { if (fs_owners_reset_hook) fs_owners_reset_hook();'),
 ('&& !(ty == 102 /* f */ && fnear(x.a[k], y.a[k]))) return w + fmt("argument %u exe ", k + 1)',
  '&& !(ty == 102 /* f */ && fnear(x.a[k], y.a[k])) && !(moved_at_(x.a[k], 4) && host(y.a[k]) /* fs25: lane E, a stack word for a moved field */)) return w + fmt("argument %u exe ", k + 1)'),
])
print('patched fs25', d)
# (10) fs26 (17.12 evening, coordinator: capture gaps): in a case replayed from a flight record, our C++ faulting at EEEExxxx read a pointer out of
#     bytes the capture never kept (the 4 KB EE slack behind a cut object, or a never-captured place): the game had a real pointer there. Such a case
#     is not compared (the exe returned); the verdict counts it as "|capgap N" so the gap stays visible (cpp_globals.py / bytes= / depth= close it).
patch('cmp.cpp', [
 ('static std::string how(const End& e, bool cpp) {', 'static bool fs_from_cap_(); static u32 g_capgap = 0;   /* fs26 */\nstatic std::string how(const End& e, bool cpp) {'),
 ('    if (B.status != A.status) { if (A.status == OK && (B.status == FAULT || B.status == OTHER)) kind = "crash";',
  '    if (B.status == FAULT && (B.fault >> 16) == 0xEEEEu && fs_from_cap_()) { ++g_capgap; return ""; }   /* fs26: capture gap */\n'
  '    if (B.status != A.status) { if (A.status == OK && (B.status == FAULT || B.status == OTHER)) kind = "crash";'),
 ('static const std::vector<CapRead>* g_cur_reads = nullptr;', 'static const std::vector<CapRead>* g_cur_reads = nullptr; static bool fs_from_cap_() { return g_cur_reads != nullptr; }'),
 ('(unsigned long long)g_moved_bytes); g_moved_bytes = 0;', '(unsigned long long)g_moved_bytes); g_moved_bytes = 0; if (g_capgap) v.detail += fmt(" |capgap %u", g_capgap); g_capgap = 0;'),
])
print('patched fs26', d)
# (8b) fs27 (17.12 night, B10.74 gate: 112 fresh-memory flags in capture replays, all false): the heap poison now covers only memory above the
#     start's heap top (blocks the run allocates; the allocator keeps what lies there), not made-up / captured blocks and their unknown slack;
#     words of the dead stack below the entry are not compared.
# (11) fs26: ORA_BUDGET=N (blocks a run may take, default 60000): a load-path replay (readSystem parsing a whole particle file) needs millions.
patch('cmp.cpp', [('static const int BUDGET = 60000;', 'static const int BUDGET = getenv("ORA_BUDGET") ? atoi(getenv("ORA_BUDGET")) : 60000;   /* fs26 */')])
print('patched budget', d)
# (12) fs27 (lane F 22:35, coordinator: fix at the root): a COM call (stdcall, `this` pushed as argument 1) does not read ecx. The rule asked for
#     ecx == 0 on the C++ side; our C++ leaves another value there (bindTargets B24E70 SetDepthStencilSurface +9C, unbindAll B24BF0 SetVertexShader +170,
#     B4C370 / B4C250). Now: argument 1 is the same object on both sides and ITS vtable holds the call target -> ecx is not compared (made-up objects share
#     made-up vtables, so the exe's ecx often 'holds the target' too: not a test). The call site pushed the object it took the vtable from = COM.
patch('cmp.cpp', [
 ('const bool com = v && y.n && x.a[0] == y.a[0] && readable(x.a[0]) && ((!y.ecx && (getenv("ORA_COM_LOOSE") || [&] { if (!vt(x.a[0])) return false; const u32 t_ = m32(x.a[0]); for (u32 s_ = 0; s_ < 256; ++s_) { if (!readable(t_ + 4 * s_)) break; if (m32(t_ + 4 * s_) == x.t) return true; } return false; }())) || (vt(x.a[0]) && !vt(x.ecx)));',
  'const auto has_t_ = [&](u32 p_) { if (!readable(p_) || !vt(p_)) return false; const u32 t_ = m32(p_); for (u32 s_ = 0; s_ < 256; ++s_) { if (!readable(t_ + 4 * s_)) break; if (m32(t_ + 4 * s_) == x.t) return true; } return false; };   /* fs27 */\n'
  '        const bool com = v && y.n && x.a[0] == y.a[0] && readable(x.a[0]) && ((!y.ecx && getenv("ORA_COM_LOOSE")) || has_t_(x.a[0]) || (vt(x.a[0]) && !vt(x.ecx)));'),
])
print('patched com ecx', d)
# (13) fs28 (mutation test 17.12 night): a dropped "isNil = 0" in makeNode (A1C100 & co.) was NOT flagged: the block comes from the exe CRT's
#     small-block heap (malloc BF9F1A) or our pool (take -> ora_block), carved from memory that exists below the start's heap top, so (8b) never
#     poisoned it. Now every block handed out DURING a poison run is filled at allocation time: CRT malloc (heap_take), HeapAlloc without
#     HEAP_ZERO_MEMORY (not the shared pool: both sides reuse its old blocks alike): run P 0x5A, run Z 0, the exe's other-fill run 0x5A.
patch('rt.cpp', [
 ('static void heap_take(Cpu& c) { const u32 ask = m32(c.esp + 4); giant_(ask); x32::core_fn(0xBF9F1A)(c);',
  'static void heap_take(Cpu& c) { const u32 ask = m32(c.esp + 4); giant_(ask); x32::core_fn(0xBF9F1A)(c); if (fs_alloc_fill >= 0 && c.eax && ask && ask < 0x1000000) memset(&m8(c.eax), fs_alloc_fill, ask);'),
 ('const u32 p = gmalloc(a(2), a(1) & 8); if (g_note_blocks) block_made(p, a(2));',
  'const u32 p = gmalloc(a(2), a(1) & 8); if (p && !(a(1) & 8) && fs_alloc_fill >= 0 && a(2) < 0x1000000) memset(&m8(p), fs_alloc_fill, a(2)); if (g_note_blocks) block_made(p, a(2));'),
 ('extern "C" void ora_block(void* p, unsigned n, int made) { if (fs_pool_self) return;',
  'extern "C" { int fs_alloc_fill = -1; }   /* fs28 (our pool take is not filled: the exe pool take BD1120 runs unhooked; both reuse old blocks the same way) */ extern "C" void ora_block(void* p, unsigned n, int made) { if (fs_pool_self) return;'),
])
patch('cmp.cpp', [
 ('static void fresh_fill_(u8 heapv, int lowv) {', 'extern "C" int fs_alloc_fill;\nstatic void fresh_fill_(u8 heapv, int lowv) { fs_alloc_fill = heapv;'),
 ('    fs_low_fill = -1; restore_start();', '    fs_low_fill = -1; fs_alloc_fill = -1; restore_start();'),
])
patch('cmp.cpp', [
 ('static bool fill_rerun() {', 'extern "C" int fs_alloc_fill;\nstatic bool fill_rerun() {'),
 ('g_ref = nullptr; g_note_blocks = false; fsg::side = 0; const int s = run(g_fill_fn, c, BUDGET);', 'g_ref = nullptr; g_note_blocks = false; fsg::side = 0; const int fa_ = fs_alloc_fill; fs_alloc_fill = 0x5A; const int s = run(g_fill_fn, c, BUDGET); fs_alloc_fill = fa_;   /* fs28: the exe\'s blocks of this run get the other fill too */'),
])
print('patched alloc fill', d)
