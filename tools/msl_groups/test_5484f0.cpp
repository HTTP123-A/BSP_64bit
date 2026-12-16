// test_5484f0.cpp - 005484F0 HudWeaponGroupScreen_Update: the port as it is now (reads weapons/weapon_groups.h) against a snapshot of
// the port before (ref_5484f0.inc), offline. Random screens, groups 0..7, every key / hold combination, PC24 and PC53:
// same game calls (address, object, arguments, kind), same memory afterwards.
#define _CRT_SECURE_NO_WARNINGS
namespace guns { inline unsigned pc_bits_now() { return 0; } }
#include "weapon_more5_a.h"
namespace weapon { namespace w5a {
#include "ref_5484f0.inc"
}}
#include <cstdio>
#include <cstring>
#include <map>
#include <random>
#include <vector>

using guns::u32;
using guns::u8;
using guns::CallRet;

namespace {
struct Call {
    u32 target, ecx, kind;
    std::vector<u32> args;
    bool operator==(const Call& o) const { return target == o.target && ecx == o.ecx && kind == o.kind && args == o.args; }
};
struct World {
    std::map<u32, u8> mem;
    std::vector<Call> calls;
    u32 seed = 0;
    std::map<u32, u32> input;   // action -> bit 0 pressed, bit 1 held, bit 2 repeat fired
};
u32 mix(u32 h, u32 v) {   // murmur3 finaliser over h ^ v: every bit of the answer depends on every input bit
    h ^= v * 0xCC9E2D51u; h ^= h >> 16; h *= 0x85EBCA6Bu; h ^= h >> 13; h *= 0xC2B2AE35u; h ^= h >> 16; return h;
}

struct FakeEnv {
    World* w;
    u32 next = 0x7F000000;   // locals
    u8 r8(u32 a) { auto it = w->mem.find(a); return it == w->mem.end() ? 0 : it->second; }
    guns::u16 r16(u32 a) { return guns::u16(r8(a) | (r8(a + 1) << 8)); }
    u32 r32(u32 a) { return r8(a) | (r8(a + 1) << 8) | (r8(a + 2) << 16) | (u32(r8(a + 3)) << 24); }
    float rf(u32 a) { const u32 v = r32(a); float f; std::memcpy(&f, &v, 4); return f; }
    void w8(u32 a, u8 v) { w->mem[a] = v; }
    void w16(u32 a, guns::u16 v) { w8(a, u8(v)); w8(a + 1, u8(v >> 8)); }
    void w32(u32 a, u32 v) { for (int i = 0; i < 4; ++i) w8(a + i, u8(v >> (8 * i))); }
    void wf(u32 a, float v) { u32 b; std::memcpy(&b, &v, 4); w32(a, b); }
    u32 local_mark() { return next; }
    void local_release(u32 m) { next = m; }
    u32 local(u32 n) { const u32 a = next; next += (n + 15u) & ~15u; return a; }
    CallRet call(u32 target, u32 ecx, const u32* args, int n, int kind, u32 edx = 0) {
        w->calls.push_back({target, ecx, (u32)kind, std::vector<u32>(args, args + n)});
        if (edx) w->calls.back().args.push_back(edx);
        using namespace weapon::w5a;
        if (target == A_INPUT_WAS_PRESSED) return {w->input[args[0]] & 1u, 0.0};
        if (target == A_INPUT_IS_HELD) return {(w->input[args[0]] >> 1) & 1u, 0.0};
        if (target == A_INPUT_REPEAT_FIRED) return {(w->input[args[0]] >> 2) & 1u, 0.0};
        u32 h = w->seed;
        h = mix(h, target); h = mix(h, ecx);
        for (int i = 0; i < n; ++i) h = mix(h, args[i]);
        if (kind == 2) return {h & 0xFFFFFF00u, double((int)(h % 7) - 3)};   // st0: -3..3
        // answers: low byte 0/1 (the booleans), the rest an address in the world (0x20000000..) so pointers stay readable
        return {0x20000000u | (h & 0x0FFF0000u) | (h & 1u), 0.0};
    }
};

// a random world: the screen, its units and the globals the function reads; everything else reads as 0
World build(std::mt19937& rng, u32 group, u32 keys) {
    World w;
    w.seed = rng();
    FakeEnv e{&w};
    auto pick = [&](u32 n) { return rng() % n; };
    using namespace weapon::w5a;
    const u32 s = 0x10000000, units = 0x10001000, player = 0x10002000, hud = 0x10003000, game = 0x10004000;
    e.w32(s + 0x40, 0x10005000);
    e.w32(s + 0x24, 1 + pick(3));
    e.w32(s + 0x20, units);
    for (u32 i = 0; i < 3; ++i) e.w32(units + i * 0x18 + 0x14, i == 0 || pick(2) ? 0x10010000 + i * 0x1000 : 0);
    e.w32(A_G_PLAYER, player);
    e.w32(A_G_HUD, hud);
    e.w32(A_G_GAME, game);
    e.w32(s + 0x44, group);
    for (u32 o : {0xD4u, 0xD5u, 0xD6u, 0x100u, 0x108u, 0x109u}) e.w8(s + o, (u8)pick(2));
    for (u32 o = 0x5C; o < 0xD0; o += 4) e.w32(s + o, pick(3) ? 0x10020000 + o : 0);
    e.w32(s + 0x54, pick(2) ? 0x10030000 : 0);
    e.w8(player + 0x5D, (u8)(pick(4) == 0));
    e.w8(player + 0x5E, (u8)(pick(4) == 0));
    for (u32 o : {0x4Cu, 0x7Cu, 0x80u, 0x84u, 0x8Cu, 0xBCu, 0xC0u, 0xCCu}) e.w32(hud + o, 0x10040000 + o * 0x10);
    e.w32(e.r32(hud + 0x4C) + 0x30, pick(2));
    e.w32(e.r32(hud + 0x4C) + 0x40, pick(2) ? 0x10050000 : 0);
    e.w32(game + 0x19CC, 0x10060000);
    e.w32(0x10060000 + 4, 0x10061000);
    e.w32(0x10061000 + 8, 1 + pick(2));
    e.w32(0x10070000 + 0x174, 0x100A0000);                 // a plane launched by the ship: kind 4..7, with a carrier record
    e.w32(0x100A0000 + 8, 4 + pick(5));
    e.w32(0x10070000 + 0x21C, pick(4) ? 0x100B0000 : 0);
    e.w32(0x10061000 + 4, 0x10070000);
    e.w32(0x10060000 + 0x21C, 1 + pick(2));
    e.w32(0x10060000 + 0x224, 0x10080000);
    e.w32(0x10080000 + 8, 0x10090000);
    e.w32(0x10090000 + 0x3BC, pick(4) ? player : 0);
    e.wf(A_G_TIME, 100.0f);
    e.wf(s + 0x104, float(pick(200)));
    // keys: bit i of "keys" -> action i of this list pressed / held / repeat
    const u32 actions[] = {0x99, 0x9B, 0x9C, 0x9D, 0x9E, 0x9F, 0x4B, 0xEC};
    for (u32 i = 0; i < 8; ++i) w.input[actions[i]] = (keys >> i & 1) ? (1u | (pick(2) << 1) | (pick(2) << 2)) : (pick(4) == 0 ? 2u : 0u);
    w.calls.clear();
    return w;
}
}  // namespace

int main() {
    std::mt19937 rng(5484);
    int checks = 0, fails = 0;
    using namespace weapon::w5a;
    const u32 watch[] = {A_HUD_SELECT_GROUP, A_HUD_STEP_GROUP, A_FRONTEND_PUSH_REQUEST, A_HUD_ORBIT_CAMERA, A_HUD_RESET_ORBIT_CAMERA,
                         A_GUI_SET_LOCAL_Y, A_AIM_MSG79_CTOR, A_SESSION_ROUTE_MESSAGE, A_HUD_QUEUE_SELECTION};
    const char* watchName[] = {"select", "step", "pushRequest", "orbit", "resetOrbit", "artilleryMarks", "aimMessage", "route", "queueSelection"};
    int seen[9] = {};
    for (int pc = 0; pc < 2; ++pc) {
        guns::pc_mode() = pc ? guns::PC53 : guns::PC24;
        for (int round = 0; round < 3000; ++round)
            for (u32 group = 0; group < 8; ++group) {
                const World base = build(rng, group, rng() & 0xFF);
                World a = base, b = base;
                FakeEnv ea{&a}, eb{&b};
                weapon::w5a::ref_hud_wg_update_5484f0(ea, 0x10000000);
                weapon::w5a::hud_wg_update_5484f0(eb, 0x10000000);
                ++checks;
                for (int k = 0; k < 9; ++k)
                    for (const Call& c : b.calls) if (c.target == watch[k]) { ++seen[k]; break; }
                if (!(a.calls == b.calls && a.mem == b.mem)) {
                    if (++fails <= 10) std::printf("FAIL 5484F0 round %d group %u pc %d (calls %zu / %zu)\n", round, group, pc, a.calls.size(), b.calls.size());
                }
            }
    }
    // the test must see the function do something: count the paths it took
    for (int k = 0; k < 9; ++k) { std::printf("  path %-15s %d\n", watchName[k], seen[k]); if (!seen[k]) ++fails; }
    std::printf("5484F0: %d screens compared, %d differ or paths not reached\n", checks, fails);
    return fails ? 1 : 0;
}
