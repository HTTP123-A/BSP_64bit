// ballistic.cpp - [ballistic] replace=1 for x64: flight of a shell 0x6E6490, bomb 0x6E1300, torpedo 0x857480, hit test 0x84C430. The calculations are
// modules\ballistic\src\bal_core.h, unchanged; this file only does what adapter32\bal_replace.cpp does around them in the 32-bit game.
#include "modules/ballistic/src/bal_core.h"
#include "modules/weapon64/weapon64_hooks.h"
#include "x64/reg_common.inc"
namespace ultra { int IniInt(const char*, const char*, int); bool HookFn(const char*, uintptr_t, const uint8_t*, size_t, x32::Fn); }
extern "C" const Weapon64Hooks* volatile weapon64_flight_hooks = nullptr;   // clean flight code, set by dll\\features\\weapon64.cpp ([world_shots] weapon_flight)
namespace ballistic64 {
inline bool Clean(uint32_t what, uint32_t e, float step, bool after) { const Weapon64Hooks* const h = weapon64_flight_hooks; return h && h->flight && h->flight(what, e, step, after); }
using u32 = uint32_t;
inline float BF(u32 b) { float f; memcpy(&f, &b, 4); return f; }
inline u32 U(u32 a) { return x32::m32(a); }
u32 CallGuest(u32 target, u32 ecx, u32 edx, const u32* args, u32 n) { u32 a = 0, d = 0; double f = 0; int left = 0; x32::asm_call(target, ecx, edx, x32::Regs{target}, args, int(n), 1, a, d, f, left); return a; }
float CallGuestF(u32 target, u32 ecx, u32 edx, const u32* args, u32 n) { u32 a = 0, d = 0; double f = 0; int left = 0; x32::asm_call(target, ecx, edx, x32::Regs{target}, args, int(n), 2, a, d, f, left); return float(f); }
float X87Sin(float x) { return float(x32::asm_sin(x)); }
float X87Cos(float x) { return float(x32::asm_cos(x)); }
float CrtAtan2(float y, float x) {                                        // 0xBF701A takes both from the x87 stack
    x32::Cpu& c = *x32::cur(); x64::push_st0(c, y); return float(x32::asm_crt(0xBF701A, x));
}
float ExeAsin(float x) { u32 a; memcpy(&a, &x, 4); return CallGuestF(0x42CF10, 0, 0, &a, 1); }
#include "modules/ballistic/adapter32/bal_live.h"
int32_t WorldMode() { return int32_t(U(U(0xE188A8) + 0x1FE4)); }
u32 Ocean() { return U(U(0xE188A8) + 0x19F0); }
bool Gate(u32 off) { return x32::m8(0xE0C978) && U(U(0xF88C30) + off); }
const bal::Mem kMem{nullptr, 0};
const bal::Host kHost{&kLiveHost};

void Bullet(x32::Cpu& c) {
    x64::Keep k(c, 4); const u32 rec = c.ecx - 0x244, keepEax = c.eax; const float step = x32::mf(c.esp + 4);
    if (Clean(0, rec, step, false)) { c.eax = keepEax; return; }
    if (x64::pc53(c)) bal::bullet_tick_6e6490<double>(kMem, kHost, rec, step, WorldMode()); else bal::bullet_tick_6e6490<bal::F24>(kMem, kHost, rec, step, WorldMode());
    Clean(0, rec, step, true);
    c.eax = keepEax;
}
void Bomb(x32::Cpu& c) {
    const u32 rec = c.ecx - 0x3E4, keepEax = c.eax;
    if (U(U(rec) + 0x1A4) != 0x6E2800) { x32::core_fn(0x6E1300)(c); return; }   // another bomb law than the stock one: the port does not know it
    x64::Keep k(c, 4); const float step = x32::mf(c.esp + 4); const bool g130 = Gate(0x130), g13c = Gate(0x13C);
    if (Clean(1, rec, step, false)) { c.eax = keepEax; return; }
    if (x64::pc53(c)) bal::bomb_tick_6e1300<double>(kMem, kHost, rec, step, WorldMode(), Ocean(), g130, g13c); else bal::bomb_tick_6e1300<bal::F24>(kMem, kHost, rec, step, WorldMode(), Ocean(), g130, g13c);
    Clean(1, rec, step, true);
    c.eax = keepEax;
}
void Torpedo(x32::Cpu& c) {
    x64::Keep k(c, 4); const u32 self = c.ecx, keepEax = c.eax; const float dt = x32::mf(c.esp + 4); const bool g130 = Gate(0x130), g13c = Gate(0x13C);
    if (Clean(2, self, dt, false)) { c.eax = keepEax; return; }
    if (x64::pc53(c)) bal::torpedo_swim_857480<double>(kMem, kHost, self, dt, Ocean(), g130, g13c); else bal::torpedo_swim_857480<bal::F24>(kMem, kHost, self, dt, Ocean(), g130, g13c);
    Clean(2, self, dt, true);
    c.eax = keepEax;
}
void Sweep(x32::Cpu& c) {
    x64::Keep k(c, 44); const u32 cl = c.ecx, dx = c.edx; u32 a[11]; float from[3], to[3];
    memcpy(a, x32::gp(c.esp + 4), 44); memcpy(from, a, 12); memcpy(to, a + 3, 12);
    if (const Weapon64Hooks* const h = weapon64_flight_hooks; h && h->hitTest && h->hitTest(uint8_t(cl), uint8_t(dx), a, &c.eax)) return;
    c.eax = x64::pc53(c) ? bal::sweep_84c430<double>(kMem, kHost, uint8_t(cl), dx, from, to, a[6], a[7], a[8], a[9], WorldMode(), Ocean())
                         : bal::sweep_84c430<bal::F24>(kMem, kHost, uint8_t(cl), dx, from, to, a[6], a[7], a[8], a[9], WorldMode(), Ocean());
}
const bool g_at = (x32::at_install([] {
    if (!ultra::IniInt("ballistic", "enabled", 0) || !ultra::IniInt("ballistic", "replace", 0)) return;
    if (ultra::IniInt("ballistic", "bullet", 1)) ultra::HookFn("ballistic shell", 0x6E6490, nullptr, 0, &Bullet);
    if (ultra::IniInt("ballistic", "bomb", 1)) ultra::HookFn("ballistic bomb", 0x6E1300, nullptr, 0, &Bomb);
    if (ultra::IniInt("ballistic", "torpedo", 1)) ultra::HookFn("ballistic torpedo", 0x857480, nullptr, 0, &Torpedo);
    if (ultra::IniInt("ballistic", "sweep", 1)) ultra::HookFn("ballistic hit test", 0x84C430, nullptr, 0, &Sweep);
}, 204), true);
}
