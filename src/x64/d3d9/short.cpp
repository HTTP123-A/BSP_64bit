// short.cpp - the short way of one draw. The exe's function 00B44750 goes through some 30 calls into the renderer class and the device for each draw; modules/render_core/short_path.cpp (made for
// the 32-bit mod, unchanged) works out the same device calls directly and leaves the renderer's own notes as the long way leaves them. This file is its other half: it carries the calls out, under one lock.
// [d3d9] short_path=1 short way, 2 = the long way draws and every call is compared with what the short way would have made (lines "short_path" in the log); short_groups = 1 shadow + 2 reflection + 4 drsh + 8 scene (15)
// short_ab=N: N frames short, N frames long, in turn. Anything it does not know (skins, instances, new classes) goes the long way by itself.
#include "../clean/gen_src/modules/render_core/short_path.cpp"
#include "short.h"
#include "../clean/asmx64.h"
#include "direct.h"
#include "ring.h"
#include <atomic>
#include <algorithm>
namespace x32::gfx {
sp::Program* g_capture; bool g_short;
static DWORD g_captureThread;
static void tape_call(const sp::Op& o, const void* c, u32 floats); static bool g_tapeAll;
void capture(u8 kind, u32 a, u32 b, u32 c, u32 d, u32 e, u32 g, const void* p, u32 floats) {
    if (g_tapeAll) { tape_call({kind, 0, 0, 0, a, b, c, d, e, g, p}, p, floats); return; }
    sp::Program* const q = g_capture; if (!q || GetCurrentThreadId() != g_captureThread || q->n >= sp::kMaxOps - 1) return;
    sp::Op& o = q->op[q->n++]; o = {kind, 0, 0, 0, a, b, c, d, e, g, p};
    if (floats) { if (q->nConsts + (int)floats > sp::kMaxConstFloats) { o.kind = sp::OK_NONE; return; } memcpy(q->consts + q->nConsts, p, floats * 4); o.p = q->consts + q->nConsts; q->nConsts += floats; }
}
namespace {
u64 g_submits, g_submitTicks, g_shortTicks, g_longs, g_longTicks;       // cost of the two ways since the last line in the log
// the count of an object goes up and down here and not through two guest calls; the last one gone: the exe's own function
sp::W invoke(sp::W target, sp::W self, const sp::W* a, sp::W n) {
    if (n == 1 && target == m32(sp::lay::kAddRef)) return (u32)_InterlockedIncrement(gp<long>(a[0]));
    if (n == 1 && target == m32(sp::lay::kRelease)) return (u32)_InterlockedDecrement(gp<long>(a[0]));
    const unsigned short saved = asm_cw(); const u32 r = asm_calli(target, self, 0, a, (int)n); asm_setcw(saved); return r;
}
sp::W thread() { return GetCurrentThreadId(); }
template <class T> T* host(const void* p) { return p ? static_cast<T*>(object((u32)(uintptr_t)p, Kinds<T>::m)) : nullptr; }
void carry_out(Dev* d, const sp::Op& o) {
    switch (o.kind) {
    case sp::OK_STREAM: stream(d, o.a, host<Buf>(o.p), o.b, o.c); break;
    case sp::OK_FREQ: freq(d, o.a, o.b); break;
    case sp::OK_DECL: set_decl(d, host<Decl>(o.p)); break;
    case sp::OK_INDICES: indices(d, host<Buf>(o.p)); break;
    case sp::OK_RS: set_rs(d, o.a, o.b); break;
    case sp::OK_SS: set_ss(d, o.a, o.b, o.c); break;
    case sp::OK_TEX: set_tex(d, o.a, host<Obj>(o.p)); break;
    case sp::OK_VS: set_vs(d, host<Shader>(o.p)); break;
    case sp::OK_PS: set_ps(d, host<Shader>(o.p)); break;
    case sp::OK_VSC: vsc(d, o.a, o.p, o.b); break;
    case sp::OK_PSC: psc(d, o.a, o.p, o.b); break;
    case sp::OK_CLIP: clip(d, o.a, (const u32*)o.p); break;
    case sp::OK_DRAW_IDX: draw_idx(d, o.a, (s32)o.b, o.c, o.d, o.e, o.g); break;
    case sp::OK_DRAW: draw(d, o.a, o.c, o.g); break;
    default: break;                                                // OK_ENGINE_DRAW: a note for a recorder of the 32-bit mod
    }
}
bool submit(const sp::Program& q) {
    if (ring::drop) return false;
    const u64 t0 = __rdtsc(); Lock l; Dev* const d = device_at((u32)(uintptr_t)q.device);
    for (int i = 0; i < q.n; ++i) carry_out(d, q.op[i]);
    ++g_submits; g_submitTicks += __rdtsc() - t0;
    return true;
}
void begin_capture(sp::Program* out) { g_captureThread = GetCurrentThreadId(); g_capture = out; }
void end_capture() { g_capture = nullptr; }
}
}
#include "short_many.h"
namespace x32::gfx {
static void tape_call(const sp::Op& o, const void* c, u32 floats) { tape(o, c, floats); }
bool short_start() {                                               // with the device. false = off
    const int mode = cfg("short_path", 0); if (!mode) return false;
    sp::test::SetGuest(0, invoke, thread); sp::g_recorder = {submit, nullptr, begin_capture, end_capture, nullptr, &g_generation};
    sp::Settings s{}; s.mode = mode; s.groups = (unsigned)cfg("short_groups", 15); s.checkFrames = cfg("short_check_frames", 0); s.ab = cfg("short_ab", 0); s.fastSpecial = cfg("short_special", 1); s.log = glog;
    sp::Configure(s); if (sp::g_on) many_start(); g_tapeAll = g_check; return sp::g_on != 0;
}
void short_draw(u32 pass, u32 entry, u32 arg, void (*longWay)(u32, u32, u32)) {
    const u64 before = g_submits, t0 = __rdtsc(); sp::Bind(pass, entry, arg, longWay); const u64 dt = __rdtsc() - t0;
    if (g_submits != before) g_shortTicks += dt; else { ++g_longs; g_longTicks += dt; }
}
static void say_cost(double ms) {                                  // every 600 frames
    static u32 frames; static u64 t0; static double sum; if (!frames) { t0 = __rdtsc(); sum = 0; } else sum += ms;
    if (++frames <= 600) return; const double us = (__rdtsc() - t0) / (sum * 1000), n = frames - 1;
    glog("short way: %.2f ms a frame; short %.0f draws a frame, %.2f us each (%.2f of it recording); long %.0f draws, %.2f us each", sum / n, g_submits / n, g_submits ? g_shortTicks / us / g_submits : 0, g_submits ? g_submitTicks / us / g_submits : 0, g_longs / n, g_longs ? g_longTicks / us / g_longs : 0);
    many_say(us, n); frames = 0; g_submits = g_submitTicks = g_shortTicks = g_longs = g_longTicks = 0;
}
void short_frame() {                                               // the game's thread, once a frame
    static LARGE_INTEGER f, before; LARGE_INTEGER n; if (!f.QuadPart) QueryPerformanceFrequency(&f); QueryPerformanceCounter(&n); const double ms = before.QuadPart ? (n.QuadPart - before.QuadPart) * 1000.0 / f.QuadPart : 0; before = n;
    static u32 last = ~0u; const u32 g = m32(0xE188A8), s = g >= 0x10000 ? m32(g + 0x5D4) : ~0u;
    if (s != last) { if (last == 0x0D) sp::ReleaseAll("mission ended"); if (s == 0x0D) sp::OnMissionStart(); last = s; }
    sp::OnFrame(ms); say_cost(ms);
}
void short_reset() { sp::ReleaseAll("device reset"); }
void short_report() { sp::LogStats(true); }
}
// B10.7: recompiled for the English log lines of the included gen_src text (the object cache did not see that include change)
