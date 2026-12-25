// depth_stage.h - what the depth cases share: a submarine (or a ship) at a depth, the table of submerged knots, and what the computer should reckon with.
// Included behind ../effects_twin/twin.cpp. Our key is on or off for the whole run (run.py: TWIN_KEYS).
#pragma once
#include "own/ships/depth_speed.h"
#include "own/ships/role_state.h"
#include "own/ai/driver_state.h"
#include "own/weapons/realism.h"
#include <algorithm>
#include <cmath>
#include <cstring>

namespace {
bool keyIsOn() { const char* k = std::getenv("TWIN_KEYS"); return k && !std::strcmp(k, "on"); }
bool ours() { return !std::strcmp(g_side, "our"); }
u32 low(const void* p) { return static_cast<u32>(reinterpret_cast<uintptr_t>(p)); }
u32 settingsAt; float gameFactor;
struct Boat { u32 unit, type; float classTop, share; };                      // share: of the surfaced speed, what the computer must reckon with
void stageStarts() {
    settingsAt = arena(0xC00); gameFactor = real(0.3f, 0.9f); mf(settingsAt + 0x4B4) = gameFactor;
    realism::tables().submerged = {{900, 4.0f}, {901, 35.0f}, {902, 70.0f}}; realism::tables().loaded = g_round % 5 != 0;       // slow; faster than above; a wrong value; 903: no row
    callee(0x424C40, {"the settings", "x x", 0, Gives::Eax, [](Cpu&, Answer& a) { a.eax = settingsAt; g_log.pop_back(); }});    // our side asks for the factor: no note
    callee(0x414DB0, {"refresh the pose", "i x", 0, Gives::Nothing, [](Cpu& c, Answer&) { m8(c.ecx + 0xC8) = 1; g_log.pop_back(); }});       // our side looks at the depth: no note
}
Boat boat() {
    Boat b; b.unit = arena(0x1400); b.type = arena(0x900);
    const u32 kind = oneOf({8u, 8u, 8u, 6u, 14u}), id = 900 + number(4); const float y = oneOf({real(-60, -3.01f), real(-60, -3.01f), -3.0f, real(-2.99f, 2)});
    m32(b.unit + 0xC4) = kind; mf(b.unit + 0x100) = y; m8(b.unit + 0xC8) = chance(); ignore(b.unit + 0xC8, 1); m32(b.unit + 0x538) = b.type;
    m32(b.type + 0x70) = id; b.classTop = mf(b.type + 0x500) = oneOf({4.5f, 9.0f, 17.0f});
    b.share = 1.0f;
    if (keyIsOn() && kind == 8 && y < -3.0f) b.share = realism::tables().loaded && id < 902 ? (id == 900 ? 4.0f : 35.0f) * 0.514444f / b.classTop : gameFactor;
    return b;
}
}  // namespace
namespace ultra {
int IniInt(const char* section, const char* key, int value) { return !std::strcmp(section, "realism") && !std::strcmp(key, "sub_speed") ? keyIsOn() : value; }
float IniFloat(const char*, const char*, float value) { return value; }
void Log(const char*, ...) {}
}
namespace units {
RoleState& roleOf(std::uint32_t object) { static RoleState r; r.group = x32::m32(object + 0x284); return r; }
RoleState& roleOf(const void* object) { return roleOf(low(object)); }
}
#define DIRECT(VA) extern "C" void k3_00##VA(x32::Cpu& c) { x32::call(c, 0x##VA##u); }   // our C++ calls our C++ directly there: the twin answers it as a call of the game
