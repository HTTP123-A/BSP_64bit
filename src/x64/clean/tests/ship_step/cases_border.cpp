// cases_border.cpp - the script function GetBorderCross(unit or place, degrees), 8AF700: own/script/placing.cpp against the frozen translation.
// modules: own/script/placing.cpp
// lifted: 8AF700
// helpers: 71C4F0 4BC120 4F3730 4F3630 4F3560 4B6720 414DB0 413920 4134F0
// run: off on
// off: [scale_fire] big_map=0: the same question to the map (from, to) and the same answer to the script.
// on:  the exe gets 300 km in place of its constant 50 km (double 0xD139A8): everything else must still be the same.
// The two versions ask the Lua layer in another order (the exe puts x, y, z by name, ours by one call), so a note is made only of what counts:
// which argument is read as what, the question to the map, what the script gets. Outside and crossing are the game's own functions (71C4F0, 4BC120).
#include "../effects_twin/twin.cpp"
#include "own/exe/addresses.h"
#include "own/shared/strings.h"
#include "own/scene/map_edge.h"
#include "own/ships/role_state.h"
#include "own/ships/repair_orders.h"
#include "own/weapons/scale_fire.h"
#include <cstring>
namespace {
bool keyIsOn() { const char* k = std::getenv("TWIN_KEYS"); return k && !std::strcmp(k, "on"); }
constexpr u32 kReach = 0xD139A8;                                            // .rdata: 50000.0
}
namespace ultra {
int IniInt(const char* section, const char* key, int value) { return !std::strcmp(section, "scale_fire") && !std::strcmp(key, "big_map") ? keyIsOn() : value; }
float IniFloat(const char*, const char*, float value) { return value; }
void Log(const char*, ...) {}
}
namespace x32 { void reg_fn(const char* module, u32 va, Fn f, const char* name) { rows()[va] = new Rep(va, module, name, f); } }
// the other functions of the module need these; GetBorderCross makes only two short texts for messages (nothing is left of them)
namespace game { void String::assign(std::string_view) {} void poolRelease(void*, u32) {} }
namespace map { Edge& edgeOf(const void*) { std::abort(); } }
namespace units { RoleState& roleOf(const void*) { std::abort(); } }
namespace ships { RepairOrders& vehicleRepair(const void*) { std::abort(); } }

namespace gui {                                                             // own/gui_call.cpp: our C++ calls a function of the game (here: the note takers); result 0 = eax, 1 = float
std::uint64_t gui_game_call(std::uint32_t target, std::uint32_t ecx, std::uint32_t edx, const std::uint32_t* args, std::uint32_t count, std::uint32_t result) {
    Cpu& c = *x32::cur(); const Cpu before = c; c.ecx = ecx; c.edx = edx;
    for (u32 i = count; i > 0; --i) m32(c.esp -= 4) = args[i - 1];
    m32(c.esp -= 4) = 0xC0DE; x32::call(c, target); const u32 eax = c.eax, edxAfter = c.edx; const double st0 = c.st[c.top & 7]; c = before;
    if (result == 0) return static_cast<u64>(edxAfter) << 32 | eax;
    if (result == 1) return bits(static_cast<float>(st0));
    u64 w; memcpy(&w, &st0, 8); return w;
}
}

namespace {
void quiet(Cpu&, Answer&) { g_log.pop_back(); }
void note(const char* what, std::initializer_list<float> numbers) {          // in place of the note of the call
    g_log.pop_back(); Seen s; s.who = what; s.va = 1;
    for (float f : numbers) { s.words.push_back(bits(f)); s.isFloat.push_back(true); }
    g_log.push_back(s);
}
std::string textAt(u32 at) { return at ? reinterpret_cast<const char*>(&m8(at)) : ""; }
float angle; bool withUnit; u32 unit; float place[3], half; float result[4]; 
// how far apart the two may be, metres: the exe adds the angle in double, ours in float, so the ways differ by up to 3 millionths of a radian (angles up to
// 800 degrees); that turns into metres with the length of the way, and more where the way meets the border at a flat angle
float mayDiffer() {
    const float dx = result[0] - place[0], dz = result[2] - place[2], way = std::sqrt(dx * dx + dz * dz);
    const float across = std::fabs(std::fabs(result[0]) - half) < std::fabs(std::fabs(result[2]) - half) ? std::fabs(dx) : std::fabs(dz);
    return 0.05f + (across > 1.0f ? 3e-6f * way * way / across : 0.0f);
}
void put(const std::string& name, float v) {                                 // the exe's run comes first: ours is held against it
    const int i = name == "x" ? 0 : name == "y" ? 1 : name == "z" ? 2 : 3; note(("result." + name).c_str(), {});
    if (i > 2 || std::string(g_side) != "our") { result[i] = v; return; }
    if (!(std::fabs(v - result[i]) <= mayDiffer())) fault("the script gets %s = %.3f, from the exe %.3f (map %.0f km)", name.c_str(), v, result[i], half / 500);
}
void world() {
    const u32 game = arena(0x7200), sea = arena(64), text = arena(64); m32(0xE188A8) = game; m32(game + 0x19F0) = sea;
    half = oneOf({10000.0f, 25000.0f, 40000.0f, 50000.0f, 75000.0f, 100000.0f});                          // maps of 20 .. 200 km
    mf(game + 0x711C) = mf(game + 0x7130) = -half; mf(game + 0x7120) = -5000; mf(game + 0x7124) = mf(game + 0x7128) = half; mf(game + 0x712C) = 20000;   // map::Edge: west low north, east high south
    const float edge = oneOf({0.2f, 0.9f, 0.999f, 1.0f, 1.001f, 1.3f});                                      // of the way to the border: inside, near, outside
    const bool alongX = chance(); const float side = chance() ? edge : -edge, other = real(-1, 1) * std::min(edge, 1.2f);
    place[0] = half * (alongX ? side : other); place[1] = oneOf({0.0f, -20.0f, 1500.0f}); place[2] = half * (alongX ? other : side);
    angle = oneOf({0.0f, 45.0f, 90.0f, 180.0f, 270.0f, 360.0f, real(-400, 800)}); withUnit = chance();
    unit = arena(0x200); const float turn = real(-3.14f, 3.14f); m8(unit + 0xC8) = chance(); m8(unit + 0x10C) = 1; floats(unit + 0x74, 40);
    for (u32 m : {unit + 0x74, unit + 0xCC}) { mf(m) = std::cos(turn); mf(m + 8) = -std::sin(turn); mf(m + 0x14) = 1; mf(m + 0x20) = std::sin(turn); mf(m + 0x28) = std::cos(turn); mf(m + 0x3C) = 1; for (int i = 0; i < 3; ++i) mf(m + 0x30 + 4 * i) = place[i]; }
    // the Lua layer: an argument is an object whose first word is 0xA0000000 + number
    callee(0x41DD40, {"resize text", "x x x x", 2, Gives::Nothing, [text](Cpu& c, Answer& a) { if (a.eax & 1) { m32(c.ecx) = 28; m32(c.ecx + 4) = text; } g_log.pop_back(); }}); ignore(text, 64);
    callee(0xBF7680, {"memcpy", "x x x x x", 3, Gives::Nothing, quiet, Pops::None}); callee(0x419CC0, {"pool", "x x", 0, Gives::Nothing, quiet}); callee(0xBD1510, {"give back", "x x x x x", 3, Gives::Nothing, quiet});
    callee(0x41E870, {"assign text", "x x x", 1, Gives::Nothing, [](Cpu& c, Answer&) { m32(c.ecx) = 1; m32(c.ecx + 4) = argument(c, 0); g_log.pop_back(); }});
    callee(0xB66C00, {"borrow state", "x x x", 1, Gives::Nothing, [](Cpu&, Answer&) { md(kReach) = keyIsOn() && std::string(g_side) != "our" ? 300000.0 : 50000.0; g_log.pop_back(); }});
    for (u32 va : {0xB679B0u}) callee(va, {"open frame", "x x x", 1, Gives::Nothing, quiet});
    for (u32 va : {0xB67700u, 0xB669A0u}) callee(va, {"end", "x x", 0, Gives::Nothing, quiet});
    callee(0xB677E0, {"argument", "x x x x", 2, Gives::Eax, [](Cpu& c, Answer& a) { a.eax = argument(c, 0); m32(a.eax) = 0xA0000000u + argument(c, 1); g_log.pop_back(); }});
    callee(0x8889C0, {"is it a unit", "x x", 0, Gives::Al, [](Cpu& c, Answer& a) { a.eax = withUnit; if (m32(c.ecx) != 0xA0000000u) fault("asks argument %u whether it is a unit", m32(c.ecx) & 0xFF); g_log.pop_back(); }});
    callee(0x888AA0, {"unit of argument", "x x", 0, Gives::Eax, [](Cpu& c, Answer& a) { a.eax = unit; if (m32(c.ecx) != 0xA0000000u || !withUnit) fault("a unit from argument %u", m32(c.ecx) & 0xFF); g_log.pop_back(); }});
    callee(0x888760, {"place of argument", "x x", 0, Gives::Eax, [](Cpu& c, Answer& a) { a.eax = c.ecx; if (m32(c.edx) != 0xA0000000u || withUnit) fault("a place from argument %u", m32(c.edx) & 0xFF); for (int i = 0; i < 3; ++i) mf(c.ecx + 4 * i) = place[i]; g_log.pop_back(); }});
    callee(0xB66270, {"number of argument", "x x", 0, Gives::Float, [](Cpu& c, Answer& a) { a.st0 = angle; if (m32(c.ecx) != 0xA0000001u) fault("a number from argument %u", m32(c.ecx) & 0xFF); g_log.pop_back(); }});
    callee(0xBF701A, {"atan2", "x x", 0, Gives::Nothing, [](Cpu& c, Answer&) { const u32 y = (c.top + 1) & 7; c.st[y] = std::atan2(c.st[y], c.st[c.top & 7]); c.top = y; g_log.pop_back(); }});
    // what the script gets
    const auto nil = [](Cpu&, Answer&) { note("result nil", {}); };
    callee(0xB66430, {"push nil", "x x", 0, Gives::Nothing, nil}); callee(0xA679C0, {"push nil", "x x", 0, Gives::Nothing, nil});
    callee(0xB67930, {"new table", "x x x", 1, Gives::Eax, [](Cpu& c, Answer& a) { a.eax = argument(c, 0); note("result table", {}); }});
    callee(0xB67400, {"set number", "x x x x", 2, Gives::Nothing, [](Cpu& c, Answer&) { put(textAt(m32(argument(c, 0) + 4)), argumentFloat(c, 1)); }});
    callee(game::exe::fn::script::BSP_LuaObject_SetVector3Fields, {"set vector", "x x", 0, Gives::Nothing, [](Cpu& c, Answer&) { const u32 v = c.edx;
        put("x", mf(v)); g_log.push_back({}); put("y", mf(v + 4)); g_log.push_back({}); put("z", mf(v + 8)); }});
    callee(0xB66400, {"result count", "x x", 0, Gives::Eax, [](Cpu&, Answer& a) { a.eax = 1; g_log.pop_back(); }});
    for (u32 va : {0x71C4F0u, 0x4BC120u, 0x4F3730u, 0x4F3630u, 0x4F3560u, 0x4B6720u, 0x414DB0u, 0x413920u, 0x4134F0u}) through(va);
}
}  // namespace

TWIN(8AF700_GetBorderCross) {
    if (keyIsOn()) unreached(0x8AFA65, "with 300 km no way ends inside a map of 20 .. 200 km: the script never gets nil");
    world(); unreached(0x8AF93E, "the pose was made fresh for the place already"); unreached(0x8AF956, "the pose was made fresh right before, without a call in between");
    both({0x8AF700, "GetBorderCross", 0, Pops::All, Gives::Eax}, 0x12345678, 0, {});
}
