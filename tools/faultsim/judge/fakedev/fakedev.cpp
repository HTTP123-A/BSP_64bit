// fakedev.cpp - fault sim (17.12): a FAKE DIRECT3D 9 DEVICE for the judge, so that render functions can be judged.
// Two halves, both end in the judge's call log (cmp.cpp note/answer), which compares exe and C++ call by call (target, arguments):
// 1. exe side (fd_call, called by rt.cpp ext() before answer()): a COM call into the facade's stubs (the guest vtables of our d3d9 facade,
//    seen in a dump as 1000xxxx) is recognised by kind + slot. Create* hands out FAKE objects (guest heap: +0 vtable with the facade's own
//    stub addresses, +4 count, +8 'FAKE', +12 the facade mark, +16.. size/usage/format/pool, +32 guest memory of the data), Lock gives
//    host-backed guest memory (fake objects: their own; objects of the dump: one block per object and run), Unlock/GetDesc/AddRef/Release
//    answer like Direct3D. The call is still logged by answer(); only eax, the popped words and the out-pointers are ours.
//    Stub layout: slot i of kind k = base + stride * (start(k) + i), learned per run from the device at [[F8D394] + 1A10] (dump) and checked
//    on all 119 device slots; nothing is recognised when that does not hold (made-up states: answer() as before).
// 2. C++ side (namespace x32::gfx, the functions of d3d9/direct.h that draw_calls.cpp & co call instead of COM): each one makes the SAME
//    guest COM call the exe makes (target = the device's own vtable slot, arguments pushed on the guest stack) through ext(), so both sides
//    produce comparable call streams; the memory written (counters, state caches, vertex data) is compared by the judge as usual.
// Switch: ORA_FAKEDEV=0 turns half 1 off (half 2 has no switch: without it these rows do not link). ORA_FAKEDEV_LOG=1 prints what it sees.
#include "int.h"
namespace ori {
namespace fd {
enum { K_D3D, K_DEV, K_SC, K_TEX, K_CUBE, K_VOL3, K_SURF, K_VOL, K_VB, K_IB, K_DECL, K_VS, K_PS, K_QUERY, K_N };   // = d3d9/facade.h Kind (tables built in this order)
static const u32 N[K_N] = {17, 119, 10, 22, 22, 22, 17, 11, 14, 14, 5, 5, 5, 8};   // methods per table, d3d9_vtables.inc
static const u32 MARK = 0x39443364, FAKE = 0x454B4146, RENDERER = 0x00F8D394, DEVOFF = 0x1A10, TOTAL = 291;
static const u32 INVALIDCALL = 0x8876086Cu;
static u32 start(int k) { u32 s = 0; for (int i = 0; i < k; ++i) s += N[i]; return s; }
static bool on() { static const int e = getenv("ORA_FAKEDEV") ? atoi(getenv("ORA_FAKEDEV")) : 1; return e != 0; }
static bool logging() { static const bool e = getenv("ORA_FAKEDEV_LOG") != nullptr; return e; }
static bool rd(u32 a) { return a >= 0x10000 && readable(a) && readable(a + 3); }
static u32 take(u32 n) { const u32 m = gmalloc(n, true); if (m && g_note_blocks) block_made(m, n); return m; }   // a block of the run like HeapAlloc's: compare() looks into it
                                                                                                            // (without the note a block made in the run is skipped as 'only one side has it')
static int g_ok = -1; static u32 g_base = 0, g_stride = 0, g_tab[K_N]; static std::map<u32, std::pair<u32, u32>> g_dbuf;   // dump object -> guest block, bytes (this run)
static void learn() {
    g_ok = 0; if (!rd(RENDERER)) return; const u32 r = m32(RENDERER); if (!rd(r + DEVOFF)) return; const u32 d = m32(r + DEVOFF); if (!rd(d + 12) || m32(d + 12) != MARK) return;
    const u32 vt = m32(d); if (!rd(vt) || !rd(vt + 4 * 118)) return; const u32 s = m32(vt + 4) - m32(vt); if (!s || s > 64) return; const u32 b = m32(vt) - s * N[K_D3D];
    for (u32 i = 0; i < N[K_DEV]; ++i) if (m32(vt + 4 * i) != b + s * (N[K_D3D] + i)) return;
    g_base = b; g_stride = s; g_ok = 1; if (logging()) fprintf(stderr, "fakedev: device %08X, stubs from %08X every %u bytes\n", d, b, s);
}
static u32 table(int k) { if (!g_tab[k]) { const u32 t = take(4 * N[k]); if (!t) return 0; for (u32 i = 0; i < N[k]; ++i) m32(t + 4 * i) = g_base + g_stride * (start(k) + i); g_tab[k] = t; } return g_tab[k]; }
static u32 make(int k, u32 bytes, u32 usage, u32 fmt, u32 pool, u32 w = 0, u32 h = 0) {
    const u32 o = take(64), vt = table(k); if (!o || !vt) return 0; m32(o) = vt; m32(o + 4) = 1; m32(o + 8) = FAKE; m32(o + 12) = MARK;
    m32(o + 16) = bytes; m32(o + 20) = usage; m32(o + 24) = fmt; m32(o + 28) = pool; m32(o + 36) = w; m32(o + 40) = h; if (bytes) { const u32 m = take(std::min(bytes, 0xC00000u)); if (!m) return 0; m32(o + 32) = m; } return o; }
static bool fake(u32 o) { return rd(o + 12) && m32(o + 8) == FAKE && m32(o + 12) == MARK; }
static u32 dump_mem(u32 o, u32 need) {   // a buffer of the dump: its bytes live in the host (not in the dump); one zeroed guest block per object and run
    if (!need) need = 0x40000; auto i = g_dbuf.find(o); if (i != g_dbuf.end() && i->second.second >= need) return i->second.first;
    const u32 m = take(std::min(need, 0xC00000u)); if (!m) return 0; if (i != g_dbuf.end()) memcpy(&m8(m), &m8(i->second.first), i->second.second); g_dbuf[o] = {m, need}; return m; }
}
void fd_reset() { fd::g_ok = -1; for (auto& t : fd::g_tab) t = 0; fd::g_dbuf.clear(); }   // rt.cpp enter(): every run starts from the same guest memory
bool fd_call(Cpu& c, u32 t) {
    using namespace fd; if (!on()) return false; if (g_ok < 0) learn(); if (g_ok != 1 || t < g_base || (t - g_base) % g_stride) return false;
    const u32 g = (t - g_base) / g_stride; if (g >= TOTAL) return false; int k = 0; while (k + 1 < K_N && g >= start(k + 1)) ++k; const u32 slot = g - start(k);
    const u32 e0 = c.esp, self = m32(e0 + 4); if (!rd(self) || !rd(m32(self) + 4 * slot) || m32(m32(self) + 4 * slot) != t) return false;   // a real call through the object's own table
    auto a = [&](u32 i) -> u32 { return m32(e0 + 4 + 4 * i); }; const bool mine = fake(self); u32 words = 0, eax = 0; std::vector<std::pair<u32, u32>> out;   // out: words written behind out-pointers
    switch (k * 1000 + slot) {
    case K_DEV * 1000 + 26: case K_DEV * 1000 + 27: {   // CreateVertexBuffer / CreateIndexBuffer (Length, Usage, FVF|Format, Pool, ppBuffer, pShared)
        words = 7; if (a(1) > 0xC00000) { eax = 0x8876017Cu; break; } const u32 o = make(slot == 26 ? K_VB : K_IB, a(1), a(2), a(3), a(4)); if (!o || !rd(a(5))) eax = INVALIDCALL; else out.push_back({a(5), o}); break; }   // > 12 MB: D3DERR_OUTOFVIDEOMEMORY (made-up sizes)
    case K_DEV * 1000 + 23: {   // CreateTexture (W, H, Levels, Usage, Format, Pool, ppTexture, pShared): level 0 at 4 bytes a pixel
        words = 9; const u64 n = (u64)a(1) * a(2) * 4; const u32 o = n && n <= 0xC00000 ? make(K_TEX, (u32)n, a(4), a(5), a(6), a(1), a(2)) : 0; if (!o || !rd(a(7))) eax = INVALIDCALL; else out.push_back({a(7), o}); break; }
    case K_DEV * 1000 + 86: { words = 3; const u32 o = make(K_DECL, 0, 0, 0, 0); if (!o || !rd(a(2))) eax = INVALIDCALL; else out.push_back({a(2), o}); break; }   // CreateVertexDeclaration
    case K_VB * 1000 + 11: case K_IB * 1000 + 11: {   // Lock (Offset, Size, ppbData, Flags)
        words = 5; const u32 off = a(1), n = a(2); u32 m = 0; if (mine) { const u32 b = m32(self + 16); m = off <= b && (!n || n <= b - off) ? m32(self + 32) : 0; } else m = dump_mem(self, n ? off + n : 0);
        if (!m || !rd(a(3))) eax = INVALIDCALL; else out.push_back({a(3), m + off}); break; }
    case K_VB * 1000 + 12: case K_IB * 1000 + 12: words = 1; break;   // Unlock
    case K_VB * 1000 + 13: case K_IB * 1000 + 13: {   // GetDesc: {Format, Type, Usage, Pool, Size[, FVF]}
        if (!mine) return false; words = 2; const u32 p = a(1); if (!rd(p)) { eax = INVALIDCALL; break; } const bool vb = k == K_VB;
        out.push_back({p, vb ? 100u : m32(self + 24)}); out.push_back({p + 4, vb ? 3u : 4u}); out.push_back({p + 8, m32(self + 20)}); out.push_back({p + 12, m32(self + 28)}); out.push_back({p + 16, m32(self + 16)}); if (vb) out.push_back({p + 20, m32(self + 24)}); break; }
    case K_TEX * 1000 + 19: {   // LockRect (Level, pLockedRect, pRect, Flags): fake textures only (a texture of the dump has no known size)
        if (!mine) return false; words = 5; const u32 lv = a(1), w = std::max(1u, m32(self + 36) >> std::min(lv, 31u)); if (lv >= 16 || !rd(a(2))) { eax = INVALIDCALL; break; } out.push_back({a(2), w * 4}); out.push_back({a(2) + 4, m32(self + 32)}); break; }
    case K_TEX * 1000 + 20: if (!mine) return false; words = 2; break;   // UnlockRect
    default:
        if (mine && slot <= 2 && k != K_DEV) { words = slot ? 1 : 3; if (slot == 1) eax = m32(self + 4) += 1; else if (slot == 2) eax = m32(self + 4) = m32(self + 4) ? m32(self + 4) - 1 : 0; else { eax = 0x80004002u; if (rd(a(2))) out.push_back({a(2), 0}); } break; }   // IUnknown of a fake object
        return false;
    }
    answer(c, t);   // the call goes into the log like every answered call (same on both sides); its made-up eax and pops are replaced
    for (auto& w : out) m32(w.first) = w.second; c.eax = eax; c.esp = e0 + 4 + 4 * words;
    if (logging()) fprintf(stderr, "fakedev: kind %d slot %u this %08X%s -> %08X (args %X %X %X %X %X)\n", k, slot, self, mine ? " (fake)" : "", out.empty() ? eax : out[0].second, a(1), a(2), a(3), a(4), a(5));
    if (logging() && mine && slot == 12 && m32(self + 32)) { const u32 m = m32(self + 32); fprintf(stderr, "fakedev:   bytes %08X %08X %08X %08X .. +100: %08X %08X\n", (u32)m32(m), (u32)m32(m + 4), (u32)m32(m + 8), (u32)m32(m + 12), (u32)m32(m + 0x100), (u32)m32(m + 0x104)); }
    return true;
}
}
namespace ori {
// made-up renderers are nearly always "no drawing now" (+1D90 / +1D8A not 0): the draw rows would never reach the device. 3 cases in 4 draw.
static void draws_on(Cpu&, u32 self) { if (self >= 0x10000 && fd::rd(self + 0x1D90) && (m32(self + 0x1D90) & 3)) { m32(self + 0x1D90) = 0; m8(self + 0x1D8A) = 0; } }
static HandSetup g_draw1{0x00B21B40, draws_on, nullptr}, g_draw2{0x00B24010, draws_on, nullptr};
static const bool g_draws = (g_draw1.next = g_hand, g_draw2.next = &g_draw1, g_hand = &g_draw2, true);
}
// ---- 2. C++ side: d3d9/direct.h of the judge (fakedev/direct.h) -> the same guest COM call as the exe
namespace x32::gfx {
struct Obj; struct Dev; struct Decl; struct Shader; struct Buf;
struct Lock { Lock(); ~Lock(); }; Lock::Lock() {} Lock::~Lock() {}
Obj* object(u32 g, u32) { return (Obj*)(uintptr_t)g; }
static u32 G(const void* p) { return (u32)(uintptr_t)p; }
static int32_t com(const void* dev, u32 slot, std::initializer_list<u32> args) {   // push the words, return address 0, call the device's own slot through ext()
    Cpu& c = *ori::cur(); const u32 self = G(dev), t = m32(m32(self) + 4 * slot), sp = c.esp, cx = c.ecx, dx = c.edx;
    static const u32 plant = getenv("ORA_FAKEDEV_PLANT") ? (u32)strtoul(getenv("ORA_FAKEDEV_PLANT"), nullptr, 0) : ~0u;   // self-test: the C++ side passes argument 1 + 1 for this device slot: the judge must say diff
    const u32 n = (u32)args.size(); u32 i = 0; for (u32 v : args) m32(sp - 4 * (n - i)) = v + (i == 0 && slot == plant), ++i; m32(sp - 4 * (n + 1)) = self; m32(sp - 4 * (n + 2)) = 0; c.esp = sp - 4 * (n + 2); c.ecx = 0;   // ecx 0: a stdcall through a vtable, ecx means nothing (cmp_calls: the object is argument 1)
    ori::ext(c, t); const u32 r = c.eax; c.esp = sp; c.ecx = cx; c.edx = dx; return (int32_t)r;
}
int32_t set_rs(Dev* d, u32 state, u32 value) { return com(d, 57, {state, value}); }
int32_t set_ss(Dev* d, u32 sampler, u32 type, u32 value) { return com(d, 69, {sampler, type, value}); }
int32_t set_tex(Dev* d, u32 sampler, Obj* texture) { return com(d, 65, {sampler, G(texture)}); }
int32_t set_decl(Dev* d, Decl* x) { return com(d, 87, {G(x)}); }
int32_t set_vs(Dev* d, Shader* s) { return com(d, 92, {G(s)}); }
int32_t set_ps(Dev* d, Shader* s) { return com(d, 107, {G(s)}); }
int32_t vsc(Dev* d, u32 first, const void* c, u32 count) { return com(d, 94, {first, G(c), count}); }
int32_t psc(Dev* d, u32 first, const void* c, u32 count) { return com(d, 109, {first, G(c), count}); }
int32_t stream(Dev* d, u32 i, Buf* b, u32 offset, u32 stride) { return com(d, 100, {i, G(b), offset, stride}); }
int32_t freq(Dev* d, u32 i, u32 v) { return com(d, 102, {i, v}); }
int32_t clip(Dev* d, u32 i, const u32* plane) { return com(d, 55, {i, G(plane)}); }
int32_t indices(Dev* d, Buf* b) { return com(d, 104, {G(b)}); }
int32_t draw(Dev* d, u32 type, u32 start, u32 count) { return com(d, 81, {type, start, count}); }
int32_t draw_idx(Dev* d, u32 type, s32 base, u32 minIndex, u32 vertices, u32 start, u32 count) { return com(d, 82, {type, (u32)base, minIndex, vertices, start, count}); }
}
