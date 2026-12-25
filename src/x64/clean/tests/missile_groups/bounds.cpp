#include "../../own/mission/worlds_ended.h"
#include "../feature_bounds.h"
#include "../../own/weapons/parts/weapon_group_ids.h"
#include <map>
using u32 = uint32_t;
using s32 = int32_t;
using u8 = uint8_t;

// Supply only screen, input and gun reads. Production code selects and cycles.
namespace weapon_groups {
#include "rows.inc"
namespace at {
constexpr u32 screenUnitCount = 0x24, screenGroup = 0x44, unitFirstGun = 0x48, gunNext = 0x44, kindPlane = 1;
}
namespace calls { constexpr u32 player = 1, gameSession = 2, isMine = 3, wasPressed = 4; }
constexpr u32 screen = 100, leadId = 200;
struct Memory {
    u32 key = 0, group = 3, lead = leadId, game = 1, picked = 0, first = 1000;
    bool mine = true;
    u32 r32(u32 p) const {
        if (p == calls::gameSession) return game;
        if (p == calls::player || p == screen + 0x40 || p == screen + at::screenUnitCount) return 1;
        if (p == screen + at::screenGroup) return group;
        if (p == leadId + at::unitFirstGun) return first;
        if (p >= 1000 + at::gunNext && p < 1004 + at::gunNext) return p - at::gunNext + 1;
        return 0;
    }
} memory;
u32 unitAt(Memory& m, u32, s32 i) { return i == 0 ? m.lead : 0; }
bool isGun(Memory&, u32 g) { return g >= 1000 && g <= 1004; }
u32 missileGroupOf(Memory&, u32 g) { return g < 1003 ? 6 : 7; }
s32 missileClassOf(Memory&, u32 g) { return g <= 1001 ? 10 : s32(g - 991); }
bool screenHasGroup(Memory& m, u32, s32 group) {
    for (u32 g = m.first; g; g = m.r32(g + at::gunNext))
        if (missileGroupOf(m, g) == u32(group)) return true;
    return false;
}
void switchTo(Memory& m, u32, s32 group) { m.group = u32(group); }
bool callAl(Memory& m, u32 fn, u32, std::initializer_list<u32> args) {
    return fn == calls::isMine ? m.mine : fn == calls::wasPressed && *args.begin() == m.key;
}
bool isKindOf(Memory&, u32, u32) { return false; }
void planeMissileKeys(u32) {}
#include "selection.inc"
}
using weapon_groups::memory;
namespace target_pick {
#include "pick.inc"
struct OrderRecord {};
u32 pickUnderCrosshair(weapon_groups::Memory& m, u32, Why* said = nullptr) { if (said) *said = Why::Picked; return ++m.picked; }
}
namespace x32 { void glog(const char*, ...) {} }
u32 addressOf(target_pick::OrderRecord*) { return 1; }
void cycleShells(u32) {}
namespace weapons::missile::rule { enum class Refusal { NothingUnderCrosshair }; void tellPlayer(Refusal) {} }
#include "dispatch.inc"

using namespace weapon_groups;
static void reset() {
    memory = {};
    chosenTypes(6).clear();
    chosenTypes(7).clear();
}
static void press(u32 key) {
    memory.key = key;
    pickKey();
    missileKeys(screen);
}
static void cases() {
    check("three bit group indices", [](bool bad) {
        return !rowOf(-1) && !rowOf(bad ? 7 : 8) && rowOf(0) && rowOf(7) &&
               !isMissileGroup(5) && !isMissileGroup(8) && !isMissileGroup(UINT32_MAX);
    });
    check("5 repeats skip duplicates, 6 independent, G wraps", [](bool bad) {
        reset();
        press(275);
        if (memory.group != 6 || chosenType(memory, leadId, 6) != 10) return false;
        press(bad ? 276 : 275);
        if (chosenType(memory, leadId, 6) != 11) return false;
        press(276);
        press(276);
        if (memory.group != 7 || chosenType(memory, leadId, 7) != 13) return false;
        press(277);
        press(275);
        return memory.group == 6 && chosenType(memory, leadId, 6) == 11 && chosenType(memory, leadId, 7) == 12;
    });
    check("G prefers 6 then 7 then stays", [](bool bad) {
        reset();
        press(277);
        if (memory.group != 6) return false;
        reset();
        memory.first = bad ? 1002 : 1003;
        press(275);
        if (memory.group != 3) return false;
        press(277);
        if (memory.group != 7) return false;
        reset();
        memory.first = 0;
        press(277);
        return memory.group == 3 && chosenType(memory, leadId, 6) == -1;
    });
    check("T dispatch keeps group and type", [](bool bad) {
        reset();
        press(275);
        press(bad ? 277 : 279);
        if (memory.picked != 1 || memory.group != 6 || chosenType(memory, leadId, 6) != 10) return false;
        memory.game = 0;
        press(279);
        return memory.picked == 1;
    });
    check("null lead and ownership", [](bool bad) {
        reset();
        memory.lead = 0;
        press(275);
        memory.lead = leadId;
        memory.mine = bad;
        press(276);
        return memory.group == 3;
    });
}
