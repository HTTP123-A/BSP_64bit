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
#include "../../own/exe/addresses.h"   // the names the vendor headers below use (::game::exe::fn::...)
#include "weapon_more5_h.h"
#include "weapon_more3.h"   // the old ports of 548300 and 545B30 (vendor/bsp_src, as built into the 32-bit DLL)
#include "../../own/weapons/parts/weapon_groups.h"
#include "../../own/weapons/parts/target_pick.h"
#include "../../own/weapons/missiles/missile_map.h"
#include "../../own/weapons/missiles/missile_host.h"
#include "../../own/weapons/missiles/guest_text.h"
#include "../../own/weapons/missiles/cell_launch.h"
#include "../../own/weapons/missiles/launch_style.h"
#include "../../own/weapons/missiles/missile_reach.h"
#include "../../own/weapons/object_kinds.h"
#include "asset_missiles.inc"   // made by run.py from assets\tables: every device whose bullet is a DummyKamikazePlane
#include <cstdio>
#include <cstring>
#include <functional>
#include <map>
#include <memory>
#include <mutex>
#include <set>
#include <thread>
#include <random>
#include <string>
#include <tuple>
#include <variant>
#include <vector>

using guns::u32;
using guns::u8;
using guns::CallRet;
using s32 = int32_t;

extern "C" __declspec(dllimport) void* __stdcall VirtualAlloc(void* at, size_t size, unsigned long type, unsigned long protect);
extern "C" __declspec(dllimport) int __stdcall VirtualFree(void* at, size_t size, unsigned long type);
namespace {
// every thread that made a call into the mock Lua (MockLua below): the game's Lua may only be called on the thread of the fixed step
struct LuaCallThreads {
    std::mutex lock;
    std::set<std::thread::id> seen;
    void note() { const std::lock_guard<std::mutex> guard(lock); seen.insert(std::this_thread::get_id()); }
    void clear() { const std::lock_guard<std::mutex> guard(lock); seen.clear(); }
    std::set<std::thread::id> all() { const std::lock_guard<std::mutex> guard(lock); return seen; }
};
LuaCallThreads g_luaCallThreads;
constexpr u32 kKindOfFn = 0x00100010;   // fake address of the IsKindOf slot function (outside the game)
constexpr u32 kFireFn = 0x001001D8;     // fake address of the Gun_Fire slot function (vtable +1D8h)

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
    std::map<u32, bool> ready, broken;            // launchers: Gun_CanFire(now) 729A80 / not Gun_IsOperational 729F10
    struct Fired { u32 gun, orderGun, orderTarget; };
    std::vector<Fired> fired;                     // Gun vcall +1D8h (fire), with the player's order seen during the call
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
        else if (target == game::exe::fn::gun::isOperational) r = !w->broken[ecx];
        else if (target == game::exe::fn::gun::baseCanFire) r = w->ready[ecx];
        else if (target == kFireFn) w->fired.push_back({ecx, weapons::missile::playerShot().gun, weapons::missile::playerShot().target});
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
        {   // B10.47: the same screens with missile groups 6 / 7 there too: the step from a stock group is still the game's ring (never 6 / 7).
            // Not on a screen with no stock group: there the new step falls back to 6 / 7 where the old one gave 0 (checked below).
            bool stock = false;
            for (u32 g = 1; g < 6; ++g) stock |= world.w.hasGroup.count({world.screen, g}) && world.w.hasGroup.at({world.screen, g});
            Built withMissiles = world;
            withMissiles.w.hasGroup[{world.screen, 6}] = seed % 2 == 0;
            withMissiles.w.hasGroup[{world.screen, 7}] = seed % 3 != 0;
            for (u32 forward : {0u, 1u})
                if (stock)
                    same(withMissiles, "548410 stepGroup (6 / 7 there)", seed, (int)forward,
                         [&](FakeEnv& e, Built& b) { oldStepGroup(e, b.screen, forward); return 0LL; },
                         [&](FakeEnv& e, Built& b) { wg::stepGroup(e, b.screen, forward); return 0LL; });
        }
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
        {   // the step key in a missile group (B10.47 owner: torpedoes, AA, guns came round in the missile cycle): 6 <-> 7 only
            World& m = w;
            for (u32 g = 1; g < 8; ++g) m.hasGroup[{screen, g}] = g != 5;        // AA, both flak groups, guns, torpedo, ASM, SAM
            auto stepFrom = [&](u32 from, u32 forward) { w.w32(screen + 0x44, from); wg::stepGroup(e, screen, forward); return e.r32(screen + 0x44); };
            expect(stepFrom(6, 1) == 7 && stepFrom(7, 1) == 6 && stepFrom(6, 0) == 7 && stepFrom(7, 0) == 6, "step in 6 / 7 stays in 6 / 7", 0, 6);
            expect(stepFrom(4, 1) == 1 && stepFrom(1, 0) == 4 && stepFrom(3, 1) == 4, "step in 1..5 never reaches 6 / 7", 0, 4);
            expect(stepFrom(0, 1) == 1, "from no group: the stock ring", 0, 0);
            m.hasGroup[{screen, 7}] = false;
            expect(stepFrom(6, 1) == 6, "only 6 left in the family: it stays", 0, 6);
            m.hasGroup[{screen, 6}] = false;
            expect(stepFrom(6, 1) == 1, "missile group lost, none left: back to the stock ring", 0, 6);
            for (u32 g = 1; g < 8; ++g) m.hasGroup.erase({screen, g});
            w.w32(screen + 0x44, 0);
        }
        // 954210: a missile launcher answers no stock group; other guns go on with the game's rule
        expect(wg::missileAccepts(e, gunAt[0]) == 0 && wg::missileAccepts(e, gunAt[1]) == 0 && wg::missileAccepts(e, gunAt[2]) == 0 &&
               wg::missileAccepts(e, gunAt[3]) == -1 && wg::missileAccepts(e, gunAt[5]) == -1, "954210: launchers refuse stock groups", 0, -1);
        // 959C20 for 6 / 7 (B10.47: SAM fire did nothing, Tomahawk only in the ship's own salvos): one missile per press of fire, from a ready
        // launcher of the chosen type, no stock aim rule (no gun-aim pass, no trigger)
        w.w32(vt + 0x1D8, kFireFn);
        wg::cycleType(e, screen, 6);   // Harpoon
        const u32 message = object();
        w.w32(message + 0x1C, 6);
        auto fire = [&](u32 group, u8 pressed) { w.mem[message + 0x35] = pressed; w.fired.clear(); w.calls.clear(); return wg::fireMissile(e, ship, message, group); };
        bool triggered = false;
        expect(fire(6, 0) == 0 && w.fired.empty(), "6: no press, no missile", 0, 6);
        expect(fire(6, 1) == 0 && w.fired.empty(), "6: press, no launcher ready", 0, 6);
        w.ready[gunAt[4]] = true;                                    // the second Harpoon launcher is loaded, the first not
        const u32 got = fire(6, 1);
        for (const Call& c : w.calls) if (c.target == weapon_groups::calls::isAntiAir || c.target == weapon_groups::calls::isArtillery) triggered = true;
        expect(got == gunAt[4] && w.fired.size() == 1 && w.fired[0].gun == gunAt[4] && w.fired[0].orderGun == gunAt[4] && weapons::missile::playerShot().gun == 0,
               "6: press fires one Harpoon from the ready launcher, the player's order lasts only through the fire call", (int)w.fired.size(), 6);
        bool args = false;
        for (const Call& c : w.calls) if (c.target == kFireFn) args = c.ecx == gunAt[4] && c.args == std::vector<u32>{0, 0, 0};
        expect(args && !triggered, "6: Gun_Fire(0, 0, 0) on the launcher, no stock trigger / aim calls", 0, 6);
        w.ready[gunAt[0]] = true; w.ready[gunAt[2]] = true; w.ready[gunAt[3]] = true;
        expect(fire(6, 1) == gunAt[4], "6: only the chosen type (Harpoon) fires, not the ready Tomahawk / 5in gun", 0, 6);
        w.broken[gunAt[4]] = true;
        expect(fire(6, 1) == 0, "6: a launcher out of action does not fire", 0, 6);
        wg::cycleType(e, screen, 6);   // Tomahawk
        expect(fire(6, 1) == gunAt[0], "6: Tomahawk (artillery launcher, V0 45 m/s) fires on the press", 0, 6);
        expect(fire(7, 1) == gunAt[2] && w.fired.size() == 1, "7: SAM fires on the press", 0, 7);
        w.w32(message + 0x1C, 3);
        expect(fire(3, 1) == 0 && w.fired.empty(), "stock group 3: not ours", 0, 3);
        w.w32(session + 0x1FE4, 2);
        expect(fire(7, 1) == 0 && w.fired.empty(), "7: a guest does not fire (the host does)", 0, 7);
        w.w32(session + 0x1FE4, 0);
        // B10.49 Lenovo: the SAM's one cell is reloaded every 8 s and its crew fires it at once, so every press found it empty.
        // A press with no loaded cell holds that missile on this unit for the player: nobody else fires it, and his shot leaves as soon as
        // a cell is loaded (any frame, without a new press); the hold ends with his shot, after kHoldSeconds, or with another type / group.
        namespace msl = weapons::missile;
        auto setTime = [&](float t) { u32 b; std::memcpy(&b, &t, 4); w.w32(game::exe::var::gameTime, b); };
        w.w32(message + 0x1C, 7);
        setTime(100.0f);
        w.ready[gunAt[2]] = false;
        expect(fire(7, 1) == 0 && w.fired.empty() && msl::isHeld(ship, 973, 100.0f), "7: press with the cell empty: held for the player", 0, 7);
        expect(msl::heldFromOthers(gunAt[2], ship, 973, 101.0f) && !msl::heldFromOthers(gunAt[2], ship, 972, 101.0f) &&
               !msl::heldFromOthers(gunAt[2], ship + 1, 973, 101.0f), "7: gun fire of others refused for that missile on that unit only", 0, 7);
        setTime(104.0f);
        expect(fire(7, 0) == 0 && w.fired.empty() && msl::isHeld(ship, 973, 104.0f), "7: still reloading: no shot, still held", 0, 7);
        w.ready[gunAt[2]] = true;
        setTime(108.0f);
        expect(fire(7, 0) == gunAt[2] && w.fired.size() == 1 && w.fired[0].orderGun == gunAt[2] && !msl::isHeld(ship, 973, 108.0f),
               "7: cell loaded: the player's SAM leaves without a new press, hold released", (int)w.fired.size(), 7);
        expect(!msl::heldFromOthers(gunAt[2], ship, 973, 108.0f), "7: crews fire again after the player's shot", 0, 7);
        expect(fire(7, 0) == 0 && w.fired.empty(), "7: no press, no hold: no second shot", 0, 7);
        w.ready[gunAt[2]] = false;
        setTime(200.0f);
        fire(7, 1);
        w.ready[gunAt[2]] = true;
        setTime(210.5f);
        expect(fire(7, 0) == 0 && w.fired.empty() && msl::playerHold().unit.load() == 0, "7: the hold runs out after kHoldSeconds", 0, 7);
        w.ready[gunAt[2]] = false;
        fire(7, 1);
        wg::leaveMissileGroups(e, ship);
        expect(!msl::isHeld(ship, 973, 211.0f), "7: a stock group's message ends the hold", 0, 7);
        fire(7, 1);
        w.w32(message + 0x1C, 6);
        w.ready[gunAt[0]] = false;
        fire(6, 0);                                                   // group 6, Tomahawk chosen: the SAM hold is not this type
        expect(!msl::isHeld(ship, 973, 211.0f), "another type chosen: the hold ends", 0, 6);
        // SAM target without an order: the aircraft under the crosshair (pick screen +4Ch); not a ship, not for group 6
        {
            const u32 view = object(), pick = object(), plane = object(), enemyShip = object();
            w.w32(game::exe::var::view, view); w.w32(view + 0xCC, pick);
            w.kinds[plane] = {5, 15}; w.kinds[enemyShip] = {5, 6};
            w.w32(pick + 0x4C, plane);
            expect(wg::missileTarget(e, ship, 7) == plane && wg::missileTarget(e, ship, 6) == 0, "7: the aircraft under the crosshair is the SAM's target", 0, 7);
            w.w32(pick + 0x4C, enemyShip);
            expect(wg::missileTarget(e, ship, 7) == 0, "7: a ship under the crosshair is no SAM target", 0, 7);
            w.w32(pick + 0x4C, plane); w.mem[plane + 0x5D] = 1;
            expect(wg::missileTarget(e, ship, 7) == 0, "7: a dead aircraft is no target", 0, 7);
            w.w32(game::exe::var::view, 0);
        }
        w.w32(message + 0x1C, 6);
        msl::releaseHold();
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
        // M5: ship anti-ship, ship SAMs (973/997), air-launched cruise (1000/1001/1013..1015), and guided AAMs (1010/1011/1029) switched;
        // Ohka (156), Funryu (370), and AIM-54 (1026, no SmartAamFlights profile yet) remain DummyKamikazePlane
        int switchedShip = 0, switchedAir = 0, untouched = 0;
        for (const AssetMissile& d : kAssetMissiles) {
            const bool onShip = std::strcmp(d.function, "BOMBPLATFORM") != 0;
            const bool expectSwitched = onShip || (d.vehicle != 156 && d.vehicle != 370 && d.vehicle != 1026);
            expect(wm::isSwitchedMissile(d.vehicle) == expectSwitched, "M5: switched table matches guided ship + air missiles", d.device, d.vehicle);
            expect(wm::isSwitchedAirMissile(d.vehicle) == (!onShip && expectSwitched), "M5: air-missile subset matches plane-rack guided missiles", d.device, d.vehicle);
            if (!expectSwitched) ++untouched;
            else if (onShip) ++switchedShip;
            else ++switchedAir;
        }
        expect(switchedShip == 8 && switchedAir == 8 && untouched == 3 && !wm::isSwitchedMissile(156) && !wm::isSwitchedMissile(370) && !wm::isSwitchedMissile(1026),
               "M5: 8 ship launchers + 8 plane racks switched, 3 untouched (Ohka, Funryu, AIM-54)", switchedShip, switchedAir);
    }
    // ---- M5 guidance dispatch (missile_host.h stepShot): SAM (SmartSamProfiles), air-launched cruise (SmartMissile air), AAM (SmartAamFlights)
    {
        wm::claimLuaThread();                                            // this thread plays the fixed step's thread: stepShot runs only there
        struct MockState;
        struct MockTable;
        using TablePtr = std::shared_ptr<MockTable>;
        using Fn = std::function<int(MockState*, int)>;
        struct Nil {};
        struct Val { std::variant<Nil, bool, double, std::string, TablePtr, Fn> v; };
        struct MockTable { std::map<std::string, Val> fields; std::map<int, Val> items; };
        struct MockState {
            std::vector<Val> stack;
            TablePtr globals = std::make_shared<MockTable>();
            double now = 0.0;
            int impacts = 0, kills = 0, effects = 0, narratives = 0;
            double damageTotal = 0.0;
            std::string lastNarrative, lastEffect;
            int absIndex(int i) const { return i > 0 ? i - 1 : static_cast<int>(stack.size()) + i; }
            Val& at(int i) { return stack[static_cast<size_t>(absIndex(i))]; }
        };
        struct MockLua {
            using S = MockState;
            static int gettop(S* L) { g_luaCallThreads.note(); return static_cast<int>(L->stack.size()); }
            static void settop(S* L, int i) { g_luaCallThreads.note();
                const int n = i >= 0 ? i : static_cast<int>(L->stack.size()) + i + 1;
                L->stack.resize(static_cast<size_t>(n > 0 ? n : 0), Val{Nil{}});
            }
            static int type(S* L, int i) { g_luaCallThreads.note();
                const int idx = L->absIndex(i);
                if (idx < 0 || idx >= static_cast<int>(L->stack.size())) return 0;
                const auto& v = L->stack[static_cast<size_t>(idx)].v;
                if (std::holds_alternative<Nil>(v)) return 0;
                if (std::holds_alternative<bool>(v)) return 1;
                if (std::holds_alternative<double>(v)) return 3;
                if (std::holds_alternative<std::string>(v)) return 4;
                if (std::holds_alternative<TablePtr>(v)) return 5;
                return 6;
            }
            static double tonumber(S* L, int i) {
                const auto& v = L->at(i).v;
                if (auto* d = std::get_if<double>(&v)) return *d;
                if (auto* s = std::get_if<std::string>(&v)) return std::strtod(s->c_str(), nullptr);
                return 0.0;
            }
            static int toboolean(S* L, int i) {
                const auto& v = L->at(i).v;
                if (std::holds_alternative<Nil>(v)) return 0;
                if (auto* b = std::get_if<bool>(&v)) return *b ? 1 : 0;
                return 1;
            }
            static const char* tostr(S* L, int i) {
                if (auto* s = std::get_if<std::string>(&L->at(i).v)) return s->c_str();
                return nullptr;
            }
            static void pushnil(S* L) { L->stack.push_back(Val{Nil{}}); }
            static void pushnumber(S* L, double v) { g_luaCallThreads.note(); L->stack.push_back(Val{v}); }
            static void pushboolean(S* L, int b) { L->stack.push_back(Val{b != 0}); }
            static void pushstring(S* L, const char* s) { g_luaCallThreads.note(); L->stack.push_back(Val{std::string(s ? s : "")}); }
            static void pushvalue(S* L, int i) { Val copy = L->at(i); L->stack.push_back(copy); }
            static void getfield(S* L, int i, const char* k) { g_luaCallThreads.note();
                if (auto* t = std::get_if<TablePtr>(&L->at(i).v)) {
                    auto it = (*t)->fields.find(k);
                    L->stack.push_back(it != (*t)->fields.end() ? it->second : Val{Nil{}});
                } else pushnil(L);
            }
            static void setfield(S* L, int i, const char* k) { g_luaCallThreads.note();
                const int idx = L->absIndex(i);
                Val val = L->stack.back(); L->stack.pop_back();
                if (auto* t = std::get_if<TablePtr>(&L->stack[static_cast<size_t>(idx)].v)) {
                    if (std::holds_alternative<Nil>(val.v)) (*t)->fields.erase(k);
                    else (*t)->fields[k] = val;
                }
            }
            static void gettable(S* L, int i) {
                const int idx = L->absIndex(i);
                Val key = L->stack.back(); L->stack.pop_back();
                if (auto* t = std::get_if<TablePtr>(&L->stack[static_cast<size_t>(idx)].v)) {
                    if (auto* d = std::get_if<double>(&key.v)) {
                        auto it = (*t)->items.find(static_cast<int>(*d));
                        L->stack.push_back(it != (*t)->items.end() ? it->second : Val{Nil{}});
                        return;
                    }
                    if (auto* s = std::get_if<std::string>(&key.v)) {
                        auto it = (*t)->fields.find(*s);
                        L->stack.push_back(it != (*t)->fields.end() ? it->second : Val{Nil{}});
                        return;
                    }
                }
                pushnil(L);
            }
            static void getglobal(S* L, const char* n) { g_luaCallThreads.note();
                auto it = L->globals->fields.find(n);
                L->stack.push_back(it != L->globals->fields.end() ? it->second : Val{Nil{}});
            }
            static void setglobal(S* L, const char* n) {
                Val val = L->stack.back(); L->stack.pop_back();
                L->globals->fields[n] = val;
            }
            static int pcall(S* L, int nargs, int nres) {
                const int fnIdx = static_cast<int>(L->stack.size()) - nargs - 1;
                if (fnIdx < 0 || !std::holds_alternative<Fn>(L->stack[static_cast<size_t>(fnIdx)].v)) {
                    settop(L, fnIdx); pushstring(L, "not a function"); return 1;
                }
                Fn fn = std::get<Fn>(L->stack[static_cast<size_t>(fnIdx)].v);
                const int got = fn(L, fnIdx + 2);
                std::vector<Val> res;
                for (int r = 0; r < nres; ++r)
                    res.push_back(r < got ? L->stack[L->stack.size() - static_cast<size_t>(got - r)] : Val{Nil{}});
                L->stack.resize(static_cast<size_t>(fnIdx));
                for (Val& rv : res) L->stack.push_back(rv);
                return 0;
            }
            static void rawgeti(S* L, int i, int n) {
                if (auto* t = std::get_if<TablePtr>(&L->at(i).v)) {
                    auto it = (*t)->items.find(n);
                    L->stack.push_back(it != (*t)->items.end() ? it->second : Val{Nil{}});
                } else pushnil(L);
            }
            static int rawequal(S* L, int a, int b) {
                const auto& va = L->at(a).v; const auto& vb = L->at(b).v;
                if (va.index() != vb.index()) return 0;
                if (std::holds_alternative<Nil>(va)) return 1;
                if (auto* x = std::get_if<bool>(&va)) return *x == std::get<bool>(vb);
                if (auto* x = std::get_if<double>(&va)) return *x == std::get<double>(vb);
                if (auto* x = std::get_if<std::string>(&va)) return *x == std::get<std::string>(vb);
                if (auto* x = std::get_if<TablePtr>(&va)) return *x == std::get<TablePtr>(vb);
                return 0;
            }
            static void createtable(S* L, int, int) { L->stack.push_back(Val{std::make_shared<MockTable>()}); }
            static void insert(S* L, int i) {
                const int idx = L->absIndex(i);
                Val top = L->stack.back(); L->stack.pop_back();
                L->stack.insert(L->stack.begin() + idx, top);
            }
            static int checkstack(S*, int) { g_luaCallThreads.note(); return 1; }
        };
        struct ShotBody {
            msl::Vec3 p{}, f{0, 0, 1};
            double v = 0.0;
            bool ended = false;
            msl::Vec3 place() const { return p; }
            msl::Vec3 forward() const { return f; }
            void steer(const msl::Vec3& d) { f = d; }
            void setSpeed(double s) { v = s; }
            void end() { ended = true; }
            const char* why = nullptr;                                    // how its law ended it (missile_flight.cpp "MSL ... end:")
            bool airBurstEfx = false, armorEfx = false, bursted = false, blasted = false;   // the class's ExplAirEfx / ExplArmorEfx (missile_flight.cpp RocketBody)
            bool hasEffect(int how) const { return how == wm::kEndsInAir ? airBurstEfx : how == wm::kEndsOnShip && armorEfx; }
            void endWith(int how, const msl::Vec3&) { (how == wm::kEndsInAir ? bursted : blasted) = true; }
            void fly(double dt) { if (!ended) { p.x += f.x * v * dt; p.y += f.y * v * dt; p.z += f.z * v * dt; } }
        };
        static std::map<double, msl::GuideState> guideMap;
        guideMap.clear();
        auto guideFor = [](double key, double) -> msl::GuideState& { return guideMap[key]; };
        auto mkTab = []() { return std::make_shared<MockTable>(); };
        auto mkVec = [&](double x, double y, double z) {
            auto t = mkTab(); t->fields["x"] = Val{x}; t->fields["y"] = Val{y}; t->fields["z"] = Val{z}; return t;
        };
        auto mkUnit = [&](double id, const char* name, double party, double x, double y, double z) {
            auto u = mkTab();
            u->fields["ID"] = Val{id}; u->fields["Name"] = Val{std::string(name)}; u->fields["Party"] = Val{party};
            u->fields["_pos"] = Val{mkVec(x, y, z)};
            auto cls = mkTab(); cls->fields["ID"] = Val{100.0}; cls->fields["Length"] = Val{120.0};
            u->fields["Class"] = Val{cls};
            return u;
        };
        auto initLua = [&](MockState& L) {
            auto& G = L.globals->fields;
            G["GameTime"] = Val{Fn{[](MockState* s, int) { MockLua::pushnumber(s, s->now); return 1; }}};
            G["tostring"] = Val{Fn{[](MockState* s, int a) {
                const int ty = MockLua::type(s, a);
                if (ty == 4) MockLua::pushvalue(s, a);
                else if (ty == 3) MockLua::pushstring(s, msl::LuaNum(MockLua::tonumber(s, a)).c_str());
                else MockLua::pushstring(s, ty == 0 ? "nil" : "obj");
                return 1;
            }}};
            G["GetPosition"] = Val{Fn{[](MockState* s, int a) { MockLua::getfield(s, a, "_pos"); return 1; }}};
            G["GetRotation"] = Val{Fn{[&](MockState* s, int) { s->stack.push_back(Val{mkVec(0, 0, 0)}); return 1; }}};
            G["luaSmartSelected"] = Val{Fn{[](MockState* s, int) { MockLua::pushnil(s); return 1; }}};
            G["luaSmartLog"] = Val{Fn{[](MockState*, int) { return 0; }}};
            G["luaSmartRand"] = Val{Fn{[](MockState* s, int) { MockLua::pushnumber(s, 0.99); return 1; }}};
            G["luaSmartCanAskTarget"] = Val{Fn{[](MockState* s, int a) { MockLua::pushboolean(s, MockLua::type(s, a) == 5 ? 1 : 0); return 1; }}};
            G["UnitGetAttackTarget"] = Val{Fn{[](MockState* s, int a) { MockLua::getfield(s, a, "_attack"); return 1; }}};
            G["luaTomahawkTargetAllowed"] = Val{Fn{[](MockState* s, int a) {
                MockLua::getfield(s, a, "Dead");
                const bool dead = MockLua::toboolean(s, -1) != 0; MockLua::settop(s, -2);
                MockLua::pushboolean(s, MockLua::type(s, a) == 5 && !dead ? 1 : 0); return 1;
            }}};
            G["luaStandardGetPlane"] = Val{Fn{[](MockState* s, int a) {
                MockLua::getfield(s, a, "_member");
                if (MockLua::type(s, -1) == 5) { MockLua::getfield(s, -1, "ID"); return 2; }
                MockLua::settop(s, -2);
                if (MockLua::type(s, a) == 5) { MockLua::pushvalue(s, a); MockLua::getfield(s, a, "ID"); return 2; }
                MockLua::pushnil(s); MockLua::pushnil(s); return 2;
            }}};
            G["luaStandardPlaneByID"] = Val{Fn{[](MockState* s, int a) {
                const int id = static_cast<int>(MockLua::tonumber(s, a));
                MockLua::getglobal(s, "thisTable");
                MockLua::rawgeti(s, -1, id);
                return 1;
            }}};
            G["luaStandardImpact"] = Val{Fn{[](MockState* s, int) { ++s->impacts; return 0; }}};
            G["Effect"] = Val{Fn{[](MockState* s, int a) {
                ++s->effects; if (const char* n = MockLua::tostr(s, a)) s->lastEffect = n; return 0;
            }}};
            G["AddDamage"] = Val{Fn{[](MockState* s, int a) { s->damageTotal += MockLua::tonumber(s, a + 1); return 0; }}};
            G["Kill"] = Val{Fn{[](MockState* s, int a) {
                ++s->kills; MockLua::pushboolean(s, 1); MockLua::setfield(s, a, "Dead"); return 0;
            }}};
            G["MissionNarrative"] = Val{Fn{[](MockState* s, int a) {
                ++s->narratives; if (const char* n = MockLua::tostr(s, a)) s->lastNarrative = n; return 0;
            }}};
            G["SmartAamFlightLog"] = Val{Fn{[](MockState*, int) { return 0; }}};
            G["SmartAamTraceWrite"] = Val{Fn{[](MockState*, int) { return 0; }}};
            G["SmartAamTracePoint"] = Val{Fn{[](MockState* s, int) { MockLua::pushstring(s, "0,0,0"); return 1; }}};
            G["thisTable"] = Val{mkTab()};

            // SmartMissile: 1000 AGM-109 (air = true, drop = 3, keepLock = true)
            auto sm = mkTab();
            auto agm = mkTab();
            agm->fields["name"] = Val{std::string("AGM-109")}; agm->fields["cruise"] = Val{200.0}; agm->fields["boost"] = Val{0.0};
            agm->fields["air"] = Val{true}; agm->fields["keepLock"] = Val{true}; agm->fields["drop"] = Val{3.0};
            sm->items[1000] = Val{agm};
            G["SmartMissile"] = Val{sm};

            auto sg = mkTab();
            sg->fields["enabled"] = Val{true}; sg->fields["turn"] = Val{40.0}; sg->fields["pitchOver"] = Val{70.0};
            sg->fields["dive"] = Val{25.0}; sg->fields["climb"] = Val{15.0}; sg->fields["glide"] = Val{1800.0};
            sg->fields["lead"] = Val{0.9}; sg->fields["boostDist"] = Val{6000.0}; sg->fields["boostMin"] = Val{0.45};
            G["SmartGuide"] = Val{sg};
            auto sad = mkTab(); sad->fields["angle"] = Val{7.0}; sad->fields["ahead"] = Val{400.0}; sad->fields["skim"] = Val{30.0};
            G["SmartAirDrop"] = Val{sad};
            auto sf = mkTab(); sf->fields["enabled"] = Val{true}; sf->fields["radius"] = Val{30.0}; sf->fields["height"] = Val{6.0}; sf->fields["samples"] = Val{8.0};
            auto sfd = mkTab(); sfd->items[1000] = Val{3200.0}; sf->fields["damage"] = Val{sfd};
            G["SmartFuze"] = Val{sf};
            auto mkPairs = [&](std::initializer_list<std::pair<double, double>> ps) {
                auto t = mkTab(); int idx = 1;
                for (auto [x, y] : ps) { auto p = mkTab(); p->items[1] = Val{x}; p->items[2] = Val{y}; t->items[idx++] = Val{p}; }
                return t;
            };
            G["SmartSpeedByCos"] = Val{mkPairs({{-1, 0.5}, {0.9, 0.85}, {1, 1.0}})};
            G["SmartCapByDist"] = Val{mkPairs({{0, 80}, {1500, 400}})};
            G["SmartAltByDist"] = Val{mkPairs({{0, 85}, {2500, 40}})};

            // SmartSamProfiles + SmartStandard (973 Standard, 997 5V55R)
            auto ssp = mkTab();
            auto p973 = mkTab();
            p973->fields["speed"] = Val{0.90}; p973->fields["miss"] = Val{0.05}; p973->fields["name"] = Val{std::string("SM")};
            p973->fields["flightTime"] = Val{20.0}; p973->fields["flightRange"] = Val{7200.0}; p973->fields["maxPasses"] = Val{5.0};
            ssp->items[973] = Val{p973};
            auto p997 = mkTab();
            p997->fields["speed"] = Val{1.05}; p997->fields["miss"] = Val{0.03}; p997->fields["name"] = Val{std::string("V55R")};
            p997->fields["flightTime"] = Val{25.0}; p997->fields["flightRange"] = Val{9000.0}; p997->fields["maxPasses"] = Val{6.0};
            ssp->items[997] = Val{p997};
            G["SmartSamProfiles"] = Val{ssp};
            auto sst = mkTab();
            sst->fields["cruise"] = Val{700.0}; sst->fields["turnSpeed"] = Val{260.0}; sst->fields["startSpeed"] = Val{160.0};
            sst->fields["boost"] = Val{0.6}; sst->fields["proxFuse"] = Val{55.0};
            G["SmartStandard"] = Val{sst};

            // SmartAamFlights + SmartAamDeparture + SmartAamRelease / Cfg (1010 AIM-9, 1029 AIM-120C)
            auto saf = mkTab();
            auto a1010 = mkTab();
            a1010->fields["name"] = Val{std::string("AIM-9")}; a1010->fields["launch"] = Val{285.0}; a1010->fields["cruise"] = Val{490.0};
            a1010->fields["time"] = Val{7.6}; a1010->fields["fuse"] = Val{30.0};
            saf->items[1010] = Val{a1010};
            auto a1029 = mkTab();
            a1029->fields["name"] = Val{std::string("AIM-120C")}; a1029->fields["launch"] = Val{300.0}; a1029->fields["cruise"] = Val{560.0};
            a1029->fields["time"] = Val{8.8}; a1029->fields["fuse"] = Val{30.0};
            saf->items[1029] = Val{a1029};
            G["SmartAamFlights"] = Val{saf};
            auto sadep = mkTab();
            sadep->fields["hold"] = Val{0.85}; sadep->fields["travel"] = Val{235.0}; sadep->fields["lead"] = Val{145.0};
            sadep->fields["ramp"] = Val{0.24}; sadep->fields["drop"] = Val{28.0}; sadep->fields["minimumDrop"] = Val{10.0};
            sadep->fields["ahead"] = Val{300.0}; sadep->fields["dropAhead"] = Val{135.0}; sadep->fields["waypoint"] = Val{1400.0};
            sadep->fields["carrierGuardRange"] = Val{260.0}; sadep->fields["carrierGuardRadius"] = Val{55.0};
            G["SmartAamDeparture"] = Val{sadep};
            auto sar = mkTab(); sar->items[1010] = Val{std::string("rail")}; sar->items[1029] = Val{std::string("eject")};
            G["SmartAamRelease"] = Val{sar};
            auto sarc = mkTab();
            auto rail = mkTab(); rail->fields["hold"] = Val{0.1}; rail->fields["drop"] = Val{0.5}; rail->fields["ignitionDelay"] = Val{0.0};
            auto eject = mkTab(); eject->fields["hold"] = Val{0.4}; eject->fields["drop"] = Val{12.0}; eject->fields["ignitionDelay"] = Val{0.3};
            sarc->fields["rail"] = Val{rail}; sarc->fields["eject"] = Val{eject};
            G["SmartAamReleaseCfg"] = Val{sarc};
        };

        auto flyOut = [&](MockState& L, ShotBody& body, const char* key, int steps) {   // steps of 0.1 s until it ends; false = Lua error
            MockLua::settop(&L, 0);
            for (int k = 0; k < steps && !body.ended; ++k) {
                L.now += 0.1; body.fly(0.1);
                if (!wm::stepShot<MockLua>(&L, guideFor, body, key, nullptr)) return false;
            }
            return MockLua::gettop(&L) == 0;
        };
        // 1) Ship SAM 973: locks squadron member via luaStandardGetPlane, guides via SamStepBody, triggers luaStandardImpact
        {
            MockState L; initLua(L);
            auto ship = mkUnit(10, "Burke", 0, 0, 10, 0);
            auto member = mkUnit(21, "Zero_1", 1, 0, 200, 900);
            auto squad = mkUnit(20, "ZeroSquad", 1, 0, 200, 900);
            squad->fields["_member"] = Val{member};
            std::get<TablePtr>(L.globals->fields["thisTable"].v)->items[21] = Val{member};
            ShotBody body{{0, 15, 0}, {0, 0, 1}, 0, false};
            L.stack.push_back(Val{ship}); const int ownerIdx = MockLua::gettop(&L);
            L.stack.push_back(Val{squad}); const int targetIdx = MockLua::gettop(&L);
            wm::Launch launch{973.0, 1e7, ownerIdx, targetIdx};
            bool ok = wm::stepShot<MockLua>(&L, guideFor, body, "s10000000", &launch);
            expect(ok && std::fabs(body.v - 144.0) < 1e-3 && !body.ended, "M5 SAM 973: launch tick locks plane at 144 m/s", 0, 973);
            MockLua::settop(&L, 0);
            for (int k = 1; k <= 80 && !body.ended; ++k) {
                L.now += 0.1; body.fly(0.1);
                ok = wm::stepShot<MockLua>(&L, guideFor, body, "s10000000", nullptr);
                if (!ok) break;
            }
            expect(ok && body.ended && L.impacts == 1 && MockLua::gettop(&L) == 0 && body.why && std::string(body.why) == "hit", "M5 SAM 973: guides via SamStepBody to proximity impact (end: hit)", L.impacts, 973);
        }
        // 2) Ship SAM 997 without lock: airbursts cleanly; SAM 973 past flightTime enters fuel-cutoff coast (MoveTo ignored on shot) and ends at water
        {
            MockState L; initLua(L);
            auto ship = mkUnit(11, "Slava", 1, 0, 10, 0);
            ShotBody body{{0, 15, 0}, {0, 0, 1}, 0, false};
            L.stack.push_back(Val{ship});
            wm::Launch launch{997.0, 1e7 + 1, MockLua::gettop(&L), 0};
            bool ok = wm::stepShot<MockLua>(&L, guideFor, body, "s10000001", &launch);
            const bool climbs = ok && !body.ended && body.f.y > 0.5;
            ok = ok && flyOut(L, body, "s10000001", 80);
            // B10.50 owner: a missile without a target blew up at mast height; now it climbs and bursts above msl::kBurstHeight (150 m)
            expect(climbs && ok && body.ended && L.lastEffect == "Impact5InchFlak" && body.p.y >= msl::kBurstHeight && L.effects == 1,
                   "M5 SAM 997: no-lock climbs from the cell and airbursts above 150 m (stock burst: its class has no ExplAirEfx)", static_cast<int>(body.p.y), 997);
        }
        {   // the same with an ExplAirEfx in its class: the shot shows that one (no Lua Effect by name)
            MockState L; initLua(L);
            auto ship = mkUnit(11, "Slava", 1, 0, 10, 0);
            ShotBody body{{0, 15, 0}, {0, 0, 1}, 0, false};
            body.airBurstEfx = true;
            L.stack.push_back(Val{ship});
            wm::Launch launch{997.0, 1e7 + 9, MockLua::gettop(&L), 0};
            bool ok = wm::stepShot<MockLua>(&L, guideFor, body, "s10000009", &launch);
            ok = ok && flyOut(L, body, "s10000009", 80);
            expect(ok && body.ended && body.bursted && L.effects == 0 && body.p.y >= msl::kBurstHeight && body.why && std::string(body.why) == "lost",
                   "M5 SAM 997: no-lock burst uses its class's own ExplAirEfx", L.effects, 997);
        }
        {
            MockState L; initLua(L);
            auto ship = mkUnit(12, "Burke2", 0, 0, 10, 0);
            auto farPlane = mkUnit(22, "FarPlane", 1, 0, 500, 6000);   // in reach (acquireRange 6500); it flies off, the SAM runs out
            std::get<TablePtr>(L.globals->fields["thisTable"].v)->items[22] = Val{farPlane};
            ShotBody body{{0, 15, 0}, {0, 0, 1}, 0, false};
            L.stack.push_back(Val{ship}); const int oIdx = MockLua::gettop(&L);
            L.stack.push_back(Val{farPlane}); const int tIdx = MockLua::gettop(&L);
            wm::Launch launch{973.0, 1e7 + 6, oIdx, tIdx};
            bool ok = wm::stepShot<MockLua>(&L, guideFor, body, "s10000006", &launch);
            MockLua::settop(&L, 0);
            L.now += 21.0; body.fly(0.1);   // past flightTime (20 s): fuel cutoff -> coast downward -> water impact
            for (int k = 0; k < 20 && !body.ended; ++k) {
                ok = wm::stepShot<MockLua>(&L, guideFor, body, "s10000006", nullptr);
                if (!ok) break;
                L.now += 0.2; body.fly(0.2);
            }
            expect(ok && body.ended && L.lastEffect == "KamikazeImpactWater" && body.why && std::string(body.why) == "miss", "M5 SAM 973: fuel-cutoff coast ends at water without MoveTo error (end: miss)", L.effects, 973);
        }
        // 2b) B10.42: SAM 973 at a formation 8.6 km out (gun range 18000 > reach 7200): no flight to fuel-out and a dive into the sea;
        //     luaStandardFindTarget takes no group beyond SmartStandard.acquireRange, so the launch tick bursts it in the air at once
        {
            MockState L; initLua(L);
            auto ship = mkUnit(13, "Burke3", 0, 0, 10, 0);
            auto squad = mkUnit(23, "2xB6N", 1, 0, 600, 8600);
            ShotBody body{{0, 35, 0}, {0, 1, 0}, 40, false};
            L.stack.push_back(Val{ship}); const int oIdx = MockLua::gettop(&L);
            L.stack.push_back(Val{squad}); const int tIdx = MockLua::gettop(&L);
            wm::Launch launch{973.0, 1e7 + 7, oIdx, tIdx};
            bool ok = wm::stepShot<MockLua>(&L, guideFor, body, "s10000007", &launch);
            const bool chosen = launch.targetId == 23.0;
            ok = ok && flyOut(L, body, "s10000007", 80);
            expect(ok && chosen && body.ended && L.lastEffect == "Impact5InchFlak" && body.p.y >= msl::kBurstHeight,
                   "M5 SAM 973: target beyond acquireRange (8.6 km) climbs and bursts high in the air, no fuel-out dive", L.effects, 973);
        }
        // 2c) B10.42: Tomahawk 972 from a ship gun with no target (log "target 0"): the launch tick takes the salvo plan's target
        //     (missile_host.h planTargets over recon[side].enemy); with none it climbs and bursts high (Tomahawk no-lock)
        // 2d) salvo plan (owner 17/12 on B10.50, B10.53 TRN9 "4 Tomahawks + 1 Harpoon at target 15"): each launch takes the best target that
        //     still needs missiles, by kind and health; the side's count is the list of launched missiles; the player's own shot keeps his
        {
            auto addTomahawk = [&](MockState& L) {
                auto tom = mkTab();
                tom->fields["name"] = Val{std::string("Tomahawk")}; tom->fields["cruise"] = Val{196.0}; tom->fields["boost"] = Val{2.8};
                tom->fields["startTime"] = Val{2.8}; tom->fields["startSpeed"] = Val{95.0}; tom->fields["fixedBoost"] = Val{true};
                tom->fields["range"] = Val{14000.0}; tom->fields["land"] = Val{true};
                std::get<TablePtr>(L.globals->fields["SmartMissile"].v)->items[972] = Val{tom};
            };
            // recon[0].enemy[kind] = { units }, the globals planTargets reads, and Lua's next over a mock table (items, then fields)
            auto addWorld = [&](MockState& L, std::vector<std::pair<std::string, TablePtr>> units) {
                auto G = L.globals;
                G->fields["next"] = Val{Fn{[](MockState* st, int a) {
                    auto t = std::get<TablePtr>(st->at(a).v);
                    const Val k = st->at(a + 1);
                    std::vector<std::pair<Val, Val>> all;
                    for (auto& [i, v] : t->items) all.push_back({Val{static_cast<double>(i)}, v});
                    for (auto& [f, v] : t->fields) all.push_back({Val{f}, v});
                    size_t at = 0;
                    if (!std::holds_alternative<Nil>(k.v)) {
                        for (; at < all.size(); ++at) {
                            const auto& kv = all[at].first.v;
                            if (kv.index() == k.v.index() && ((std::holds_alternative<double>(kv) && std::get<double>(kv) == std::get<double>(k.v)) ||
                                                              (std::holds_alternative<std::string>(kv) && std::get<std::string>(kv) == std::get<std::string>(k.v)))) break;
                        }
                        ++at;
                    }
                    if (at >= all.size()) { MockLua::pushnil(st); return 1; }
                    st->stack.push_back(all[at].first); st->stack.push_back(all[at].second); return 2;
                }}};
                G->fields["GetHpPercentage"] = Val{Fn{[](MockState* s2, int a) {
                    MockLua::getfield(s2, a, "_hp");
                    if (MockLua::type(s2, -1) != 3) { MockLua::settop(s2, -2); MockLua::pushnumber(s2, 1.0); }
                    return 1;
                }}};
                auto types = mkTab(); int i = 1;
                for (const char* k : {"battleship", "cruiser", "destroyer", "mothership", "cargo", "landingship", "torpedoboat"}) types->items[i++] = Val{std::string(k)};
                G->fields["MissileShipTypes"] = Val{types};
                auto sa = mkTab(); sa->fields["minRange"] = Val{1200.0}; G->fields["SmartAuto"] = Val{sa};
                auto w = mkTab(); w->fields["battleship"] = Val{3.0}; w->fields["cruiser"] = Val{2.0}; w->fields["destroyer"] = Val{1.0};
                G->fields["SmartAutoWeight"] = Val{w};
                auto enemy = mkTab();
                auto tt = std::get<TablePtr>(G->fields["thisTable"].v);
                for (auto& [kind, u] : units) {
                    if (!enemy->fields.count(kind)) enemy->fields[kind] = Val{mkTab()};
                    auto list = std::get<TablePtr>(enemy->fields[kind].v);
                    list->items[static_cast<int>(list->items.size()) + 1] = Val{u};
                    tt->fields[msl::LuaNum(std::get<double>(u->fields["ID"].v))] = Val{u};
                }
                auto side0 = mkTab(); side0->fields["enemy"] = Val{enemy};
                auto recon = mkTab(); recon->items[0] = Val{side0};
                G->fields["recon"] = Val{recon};
            };
            static std::map<int32_t, int> flying;                          // the side's launched missiles per target (missile_flight.cpp committedOn)
            static std::vector<std::string> planLines;
            wm::planEnv().committedOn = [](int32_t t, int32_t) { auto it = flying.find(t); return it == flying.end() ? 0 : it->second; };
            wm::planEnv().log = [](const char* line) { planLines.push_back(line); };
            int picked = 0, none = 0;
            for (int withEnemy = 1; withEnemy >= 0; --withEnemy) {
                MockState L; initLua(L); addTomahawk(L);
                flying.clear();
                auto ship = mkUnit(14, "Burke4", 0, 0, 10, 0);
                auto enemy = mkUnit(32, "Kongo", 1, 0, 0, 9000);
                if (withEnemy) addWorld(L, {{"battleship", enemy}}); else addWorld(L, {});
                ShotBody body{{0, 35, 0}, {0, 1, 0}, 40, false};
                L.stack.push_back(Val{ship});
                wm::Launch launch{972.0, 1e7 + 8, MockLua::gettop(&L), 0};
                const bool ok = wm::stepShot<MockLua>(&L, guideFor, body, "s10000008", &launch);
                if (withEnemy) picked = ok && !body.ended && launch.targetId == 32.0;
                else none = ok && !body.ended && launch.targetId == 0.0 && flyOut(L, body, "s10000008", 80) && body.ended && body.p.y >= msl::kBurstHeight;
            }
            expect(picked && none, "M5 Tomahawk 972 fired with gun target 0: the plan picks the enemy ship, climbs and bursts high if none", picked + 2 * none, 972);
            {   // 5 launches of one Burke: a full cruiser (weight 2) wants 3, a destroyer 1, a far one beyond 0.85 x range none; the 5th has no
                // room: its launcher's target. A cruiser at 40 % wants 2. The player's shot keeps his target.
                int got[64] = {}, fifth = 0, ordered = 0, stackOk = 1;
                planLines.clear();
                for (int round = 0; round < 2; ++round) {
                    MockState L; initLua(L); addTomahawk(L);
                    flying.clear();
                    auto ship = mkUnit(15, "Burke5", 0, 0, 10, 0);
                    auto dd = mkUnit(34, "Fubuki", 1, 0, 0, 6000), ca = mkUnit(35, "Myoko", 1, 500, 0, 9000), far = mkUnit(37, "Yamato", 1, 0, 0, 13000);
                    auto gunTarget = mkUnit(36, "Kongo", 1, 0, 0, 7000);
                    if (round == 1) ca->fields["_hp"] = Val{0.4};
                    addWorld(L, {{"destroyer", dd}, {"cruiser", ca}, {"battleship", far}});
                    for (int k = 0; k < 5; ++k) {
                        ShotBody body{{0, 35, 0}, {0, 1, 0}, 40, false};
                        L.stack.push_back(Val{ship}); const int oIdx = MockLua::gettop(&L);
                        L.stack.push_back(Val{gunTarget}); const int tIdx = MockLua::gettop(&L);
                        wm::Launch launch{972.0, 1e7 + 20 + k + 10 * round, oIdx, tIdx};
                        const std::string key = "s1000" + std::to_string(20 + k + 10 * round);
                        const bool ok = wm::stepShot<MockLua>(&L, guideFor, body, key.c_str(), &launch);
                        stackOk = stackOk && ok && MockLua::gettop(&L) == 2;
                        MockLua::settop(&L, 0);
                        const int t = static_cast<int>(launch.targetId);
                        ++flying[t];
                        if (round == 0) { ++got[t]; if (k == 4) fifth = t; }
                    }
                    if (round == 1) ordered = flying[35] == 2 && flying[34] == 1 && flying[36] == 2;
                }
                {
                    MockState L; initLua(L); addTomahawk(L);
                    flying.clear();
                    auto ship = mkUnit(15, "Burke5", 0, 0, 10, 0);
                    auto gunTarget = mkUnit(36, "Kongo", 1, 0, 0, 7000);
                    addWorld(L, {{"cruiser", mkUnit(35, "Myoko", 1, 500, 0, 9000)}});
                    ShotBody body{{0, 35, 0}, {0, 1, 0}, 40, false};
                    L.stack.push_back(Val{ship}); const int oIdx = MockLua::gettop(&L);
                    L.stack.push_back(Val{gunTarget}); const int tIdx = MockLua::gettop(&L);
                    wm::Launch launch{972.0, 1e7 + 40, oIdx, tIdx};
                    launch.ordered = true;
                    ordered = ordered && wm::stepShot<MockLua>(&L, guideFor, body, "s10000040", &launch) && launch.targetId == 36.0;
                }
                expect(stackOk && got[35] == 3 && got[34] == 1 && got[37] == 0 && fifth == 36, "salvo plan: cruiser 3, destroyer 1, none out of reach, 5th to its launcher's target",
                       got[35] * 100 + got[34] * 10 + fifth, 972);
                expect(ordered, "salvo plan: a cruiser at 40 % wants 2; the player's shot keeps his target", 0, 972);
                expect(!planLines.empty() && planLines[0] == "AUTO Burke5 plan Myoko id 35 (ca hp 100%): wants 3, flying/queued 0, now 1",
                       "salvo plan: the gate's plan line (ship, target, id, kind code, hp, W, C, K)", static_cast<int>(planLines.size()), 972);
            }
            {   // a ship's SAM cap = SmartFc.ships[class].midcourse when FC is on (one number for FcCan and gun_fire.h's gate), else 2
                int caps[3] = {};
                for (int mode = 0; mode < 3; ++mode) {
                    MockState L; initLua(L);
                    auto ship = mkUnit(16, "Burke6", 0, 0, 10, 0);
                    std::get<TablePtr>(ship->fields["Class"].v)->fields["ID"] = Val{969.0};
                    auto fc = mkTab(); fc->fields["enabled"] = Val{mode != 2};
                    auto ships = mkTab(); auto burke = mkTab(); burke->fields["midcourse"] = Val{mode == 0 ? 2.0 : 12.0};
                    ships->items[969] = Val{burke}; fc->fields["ships"] = Val{ships};
                    L.globals->fields["SmartFc"] = Val{fc};
                    L.stack.push_back(Val{ship});
                    msl::LuaHost<MockLua> h{};
                    h.L = &L;
                    bool fromRow = false;
                    caps[mode] = wm::samCapOf<MockLua>(h, MockLua::gettop(&L), &fromRow);
                    caps[mode] += fromRow == (mode != 2) ? 0 : 10000;
                    caps[mode] += MockLua::gettop(&L) == 1 ? 0 : 1000;
                }
                expect(caps[0] == 2 && caps[1] == 12 && caps[2] == msl::salvo::kSamPerShip, "salvo plan: SAM cap from SmartFc midcourse (FC off: 2)", caps[0] * 100 + caps[1], 973);
            }
            wm::planEnv() = wm::PlanEnv{};
        }
        // 3) Air-launched cruise 1000 (AGM-109): inherits carrier attack target, glides 3s (SmartAirDrop), then guides & fuzes
        {
            MockState L; initLua(L);
            auto bomber = mkUnit(30, "B25", 0, 0, 260, 0);
            auto targetShip = mkUnit(31, "Yamato", 1, 0, 0, 2400);
            bomber->fields["_attack"] = Val{targetShip};
            ShotBody body{{0, 250, 0}, {0, 0, 1}, 120, false};
            L.stack.push_back(Val{bomber});
            wm::Launch launch{1000.0, 1e7 + 2, MockLua::gettop(&L), 0};
            bool ok = wm::stepShot<MockLua>(&L, guideFor, body, "s10000002", &launch);
            MockLua::settop(&L, 0);
            expect(ok && !body.ended && body.f.y < 0.0, "M5 air AGM-109: carrier target handoff + initial drop glide", 0, 1000);
            for (int k = 1; k <= 200 && !body.ended; ++k) {
                L.now += 0.1; body.fly(0.1);
                ok = wm::stepShot<MockLua>(&L, guideFor, body, "s10000002", nullptr);
                if (!ok) break;
            }
            expect(ok && body.ended && L.damageTotal == 3200.0, "M5 air AGM-109: guides after drop delay and fuzes for 3200 damage", (int)L.damageTotal, 1000);
        }
        {   // the same with an ExplArmorEfx in its class: the fuze shows that one, no Lua Effect by name (owner B10.50: the blast looked dull)
            MockState L; initLua(L);
            auto bomber = mkUnit(30, "B25", 0, 0, 260, 0);
            auto targetShip = mkUnit(31, "Yamato", 1, 0, 0, 2400);
            bomber->fields["_attack"] = Val{targetShip};
            ShotBody body{{0, 250, 0}, {0, 0, 1}, 120, false};
            body.armorEfx = true;
            L.stack.push_back(Val{bomber});
            wm::Launch launch{1000.0, 1e7 + 13, MockLua::gettop(&L), 0};
            bool ok = wm::stepShot<MockLua>(&L, guideFor, body, "s10000013", &launch);
            ok = ok && flyOut(L, body, "s10000013", 200);
            expect(ok && body.ended && body.blasted && L.effects == 0 && L.damageTotal == 3200.0 && body.why && std::string(body.why) == "fuze", "M5 fuze blast uses its class's own ExplArmorEfx", L.effects, 1000);
        }
        // 4) Air-launched AAM 1010 (AIM-9 rail, the lock of the player's jet = launch.target, aam_lock.h) & 1029 (AIM-120C eject, launch.target);
        //    an old Lua lock (Mission.SmartAam) is not read any more: the C++ lock is the one lock of the player
        {
            MockState L; initLua(L);
            auto jet = mkUnit(40, "F15", 0, 0, 500, 0);
            auto enemyPlane = mkUnit(41, "Mig_1", 1, 0, 500, 1100);
            auto decoy = mkUnit(42, "Mig_2", 1, 0, 500, -1500);
            std::get<TablePtr>(L.globals->fields["thisTable"].v)->items[41] = Val{enemyPlane};
            std::get<TablePtr>(L.globals->fields["thisTable"].v)->items[42] = Val{decoy};
            auto mission = mkTab(), smartAam = mkTab(), lock = mkTab();
            lock->fields["group"] = Val{decoy}; lock->fields["plane"] = Val{decoy}; lock->fields["id"] = Val{42.0};
            smartAam->fields["squad"] = Val{jet}; smartAam->fields["target"] = Val{lock};
            mission->fields["SmartAam"] = Val{smartAam};
            L.globals->fields["Mission"] = Val{mission};
            ShotBody body{{0, 498, 0}, {0, 0, 1}, 285, false};
            L.stack.push_back(Val{jet}); const int oIdx = MockLua::gettop(&L);
            L.stack.push_back(Val{enemyPlane}); const int tIdx = MockLua::gettop(&L);
            wm::Launch launch{1010.0, 1e7 + 3, oIdx, tIdx};
            bool ok = wm::stepShot<MockLua>(&L, guideFor, body, "s10000003", &launch);
            MockLua::settop(&L, 0);
            for (int k = 1; k <= 60 && !body.ended; ++k) {
                L.now += 0.1; body.fly(0.1);
                ok = wm::stepShot<MockLua>(&L, guideFor, body, "s10000003", nullptr);
                if (!ok) break;
            }
            expect(ok && body.ended && L.kills == 1 && L.lastNarrative == "AIM-9 HIT" && enemyPlane->fields.count("Dead") && !decoy->fields.count("Dead"),
                   "M5 AAM 1010: the jet's lock (launch.target) -> departure -> hit; Mission.SmartAam ignored", L.kills, 1010);
        }
        // 4b) the player's AAM without a lock (aam::kNoLock): no target even when the jet's unit attacks one, "AIM-9 - NO LOCK", straight, MISS
        {
            MockState L; initLua(L);
            auto jet = mkUnit(43, "F16", 0, 0, 500, 0);
            auto enemyPlane = mkUnit(44, "Mig_3", 1, 0, 500, 1100);
            std::get<TablePtr>(L.globals->fields["thisTable"].v)->items[44] = Val{enemyPlane};
            jet->fields["_attack"] = Val{enemyPlane};
            ShotBody body{{0, 498, 0}, {0, 0, 1}, 285, false};
            L.stack.push_back(Val{jet}); const int oIdx = MockLua::gettop(&L);
            wm::Launch launch{1010.0, 1e7 + 6, oIdx, 0};
            launch.noLock = true;
            bool ok = wm::stepShot<MockLua>(&L, guideFor, body, "s10000006", &launch);
            MockLua::settop(&L, 0);
            const std::string first = L.lastNarrative;
            const double startX = body.p.x;
            for (int k = 1; k <= 120 && !body.ended; ++k) {
                L.now += 0.1; body.fly(0.1);
                ok = wm::stepShot<MockLua>(&L, guideFor, body, "s10000006", nullptr);
                if (!ok) break;
            }
            expect(ok && first == "AIM-9 - NO LOCK" && L.kills == 0 && L.lastNarrative == "AIM-9 MISS" && std::abs(body.p.x - startX) < 1.0,
                   "M5 AAM 1010 without lock: NO LOCK, no fallback target, straight, MISS", L.kills, 1010);
        }
        {
            MockState L; initLua(L);
            auto jet = mkUnit(50, "F16", 0, 0, 600, 0);
            auto enemyPlane = mkUnit(51, "Su_1", 1, 0, 580, 1400);
            std::get<TablePtr>(L.globals->fields["thisTable"].v)->items[51] = Val{enemyPlane};
            ShotBody body{{0, 595, 0}, {0, 0, 1}, 300, false};
            L.stack.push_back(Val{jet}); const int oIdx = MockLua::gettop(&L);
            L.stack.push_back(Val{enemyPlane}); const int tIdx = MockLua::gettop(&L);
            wm::Launch launch{1029.0, 1e7 + 4, oIdx, tIdx};
            bool ok = wm::stepShot<MockLua>(&L, guideFor, body, "s10000004", &launch);
            MockLua::settop(&L, 0);
            for (int k = 1; k <= 70 && !body.ended; ++k) {
                L.now += 0.1; body.fly(0.1);
                ok = wm::stepShot<MockLua>(&L, guideFor, body, "s10000004", nullptr);
                if (!ok) break;
            }
            expect(ok && body.ended && L.kills == 1 && L.lastNarrative == "AIM-120C HIT", "M5 AAM 1029: eject fallback lock -> departure -> hit", L.kills, 1029);
        }
        // 5) Unconfigured vehicle (1026 AIM-54): stepShot returns false cleanly with balanced Lua stack
        {
            MockState L; initLua(L);
            ShotBody body{{0, 500, 0}, {0, 0, 1}, 100, false};
            wm::Launch launch{1026.0, 1e7 + 5, 0, 0};
            const bool ok = wm::stepShot<MockLua>(&L, guideFor, body, "s10000005", &launch);
            expect(!ok && MockLua::gettop(&L) == 0, "M5: vehicle without guidance profile stops cleanly", MockLua::gettop(&L), 1026);
        }
        // 6) threads (shot_inbox.h; B10.35 TRN9 crash: lua_pushstring from Rocket_AirStep on a FrameJobPool worker). Workers do what launched() and
        //    afterAirStep() do there (announce / askStep) and one starts a stray stepShot: no Lua call may come from them. The Lua thread then takes
        //    the requests out and runs the guidance; every Lua call is on it.
        {
            MockState L; initLua(L);
            auto ship = mkUnit(13, "Burke3", 0, 0, 10, 0);
            auto member = mkUnit(25, "Zero_3", 1, 0, 200, 900);
            auto squad = mkUnit(24, "ZeroSquad3", 1, 0, 200, 900);
            squad->fields["_member"] = Val{member};
            std::get<TablePtr>(L.globals->fields["thisTable"].v)->items[25] = Val{member};
            ShotBody body{{0, 15, 0}, {0, 0, 1}, 0, false};
            constexpr int kWorkers = 4, kStepsEach = 50;
            constexpr uint32_t kStep = 7, kFirstRocket = 0x1000, kFlightAt = 0x310;
            wm::ShotInbox<8> inbox;
            g_luaCallThreads.clear();
            const uint32_t refusedBefore = wm::refusedOffLuaThread().load();
            std::atomic<int> strayGuided{0};
            std::vector<std::thread> workers;
            for (int w = 0; w < kWorkers; ++w)
                workers.emplace_back([&, w] {
                    const uint32_t rocket = kFirstRocket + 0x1000 * static_cast<uint32_t>(w);
                    inbox.announce(rocket + kFlightAt, 13, 24);
                    for (int k = 0; k < kStepsEach; ++k) inbox.askStep(rocket, kStep, 0.05f);
                    if (w == 0 && wm::stepShot<MockLua>(&L, guideFor, body, "s10000007", nullptr)) ++strayGuided;
                });
            for (std::thread& t : workers) t.join();
            const bool workersQuiet = g_luaCallThreads.all().empty() && strayGuided == 0 && wm::refusedOffLuaThread().load() == refusedBefore + 1;
            wm::LaunchRequest launches[8];
            wm::StepRequest steps[8];
            const int launchCount = inbox.takeLaunches(launches), stepCount = inbox.takeSteps(steps);
            bool merged = launchCount == kWorkers && stepCount == kWorkers && inbox.dropped() == 0;
            for (int i = 0; i < stepCount; ++i) merged = merged && steps[i].step == kStep && std::fabs(steps[i].seconds - kStepsEach * 0.05f) < 1e-3f;
            const bool emptied = inbox.takeSteps(steps) == 0 && inbox.takeLaunches(launches) == 0;
            L.stack.push_back(Val{ship}); const int oIdx = MockLua::gettop(&L);
            L.stack.push_back(Val{squad}); const int tIdx = MockLua::gettop(&L);
            wm::Launch launch{973.0, 1e7 + 7, oIdx, tIdx};
            const bool ok = wm::stepShot<MockLua>(&L, guideFor, body, "s10000007", &launch);
            MockLua::settop(&L, 0);
            const std::set<std::thread::id> callers = g_luaCallThreads.all();
            const bool onlyLuaThread = callers.size() == 1 && *callers.begin() == std::this_thread::get_id();
            expect(workersQuiet && merged && emptied && ok && onlyLuaThread, "M5 threads: workers only queue (no Lua call off the fixed step thread), the Lua thread guides",
                   static_cast<int>(callers.size()), stepCount);
        }
    }
    // ---- texts for the game's Lua (guest_text.h; B10.38 TRN9: lua_pushstring read 3C331370 = a std::string of the 64-bit heap cut to 32 bits)
    {
        constexpr unsigned long kReserveCommit = 0x3000, kReadWrite = 4, kRelease = 0x8000;
        constexpr size_t kSize = 0x10000;
        char* low = nullptr;                                             // plays the guest stack: below 4 GB
        for (uintptr_t a = 0x10000000; !low && a < 0x80000000; a += 0x01000000) low = static_cast<char*>(VirtualAlloc(reinterpret_cast<void*>(a), kSize, kReserveCommit, kReadWrite));
        char* high = nullptr;                                            // plays new / std::string of the 64-bit program: above 4 GB
        for (uintptr_t a = 0x700000000ull; !high && a < 0x7F0000000ull; a += 0x10000000) high = static_cast<char*>(VirtualAlloc(reinterpret_cast<void*>(a), kSize, kReserveCommit, kReadWrite));
        if (!low || !high) expect(false, "guest text: test memory below / above 4 GB could not be mapped", low != nullptr, high != nullptr);
        else {
            struct LowStack {
                uint32_t esp;
                uint32_t& top() { return esp; }
                char* at(uint32_t address) { return reinterpret_cast<char*>(static_cast<uintptr_t>(address)); }
            };
            const uint32_t start = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(low)) + static_cast<uint32_t>(kSize);
            LowStack stack{start};
            const char* const line = "MSL Standard -> Zero_3 at 15 m, boost 0.6 s (shot)";
            std::strcpy(high, line);
            const char* seen = nullptr; std::string read; uint32_t espInCall = 0;
            wm::withGuestText(stack, high, [&](const char* t) { seen = t; read = t; espInCall = stack.esp; });
            const bool copied = wm::guestCanRead(seen) && read == line && espInCall < start && espInCall % 16 == 0 && stack.esp == start;
            std::strcpy(low, "SmartShots");                              // already below 4 GB: given as it is, the stack untouched
            const int got = wm::withGuestText(stack, low, [&](const char* t) { seen = t; espInCall = stack.esp; return 7; });
            const bool asIs = seen == low && espInCall == start && got == 7;
            std::memset(high, 'x', kSize - 1); high[kSize - 1] = 0;      // longer than kMostGuestText: cut, still ended
            wm::withGuestText(stack, high, [&](const char* t) { read = t; });
            const bool cut = read.size() == wm::kMostGuestText - 1 && stack.esp == start;
            expect(copied && asIs && cut && !wm::guestCanRead(high), "guest text: a text above 4 GB reaches Lua as a copy below 4 GB, one below goes as it is",
                   static_cast<int>(read.size()), copied + 2 * asIs);
            VirtualFree(low, 0, kRelease);
            VirtualFree(high, 0, kRelease);
        }
    }
    // ---- cell launch (cell_launch.h): Burke VLS slot #6 at 7.9 m, muzzle of the ghost launcher ~4.4 m higher; a slow exit, then the law
    {
        namespace cl = weapons::missile::cell;
        const bool where = cl::isCellLaunch(0.996f) && !cl::isCellLaunch(0.34f) && std::fabs(cl::cellHeight(7.9f) - 8.9f) < 1e-4f;   // 85 deg VLS yes, 20 deg Harpoon no
        float height = cl::cellHeight(7.9f), t = 0.0f, lastSpeed = 0.0f;
        bool rising = true;
        constexpr float kStep = 0.05f;                                   // the fixed step
        while (cl::inExit(t)) {
            const float v = cl::exitSpeed(t);
            rising = rising && v >= lastSpeed && v >= cl::kCellExitStartSpeed && v <= cl::kCellExitEndSpeed;
            lastSpeed = v; height += v * kStep; t += kStep;
        }
        const bool exit = rising && t >= cl::kCellExitSeconds && t < cl::kCellExitSeconds + kStep && height > 25.0f && height < 45.0f && !cl::inExit(-0.1f);
        expect(where && exit, "cell launch: VLS shot starts 1 m over its mount and rises 25..40 m/s for 0.8 s (visible leaving the deck)", static_cast<int>(height), 6);
    }
    // ---- launch style (launch_style.h, owner B10.42 "shoots out horizontally"): a ship launcher aiming almost flat at a far target
    {
        namespace ls = weapons::missile::launch;
        const ls::Dir flat{0.0f, 0.02f, 1.0f}, steep{0.6f, 0.8f, 0.0f};
        const ls::Dir bow{0.0f, 0.0f, 1.0f};                              // the ship lies bow +z, starboard +x
        auto pitch = [&](int vehicle, const ls::Dir& aim) { return ls::pitchDegOf(ls::shipLaunchDirection(vehicle, aim, bow)); };
        // Burke Mk 141 (beam): a target ahead-starboard leaves to starboard, not along the deck; P-700 (bow): ahead whatever the aim; VLS: the aim's bearing
        const ls::Dir aheadPort{-0.3f, 0.02f, 1.0f};
        const ls::Dir harpoon = ls::shipLaunchDirection(970, steep, bow), harpoonPort = ls::shipLaunchDirection(970, aheadPort, bow);
        const ls::Dir p700 = ls::shipLaunchDirection(983, steep, bow), vlsAim = ls::shipLaunchDirection(972, steep, bow);
        auto bearingKept = [&](int) {
            return harpoon.x > 0.8f && std::fabs(harpoon.z) < 1e-4f && harpoonPort.x < -0.8f && std::fabs(p700.x) < 1e-4f && p700.z > 0.0f &&
                   vlsAim.x > 0.0f && std::fabs(vlsAim.z) < 1e-4f;
        };
        const bool vls = std::fabs(pitch(972, flat) - 88.0f) < 0.05f && std::fabs(pitch(973, flat) - 88.0f) < 0.05f && std::fabs(pitch(997, steep) - 88.0f) < 0.05f;
        const bool canister = std::fabs(pitch(970, flat) - 35.0f) < 0.05f && std::fabs(pitch(970, steep) - 35.0f) < 0.05f &&
                              std::fabs(pitch(983, flat) - 60.0f) < 0.05f && std::fabs(pitch(980, flat) - 15.0f) < 0.05f && bearingKept(970);
        const bool arm = std::fabs(pitch(12345, flat) - ls::kArmMinPitchDeg) < 0.05f && std::fabs(pitch(12345, steep) - 53.13f) < 0.05f;
        bool neverLow = true;
        for (const ls::Row& r : ls::kShipLaunchers) {
            const ls::Dir d = ls::shipLaunchDirection(r.vehicle, ls::Dir{0.0f, -0.3f, 1.0f}, bow);
            neverLow = neverLow && ls::pitchDegOf(d) >= ls::kLowestLaunchDeg - 0.01f && std::fabs(d.x * d.x + d.y * d.y + d.z * d.z - 1.0f) < 1e-4f &&
                       d.y >= ls::lowestLaunchUp();
        }
        expect(vls && canister && arm && neverLow, "launch style: VLS 88 deg, canisters at their tube (Harpoon 35, P-700 60, P-1000 15), arm >= 30, none below 10",
               vls + 2 * canister + 4 * arm + 8 * neverLow, 15);
    }
    // ---- our Missile kind (object_kinds.h): never a number the exe's isKindOf answers (lane E2 17/12: 56 was the exe's ClassId38)
    {
        // every own kind of an exe isKindOf answer (scene/kind_rows.inc, object_kinds.h): 0x37..0x60 scene classes, 1..68 world things
        const int exeKinds[] = {1, 2, 4, 5, 6, 9, 13, 14, 15, 16, 17, 18, 23, 24, 25, 26, 27, 28, 30, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46,
                                47, 49, 50, 51, 53, 55, 56, 57, 58, 60, 63, 64, 65, 68, 71, 73, 75, 76, 77, 79, 80, 81, 82, 83, 84, 85, 86, 96};
        bool apart = weapons::kinds::kMissile > 255;
        for (int k : exeKinds) apart = apart && k != weapons::kinds::kMissile;
        expect(apart, "object kinds: our Missile kind is outside the exe's kind numbers (not 56 = ClassId38)", weapons::kinds::kMissile, 1 << 14);
    }
    // ---- fire gate (missile_reach.h, owner 17/12: fire only when the estimate meets the target inside the range / 1.1..1.2)
    {
        namespace rr = weapons::missile::reach;
        const rr::V burke{0, 9, 0}, still{0, 0, 0};
        auto can = [&](int vehicle, float z, float y, const rr::V& v) { return rr::canHit(vehicle, burke, rr::V{0, y, z}, v); };
        const bool sam = !can(973, 8600, 600, still) && can(973, 5000, 600, still) && can(973, 6400, 600, rr::V{0, 0, -150}) &&   // B10.42 B6N at 8.6 km: hold
                         !can(973, 6000, 600, rr::V{0, 0, 200}) && !can(973, 6300, 600, rr::V{0, 0, 120});                     // receding: its meeting point is out
        const bool asm_ = can(970, 7000, 0, still) && !can(970, 8000, 0, still) && can(972, 11500, 0, rr::V{0, 0, -10}) && !can(972, 12500, 0, still);
        const rr::Row* sm = rr::rowOf(973);
        const rr::Intercept i = rr::estimate(*sm, burke, rr::V{0, 600, 5000}, still);
        const bool timing = i.hits && i.seconds > 7.0f && i.seconds < 9.0f && rr::canHit(12345, burke, rr::V{0, 0, 90000}, still);   // ~5 km at 630 m/s; unknown: not held
        expect(sam && asm_ && timing, "fire gate: SAM holds at 8.6 km and on a receding plane, fires at 5 km; Harpoon 7 km yes / 8 km no; unknown missile not held",
               sam + 2 * asm_ + 4 * timing, 7);
    }
    // ---- M5 part B (missile_map.h): tactical map & minimap projection, clamping, rotation and widget-pool lifecycle
    {
        namespace mm = weapons::missile::map;
        using weapons::missile::ShotView;
        mm::TacticalMapSpec mspec{1000.0f, 2000.0f, 4000.0f, 3000.0f, 0.5f, 0.5f};
        ShotView shots[3] = {
            {1e7, 1, 2, 0, 2000.0f, 10.0f, 2750.0f, 0.0f, 1.0f, 970, 1, 34},
            {1e7 + 1, 1, 2, 1, 9000.0f, 10.0f, 2000.0f, 1.0f, 0.0f, 972, 1, 34},
            {1e7 + 2, 1, 2, 0, 1000.0f, 10.0f, 2000.0f, 0.0f, 1.0f, 0, 0, -1},
        };
        struct FakeMapOps {
            u32 nextId = 100;
            std::map<u32, bool> visible;
            std::map<u32, mm::TacticalMapPlacement> placed;
            u32 cloneWidget() { return nextId++; }
            bool isInside(float x, float y, float) const { return x >= 0.0f && x <= 1.0f && y >= 0.0f && y <= 1.0f; }
            void place(u32 w, const mm::TacticalMapPlacement& p) { visible[w] = true; placed[w] = p; }
            void hide(u32 w) { visible[w] = false; }
        } mapOps;
        mm::WidgetPool mapPool{};
        const int drawn1 = mm::syncTacticalMap(mapOps, mapPool, 10, 20, mspec, shots, 3);
        expect(drawn1 == 1 && mapPool.allocated == 1 && mapOps.visible[100], "M5 map: 1 visible in-bounds missile cloned and shown", drawn1, mapPool.allocated);
        expect(std::fabs(mapOps.placed[100].x - 0.75f) < 1e-4f && std::fabs(mapOps.placed[100].y - 0.25f) < 1e-4f && mapOps.placed[100].icon == 34,
               "M5 map: world-to-map projection and icon state", 0, mapOps.placed[100].icon);
        const int drawn0 = mm::syncTacticalMap(mapOps, mapPool, 10, 20, mspec, shots, 0);
        expect(drawn0 == 0 && mapPool.allocated == 1 && !mapOps.visible[100], "M5 map: hides unused pooled widget when no missiles fly", drawn0, -1);
        const int drawnNew = mm::syncTacticalMap(mapOps, mapPool, 10, 21, mspec, shots, 1);
        expect(drawnNew == 1 && mapPool.allocated == 1 && mapPool.widgets[0] == 101, "M5 map: resets pool when page changes", drawnNew, (int)mapPool.widgets[0]);

        mm::MinimapSpec rspec{0.0f, 0.0f, 0.0f, 1000.0f, 2000.0f, 0.0f};
        ShotView rshots[3] = {
            {1e7, 1, 2, 0, 500.0f, 0.0f, 0.0f, 1.0f, 0.0f, 970, 1, 34},
            {1e7 + 1, 1, 2, 1, 1500.0f, 0.0f, 0.0f, 0.0f, 1.0f, 972, 1, 34},
            {1e7 + 2, 1, 2, 0, 2500.0f, 0.0f, 0.0f, 0.0f, 1.0f, 980, 1, 34},
        };
        struct FakeMinimapOps {
            u32 nextId = 200;
            std::map<u32, bool> visible;
            std::map<u32, mm::MinimapPlacement> placed;
            u32 cloneWidget() { return nextId++; }
            void place(u32 w, const mm::MinimapPlacement& p) { visible[w] = true; placed[w] = p; }
            void hide(u32 w) { visible[w] = false; }
        } miniOps;
        mm::WidgetPool miniPool{};
        const int mdrawn = mm::syncMinimap(miniOps, miniPool, 30, 40, rspec, rshots, 3);
        expect(mdrawn == 2 && miniPool.allocated == 2, "M5 minimap: draws 2 in-range missiles, skips beyond maxRange", mdrawn, miniPool.allocated);
        expect(!miniOps.placed[200].clamped && std::fabs(miniOps.placed[200].localX - (40.0f / 1024.0f)) < 1e-5f && std::fabs(miniOps.placed[200].rotationRad) < 1e-4f,
               "M5 minimap: inner missile position and east heading", 0, -1);
        expect(miniOps.placed[201].clamped && std::fabs(miniOps.placed[201].localX - (80.0f / 1024.0f)) < 1e-5f && std::fabs(miniOps.placed[201].rotationRad - mm::kHalfPi) < 1e-4f,
               "M5 minimap: outer missile clamped to radar radius and north heading", 0, -1);
        const int mdrawn1 = mm::syncMinimap(miniOps, miniPool, 30, 40, rspec, rshots, 1);
        expect(mdrawn1 == 1 && miniOps.visible[200] && !miniOps.visible[201], "M5 minimap: hides excess pooled widget", mdrawn1, -1);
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
    // ---- groups 6 / 7 fire at the player's target (director fireTarget, X / right click); a dead one is not used
    {
        World w;
        FakeEnv e{&w};
        const u32 vt = 0x30000000, vtDir = 0x30000400, unit = 0x31000000, director = 0x31001000, target = 0x31002000, message = 0x31003000;
        w.w32(unit, vt); w.w32(director, vtDir); w.w32(vt + 0x5C, kKindOfFn); w.w32(vt + 0x1D8, kFireFn);
        w.w32(vt + 0x114, 0x00300114); w.w32(vtDir + 0x48, 0x00300048); w.w32(vtDir + 0x2C, 0x0030002C);
        w.answer[0x00300114] = director; w.answer[0x00300048] = 1; w.answer[0x0030002C] = target;
        w.w32(weapon_groups::calls::gameSession, 0x31009000);
        // one Harpoon launcher, loaded
        const u32 g = 0x31004000, cls = 0x31005000, ammo = 0x31006000, shot = 0x31007000, vehicle = 0x31008000;
        w.w32(unit + 0x48, g); w.w32(g, vt); w.kinds[g] = {0x20}; w.ready[g] = true;
        w.w32(g + 0x3F4, cls); w.w32(cls + 0x74, ammo); w.w32(ammo + 0x34, shot); w.w32(shot + 8, 0xD); w.w32(shot + 0xDC, vehicle); w.w32(vehicle + 0x70, 970);
        wg::chosenTypes(6).clear();
        w.w32(message + 0x1C, 6); w.w32(message + 0x34, 0x00000101u); w.w32(message + 0x38, 0x77770042u);
        expect(wg::fireMissile(e, unit, message, 6) == g && w.fired.size() == 1 && w.fired[0].orderTarget == target, "6/7: the player's target goes with the shot", 0, 6);
        expect(w.r32(message + 0x34) == 0x00000101u && w.r32(message + 0x38) == 0x77770042u && w.r32(message + 0x1C) == 6, "6/7: message not changed", 0, 6);
        w.mem[target + 0x5D] = 1;                                     // dead: no target, the missile picks its own
        w.fired.clear();
        expect(wg::fireMissile(e, unit, message, 6) == g && w.fired.size() == 1 && w.fired[0].orderTarget == 0, "6/7: a dead target is not used", 0, 6);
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
    {   // shared/salvo_plan.h (owner 17/12 on B10.50: a Burke dumped 4-6 missiles at one target)
        namespace sp = msl::salvo;
        expect(sp::wanted("destroyer", 1.0) == 1 && sp::wanted("destroyer", 0.1) == 1, "plan: destroyer 1", 0, 6);
        expect(sp::wanted("cruiser", 1.0) == 3 && sp::wanted("cruiser", 0.6) == 2 && sp::wanted("cruiser", 0.4) == 2 && sp::wanted("cruiser", 0.1) == 1,
               "plan: cruiser 2-3 at full health, 1-2 below half", 0, 6);
        bool bb = true;
        for (double hp = 0.0; hp <= 1.0; hp += 0.05) {
            const int b = sp::wanted("battleship", hp), c = sp::wanted("mothership", hp);
            bb = bb && b >= 4 && b <= 6 && c == b && (hp < 0.75 || b == 6);
        }
        expect(bb, "plan: battleship 4-6, carrier like a battleship", 0, 6);
        expect(sp::wanted("cargo", 1) == 1 && sp::wanted("landfort", 1) == 2 && sp::wanted("nonsense", 1) == sp::kUnknownNeed && sp::wanted(nullptr, 1) == 1, "plan: others", 0, 6);
        expect(sp::isSam(973) && sp::isSam(997) && !sp::isSam(972) && !sp::isSam(970), "plan: SAM vehicles", 0, 7);
        expect(sp::room(false, 0) == 4 && sp::room(false, 3) == 1 && sp::room(false, 6) == 0 && sp::room(true, 1) == 1 && sp::room(true, 2) == 0,
               "plan: a ship guides at most 4 anti-ship missiles and 2 SAMs", 0, 6);
        {   // best target first, enough for it, then the next
            const sp::Target t[3] = {{1, 0}, {3, 0}, {6, 0}};                // DD, cruiser, BB (score order)
            int take[3];
            const int n = sp::fill(t, 3, 4, take);
            expect(n == 4 && take[0] == 1 && take[1] == 3 && take[2] == 0, "plan: DD 1 then cruiser 3, nothing more in a salvo of 4", n, 6);
        }
        {   // the side shares one count: a second Burke sees the first one's 1+3 (flying or queued) and goes on to the battleship
            const sp::Target t[3] = {{1, 1}, {3, 3}, {6, 0}};
            int take[3];
            const int n = sp::fill(t, 3, sp::room(false, 0), take);
            expect(n == 4 && take[0] == 0 && take[1] == 0 && take[2] == 4, "plan: shared count, the second ship fires at the next target", n, 6);
            const sp::Target u[2] = {{1, 2}, {3, 5}};                        // more than wanted already (crew fire): nothing, never negative
            int take2[2];
            expect(sp::fill(u, 2, 4, take2) == 0 && take2[0] == 0 && take2[1] == 0, "plan: an over-served target gets none", 0, 6);
        }
        {   // a whole fight: 3 Burkes, salvos of 4, room 4 each, against DD, cruiser at 40 %, BB, carrier: no target over its share
            const char* kinds[4] = {"destroyer", "cruiser", "battleship", "mothership"};
            const double hp[4] = {1.0, 0.4, 1.0, 1.0};
            int committed[4] = {0, 0, 0, 0}, fired = 0;
            for (int ship = 0; ship < 3; ++ship) {
                sp::Target t[4];
                for (int i = 0; i < 4; ++i) t[i] = {sp::wanted(kinds[i], hp[i]), committed[i]};
                int take[4];
                fired += sp::fill(t, 4, sp::room(false, 0), take);
                for (int i = 0; i < 4; ++i) committed[i] += take[i];
            }
            expect(committed[0] == 1 && committed[1] == 2 && committed[2] == 6 && committed[3] == 3 && fired == 12,
                   "plan: three Burkes share DD 1, cruiser 2, BB 6, then the carrier", fired, 6);
        }
        {   // crew fire (gun_fire.h shipHolds -> mayLaunch): a lone destroyer gets 1 missile, then the crew holds; nothing is launched to be redirected
            int committed = 0, guided = 0, launched = 0, unborn = 0;
            for (int tick = 0; tick < 20; ++tick) {                         // the crew tries every tick; a missile is 2 ticks in its cell
                if (unborn > 0 && tick % 2 == 0) { --unborn; ++committed; } // its launch tick chose the destroyer
                if (!sp::mayLaunch(false, guided, sp::wanted("destroyer", 1.0) - committed, unborn)) continue;
                ++launched; ++unborn; ++guided;
            }
            expect(launched == 1, "plan: crew fire at a lone DD stops after 1 missile (also while the first is still in its cell)", launched, 6);
            expect(!sp::mayLaunch(false, 0, 0, 0) && !sp::mayLaunch(false, 4, 6, 0) && sp::mayLaunch(false, 3, 1, 0), "plan: no room or 4 guided = hold", 0, 6);
            expect(sp::mayLaunch(true, 1, 0, 0) && !sp::mayLaunch(true, 2, 5, 0), "plan: SAMs only by the per-ship cap", 0, 7);
            committed = 0;
            for (int tick = 0; tick < 10; ++tick)
                if (sp::mayLaunch(false, 0, sp::wanted("cruiser", 1.0) - committed, 0)) ++committed;
            expect(committed == 3, "plan: crew fire at a full cruiser stops after 3", committed, 6);
            expect(std::strcmp(sp::code("destroyer"), "dd") == 0 && std::strcmp(sp::code("cruiser"), "ca") == 0 && std::strcmp(sp::code("x"), "?") == 0, "plan: kind codes", 0, 6);
        }
    }
    // ---- planes (23.12): the jet's racks in the 5 / 6 / G scheme; Ohka never a missile; a plane without missiles has no group
    {
        namespace wg = weapon_groups;
        const u32 six = (u32)wg::WeaponGroup::AntiShip, seven = (u32)wg::WeaponGroup::Sam;
        expect(wg::missileGroupOfClass(156) == 0 && wg::missileGroupOfClass(370) == 0, "Ohka / Funryu: no ship missile group", 0, 0);
        expect(wg::planeGroupOfClass(156, false) == 0 && wg::planeGroupOfClass(156, true) == 0 && wg::planeGroupOfClass(370, true) == 0,
               "Ohka / Funryu: no plane missile group, whatever the shot kind", 0, 0);
        expect(wg::planeGroupOfClass(1010, true) == seven && wg::planeGroupOfClass(1029, true) == seven && wg::planeGroupOfClass(1026, false) == seven,
               "AIM-9 / AIM-120C / AIM-54: air-to-air (7)", 0, 7);
        expect(wg::planeGroupOfClass(1000, true) == six && wg::planeGroupOfClass(1015, true) == six && wg::planeGroupOfClass(4242, true) == six,
               "AGM-109 / Kh-55 / any Missile shot: air-to-surface (6)", 0, 6);
        expect(wg::planeGroupOfClass(-1, false) == 0 && wg::planeGroupOfClass(4242, false) == 0, "a bomb, an unknown kamikaze vehicle: no group", 0, 0);
        for (const AssetMissile& m : kAssetMissiles)                          // every DummyKamikazePlane of the assets named Ohka / Funryu
            if (std::strstr(m.name, "Ohka") || std::strstr(m.name, "Funryu") || std::strstr(m.name, "OHKA"))
                expect(wg::isPilotedBomb(m.vehicle), "asset piloted bomb in kPilotedBombs", m.vehicle, 0);
        // a fake jet: racks of AIM-9 x2 (two racks, one class), AIM-120 x1, AGM-109 x0 (empty), bombs x4, a gun, an Ohka rack
        World w;
        FakeEnv e{&w};
        u32 next = 0x32000000;
        auto object = [&]() { const u32 a = next; next += 0x1000; return a; };
        const u32 plane = object();
        u32 prev = plane + 0x48;
        struct R { u32 table; s32 vehicle; s32 shotKind; s32 reserve; int hanging; bool sameClassAsLast; };
        const R racks[] = {{game::exe::vtable::BombRack, 1010, 20, 1, 0, false}, {game::exe::vtable::MultipleBombRack, 1010, 20, 0, 1, true},
                           {game::exe::vtable::BombRack, 1029, 20, 0, 1, false}, {game::exe::vtable::BombRack, 1000, 20, 0, 0, false},
                           {game::exe::vtable::BombRack, -1, 4, 2, 2, false}, {0x30000000, 1011, 20, 5, 0, false}};
        u32 lastCls = 0;
        std::vector<u32> clsOf;
        for (const R& r : racks) {
            const u32 rack = object(), ammo = object(), shot = object();
            w.w32(prev, rack); prev = rack + 0x44;
            w.w32(rack, r.table);
            const u32 cls = r.sameClassAsLast ? lastCls : object();
            lastCls = cls; clsOf.push_back(cls);
            w.w32(rack + 0x3F4, cls); w.w32(rack + 0x3F8, ammo); w.w32(ammo + 0x34, shot); w.w32(shot + 8, (u32)r.shotKind);
            if (r.vehicle >= 0) { const u32 v = object(); w.w32(shot + (r.shotKind == 20 ? weapons::missile::kVehicleAt : 0xDC), v); w.w32(v + 0x70, (u32)r.vehicle); }
            w.w32(rack + 0x484, (u32)r.reserve);
            u32 hp = rack + 0x48;
            for (int h = 0; h < r.hanging; ++h) { const u32 item = object(); w.w32(hp, item); hp = item + 0x44; }
            w.w32(cls + 0xE0, r.shotKind == 4 ? 0x3E800000u : 0x40000000u);     // RepeatTime 0.25 s (bombs) / 2 s
        }
        const wg::PlaneTypes t = wg::planeTypes(e, plane);
        expect(t.count == 4, "jet: 4 types (two AIM-9 racks are one, the non-rack part is none)", t.count, 0);
        expect(t.count == 4 && t.type[0].group == seven && t.type[0].ammo == 2 && t.type[1].group == seven && t.type[2].group == six && t.type[2].ammo == 0 &&
               t.type[3].group == 0 && t.type[3].ammo == 4, "jet: groups and ammunition as the asm counts", 0, 0);
        expect(t.anyMissile() && t.any(six) && t.any(seven), "jet: carries missiles", 0, 0);
        using K = wg::PlaneKey;
        expect(wg::planePick(t, 3, K::Sam) == 0 && wg::planePick(t, 0, K::Sam) == 1 && wg::planePick(t, 1, K::Sam) == 0, "jet 6: AIM-9 -> AIM-120 -> AIM-9", 0, 7);
        expect(wg::planePick(t, 0, K::Cycle) == 1 && wg::planePick(t, 3, K::Cycle) == 2 && wg::planePick(t, -1, K::Cycle) == 2,
               "jet G: next AAM in 7; outside the missiles the first of 6 (empty AGM-109)", 0, 6);
        expect(wg::planePick(t, 2, K::AntiShip) == 2, "jet 5: the only AGM (empty) stays chosen", 0, 6);
        expect(wg::planePick(t, 0, K::Leave) == 3 && wg::planePick(t, 2, K::Leave) == 3, "jet 1 / 2: back to the bombs", 0, 0);
        expect(wg::asmCategoryOf(e, clsOf[4]) == 1, "jet: bombs are the asm's group 1", 0, 0);
        // a WW2 plane: bombs and an Ohka rack, no missile -> no group, no key changes anything
        World w2;
        FakeEnv e2{&w2};
        const u32 ww2 = object();
        prev = ww2 + 0x48;
        for (s32 vehicle : {-1, 156}) {
            const u32 rack = object(), ammo = object(), shot = object(), cls = object();
            w2.w32(prev, rack); prev = rack + 0x44;
            w2.w32(rack, game::exe::vtable::BombRack); w2.w32(rack + 0x3F4, cls); w2.w32(rack + 0x3F8, ammo); w2.w32(ammo + 0x34, shot);
            w2.w32(shot + 8, vehicle < 0 ? 4u : 13u); w2.w32(rack + 0x484, 1);
            if (vehicle >= 0) { const u32 v = object(); w2.w32(shot + 0xDC, v); w2.w32(v + 0x70, (u32)vehicle); }
        }
        const wg::PlaneTypes t2 = wg::planeTypes(e2, ww2);
        expect(t2.count == 2 && !t2.anyMissile() && t2.type[1].id == 156 && t2.type[1].group == 0, "WW2 plane with Ohka: two types, no missile group", t2.count, 0);
        expect(wg::planePick(t2, 0, K::Sam) < 0 && wg::planePick(t2, 0, K::AntiShip) < 0, "WW2 plane: 5 / 6 find no group", 0, 0);
    }
    std::printf("weapon_groups.h: %d checks, %d failed\n", checks, fails);
    return fails ? 1 : 0;
}
