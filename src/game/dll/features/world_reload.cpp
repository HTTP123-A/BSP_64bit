// world_reload.cpp - gun reload timers owned by BSP.exe, the worker's side (claude_sub world_projectiles, 14/12/2026).
// The exe has one setter of a barrel's timer ([gun+414h][i], full time [gun+418h][i]): 0x72CF00, already our C++; and one countdown, the gun's
// fixed-step tick 0x72D130, already our C++ too. Both call the two hooks below (function pointers, set at the start and never taken back):
//   SetHook        every setter call that is not the countdown (shot, rearm, mode change, load ..) -> one event for BSP.exe
//   CountdownHook  t >= 0: the next value comes from BSP.exe's table (common\world_shots_link.h: ReloadNext). Never waits, never asks.
//                  Computed here instead, with the same formula, counted by reason: no answer (first step after a set, several steps at once), a reload
//                  power-up (the setter divides by its modifier), no BSP.exe (the game was started directly, or BSP.exe is gone). The first two send
//                  an event with the result.
// No switch. Flights: compare A108 + A109 204,166 countdowns, own A108L2 35,970, wrong 0. Needs [guns] enabled=1, else an ERROR line.
// Runs on the job threads of the fixed step. New writes into exe memory: none (the same word gets the same value the setter would store).
#include "world_reload.h"
#include <stdio.h>
#include "ultra.h"

extern "C" void(__cdecl* volatile bsp_gun_countdown)(unsigned gun, float dt);                 // modules\guns\src\guns_game32.cpp
extern "C" void(__cdecl* volatile bsp_reload_set)(unsigned gun, unsigned barrel);             // modules\weapon\src\weapon_game32.cpp
extern "C" void __fastcall weapon32_barrel_reload_raw(unsigned gun, unsigned, unsigned barrel, unsigned tBits, unsigned both);   // 0x72CF00

namespace ultra::wshots::reload {
namespace {
using namespace ::wshots;
Block* volatile g_b;                                  // nullptr = no BSP.exe; the jobs read it once per gun
volatile bool g_called; uint32_t g_frames;
struct alignas(64) Count { uint32_t hit, miss, power, alone, at, pad[11]; } g_n[32];   // one line per thread (nearly): plain adds, statistics only
constexpr uint32_t kFltMax = 0x7F7FFFFF, kDt = 0x3D4CCCCD;                // 0.05f, the fixed step
constexpr uint32_t kModOn = 0xE0C978, kMods = 0xF88C30, kStep = 0xF876B0;

inline uint32_t R(uint32_t a) { return *reinterpret_cast<const volatile uint32_t*>(a); }
inline float F(uint32_t b) { float f; memcpy(&f, &b, 4); return f; }
inline uint32_t B(float f) { uint32_t b; memcpy(&b, &f, 4); return b; }
inline bool PowerUp() { return *reinterpret_cast<const volatile uint8_t*>(kModOn) && R(R(kMods) + 0xE8); }   // the setter would divide by the reload modifier

void Event(Block& b, uint32_t gun, uint32_t i, uint32_t why) {
    const uint32_t timers = R(gun + 0x414);
    if (!timers) return;                                                    // gun still being built (menu, A103 crash): no timer, nothing to own
    const uint32_t at = timers + 4 * i, n = static_cast<uint32_t>(InterlockedIncrement(reinterpret_cast<volatile long*>(&b.h.reloadHead))) - 1;
    ReloadEvent& e = b.ev[n & (kReloadRing - 1)];
    e.seq = 0; _ReadWriteBarrier();
    e.key = gun; e.index = i; e.why = why; e.addr = at; e.left = R(at); e.step = R(kStep);
    StoreRelease(&e.seq, n + 1);
}
void __cdecl SetHook(unsigned gun, unsigned i) { if (Block* const b = g_b) Event(*b, gun, i, kRlSet); }

// the setter with t > 0 only removes the "ready" effect of the barrel: nothing to remove = only the store is left
inline bool NoEffect(uint32_t gun, uint32_t i) {
    const uint32_t b = R(gun + 0x3E4), n = b ? (R(gun + 0x3E8) - b) >> 2 : 0;
    return !n || (i < n && !R(b + 4 * i));
}
void __cdecl CountdownHook(unsigned gun, float dt) {
    Block* const b = g_b; Count* c = nullptr; int power = -1;
    const ReloadSet* set = nullptr; uint32_t first = 0;                    // looked up at the first counting barrel
    if (!g_called) g_called = true;
    _mm_prefetch(reinterpret_cast<const char*>(gun + 0x3E4), _MM_HINT_T0);
    for (uint32_t i = 0; static_cast<int32_t>(i) < static_cast<int32_t>(R(gun + 0x448)); i++) {
        const uint32_t timers = R(gun + 0x414);
        if (!timers) return;                                               // gun still being built: no timer, nothing to count
        const uint32_t at = timers + 4 * i, old = R(at); const float t = F(old);
        if (t < 0.f || t != t) continue;                                   // as 0x72D130
        const uint32_t own = B(t - dt);
        if (old == kFltMax) { weapon32_barrel_reload_raw(gun, 0, i, own, 0); continue; }   // no ammunition: the value does not move
        if (!c) {
            c = &g_n[(GetCurrentThreadId() >> 2) & 31];
            const uint32_t use = b ? b->h.rlSet : 0;
            if (use - 1 < 2) {                                             // the jobs go through the guns in walk order (backwards): the next gun is near the last
                const ReloadSet& s = b->set[use - 1]; const uint32_t n = s.n < kGunCap ? s.n : kGunCap, g = FindNear(s.gun, n, gun, c->at);
                if (g < n) {
                    set = &s; c->at = g; first = s.first[g];
                    _mm_prefetch(reinterpret_cast<const char*>(s.row + first - 8), _MM_HINT_T0);   // never faults
                }
            }
        }
        if (!b) { weapon32_barrel_reload_raw(gun, 0, i, own, 0); c->alone++; continue; }
        if (power < 0) power = PowerUp() || B(dt) != kDt;
        if (power) { weapon32_barrel_reload_raw(gun, 0, i, own, 0); c->power++; Event(*b, gun, i, kRlPower); continue; }
        uint32_t v = 0;
        if (!set || first + i >= kBarrelCap || !ReloadNext(set->row[first + i], old, v)) { weapon32_barrel_reload_raw(gun, 0, i, own, 0); c->miss++; Event(*b, gun, i, kRlMiss); continue; }
        c->hit++;
        if (F(v) > 0.f && NoEffect(gun, i)) *reinterpret_cast<volatile uint32_t*>(at) = v;
        else weapon32_barrel_reload_raw(gun, 0, i, v, 0);
    }
}
void Report(const char* when) {
    uint32_t s[4] = {};
    for (const Count& c : g_n) { s[0] += c.hit; s[1] += c.miss; s[2] += c.power; s[3] += c.alone; }
    static const Header none{};
    const Block* const b = g_b; const Header& h = b ? b->h : none;
    Log("%sworld_reload %s: countdowns answered by BSP.exe=%u computed_here=%u (no answer %u, power-up %u, no BSP.exe %u) events=%u | BSP.exe: applied %u lost %u, barrels %u counting %u, rows equal %u off %u held %u",
        *when ? "" : "BSPCHECK ", *when ? when : "at exit", s[0], s[1] + s[2] + s[3], s[1], s[2], s[3], h.reloadHead, h.rlEvents, h.rlLost, h.rlBarrels, h.rlActive, h.rlRowEqual, h.rlRowOff, h.rlRowHeld);
}
void Flush() { Report(""); }
}  // namespace

void Install() {
    bsp_reload_set = &SetHook; bsp_gun_countdown = &CountdownHook;
    AddFlush(&Flush);
}
void Link(Block* b) {
    g_b = b;
    Log(b ? "world_reload: gun reload timers counted by BSP.exe, the worker writes its values" : "world_reload: no BSP.exe: the gun reload timers are counted in this DLL (same formula)");
}
void FrameEnd(bool guns) {
    if (Block* const b = g_b) {
        uint32_t s[4] = {};
        for (const Count& c : g_n) { s[0] += c.hit; s[1] += c.miss; s[2] += c.power; s[3] += c.alone; }
        b->h.rlHit = s[0]; b->h.rlMiss = s[1]; b->h.rlPower = s[2];
    }
    if (guns && ++g_frames == 100 && !g_called) Log("ERROR world_reload: guns in the world for 100 steps and not one gun tick in C++: needs [guns] enabled=1 (now %d): the exe counts the reload timers itself", IniInt("guns", "enabled", 0));
    static DWORD last = GetTickCount();
    if (ReportMs() && GetTickCount() - last > ReportMs()) { last = GetTickCount(); Report("so far"); }
}

}  // namespace ultra::wshots::reload
