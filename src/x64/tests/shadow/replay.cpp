// replay.cpp - real calls of the running game (rec_rt.cpp) made again: the translated exe function and our C++ on the same copy of the game's memory; results, registers and every memory word are compared.
// Built on the oracle of fn_tools/ora (its cmp.cpp is included, patched by build_replay.py). replay.exe DIR SHOT PART PARTS [--va HEX] [--trace] [--not HEX,HEX] [--export FILE --most N]
#include "ora_cmp.cpp"
#if defined(_WIN32)
#define NOMINMAX
#include <windows.h>
#undef OK
#endif
#include <thread>
#include <d3d9.h>
namespace x32 { void clean_report(); void own_first(); void hooks_to_table(); struct Cov { u32 va; Fn fn; int first, n; }; extern const Cov cov_table[]; extern unsigned char cov_now[]; extern u32 g_stub0; extern std::vector<std::string> g_stubn; }
namespace ori {
bool load_memory(const char* fn, std::string& err);
struct Rec { u32 magic, bytes, fun, va, shot, tid, nth, chunks, fs, wide, r1, r2; };
struct Fun { u32 va; std::string module, name; Fn fn = nullptr; const x32::Cov* cov = nullptr; bool mine = false, skip = false; u32 eq = 0, nw = 0, rnd = 0, bad = 0, drop[8] = {}, sent = 0; std::vector<u8> seen; std::string why; };
void set_base(u32 page, const u8* d); void tracing(bool on); extern std::vector<u32> g_read;
// blocks the function under test took from the pool or gave back, in each of the two runs: what lies in a block that is free at the end does not matter, and two blocks with the same content are the same block
struct Block { u32 n; bool wasFree, free; }; typedef std::map<u32, Block> Blocks; static Blocks g_now, g_exe, g_cpp;
static void pool_take(Cpu& c) { const u32 n = m32(c.esp + 4); x32::core_fn(0xBD1120)(c); auto i = g_now.insert({c.eax, {n, true, false}}).first; i->second.free = false; i->second.n = n; }
static void pool_put(Cpu& c) { const u32 p = m32(c.esp + 4), n = m32(c.esp + 8); x32::core_fn(0xBD1510)(c); if (p) { auto i = g_now.insert({p, {n, false, true}}).first; i->second.free = true; i->second.n = n; } }
void heap_free(u32 p) { if (p > 0x10000 && readable(p - 16)) g_now.insert({p, {m32(p - 16), false, true}}).first->second.free = true; }
static const Block* in(const Blocks& b, u32 a, u32* at = nullptr) { auto i = b.upper_bound(a); if (i == b.begin()) return nullptr; --i; if (at) *at = i->first; return a - i->first < i->second.n ? &i->second : nullptr; }
static bool dead_byte(u32 a) { const Block *x = in(g_exe, a), *y = in(g_cpp, a); if (!x && !y) return false; const bool fx = x ? x->free : y->wasFree, fy = y ? y->free : x->wasFree; return fx && fy; }
static bool dead(u32 w) { const u32 x = word(1, w) ^ word(2, w); for (u32 i = 0; i < 4; ++i) if (x >> 8 * i & 0xFF && !dead_byte((w & ~3u) + i)) return false; return true; }   // byte by byte: blocks for short texts start at any address
static bool pool_state(u32 a) { const u32 p = m32(0x1090AA8); return p && a - (p + 0x6ACFCC) < 0x2004D8; }   // which free block comes next: follows from what was taken
static bool twins(u32 w, u32 x, u32 y) { u32 p, q; const Block *a = in(g_exe, x, &p), *b = in(g_cpp, y, &q); if (!a || !b || a->free || b->free || x - p != y - q || a->n != b->n) return false; for (u32 i = 0; i < a->n; i += 4) if (word(1, p + i) != word(2, q + i)) return false; for (u32 i = 0; i < a->n; i += 4) { g_skip.insert(p + i); g_skip.insert(q + i); } return true; }
static const int STEPS = 6000000;
static std::string place(u32 a, const Cpu& c) {   // what lies at this address, seen from the call
    if (a >= g_slo && a < g_slo + 0x100000 && a >= g_entry) return fmt("caller's frame %d bytes above the return address", (int)(a - g_entry)); if (a < IMAGE_END) return fmt("global %X", a); if (a >= HEAP && a < HEAP + HEAPN) return fmt("newly allocated +%X", a - HEAP);
    if (a - c.ecx < 0x4000) return fmt("this+%X", a - c.ecx); for (u32 i = 1; i < 9; ++i) { const u32 v = m32(g_entry + 4 * i); if (v > 0x10000 && a - v < 0x2000) return fmt("argument %u +%X", i, a - v); } if (c.edx > 0x10000 && a - c.edx < 0x1000) return fmt("edx+%X", a - c.edx);
    for (u32 o = 0; o < 0x1000; o += 4) if (tracked(c.ecx + o) && c.ecx > 0x10000) { const u32 v = m32(c.ecx + o); if (v > 0x10000 && a - v < 0x1000) return fmt("[this+%X]+%X", o, a - v); } return fmt("%X", a);
}
// ---- what Windows, Direct3D and the sound library answer: success, the right number of arguments taken off, memory to write into. The calls are noted: both sides must make the same ones
template <class R, class I, class... P> constexpr u32 words_of(R (__stdcall I::*)(P...)) { return 1 + sizeof...(P); }
static const std::map<std::string, u32>& com() { static std::map<std::string, u32> m; if (m.empty()) {
#define TABLE(I)
#define END
#define M(I, f) m[#I "::" #f] = words_of(&I::f);
#include "../../d3d9/d3d9_vtables.inc"
#undef M
#undef TABLE
#undef END
    } return m; }
static std::map<std::string, u32> g_vt; static u32 g_room = 0; static const u32 ROOM = 0x600000;
static void host_memory() { std::string last; for (size_t i = 0; i < x32::g_stubn.size(); ++i) { const std::string& n = x32::g_stubn[i]; const size_t k = n.find("::"); if (n.compare(0, 9, "IDirect3D") || k == n.npos) continue; const std::string f = n.substr(0, k); u32& v = g_vt[f]; if (!v) { v = gmalloc(0x400, true); m32(v) = v + 16; last = f; m32(v + 8) = 0; } m32(v + 16 + 4 * m32(v + 8)) = x32::g_stub0 + 8 * (u32)i; m32(v + 8) = m32(v + 8) + 1; } g_room = gmalloc(ROOM, true); }
struct Answer { u32 t, eax, edx, pops; std::string name; std::vector<std::pair<u32, std::string>> wr; }; static std::vector<Answer> g_answers;   // what they answered, for the export
bool host_answer(Cpu& c, u32 t, const std::string& name) {
    static const std::map<std::string, u32> pops = {
#include "pops.inc"
    };
    u32 words = 0; const auto q = com().find(name); if (q != com().end()) words = q->second; else { std::string l = name; for (char& x : l) x = (char)tolower((u8)x); auto i = pops.find(l); if (i == pops.end()) if (const size_t k = l.find('!'); k != l.npos) i = pops.find(l.substr(k + 1)); if (i == pops.end()) return false; words = i->second; }
    const auto a = [&](u32 i) -> u32& { return m32(c.esp + 4 + 4 * i); }; Call k{}; k.t = t; k.n = std::min(words, 14u); k.ret = m32(c.esp); k.pops = 4 * words; for (u32 i = 0; i < k.n; ++i) { k.a[i] = a(i); k.at[i + 1] = peek(a(i)); } g_log.push_back(k); u32 r = 0; Answer an{t, 0, 0, 4 * words, name, {}}; const auto put = [&](u32 p, u32 v) { m32(p) = v; an.wr.push_back({p, std::string((const char*)&v, 4)}); };
    if (q != com().end()) { const std::string f = name.substr(name.find("::") + 2), I = name.substr(0, name.find("::")); const auto out = [&](u32 i, const char* kind) { if (a(i) && g_vt.count(kind)) put(a(i), g_vt[kind]); };
        if (f == "Lock") put(a(3), g_room); else if (f == "LockRect") { const u32 p = I == "IDirect3DSurface9" ? a(1) : I == "IDirect3DCubeTexture9" ? a(3) : a(2); put(p, 4096); put(p + 4, g_room); } else if (f == "LockBox") { put(a(2), 1024); put(a(2) + 4, 65536); put(a(2) + 8, g_room); }
        else if (f == "CreateVertexBuffer") out(5, "IDirect3DVertexBuffer9"); else if (f == "CreateIndexBuffer") out(5, "IDirect3DIndexBuffer9"); else if (f == "CreateTexture") out(7, "IDirect3DTexture9"); else if (f == "CreateCubeTexture") out(6, "IDirect3DCubeTexture9"); else if (f == "CreateVolumeTexture") out(8, "IDirect3DVolumeTexture9");
        else if (f == "CreateRenderTarget" || f == "CreateDepthStencilSurface") out(7, "IDirect3DSurface9"); else if (f == "CreateOffscreenPlainSurface") out(5, "IDirect3DSurface9"); else if (f == "GetSurfaceLevel" || f == "GetRenderTarget") out(2, "IDirect3DSurface9"); else if (f == "GetDepthStencilSurface") out(1, "IDirect3DSurface9"); else if (f == "GetBackBuffer") out(I == "IDirect3DDevice9" ? 4 : 3, "IDirect3DSurface9");
        else if (f == "CreateQuery") out(2, "IDirect3DQuery9"); else if (f == "CreateVertexDeclaration") out(2, "IDirect3DVertexDeclaration9"); else if (f == "CreateVertexShader") out(2, "IDirect3DVertexShader9"); else if (f == "CreatePixelShader") out(2, "IDirect3DPixelShader9"); else if (f == "AddRef" || f == "Release") r = 1; else if (f == "GetDevice") return false;
    } else if (name.find("esumeThread") != name.npos || name.find("esumethread") != name.npos) r = 1; else if (name.find("xinput") != name.npos || name == "#2") r = 1167;
    c.eax = r; c.ecx = 0xC1C1C1C1; c.edx = 0xD1D1D1D1; c.esp += 4 + 4 * words; an.eax = r; an.edx = c.edx; g_answers.push_back(an); return true;
}
// the recorded cases for the oracle on the Ubuntu machine, format BSPCASE1: see case_format.txt
struct Export { FILE* f = nullptr; std::string cases; std::map<std::string, u32> pages; std::vector<const std::string*> order; std::map<u32, std::pair<std::string, u32>> fns; u32 n = 0;
    Export(const char* fn) { if (fn) f = fopen(fn, "wb"); }
    static void w(std::string& s, const void* p, size_t k) { s.append((const char*)p, k); } static void w(std::string& s, u32 v) { w(s, &v, 4); }
    bool add(u32 va, u32 nth, const std::string& m, const std::string& name, const Cpu& c, u32 fs, const std::set<u32>& P, const std::vector<Answer>& A) {
        for (u32 p : P) if (p >= 0x70000000u) return false; std::string s; w(s, va); w(s, nth); for (auto* t : {&m, &name}) { w(s, (u32)t->size()); w(s, t->data(), t->size()); } w(s, &c.eax, 32); w(s, c.top); w(s, (u32)c.cw); w(s, (u32)c.sw); w(s, (u32)c.fl); w(s, c.df); w(s, c.st, 64); w(s, c.x, 128); w(s, fs); w(s, (u32)P.size());
        for (u32 p : P) { std::string d((const char*)&m8(p), 4096); auto i = pages.insert({std::move(d), (u32)pages.size()}); if (i.second) order.push_back(&i.first->first); w(s, p); w(s, i.first->second); }
        w(s, (u32)A.size()); for (auto& a : A) { fns[a.t] = {a.name, a.pops}; w(s, a.t); w(s, a.eax); w(s, a.edx); w(s, (u32)a.wr.size()); for (auto& x : a.wr) { w(s, x.first); w(s, (u32)x.second.size()); w(s, x.second.data(), x.second.size()); } } w(cases, (u32)s.size()); cases += s; ++n; return true; }
    void finish() { if (!f) return; std::string h = "BSPCASE1"; w(h, (u32)order.size()); w(h, (u32)fns.size()); w(h, n); fwrite(h.data(), 1, h.size(), f); for (auto* p : order) fwrite(p->data(), 1, 4096, f); h.clear(); for (auto& x : fns) { w(h, x.first); w(h, x.second.second); w(h, (u32)x.second.first.size()); h += x.second.first; } fwrite(h.data(), 1, h.size(), f); fwrite(cases.data(), 1, cases.size(), f); fclose(f); } };
static int work(int ac, char** av) {
    setvbuf(stdout, nullptr, _IOFBF, 1 << 16); const std::string D = av[1]; const u32 shot = atoi(av[2]), part = atoi(av[3]), parts = atoi(av[4]); u32 only = 0, most = 6; const char* out = nullptr; std::set<u32> without; bool trace = false; for (int i = 5; i < ac; ++i) { if (!strcmp(av[i], "--va")) only = strtoul(av[++i], 0, 16); else if (!strcmp(av[i], "--not")) without = hexes(av[++i]); else if (!strcmp(av[i], "--export")) out = av[++i]; else if (!strcmp(av[i], "--most")) most = atoi(av[++i]); else if (!strcmp(av[i], "--trace")) trace = true; }
    std::string e; if (!load("C:/BSP/Battlestation Pacifics/MOD/agents/sub/guest64/obj/bsp_guest.exe", e) || !load_recipes("C:/BSP/Battlestation Pacifics/MOD/agents/sub/fn_tools/ora/recipes.txt")) { fprintf(stderr, "replay: %s\n", e.c_str()); return 2; }
    hooks_window(true); x32::hooks_to_table(); hooks_window(false); x32::own_first();
    if (FILE* f = fopen((D + "/stubs.tsv").c_str(), "r")) { char l[300]; fgets(l, 300, f); g_stub0 = strtoul(l, 0, 10); while (fgets(l, 300, f)) { l[strcspn(l, "\r\n")] = 0; g_stubn.push_back(l); } fclose(f); }
    std::vector<Fun> F; if (FILE* f = fopen((D + "/functions.tsv").c_str(), "r")) { char l[900]; while (fgets(l, 900, f)) { Fun x; std::vector<std::string> p; for (char* q = l; q;) { char* t = strchr(q, '\t'); p.push_back(std::string(q, t ? t - q : strlen(q))); q = t ? t + 1 : nullptr; } x.va = strtoul(p[1].c_str(), 0, 16); x.module = p[2]; x.name = p[3]; F.push_back(x); } fclose(f); }
    std::map<u32, std::vector<Rep*>> by; for (Rep* r = x32::g_rep; r; r = r->next) by[r->va].push_back(r); std::map<u32, const x32::Cov*> cv; for (auto* c = x32::cov_table; c->va; ++c) cv[c->va] = c;
    for (auto& x : F) { for (Rep* r : by[x.va]) if (r->module == x.module && r->name == x.name && !x.fn) x.fn = r->fn; x.cov = cv.count(x.va) ? cv[x.va] : nullptr; }
    if (!load_memory((D + "/mem_" + av[2] + ".dmp").c_str(), e)) { fprintf(stderr, "replay: %s\n", e.c_str()); return 2; }
    hooks_window(true); host_memory(); hooks_window(false); put_fn(0xBD1120, pool_take); put_fn(0xBD1510, pool_put);
    FILE* f = fopen((D + "/calls_" + av[2] + ".bin").c_str(), "rb"); if (!f) return 2; setvbuf(f, nullptr, _IOFBF, 4 << 20); std::vector<u8> b; u32 head[3], order = 0; Export ex(out); for (size_t i = 0; i < F.size(); ++i) { F[i].mine = only ? F[i].va == only : i % parts == part; F[i].skip = without.count(F[i].va) != 0; }
    while (fread(head, 12, 1, f) == 1) {
        if (head[0] == 0x00474150u) { b.resize(head[1] - 12); if (fread(b.data(), 1, b.size(), f) != b.size()) break; cool(); for (u32 i = 0; i < head[2]; ++i) { u32 a; memcpy(&a, &b[4100 * (size_t)i], 4); set_base(a, &b[4100 * (size_t)i + 4]); } continue; }
        if (head[0] != 0x43455253u) break; Rec r; memcpy(&r, head, 12); Cpu c; if (fread((u8*)&r + 12, sizeof r - 12, 1, f) != 1 || fread((void*)&c, sizeof c, 1, f) != 1) break; ++order; if (r.fun >= F.size()) continue; Fun& x = F[r.fun]; if (!x.mine || x.skip) continue;
        printf("BEGIN\t%u\t%08X\n", order, x.va); fflush(stdout); Fn core = x32::core_fn(x.va); if (x.cov) core = x.cov->fn; if (!x.fn || !core) continue; c.user = nullptr; cool();
        g_entry = c.esp; g_slo = g_entry & ~4095u; for (int z = 0; z < 48 && tracked(g_slo - 4096); ++z) g_slo -= 4096; if (!tracked(g_entry)) { ++x.drop[WILD]; continue; }
        x32::g_fs = tracked(r.fs) ? r.fs : TEB; g_argn = 4 * std::max(rec(x.va).pops / 4, rec(x.va).nargs); g_mode = DEEP; g_seed = order; const size_t h0 = snap_start(); g_c0 = c; g_watch = 0; const bool trying = x.va == 0xBD1120 || x.va == 0xBD1510;
        if (trying) { put_fn(0xBD1120, x32::core_fn(0xBD1120)); put_fn(0xBD1510, x32::core_fn(0xBD1510)); } const auto over = [&] { if (trying) { put_fn(0xBD1120, pool_take); put_fn(0xBD1510, pool_put); } };
        if (x.cov) { memset(x32::cov_now + 2 * x.cov->first, 0, 2 * x.cov->n); x.seen.resize(2 * x.cov->n); } g_now.clear(); int s = run(core, c, STEPS); if (s == OK && bad_stack(x.va, c)) { s = WILD; g_note = "(stack bytes of a virtual call unknown)"; } const End A = take(c, s); snap_end(h0); g_exe = g_now;
        if (trace) printf("call %u thread %u: ecx %08X edx %08X args %08X %08X %08X; exe %s; eax %08X; %d steps\n", r.nth, r.tid, g_c0.ecx, g_c0.edx, (u32)m32(g_entry + 4), (u32)m32(g_entry + 8), (u32)m32(g_entry + 12), how(A, false).c_str(), A.c.eax, STEPS - x32::g_budget);
        if (s != OK) { if (!x.drop[s]++) x.why += how(A, false) + "; "; over(); continue; } bool fresh = !x.cov && x.sent < 2; if (x.cov) for (size_t z = 0; z < x.seen.size(); ++z) if (x32::cov_now[2 * x.cov->first + z] && !x.seen[z]) x.seen[z] = 1, fresh = true;
        restore_start(); Cpu q = g_c0; g_ref = &A.log; g_now.clear(); const int s2 = run(x.fn, q, STEPS * 2); g_cpp = g_now; g_ref = nullptr; const End B = take(q, s2); std::string kind, d; u32 temp = 0, more = 0; std::string pl; double tol = 0; bool rounded = false; g_skip.clear();
        for (int turn = 0; turn < 400; ++turn) {   // word by word: what does not matter is passed over
            g_watch = 0; d = compare(x.va, A, B, nullptr, tol, false, kind); if (d.empty()) break; const u32 w = g_watch;
            if (w) { const u32 ex_ = word(1, w), cp = word(2, w); if (dead(w) || pool_state(w) || twins(w, ex_, cp)) { ++temp; g_skip.insert(w); continue; } }
            if (tol == 0) { tol = 2e-4; rounded = true; if (trace || !x.rnd) pl = d; continue; } if (!w) break;
            const u32 was = word(0, w), ex_ = word(1, w), cp = word(2, w); if (!more) pl.clear(); if (more++ < 6) pl += fmt("{%s: %s -> exe %s, C++ %s} ", place(w, g_c0).c_str(), val(was).c_str(), val(ex_).c_str(), val(cp).c_str()); g_skip.insert(w); if (more > 12) break; }
        g_skip.clear(); g_watch = 0;
        if (more || !d.empty()) { if (x.bad++ < 4 || trace) printf("DIFF\t%08X\t%u\t%s\t%s\t%s\n", x.va, r.nth, kind.c_str(), more ? fmt("memory, %u words%s", more, more > 12 ? " and more" : "").c_str() : d.c_str(), pl.c_str()); }
        else if (rounded) { if (!x.rnd++ || trace) printf("ROUND\t%08X\t%u\t%s\n", x.va, r.nth, pl.c_str()); }
        else { g_newmem = true; d = compare(x.va, A, B, nullptr, 2e-4, false, kind); g_newmem = false; if (d.empty()) ++x.eq; else if (!x.nw++ || trace) printf("NEWMEM\t%08X\t%u\t%s\n", x.va, r.nth, d.c_str()); g_watch = 0; }
        if (out && (fresh || more) && x.sent < most) {   // once more, every page closed: which pages do the two runs touch?
            restore_start(); g_read.clear(); Cpu t = g_c0; tracing(true); g_answers.clear(); run(core, t, STEPS); std::vector<Answer> ans = g_answers; restore_start(); Cpu t2 = g_c0; run(x.fn, t2, STEPS * 2); tracing(false); std::set<u32> P(g_read.begin(), g_read.end()); for (auto& h : g_hot) P.insert(h.va); restore_start(); if (ex.add(x.va, r.nth, D, x.name, g_c0, r.fs, P, ans)) ++x.sent; }
        over();
    }
    for (auto& x : F) if (x.mine && (x.eq || x.nw || x.rnd || x.bad || !x.why.empty())) { std::string sv; for (u8 z : x.seen) sv += z ? '1' : '0'; printf("END\t%08X\t%s\t%s\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%s\t%s\n", x.va, x.module.c_str(), x.name.c_str(), x.eq + x.nw, x.rnd, x.bad, x.drop[FAULT], x.drop[TIMEOUT], x.drop[WILD], x.drop[THROWN] + x.drop[EXITED] + x.drop[TRAP] + x.drop[OTHER], sv.c_str(), x.why.substr(0, 300).c_str()); }
    ex.finish();
    printf("DONE\n"); fflush(stdout); return 0;
}
}
int main(int ac, char** av) { if (!getenv("ORA_CHILD")) return ori::relaunch(); int r = 0; std::thread t([&] { r = ori::work(ac, av); fflush(stdout); }); t.join(); return r; }
