// fast_particles.cpp - vertex ranges of the particle models (modern_algos_1312 p4, claude3 13/12; the only way since finish6_fx_1412).
//
// AF63A0 runs about 620 times per frame on the main thread and the pool helpers at once. Each call takes a range of the game's one 16 MB dynamic vertex buffer (count of
// LIVE particles * 224 bytes). The game's own Lock / Unlock held one critical section C = [[F8C274]+30h] (inside the renderer, +19F4h) over everything and copied the whole
// range. Here: the range is taken from the buffer's write cursor under C (a few ns), no D3D9 call; the 64-bit host fills it from particle records (particles64.cpp).
//
// Why this is the same as before:
// - C protects the buffer object PB: +8/+0C list of logical streams, +1Ch write cursor, +20h open locks, +24h lock count; plus the list of the render service that
//   B0D170 appends to. Its other takers: 70A710 (flags), B2D99B (rewind at the frame start), B4BD53 / B4B636 (stream register / unregister), B33611 (destructor).
//   The cursor, +24h and B0D170 are still done under C here. +20h goes +1 and -1 with nobody reading it in between (only B4B9D0, B4BA00 and the constructors
//   touch it), so both are left out. The logical stream (+8, +5Ch, +64h) belongs to one model and a model is built by one thread.
// - The null device's Lock does nothing for this buffer but add the offset: dynamic buffers keep one block for life (R6 frees static ones only).
// - Order in the ring: the records are complete before AF63A0 returns, so before the job counts as done, and the main thread records the draw after the jobs. Ranges never
//   overlap until the rewind, which runs after the jobs as today.
#include "ultra.h"
#include "../../shared/ipc/fast_particles.h"
#include <atomic>

namespace ultra::r4shadow { uint8_t* BufDirect(const void* vb, uint32_t* bytes); }   // r4shadow.cpp: memory of a dynamic buffer of the null device, nullptr = not one
using u32 = uint32_t;
namespace ultra::fastpt { struct Range { u32 stream, phys, vb, stride, quads, at, size; uint8_t* mem; }; }
using ultra::fastpt::Range;

namespace {
std::atomic<u32> g_builds, g_none, g_quads, g_flagAsk, g_flagSkip, g_reg;

inline u32& D(u32 a) { return *reinterpret_cast<u32*>(static_cast<uintptr_t>(a)); }
template <class T = void> T* P(u32 a) { return reinterpret_cast<T*>(static_cast<uintptr_t>(a)); }

void LogLine(const char* why) {
    ultra::Log("fast_particles%s: ranges for %u models (none: %u), quads taken %u | flag ranges known %u asked %u", why, g_builds.load(), g_none.load(), g_quads.load(), g_flagSkip.load(), g_flagAsk.load());
    ultra::Log("BSPCHECK fast_particles_calls=%u fast_particles_bad=%u", g_builds.load(), g_none.load());
}
void AtExit() { LogLine(" (end)"); }

// the game's lock object: CRITICAL_SECTION (24 bytes) + its own recursion counter at +18h, changed only by the owner
struct GameCs {
    u32 cs;
    explicit GameCs(u32 c) : cs(c) { EnterCriticalSection(P<CRITICAL_SECTION>(cs)); ++D(cs + 0x18); }
    ~GameCs() { --D(cs + 0x18); LeaveCriticalSection(P<CRITICAL_SECTION>(cs)); }
    GameCs(const GameCs&) = delete; GameCs& operator=(const GameCs&) = delete;
};

// stream 0 of a geometry ([geometry+64h]) when it is exactly the kind we know: streaming logical stream B49980 / B49A80 on a dynamic D3D9 vertex buffer B4BA00 / B4B9D0
bool Known(u32 geometry, Range& r) {
    if (!geometry || !(r.stream = D(geometry + 0x64))) return false;
    const u32 sv = D(r.stream);
    if (D(sv + 0x10) != 0xB49980 || D(sv + 0x14) != 0xB49A80 || (D(r.stream + 0x60) & 0xF000u) != 0x1000u || !(r.phys = D(r.stream + 0x58))) return false;
    const u32 pv = D(r.phys);
    if (D(pv + 8) != 0xB4BA00 || D(pv + 0x0C) != 0xB4B9D0 || !(D(r.phys + 0x14) & 0x1000u) || !(r.vb = D(r.phys + 0x28))) return false;
    r.stride = D(D(r.stream + 0x68) + 0xCC);
    r.size = r.quads * 4u * r.stride;
    u32 bytes = 0;
    r.mem = ultra::r4shadow::BufDirect(P(r.vb), &bytes);
    return r.mem && r.stride == 56 && bytes == D(r.phys + 0x18);
}
bool None(u32 m, const char* why, u32 a, u32 b) {
    if (++g_none <= 40) ultra::Log("fast_particles: no range: %s (model %08X, %08X %08X)", why, m, a, b);
    return false;
}
}  // namespace

namespace ultra::fastpt {
// main: geometry +1B4h, quads +1F4h, write pointer +1C0h;  alternate stream: +1C8h, +1F0h, +1D0h
bool Take(u32 m, Range* main, Range* alt) {
    if (!g_reg.exchange(1)) {
        ultra::CompRegister("fast_particles", "replace", [](ultra::CompStats& s) { s.calls = g_builds.load(); s.fallback = 0; s.bad = g_none.load(); });
        ultra::AddFlush(&AtExit);
    }
    Range* const r[2] = {main, alt};
    const u32 geometry[2] = {D(m + 0x1B4), D(m + 0x1C8)}, pointer[2] = {0x1C0, 0x1D0};
    main->quads = D(m + 0x1F4); alt->quads = D(m + 0x1F0);
    if ((++g_builds & 0x1FFFF) == 0) LogLine("");
    const u32 service = D(0xF8C274), cs = service ? D(service + 0x30) : 0;
    if (!cs) return None(m, "no render service lock", 0, 0);
    if (*P<const volatile uint8_t>(0x108D6DC)) return None(m, "renderer guard on", geometry[0], geometry[1]);   // the "renderer optional guard" of B49980 / B49A80
    for (u32 k = 0; k < 2; ++k) if (r[k]->quads && !Known(geometry[k], *r[k])) return None(m, "vertex stream of another kind", k, geometry[k]);
    GameCs c(cs);
    u32 phys = 0, at = 0;
    for (Range* q : r) {
        if (!q->quads) continue;
        if (q->phys != phys) { phys = q->phys; at = D(phys + 0x1C); }
        const u32 cap = D(phys + 0x18);
        if (at > cap || q->size > cap - at) return None(m, "buffer full", at, q->size);   // nothing changed yet
        q->at = at; at += q->size;
    }
    for (u32 k = 0; k < 2; ++k) {
        const Range& q = *r[k];
        if (!q.quads) continue;
        D(q.phys + 0x1C) = q.at + q.size;   // B4BA9F
        ++D(q.phys + 0x24);                 // B4BA54
        D(q.stream + 0x64) = q.quads * 4u;  // B499EA
        D(q.stream + 0x5C) = q.at;          // B4BA91
        D(q.stream + 8) = D(m + pointer[k]) = reinterpret_cast<uintptr_t>(q.mem) + q.at;
        g_quads += q.quads;
    }
    if (alt->quads) reinterpret_cast<void(__thiscall*)(u32, u32, u32)>(0xB0D170)(D(0xF8D39C), m, geometry[1]);   // AF6513
    return true;
}
void Release(const Range& r) { D(r.stream + 8) = 0; }   // B49AD6
}  // namespace ultra::fastpt

// 70A710 asks VirtualQuery about the locked range once per ms (cave CE1C00); a range the null device has just handed out needs no question
extern "C" int __cdecl fp_flag_ok(unsigned stream, unsigned ptr, unsigned bytes) {
    const u32 phys = D(stream + 0x58), vb = phys ? D(phys + 0x28) : 0;
    u32 total = 0;
    const uint8_t* const mem = vb && D(D(stream) + 0x10) == 0xB49980 ? ultra::r4shadow::BufDirect(P(vb), &total) : nullptr;
    const u32 at = ptr - static_cast<u32>(reinterpret_cast<uintptr_t>(mem));
    if (!mem || at > total || bytes > total - at) { ++g_flagAsk; return 0; }   // inside the buffer's own block: committed and writable for the buffer's life
    ++g_flagSkip;
    return 1;
}
