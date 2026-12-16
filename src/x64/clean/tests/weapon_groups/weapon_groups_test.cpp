#define _CRT_SECURE_NO_WARNINGS
// weapon_groups_test.cpp - own/weapons/parts/weapon_groups.h (the code of weapon_groups.cpp in the game) against the game's functions, offline.
//   old = the 32-bit weapon module's ports of 9542B0, 545B30, 548300 (vendor/bsp_src, ref_groups.inc), and a line-by-line transcription of the
//         machine code (bsp_hybrid.exe, capstone 16/12) of 548410 StepGroup, 5484B0 SelectGroup, 545410 SetUnitGroupRoles, 545370, 545E50,
//         the key chain of 5484F0.
//   new = the table-driven functions, for groups 0..5 (where the game has an answer); groups 6 / 7 (ours) are checked on their own below.
// Both run on the same fake world; the test compares the result AND the list of game calls (address, object, arguments, kind).
// Optional argument: path of bsp_hybrid.exe -> the names of the table are compared with the strings of the game.
// Build and run: python -B src/x64/clean/tests/weapon_groups/run.py
namespace guns { inline unsigned pc_bits_now() { return 0; } }   // x86-only in the module; the test runs on the PC24 path
#include "weapon_more5_h.h"
#include "weapon_more3.h"   // the old ports of 548300 and 545B30 (vendor/bsp_src, as built into the 32-bit DLL)
#include "../../own/weapons/parts/weapon_groups.h"
#include "../../own/weapons/parts/target_pick.h"
#include "asset_missiles.inc"   // made by run.py from assets\tables: every device whose bullet is a DummyKamikazePlane
#include <cstdio>
#include <cstring>
#include <map>
#include <random>
#include <string>
#include <tuple>
#include <vector>

using guns::u32;
using guns::u8;
using guns::CallRet;
using s32 = int32_t;

namespace {
constexpr u32 kKindOfFn = 0x00100010;   // fake address of the IsKindOf slot function (outside the game)

struct Call {
    u32 target, ecx, kind;
    std::vector<u32> args;
    bool operator==(const Call& o) const { return target == o.target && ecx == o.ecx && kind == o.kind && args == o.args; }
};

struct World {
    std::map<u32, u8> mem;
    std::map<u32, std::vector<u32>> kinds;        // object -> IsKindOf answers that are true
    std::map<u32, bool> aa, art, shallow, roleOpen;
    std::map<std::pair<u32, u32>, bool> mine;     // (unit, role) -> 927F30: the local player holds the role
    std::map<std::pair<u32, u32>, bool> hasGroup; // (unit, group) -> answer of 9542B0 when asked through e.call
    std::vector<Call> calls;
    std::map<u32, u32> answer;                    // fake functions (vtable slots, game functions) -> eax
    std::vector<u32> edx;                         // the edx of every call, in order
    u32 wild = 0;                                 // reads at 38000000+ (where the Lenovo crash read, 38FD86B4): memory nobody gave us

    void w32(u32 a, u32 v) { for (int i = 0; i < 4; ++i) mem[a + i] = u8(v >> (8 * i)); }
    u32 r32(u32 a) { u32 v = 0; for (int i = 0; i < 4; ++i) { auto it = mem.find(a + i); v |= u32(it == mem.end() ? 0 : it->second) << (8 * i); } return v; }
};

struct FakeEnv {
    World* w;
    u8 r8(u32 a) { if (a >= 0x38000000u && a < 0x39000000u) ++w->wild; auto it = w->mem.find(a); return it == w->mem.end() ? 0 : it->second; }
    guns::u16 r16(u32 a) { return guns::u16(r8(a) | (r8(a + 1) << 8)); }
    u32 r32(u32 a) { if (a >= 0x38000000u && a < 0x39000000u) ++w->wild; return w->r32(a); }
    float rf(u32 a) { const u32 v = r32(a); float f; std::memcpy(&f, &v, 4); return f; }
    void w8(u32 a, u8 v) { w->mem[a] = v; }
    void w16(u32 a, guns::u16 v) { w8(a, u8(v)); w8(a + 1, u8(v >> 8)); }
    void w32(u32 a, u32 v) { w->w32(a, v); }
    void wf(u32 a, float v) { u32 b; std::memcpy(&b, &v, 4); w32(a, b); }
    CallRet call(u32 target, u32 ecx, const u32* args, int n, int kind, u32 second = 0) {
        w->calls.push_back({target, ecx, (u32)kind, std::vector<u32>(args, args + n)});
        w->edx.push_back(second);
        namespace A = weapon_groups::calls;
        if (auto it = w->answer.find(target); it != w->answer.end()) return CallRet{it->second, 0.0};
        u32 r = 0;
        if (target == kKindOfFn) { for (u32 k : w->kinds[ecx]) if (k == args[0]) r = 1; }
        else if (target == A::isAntiAir) r = w->aa[ecx];
        else if (target == A::isArtillery) r = w->art[ecx];
        else if (target == A::shallowEnoughToEngage) r = w->shallow[ecx];
        else if (target == A::roleOpenToSlot) r = w->roleOpen[ecx];
        else if (target == A::hasWeaponGroup) r = w->hasGroup[{ecx, args[0]}];
        else if (target == A::anyUnitHasGroup) r = w->hasGroup[{ecx, args[0]}];   // the screen's answer
        else if (target == A::isMine) r = w->mine[{ecx, args[0]}];
        return CallRet{r | 0xABCD0000u, 0.0};   // high bits set: the callers must look at al only
    }
};

// ---- transcriptions of the machine code (bsp_hybrid.exe)
// 00548410 StepGroup(screen, forward, unused)
void oldStepGroup(FakeEnv& e, u32 s, u32 forward) {
    if (e.r32(e.r32(s + 0x20) + 0x14) == 0) return;                          // 548416..54841D
    u8 avail[6] = {0};
    bool bl = false;
    for (u32 esi = 1; esi < 6; ++esi) {                                       // 548430..548448
        const u8 al = u8(guns::call_i(e, weapon_groups::calls::anyUnitHasGroup, s, {esi}));
        avail[esi] = al;
        if (al) bl = true;
    }
    int esi = 0;
    if (bl) {
        esi = (int)e.r32(s + 0x44);
        const int ecx = (u8(forward) == 0) * 4 + 1;                           // sete cl; lea ecx, [ecx*4+1]
        do { esi = (ecx + esi) % 6; } while (avail[esi] == 0);               // cdq; idiv 6
    }
    if (esi == (int)e.r32(s + 0x44)) return;
    guns::call_v(e, weapon_groups::calls::setAllGroupRoles, s, {0u});
    e.w32(s + 0x44, (u32)esi);
    guns::call_v(e, weapon_groups::calls::setAllGroupRoles, s, {1u});
    guns::call_v(e, weapon_groups::calls::showAaHint, s, {});
}
// 005484B0 SelectGroup(screen, group)
void oldSelectGroup(FakeEnv& e, u32 s, u32 g) {
    if (e.r32(s + 0x44) == g) return;
    if ((guns::call_i(e, weapon_groups::calls::anyUnitHasGroup, s, {g}) & 0xFF) == 0) return;
    guns::call_v(e, weapon_groups::calls::setAllGroupRoles, s, {0u});
    e.w32(s + 0x44, g);
    guns::call_v(e, weapon_groups::calls::setAllGroupRoles, s, {1u});
    guns::call_v(e, weapon_groups::calls::showAaHint, s, {});
}
// 00545410 SetUnitGroupRoles(screen, unit, on) (src/x64/clean/own/generated_ai/xai536800e_01.cpp, proven against the oracle)
void oldSetUnitGroupRoles(FakeEnv& e, u32 s, u32 unit, u32 on) {
    if ((guns::call_i(e, weapon_groups::calls::hasWeaponGroup, unit, {e.r32(s + 0x44)}) & 0xFF) || (int)on != 1) {
        static const u32 roles[5] = {4, 12, 16, 32, 128};
        const u32 v = e.r32(s + 0x44) - 1;
        if (v < 5) guns::call_v(e, weapon_groups::calls::sendRoleTransfer, unit, {roles[v], on});
    }
}
// 00545370 (screen, unit) -> al: the game's switch on the group (as the x64 port had it before the table)
bool oldServesUnit(FakeEnv& e, u32 s, u32 unit) {
    auto mine = [&](u32 role) { return (guns::call_i(e, weapon_groups::calls::isMine, unit, {role}) & 0xFF) != 0; };
    switch (e.r32(s + 0x44)) {
    case 0: return true;
    case 1: return mine(2);
    case 2: return mine(2) || mine(3);
    case 3: return mine(4);
    case 4: return mine(5);
    case 5: return mine(7);
    default: return false;
    }
}
// 00545E50 (screen) -> al: jump table on [ecx+44h] (> 5 -> 0), each case 545B80(role) = a unit of the screen whose role is the player's
bool oldServesScreen(FakeEnv& e, u32 s) {
    auto any = [&](u32 role) {   // 00545B80 (the x64 port iServeAny: the units in order, empty places skipped)
        for (u32 i = 0; i < e.r32(s + 0x24); ++i) {
            const u32 u = e.r32(e.r32(s + 0x20) + i * 0x18 + 0x14);
            if (u && (guns::call_i(e, weapon_groups::calls::isMine, u, {role}) & 0xFF)) return true;
        }
        return false;
    };
    switch (e.r32(s + 0x44)) {
    case 0: return true;
    case 1: return any(2);
    case 2: return any(2) || any(3);
    case 3: return any(4);
    case 4: return any(5);
    case 5: return any(7);
    default: return false;
    }
}
// 005484F0 548818..548AD6: WasPressed 9Ch -> 2, 9Dh -> 3, 9Eh -> 4, 9Fh -> 5 (first one wins)
int oldGroupForKey(unsigned pressedMask) {
    const u32 ids[4] = {0x9C, 0x9D, 0x9E, 0x9F};
    for (int i = 0; i < 4; ++i) if (pressedMask & (1u << i)) { (void)ids; return i + 2; }
    return -1;
}

int fails = 0, checks = 0;
void expect(bool ok, const char* what, int seed, int group) {
    ++checks;
    if (!ok && ++fails <= 20) std::printf("FAIL %s (seed %d, group %d)\n", what, seed, group);
}

// a random world: one screen with 0..3 units; units with role owners, submarine or not, guns of all kinds
struct Built { World w; u32 screen; std::vector<u32> units; };
Built build(std::mt19937& rng) {
    Built b;
    World& w = b.w;
    auto pick = [&](int n) { return (int)(rng() % (u32)n); };
    const u32 vt = 0x30000000, session = 0x30001000, slot = 2;
    w.w32(vt + 0x5C, kKindOfFn);
    w.w32(weapon_groups::calls::gameSession, session);
    w.w32(session + 0x18EC, slot);
    u32 next = 0x31000000;
    auto object = [&]() { const u32 a = next; next += 0x1000; w.w32(a, vt); return a; };
    b.screen = object();
    const int n = pick(4);
    const u32 table = object();
    w.w32(b.screen + 0x20, table);
    w.w32(b.screen + 0x24, (u32)n);
    w.w32(b.screen + 0x40, (u32)pick(2));
    w.w32(b.screen + 0x44, (u32)pick(6));
    for (u32 g = 0; g < 6; ++g) w.hasGroup[{b.screen, g}] = pick(3) == 0;   // no unit of these worlds has a missile: groups 6, 7 never there
    for (int i = 0; i < n; ++i) {
        const u32 u = pick(6) == 0 ? 0 : object();
        w.w32(table + i * 0x18 + 0x14, u);
        if (!u) continue;
        b.units.push_back(u);
        const u32 owners[4] = {9, slot, 5, 0};
        for (u32 f : {0x194u, 0x198u, 0x19Cu, 0x1A4u}) w.w32(u + f, owners[pick(4)]);
        if (pick(3) == 0) w.kinds[u].push_back(8);
        w.mem[u + 0xC8] = u8(pick(2));
        const float h = pick(2) ? -10.0f : 1.0f;
        u32 hb; std::memcpy(&hb, &h, 4); w.w32(u + 0x100, hb);
        w.shallow[u] = pick(2) != 0;
        w.roleOpen[u] = pick(2) != 0;
        for (u32 g = 0; g < 8; ++g) w.hasGroup[{u, g}] = pick(2) != 0;
        for (u32 role = 0; role < 9; ++role) w.mine[{u, role}] = pick(3) == 0;
        u32* link = nullptr;
        u32 prev = u + 0x48;
        const int guns = pick(5);
        for (int k = 0; k < guns; ++k) {
            const u32 gun = object(), cls = object();
            w.w32(prev, gun); prev = gun + 0x44;
            if (pick(4)) w.kinds[gun].push_back(0x20);
            w.aa[gun] = pick(3) == 0;
            w.art[gun] = pick(3) == 0;
            w.w32(gun + 0x3F4, cls);
            const u32 fn[5] = {0, 7, 8, 9, 3};
            w.w32(cls + 0x80, fn[pick(5)]);
        }
        (void)link;
    }
    return b;
}

// run old and new on two copies of the same world: same result, same calls, same memory afterwards
template <class Old, class New> void same(const Built& base, const char* what, int seed, int group, Old old, New nw) {
    Built a = base, b = base;
    FakeEnv ea{&a.w}, eb{&b.w};
    const long long ra = old(ea, a), rb = nw(eb, b);
    // StepGroup: the new code also asks the screen for groups 6 and 7 (answer: no); the old one did not know them
    std::vector<Call> kept;
    for (const Call& c : b.w.calls)
        if (!(c.target == weapon_groups::calls::anyUnitHasGroup && c.args.size() == 1 && c.args[0] >= 6 && std::strncmp(what, "548410", 6) == 0)) kept.push_back(c);
    b.w.calls = kept;
    expect(ra == rb, what, seed, group);
    expect(a.w.calls == b.w.calls, what, seed, group);
    expect(a.w.mem == b.w.mem, what, seed, group);
}
}  // namespace

int main(int argc, char** argv) {
    namespace wg = weapon_groups;
    namespace wm = weapons::missile;
    std::mt19937 rng(20261216);
    for (int seed = 0; seed < 4000; ++seed) {
        const Built world = build(rng);
        for (u32 g = 0; g < 8; ++g) {
            if (g < 6) for (u32 u : world.units)   // 6, 7: the old port said "no" without a call; the new one looks (test below)
                same(world, "9542B0 hasGroup", seed, (int)g,
                     [&](FakeEnv& e, Built&) { return (long long)weapon::w5h::unit_has_weapon_group_9542b0(e, u, g); },
                     [&](FakeEnv& e, Built&) { return (long long)wg::hasGroup(e, u, g); });
            same(world, "545B30 anyUnitHasGroup", seed, (int)g,
                 [&](FakeEnv& e, Built& b) { return (long long)weapon::hud_any_unit_has_group_545b30(e, b.screen, g); },
                 [&](FakeEnv& e, Built& b) { return (long long)wg::anyUnitHasGroup(e, b.screen, (int)g); });
            same(world, "5484B0 selectGroup", seed, (int)g,
                 [&](FakeEnv& e, Built& b) { oldSelectGroup(e, b.screen, g); return 0LL; },
                 [&](FakeEnv& e, Built& b) { wg::selectGroup(e, b.screen, (int)g); return 0LL; });
        }
        for (u32 forward : {0u, 1u, 0x100u})
            same(world, "548410 stepGroup", seed, (int)forward,
                 [&](FakeEnv& e, Built& b) { oldStepGroup(e, b.screen, forward); return 0LL; },
                 [&](FakeEnv& e, Built& b) { wg::stepGroup(e, b.screen, forward); return 0LL; });
        same(world, "548300 updateSight", seed, -1,
             [&](FakeEnv& e, Built& b) { weapon::hud_group_update_sight_548300(e, b.screen); return 0LL; },
             [&](FakeEnv& e, Built& b) { wg::updateSight(e, b.screen); return 0LL; });
        for (u32 g = 0; g < 6; ++g) {
            Built w = world;
            w.w.w32(w.screen + 0x44, g);
            same(w, "545E50 holdsOnScreen", seed, (int)g, [&](FakeEnv& e, Built& b) { return (long long)oldServesScreen(e, b.screen); },
                 [&](FakeEnv& e, Built& b) { return (long long)wg::holdsOnScreen(e, b.screen); });
            for (u32 u : world.units)
                same(w, "545370 holdsOnUnit", seed, (int)g, [&](FakeEnv& e, Built& b) { return (long long)oldServesUnit(e, b.screen, u); },
                     [&](FakeEnv& e, Built& b) { return (long long)wg::holdsOnUnit(e, u, (s32)e.r32(b.screen + 0x44)); });
        }
        for (u32 u : world.units)
            for (u32 on : {0u, 1u})
                same(world, "545410 setUnitGroupRoles", seed, (int)on,
                     [&](FakeEnv& e, Built& b) { oldSetUnitGroupRoles(e, b.screen, u, on); return 0LL; },
                     [&](FakeEnv& e, Built& b) { wg::setUnitGroupRoles(e, b.screen, u, on); return 0LL; });
    }
    for (unsigned mask = 0; mask < 16; ++mask) {
        const u32 ids[4] = {0x9C, 0x9D, 0x9E, 0x9F};
        const int got = wg::groupForKey([&](u32 id) { for (int i = 0; i < 4; ++i) if (ids[i] == id) return (mask >> i & 1) != 0; return false; });
        expect(got == oldGroupForKey(mask), "5484F0 key chain", (int)mask, got);
    }
    // ---- missiles (groups 6, 7): a ship with Tomahawk (artillery launcher), Harpoon (torpedo launcher), SM (flak launcher) and a plain gun
    {
        World w;
        FakeEnv e{&w};
        const u32 vt = 0x30000000, session = 0x30001000;
        w.w32(vt + 0x5C, kKindOfFn);
        w.w32(weapon_groups::calls::gameSession, session);
        u32 next = 0x31000000;
        auto object = [&]() { const u32 a = next; next += 0x1000; w.w32(a, vt); return a; };
        const u32 ship = object(), screen = object(), table = object();
        w.w32(screen + 0x20, table); w.w32(screen + 0x24, 1); w.w32(table + 0x14, ship);
        for (u32 f : {0x194u, 0x198u, 0x19Cu, 0x1A4u}) w.w32(ship + f, 9);
        struct G { s32 vehicle; u32 function; bool aa, art; const char* name; };
        const G guns[] = {{972, 2, false, true, "BGM-109 Tomahawk"}, {970, 7, false, false, "RGM-84 Harpoon"}, {973, 5, true, false, "RIM-67 Standard"},
                          {-1, 2, false, true, "5in gun"}, {970, 7, false, false, "RGM-84 Harpoon"}, {156, 10, false, false, "Ohka"}};
        u32 prev = ship + 0x48;
        std::vector<u32> gunAt;
        for (const G& g : guns) {
            const u32 gun = object(), cls = object(), ammo = object(), shot = object(), vehicle = object(), name = object();
            w.w32(prev, gun); prev = gun + 0x44; gunAt.push_back(gun);
            w.kinds[gun].push_back(0x20);
            w.aa[gun] = g.aa; w.art[gun] = g.art;
            w.w32(gun + 0x3F4, cls); w.w32(cls + 0x80, g.function); w.w32(cls + 0x74, ammo); w.w32(ammo + 0x34, shot);
            w.w32(shot + 8, g.vehicle < 0 ? 1 : 0xD); w.w32(shot + 0xDC, vehicle); w.w32(vehicle + 0x70, (u32)g.vehicle); w.w32(vehicle + 0x54, name);
            for (u32 i = 0; g.name[i]; ++i) w.mem[name + i] = (u8)g.name[i];
        }
        const char* what[] = {"group 2 = only the SM launcher? no: no AA gun left", "artillery keeps the 5in gun", "torpedo group loses Harpoon",
                              "group 6 has Tomahawk / Harpoon", "group 7 has SM"};
        expect(!wg::hasGroup(e, ship, 2), what[0], 0, 2);
        expect(wg::hasGroup(e, ship, 3), what[1], 0, 3);
        expect(!wg::hasGroup(e, ship, 4), what[2], 0, 4);
        expect(wg::hasGroup(e, ship, 6), what[3], 0, 6);
        expect(wg::hasGroup(e, ship, 7), what[4], 0, 7);
        expect(wg::chosenType(e, ship, 6) == 972, "first type = order of the guns", 0, 6);
        wg::cycleType(e, screen, 6);
        expect(wg::chosenType(e, ship, 6) == 970, "cycle: Harpoon", 0, 6);
        wg::cycleType(e, screen, 6);
        expect(wg::chosenType(e, ship, 6) == 972, "cycle wraps, the second Harpoon launcher is no new type", 0, 6);
        wg::cycleType(e, screen, 7);
        expect(wg::chosenType(e, ship, 7) == 973, "one SAM type stays", 0, 7);
        expect(std::string(wg::missileLine(e, ship, 6)) == "^ANTI-SHIP  BGM-109 Tomahawk", "HUD line", 0, 6);
        // 954210 / 959C20: stock groups refuse missiles; under the filter only the chosen type passes
        expect(wg::missileAccepts(e, gunAt[0]) == 0 && wg::missileAccepts(e, gunAt[3]) == -1 && wg::missileAccepts(e, gunAt[5]) == -1, "no filter", 0, -1);
        wg::cycleType(e, screen, 6);   // Harpoon
        std::vector<std::pair<u32, int>> seen;
        const u32 message = object();
        w.w32(message + 0x1C, 6);
        wg::applyMissileAim(e, ship, message, 6, [&] {
            for (u32 g : gunAt) seen.push_back({e.r32(message + 0x1C), wg::missileAccepts(e, g)});
        });
        int passes = 0, harpoon = 0, others = 0;
        for (auto& [as, ok] : seen) { passes += 1; if (ok == -1) ++harpoon; else if (ok != 0) ++others; }
        expect(passes == 18 && harpoon == 6 && others == 0, "filter: 3 passes (as 2, 3, 4), 2 Harpoon launchers each", passes, harpoon);
        expect(e.r32(message + 0x1C) == 6 && wg::missileFilter().group == 0, "message and filter restored", 0, 6);
        expect(std::string(wg::luaRoleName(6)) == "asmrole" && std::string(wg::luaRoleName(7)) == "samrole", "Lua names", 0, 6);
        w.w32(screen + 0x44, 6);
        expect(wg::holdsOnScreen(e, screen) && wg::holdsOnUnit(e, ship, 7), "groups 6 / 7 need no role (local)", 0, 6);
        expect(wg::luaRoleName(8) == std::string("invalid") && wg::luaRoleName(-1) == std::string("invalid"), "outside the table", 0, 8);
    }
    // ---- the Burke of the Lenovo run (16/12), from the asset tables: devices 678 Tomahawk (LIGHTARTILLERY), 676 Harpoon (TORPEDO) x2,
    //      681 Standard (FLAK), a 5 inch gun, a CIWS, and a radar part first in the list whose +3F4h points at the crash address.
    //      M1 (section 8): the same ship once as today (DummyKamikazePlane 0Dh, vehicle at +DCh) and once with Type "Missile" (14h, vehicle at +E8h)
    for (const s32 shotKind : {wm::kDummyKamikazePlaneShot, wm::kMissileShot}) {
        World w;
        FakeEnv e{&w};
        const u32 vt = 0x30000000, session = 0x30001000;
        w.w32(vt + 0x5C, kKindOfFn);
        w.w32(weapon_groups::calls::gameSession, session);
        u32 next = 0x31000000;
        auto object = [&]() { const u32 a = next; next += 0x1000; w.w32(a, vt); return a; };
        const u32 ship = object(), screen = object(), table = object();
        w.w32(screen + 0x20, table); w.w32(screen + 0x24, 1); w.w32(table + 0x14, ship);
        for (u32 f : {0x194u, 0x198u, 0x19Cu, 0x1A4u}) w.w32(ship + f, 9);
        auto device = [&](int id) -> const AssetMissile* { for (const AssetMissile& d : kAssetMissiles) if (d.device == id) return &d; return nullptr; };
        u32 prev = ship + 0x48;
        const u32 radar = object();                                  // not a gun: no kind 20h, +3F4h = garbage
        w.w32(prev, radar); prev = radar + 0x44; w.w32(radar + 0x3F4, 0x38FD8640u);
        auto gun = [&](const AssetMissile* d, bool aa, bool art, u32 function) {
            const u32 g = object(), cls = object(), ammo = object(), shot = object(), vehicle = object(), name = object();
            w.w32(prev, g); prev = g + 0x44;
            w.kinds[g].push_back(0x20);
            w.aa[g] = aa; w.art[g] = art;
            w.w32(g + 0x3F4, cls); w.w32(cls + 0x80, function); w.w32(cls + 0x74, ammo); w.w32(ammo + 0x34, shot);
            w.w32(shot + 8, d ? (u32)shotKind : 1); w.w32(vehicle + 0x70, d ? (u32)d->vehicle : 0u); w.w32(vehicle + 0x54, name);
            if (d) w.w32(shot + (u32)wm::vehicleFieldOf(shotKind), vehicle);
            const char* n = d ? d->name : "5in";
            for (u32 i = 0; n[i]; ++i) w.mem[name + i] = (u8)n[i];
            return g;
        };
        const AssetMissile *tomahawk = device(678), *harpoon = device(676), *standard = device(681);
        expect(tomahawk && harpoon && standard, "assets: Burke's devices 678 676 681 have DummyKamikazePlane bullets", 0, -1);
        if (tomahawk && harpoon && standard) {
            wg::chosenTypes(6).clear();                                  // the block above used the same unit address
            wg::chosenTypes(7).clear();
            gun(nullptr, false, true, 2);                                // 5 inch
            gun(tomahawk, false, true, 2);                               // LIGHTARTILLERY: the game calls it artillery
            gun(harpoon, false, false, 7);                               // TORPEDO = function 7
            gun(harpoon, false, false, 7);
            gun(standard, true, false, 5);                               // FLAK
            gun(nullptr, true, false, 5);                                // CIWS
            expect(wg::hasGroup(e, ship, 2) && wg::hasGroup(e, ship, 3), "Burke: guns keep 2 and 3", 0, 2);
            expect(!wg::hasGroup(e, ship, 4), "Burke: Harpoon left group 4", 0, 4);
            expect(wg::hasGroup(e, ship, 6) && wg::hasGroup(e, ship, 7), "Burke: groups 6 and 7", 0, 6);
            w.w32(screen + 0x44, 6);
            const s32 first = wg::chosenType(e, ship, 6);
            wg::cycleType(e, screen, 6);
            const s32 second = wg::chosenType(e, ship, 6);
            wg::cycleType(e, screen, 6);
            expect(first == tomahawk->vehicle && second == harpoon->vehicle && wg::chosenType(e, ship, 6) == first, "Burke: G cycles Tomahawk, Harpoon", 0, 6);
            expect(std::string(wg::missileLine(e, ship, 6)) == std::string("^ANTI-SHIP  ") + tomahawk->name, "Burke: HUD line", 0, 6);
            expect(wg::missileAccepts(e, radar) == -1, "a part that is no gun is left to the game", 0, -1);
            expect(w.wild == 0, "no read through a part that is no gun (Lenovo crash 38FD86B4)", (int)w.wild, 6);
            // M1: who fires each launcher when the shot is a Missile: the one crew of its Function (crewFor, gun.h)
            expect(wm::missileCrewOf(2) == wm::Crew::Shell && wm::missileCrewOf(7) == wm::Crew::Torpedo && wm::missileCrewOf(5) == wm::Crew::Flak,
                   "Burke: Tomahawk by the shell crew, Harpoon by the torpedo crew, Standard by the flak crew", shotKind, 6);
        }
        // every ship launcher of the assets is claimed by group 6 or 7; bombs (Ohka 156, Funryu 370) and air-launched ones are not
        for (const AssetMissile& d : kAssetMissiles) {
            const bool onShip = std::strcmp(d.function, "BOMBPLATFORM") != 0;
            const u32 g = wg::missileGroupOfClass(d.vehicle);
            expect(onShip ? (g == 6 || g == 7) : (d.vehicle != 156 && d.vehicle != 370) || g == 0, "assets: ship launcher claimed / bomb not", d.device, (int)g);
            if (onShip) expect((g == 7) == (std::strcmp(d.function, "FLAK") == 0), "assets: FLAK launchers are SAM (7), the others anti-ship (6)", d.device, (int)g);
        }
    }
    // ---- M1 (section 8): the shot kind Missile. Every launcher of the assets, as if its bullet's Type were "Missile": the ship launchers get
    //      a crew (so the gunnery AI 864FE0 gives them targets), the racks of planes (BOMBPLATFORM) none; the group is the same as today
    {
        struct Named { const char* name; s32 function; };
        constexpr Named kFunctions[] = {{"AAMACHINEGUN", wm::kAaMachineGun}, {"LIGHTARTILLERY", wm::kLightArtillery}, {"MEDIUMARTILLERY", wm::kMediumArtillery},
            {"HEAVYARTILLERY", wm::kHeavyArtillery}, {"FLAK", wm::kFlak}, {"LIGHTARTILLERYFLAK", wm::kLightArtilleryFlak}, {"TORPEDO", wm::kTorpedo},
            {"DEPTHCHARGE", wm::kDepthCharge}, {"DEPTHCHARGELAUNCHER", wm::kDepthChargeLauncher}, {"BOMBPLATFORM", wm::kBombPlatform}, {"CATAPULT", wm::kCatapult}};
        int crewed = 0, uncrewed = 0;
        for (const AssetMissile& d : kAssetMissiles) {
            s32 function = -1;
            for (const Named& n : kFunctions) if (std::strcmp(n.name, d.function) == 0) function = n.function;
            expect(function >= 0, "assets: missile launcher Function is known", d.device, -1);
            const bool onShip = function != wm::kBombPlatform;
            const wm::Crew crew = wm::missileCrewOf(function);
            expect(onShip == (crew != wm::Crew::None), "M1: ship launchers get a crew, plane racks none", d.device, (int)crew);
            (crew != wm::Crew::None ? crewed : uncrewed) += 1;
        }
        expect(crewed == 8 && uncrewed == 11, "M1: 8 ship launchers, 11 plane racks (BOMBPLATFORM) in the assets", crewed, uncrewed);
        expect(wm::vehicleFieldOf(wm::kMissileShot) == 0xE8 && wm::vehicleFieldOf(wm::kDummyKamikazePlaneShot) == 0xDC && wm::vehicleFieldOf(0x12) == -1,
               "M1: vehicle fields (Missile behind the rocket's 0xE8 bytes, DummyKamikazePlane +DCh, a plain Rocket none)", 0, -1);
        expect(wm::kMissileClassSize == 0xEC && std::strcmp(wm::kOwnShotKindNames[wm::kMissileShot - game::limits::kShotKindsOfGame], "MISSILE") == 0,
               "M1: class size and name", 0, -1);
    }
    // ---- item 2, SAM targets: every missile of the assets flies as a Kamikaze-type vehicle (kind 23 once it is a squadron), each is in
    //      exactly one list; an anti-ship missile is a SAM target (priority 2) before a plane (1); SAMs and AAMs are not
    {
        for (const AssetMissile& d : kAssetMissiles) {
            const bool known = wg::missileGroupOfClass(d.vehicle) != 0 || wg::isOtherMissile(d.vehicle) || d.vehicle == 156 || d.vehicle == 370;
            expect(known, "assets: every DummyKamikazePlane vehicle is in a list", d.vehicle, -1);
            expect(std::strcmp(d.vehicleType, "Kamikaze") == 0, "assets: missile vehicle Type is Kamikaze (-> kind 23)", d.vehicle, -1);
        }
        World w;
        FakeEnv e{&w};
        const u32 vt = 0x30000000;
        w.w32(vt + 0x5C, kKindOfFn);
        u32 next = 0x31000000;
        auto unit = [&](std::vector<u32> kinds, s32 id) { const u32 u = next, c = next + 0x800; next += 0x1000; w.w32(u, vt); w.kinds[u] = kinds; w.w32(u + 0x538, c); w.w32(c + 0x70, (u32)id); return u; };
        const u32 harpoon = unit({5, 24, 15, 23}, 970), sm = unit({5, 24, 15, 23}, 973), aam = unit({5, 24, 15, 23}, 1010), ohka = unit({5, 24, 15, 23}, 156),
                  zero = unit({5, 24, 15}, 100), ship = unit({5, 6}, 969), shell = unit({41, 42}, 0);
        expect(wg::samTarget(e, harpoon) == wg::SamTarget::Missile && wg::samTarget(e, ohka) == wg::SamTarget::Missile, "SAM: anti-ship missile / kamikaze first", 0, 7);
        expect(wg::samTarget(e, zero) == wg::SamTarget::Plane, "SAM: then planes", 0, 7);
        expect(wg::samTarget(e, sm) == wg::SamTarget::No && wg::samTarget(e, aam) == wg::SamTarget::No, "SAM: not at SAMs / AAMs", 0, 7);
        expect(wg::samTarget(e, ship) == wg::SamTarget::No && wg::samTarget(e, shell) == wg::SamTarget::No && wg::samTarget(e, 0) == wg::SamTarget::No, "SAM: not ships / shots", 0, 7);
        expect(w.wild == 0, "SAM: no wild reads", 0, 7);
    }
    // ---- key X (target_pick.h): the attack order on the unit under the crosshair, as right click (526720) gives it
    {
        namespace tp = target_pick;
        auto run = [&](int variant) {
            World w;
            FakeEnv e{&w};
            const u32 vtMe = 0x30000000, vtTarget = 0x30000400, vtOrder = 0x30000800, game = 0x30001000, view = 0x30002000, pick = 0x30003000;
            const u32 me = 0x31000000, target = 0x31001000, record = 0x31002000;
            w.w32(me, vtMe); w.w32(target, vtTarget);
            w.w32(vtMe + 0x5C, kKindOfFn); w.w32(vtTarget + 0x5C, kKindOfFn);
            w.w32(vtMe + 91 * 4, 0x00200091); w.w32(vtMe + 364, 0x00200364);
            w.w32(tp::calls::attackOrder, vtOrder); w.w32(vtOrder + 4, 0x00200004);
            w.w32(tp::calls::player, me); w.w32(tp::calls::game, game); w.w32(tp::calls::view, view);
            w.w32(view + 0xCC, pick); w.w32(pick + 0x4C, variant == 1 ? 0 : target);
            w.w32(me + 0x54, 1); w.w32(target + 0x54, variant == 2 ? 1 : 2); w.w32(target + 0x174, 0xABCD1234u);
            for (u32 i = 0; i < 3; ++i) w.w32(tp::calls::nowhere + 4 * i, 0x40000000u + i);
            w.kinds[me] = {6, 24};
            w.answer[tp::calls::directorAllows] = variant == 3 ? 0 : 1;
            w.answer[0x00200004] = 3;                                // the attack order's kind
            w.answer[0x00200364] = variant == 4 ? 0 : 1;             // the player's unit may take it
            w.answer[kKindOfFn] = 0;                                 // (not used: kinds map answers; keep the default path)
            w.answer.erase(kKindOfFn);
            const u32 got = tp::pickUnderCrosshair(e, record);
            return std::make_tuple(got, w.calls, w.edx, w.r32(record), w.r32(record + 4), w.r32(record + 8), w.r32(record + 0x14), w.mem[pick + 0xD8]);
        };
        {
            auto [got, calls, edx, r0, r4, r8, r14, given] = run(0);
            expect(got == 0x31001000u, "X: the unit under the crosshair is ordered", 0, -1);
            expect(calls.size() >= 5 && calls[0].target == tp::calls::directorAllows && calls[0].ecx == 2 && edx[0] == 0x31000000u, "X: Unit_DirectorFlagsAllow(2, me) first, as the cycle", 0, -1);
            const Call& order = calls.back();
            expect(order.target == tp::calls::orderGiven && order.ecx == 0x31000000u && order.args.size() == 3 && order.args[0] == tp::calls::attackOrder &&
                   order.args[1] == 0x31002000u && (order.args[2] & 0xFF) == 1, "X: Entity_IssueCommand(me, attack, record, IsKindOf(24) eax)", 0, -1);
            expect(r0 == (1u | 0x1234u << 16) && r4 == 0x31001000u && r8 == 0x40000000u && r14 == 0 && given == 1, "X: the order record of the cycle", 0, -1);
            bool asked = false;
            for (const Call& c : calls) if (c.target == 0x00200364 && c.args.size() == 2 && c.args[0] == 3 && c.args[1] == 0x31001000u) asked = true;
            expect(asked, "X: the player's unit is asked (kind, target) first", 0, -1);
        }
        for (int v = 1; v <= 4; ++v) {
            auto [got, calls, edx, r0, r4, r8, r14, given] = run(v);
            bool ordered = false;
            for (const Call& c : calls) if (c.target == tp::calls::orderGiven) ordered = true;
            expect(got == 0 && !ordered && given == 0, "X: no order (nothing under the crosshair / own side / not allowed / refused)", v, -1);
        }
    }
    // ---- groups 6 / 7 aim at the player's target first (director fireTarget), and the message is put back
    {
        World w;
        FakeEnv e{&w};
        const u32 vt = 0x30000000, vtDir = 0x30000400, unit = 0x31000000, director = 0x31001000, target = 0x31002000, message = 0x31003000;
        w.w32(unit, vt); w.w32(director, vtDir); w.w32(vt + 0x5C, kKindOfFn);
        w.w32(vt + 0x114, 0x00300114); w.w32(vtDir + 0x48, 0x00300048); w.w32(vtDir + 0x2C, 0x0030002C);
        w.answer[0x00300114] = director; w.answer[0x00300048] = 1; w.answer[0x0030002C] = target;
        w.w32(target + 0x174, 0x0000BEEF);
        // one Harpoon launcher so a type is chosen
        const u32 g = 0x31004000, cls = 0x31005000, ammo = 0x31006000, shot = 0x31007000, vehicle = 0x31008000;
        w.w32(unit + 0x48, g); w.w32(g, vt); w.kinds[g] = {0x20};
        w.w32(g + 0x3F4, cls); w.w32(cls + 0x74, ammo); w.w32(ammo + 0x34, shot); w.w32(shot + 8, 0xD); w.w32(shot + 0xDC, vehicle); w.w32(vehicle + 0x70, 970);
        wg::chosenTypes(6).clear();
        w.w32(message + 0x1C, 6); w.w32(message + 0x34, 0x00000101u); w.w32(message + 0x38, 0x77770042u);
        std::vector<std::pair<u32, u32>> seen;
        wg::applyMissileAim(e, unit, message, 6, [&] { seen.push_back({w.mem[message + 0x36], w.r32(message + 0x38) & 0xFFFF}); });
        expect(seen.size() == 3 && seen[0] == std::make_pair(1u, 0xBEEFu) && seen[2] == std::make_pair(1u, 0xBEEFu), "6/7: the player's target is aimed at", 0, 6);
        expect(w.r32(message + 0x34) == 0x00000101u && w.r32(message + 0x38) == 0x77770042u && w.r32(message + 0x1C) == 6, "6/7: message put back", 0, 6);
        w.mem[target + 0x5D] = 1;                                     // dead: the crosshair's unit stays
        seen.clear();
        wg::applyMissileAim(e, unit, message, 6, [&] { seen.push_back({w.mem[message + 0x36], w.r32(message + 0x38) & 0xFFFF}); });
        expect(seen.size() == 3 && seen[0] == std::make_pair(0u, 0x0042u), "6/7: a dead target is not used", 0, 6);
    }
    // the names against the game's own strings
    if (argc > 1) {
        FILE* f = std::fopen(argv[1], "rb");
        if (!f) { std::printf("cannot open %s\n", argv[1]); return 2; }
        std::vector<unsigned char> d;
        unsigned char buf[65536];
        for (size_t n; (n = std::fread(buf, 1, sizeof buf, f)) > 0;) d.insert(d.end(), buf, buf + n);
        std::fclose(f);
        auto rd = [&](size_t o) { u32 v; std::memcpy(&v, &d[o], 4); return v; };
        const u32 pe = rd(0x3C), base = rd(pe + 0x34);
        const unsigned sections = d[pe + 6] | (d[pe + 7] << 8), opt = d[pe + 20] | (d[pe + 21] << 8);
        auto fileAt = [&](u32 va) -> size_t {
            for (unsigned i = 0; i < sections; ++i) {
                const size_t s = pe + 24 + opt + 40 * i;
                const u32 vs = rd(s + 8), vaddr = rd(s + 12), rs = rd(s + 16), ro = rd(s + 20);
                if (va >= base + vaddr && va < base + vaddr + (vs > rs ? vs : rs)) return va - base - vaddr + ro;
            }
            return 0;
        };
        auto str = [&](u32 va) { const size_t o = fileAt(va); return o ? std::string((const char*)&d[o]) : std::string("?"); };
        const u32 roleTable = 0xE0CFC4;   // GetPlayerActWeapon names (008BE2F0)
        for (int g = 0; g < 6; ++g)
            expect(str(rd(fileAt(roleTable + 4 * g))) == wg::luaRoleName(g), "E0CFC4 role name", 0, g);
        const u32 hudStrings[6] = {0xCF5BDC, 0xCF5B38, 0xCF5B20, 0xCF5B04, 0xCF5AD0, 0xCF5AE8};   // 639230 cases 0..5
        for (int g = 0; g < 6; ++g) expect(str(hudStrings[g]) == wg::hudTextKey(g), "639230 HUD text", 0, g);
        // item 2: the game's AA rank list for FLAK (category 5, 97 kinds each) starts with kind 23 (kamikaze = a missile in flight)
        const u32 flakOrder = game::exe::var::targetOrders + 5 * 97 * 4;
        expect(fileAt(flakOrder) && rd(fileAt(flakOrder)) == 23, "targetOrders: FLAK ranks kind 23 first", (int)rd(fileAt(flakOrder)), 5);

        // ---- M1 against the machine code
        // shot kind names (shotKindNames 0xE08E58): the game's end at 0x13 WATERMINE, 0x14 is empty -> ours start there, no name taken twice
        const u32 kindNames = game::exe::var::shotKindNames;
        expect(str(rd(fileAt(kindNames + 4 * 0x12))) == "ROCKET" && str(rd(fileAt(kindNames + 4 * 0x13))) == "WATERMINE" &&
               str(rd(fileAt(kindNames + 4 * game::limits::kShotKindsOfGame))).empty(), "shotKindNames: 0x12 ROCKET, 0x13 WATERMINE, 0x14 empty", 0, -1);
        for (int k = 0; k < game::limits::kShotKindsOfGame; ++k)
            for (const char* own : wm::kOwnShotKindNames) expect(str(rd(fileAt(kindNames + 4 * k))) != own, "shotKindNames: our name is new", k, -1);
        // constructors: Rocket sets kind 12h (6EA348), DummyKamikazePlane 0Dh (6EA808): C7 46 08 imm32
        auto bytesAt = [&](u32 va, std::initializer_list<int> b) { const size_t o = fileAt(va); size_t i = 0; for (int x : b) if (!o || d[o + i++] != x) return false; return true; };
        expect(bytesAt(game::exe::fn::shotClass::makeRocket + 0x18, {0xC7, 0x46, 0x08, 0x12, 0, 0, 0}) &&
               bytesAt(game::exe::fn::shotClass::makeDummyKamikazePlane + 0x18, {0xC7, 0x46, 0x08, 0x0D, 0, 0, 0}), "constructors: Rocket 12h, DummyKamikazePlane 0Dh", 0, -1);
        // DummyKamikazePlane keeps its vehicle at +DCh (6FF1EE: 89 86 DC 00 00 00)
        expect(bytesAt(0x6FF1EE, {0x89, 0x86, 0xDC, 0, 0, 0}), "DummyKamikazePlane: vehicle at +DCh", 0, -1);
        // Function names -> numbers (7327B0): push "<name>" then mov [esi+80h], imm32 (C7 86 80 00 00 00 imm)
        int functions = 0;
        for (u32 va = 0x7327B0; va < 0x7329A0; ++va) {
            if (!bytesAt(va, {0x68})) continue;
            const std::string name = str(rd(fileAt(va + 1)));
            for (u32 m = va + 5; m < va + 0x24; ++m)
                if (bytesAt(m, {0xC7, 0x86, 0x80, 0, 0, 0})) {
                    const s32 value = (s32)rd(fileAt(m + 6));
                    for (const auto& [n, number] : std::initializer_list<std::pair<const char*, s32>>{{"AAMACHINEGUN", wm::kAaMachineGun}, {"MEDIUMARTILLERY", wm::kMediumArtillery},
                             {"HEAVYARTILLERY", wm::kHeavyArtillery}, {"FLAK", wm::kFlak}, {"LIGHTARTILLERYFLAK", wm::kLightArtilleryFlak}, {"TORPEDO", wm::kTorpedo},
                             {"DEPTHCHARGE", wm::kDepthCharge}, {"DEPTHCHARGELAUNCHER", wm::kDepthChargeLauncher}, {"BOMBPLATFORM", wm::kBombPlatform}, {"CATAPULT", wm::kCatapult}})
                        if (name == n) { ++functions; expect(value == number, "Function number (7327B0)", value, number); }
                    break;
                }
        }
        expect(functions == 10, "Function numbers: 10 read with an immediate (LIGHTARTILLERY = ebx, PLANEGUN = ebp)", functions, -1);
        // the crews a Gun gets by its Function (72C6A0): each test and each store, as the machine code has them
        struct Site { u32 va; std::initializer_list<int> bytes; };
        const Site kCrewSites[] = {
            {0x72C6BF, {0x83, 0xB8, 0x80, 0, 0, 0, 0x01}}, {0x72C741, {0x89, 0x86, 0x90, 0x03, 0, 0}},                 // 1 -> bullet crew +390h
            {0x72C769, {0x83, 0xF8, 0x05}}, {0x72C76E, {0x83, 0xF8, 0x06}}, {0x72C7A7, {0x89, 0x86, 0x94, 0x03, 0, 0}},  // 5, 6 -> flak crew +394h
            {0x72C7E7, {0x83, 0xF8, 0x02}}, {0x72C7EC, {0x83, 0xF8, 0x03}}, {0x72C7F1, {0x83, 0xF8, 0x04}}, {0x72C7F6, {0x83, 0xF8, 0x06}},
            {0x72C826, {0x89, 0x86, 0x98, 0x03, 0, 0}},                                                                // 2, 3, 4, 6 -> shell crew +398h
            {0x72C83C, {0x83, 0xB9, 0x80, 0, 0, 0, 0x07}}, {0x72C879, {0x89, 0x86, 0x9C, 0x03, 0, 0}},                 // 7 -> torpedo crew +39Ch
            {0x72C897, {0x83, 0xB9, 0x80, 0, 0, 0, 0x08}}, {0x72C8F2, {0x83, 0xB9, 0x80, 0, 0, 0, 0x09}}};             // 8, 9 -> depth charge crews
        for (const Site& s : kCrewSites) expect(bytesAt(s.va, s.bytes), "72C6A0: crew by Function", (int)s.va, -1);
        const std::map<s32, std::vector<wm::Crew>> crewsOf = {{1, {wm::Crew::Bullet}}, {2, {wm::Crew::Shell}}, {3, {wm::Crew::Shell}}, {4, {wm::Crew::Shell}},
            {5, {wm::Crew::Flak}}, {6, {wm::Crew::Flak, wm::Crew::Shell}}, {7, {wm::Crew::Torpedo}}};       // 8, 9: depth charge crews (not in missile::Crew)
        for (s32 function = 0; function <= wm::kCatapult; ++function) {
            const auto it = crewsOf.find(function);
            const bool one = it != crewsOf.end() && it->second.size() == 1;
            expect(wm::missileCrewOf(function) == (one ? it->second[0] : wm::Crew::None), "missile crew = the only crew the game makes for that Function", function, -1);
        }
        // the gunnery AI asks every gun 729BC0 (our crewAcceptsTarget -> crewFor) and then gives the target with 727F10: the auto-fire path
        int asks = 0, gives = 0;
        for (u32 va = 0x864FE0; va < 0x8658A0; ++va) {                     // the function ends at 86589E
            if (!bytesAt(va, {0xE8})) continue;
            const u32 to = va + 5 + rd(fileAt(va + 1));
            asks += to == 0x729BC0; gives += to == 0x727F10;
        }
        expect(asks == 1 && gives == 1, "864FE0 calls Gun_BotSlotAcceptsTarget and Gun_SetBotFireTarget", asks, gives);
        // 727F10 hands the target to every crew the gun has (+390h..+3A4h), whatever the shot: a missile's crew gets it too
        expect(bytesAt(0x727F13, {0x83, 0xBE, 0x90, 0x03, 0, 0, 0}) && bytesAt(0x727F2F, {0x83, 0xBE, 0x9C, 0x03, 0, 0, 0}) &&
               bytesAt(0x727F86, {0x83, 0xBE, 0x98, 0x03, 0, 0, 0}) && bytesAt(0x727FB3, {0x83, 0xBE, 0x94, 0x03, 0, 0, 0}), "727F10: every crew of the gun", 0, -1);
    }
    std::printf("weapon_groups.h: %d checks, %d failed\n", checks, fails);
    return fails ? 1 : 0;
}
