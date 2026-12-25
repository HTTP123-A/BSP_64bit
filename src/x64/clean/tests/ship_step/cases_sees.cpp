// cases_sees.cpp - what the HUD and the automatic target ask: does this unit itself see that one (804350), that place (804620)? own/ships/reports.cpp.
// modules: own/ships/reports.cpp
// lifted: 804350 804620
// helpers: 414DB0 413920 4134F0
// run: off on
// unresolved: yes
// off: no rule of detection.h is on: the exe's answer. on: the row "sensor" answers (detection::holds, answered here); when it cannot, the exe's rule.
#include "../effects_twin/twin.cpp"
#include "own/ships/detection.h"
#include <cmath>
#include <cstring>

namespace {
bool keyIsOn() { const char* k = std::getenv("TWIN_KEYS"); return k && !std::strcmp(k, "on"); }
u32 low(const void* p) { return static_cast<u32>(reinterpret_cast<uintptr_t>(p)); }
int says; struct { u32 observer, target, senses; int times; } asked;
u32 observer, target;
}
namespace detection {
bool hasRules() { return keyIsOn(); }
int holds(const void* o, const void* t, std::uint32_t s) { asked = {low(o), low(t), s, asked.times + 1}; return says; }
}
namespace ultra { int IniInt(const char*, const char*, int v) { return v; } float IniFloat(const char*, const char*, float v) { return v; } void Log(const char*, ...) {} }

static void matrixAt(u32 at, float reach) {
    for (int i = 0; i < 16; ++i) mf(at + 4 * i) = i % 4 == 3 ? 0.0f : real(-1, 1);
    mf(at + 48) = real(-reach, reach); mf(at + 52) = real(-50, 50); mf(at + 56) = real(-reach, reach); mf(at + 60) = 1.0f;
}
static void world() {
    observer = arena(0x700); target = arena(0x700);
    const u32 cls = arena(0x100), targetClass = arena(0x100), sensors = arena(8 + 7 * 0x60), game = arena(0x2200), weather = arena(0x100), modifiers = arena(0x200);
    m32(observer + 0x538) = cls; m32(target + 0x538) = targetClass; m32(cls + 0xB4) = chance(0.95f) ? sensors : 0; mf(targetClass + 0xB8) = real(0.2f, 1.5f);
    for (u32 u : {observer, target}) { matrixAt(u + 0xCC, 3000); matrixAt(u + 0x74, 3000); m8(u + 0xC8) = chance(0.8f); floats(u + 0xCC, 16); floats(u + 0x74, 16); }
    for (u32 i = 0; i < 7; ++i) for (u32 j = 0; j < 7; ++j) {
        const u32 cell = sensors + 0x60 * i + 0xC * j + 8, n = chance(0.12f) ? 1 + number(3) : 0, list = arena(0x1C * n + 4);
        m32(cell) = list; m32(cell + 4) = n;
        for (u32 k = 0; k < n; ++k) { const u32 e = list + 0x1C * k; mf(e) = real(200, 5000); mf(e + 4) = mf(e) * mf(e); m32(e + 0x10) = number(3); mf(e + 0x14) = real(0.1f, 3); m8(e + 0x18) = chance(); }
    }
    m32(0xE188A8) = game; m32(game + 0x21C4) = weather; mf(weather + 0x74) = real(0.5f, 1.2f); mf(weather + 0x78) = real(0.3f, 1);
    m8(0xE0C978) = chance(0.7f); m32(0xF88C30) = modifiers; m32(modifiers + 0x118) = chance() ? arena(16) : 0;
    static float heading, power; static bool isUnit; heading = real(-3.1f, 3.1f); power = real(0.6f, 1.4f); isUnit = chance(0.7f);
    const auto quiet = [](Callee f) { auto act = f.act; f.act = [act](Cpu& c, Answer& a) { act(c, a); g_log.pop_back(); }; return f; };           // asked once more or in another order: no note
    const u32 slots = arena(0x100); for (u32 i = 0; i < 0x100; i += 4) m32(slots + i) = madeUp({"another slot", "i x", 0});
    m32(slots + 0x50) = madeUp(quiet({"heading", "i x", 0, Gives::Float, [](Cpu&, Answer& a) { a.st0 = heading; }}));
    m32(slots + 0x5C) = madeUp(quiet({"is it a unit", "i x i", 1, Gives::Al, [](Cpu& c, Answer& a) { a.eax = argument(c, 0) == 5 && isUnit; }}));
    m32(observer) = m32(target) = slots;
    callee(0x8E6430, quiet({"modifier", "i x i i", 2, Gives::Float, [](Cpu&, Answer& a) { a.st0 = power; }}));
    callee(0xBF701A, quiet({"atan2", "x x", 0, Gives::Nothing, [](Cpu& c, Answer&) { const u32 y = (c.top + 1) & 7; c.st[y] = std::atan2(c.st[y], c.st[c.top & 7]); c.top = y; }}));
    callee(0x438B10, quiet({"turn between", "x x f f", 2, Gives::Float, [](Cpu& c, Answer& a) { a.st0 = static_cast<float>(std::remainder(double(argumentFloat(c, 0)) - argumentFloat(c, 1), 6.283185307179586)); }}));
    for (u32 va : {0x414DB0u, 0x413920u, 0x4134F0u}) through(va);
}
// our row alone: al
static bool our(u32 va, u32 ecx, u32 edx, u32 senses) {
    Cpu& c = x32::g_cpu; std::memset(static_cast<void*>(&c), 0, sizeof c); c.df = 1; c.cw = 0x27F; x32::g_fs = kFs; m32(kFs) = 0xFFFFFFFFu;
    c.esp = kStack + kStackBytes - 0x1000; m32(c.esp) = kReturnTo; m32(c.esp + 4) = senses; c.ecx = ecx; c.edx = edx; g_side = "our";
    x32::rows().find(va)->second->fn(c); return (c.eax & 0xFF) != 0;
}
static void ask(u32 va, const char* name, u32 edx) {
    const u32 senses = oneOf({5u, 5u, 0xFFu, 1u, 4u}); asked = {};
    says = -1; both({va, name, 1, Pops::All, Gives::Al}, observer, edx, {senses});
    if (!keyIsOn()) { if (asked.times) fault("%s: the key is off and the rule was asked", name); return; }
    if (!asked.times || asked.observer != observer || asked.target != target || asked.senses != senses) fault("%s: asked for %08X %08X %X, wanted %08X %08X %X", name, asked.observer, asked.target, asked.senses, observer, target, senses);
    for (says = 0; says < 2; ++says) if (our(va, observer, edx, senses) != (says != 0)) fault("%s: the rule says %d, the HUD does not follow", name, says);
}
TWIN(804350_sees_a_unit) { world(); ask(0x804350, "seesUnit", target); }
TWIN(804620_sees_a_place) { world(); m8(target + 0xC8) = 1; ask(0x804620, "seesPoint", target + 0xFC); }
