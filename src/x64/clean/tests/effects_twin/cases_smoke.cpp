// cases_smoke.cpp - own/effects/unit_damage_smoke.cpp against the frozen translation
// modules: own/effects/unit_damage_smoke.cpp
// lifted: 822770 8227E0 815AA0 822560
// What the functions leave in eax is not compared: each has one caller (822770 <- 8227E0, 822560 <- 822770, 8227E0 and 815AA0 <- 825720), and each
// loads eax anew behind the call.
#include "twin.h"
#include "own/ships/role_state.h"
#include <cmath>
#include <limits>
using namespace twin;

// the role layer owns these two values; the test keeps them at the exe's places in the unit, where the translation reads them
namespace units {
RoleState& roleOf(const void* object) {
    static RoleState role; const u32 unit = static_cast<u32>(reinterpret_cast<uintptr_t>(object));
    role.forcedVisible = m8(unit + 0x2F0); role.visibility = mf(unit + 0x2F4); return role;
}
}  // namespace units

static u32 deleteEffect;
static u32 counted(u32 bytes, u32 users) { const u32 at = arena(bytes); m32(at) = table({deleteEffect}); m32(at + 4) = users; return at; }
static u32 effect() { return counted(16, 1 + number(3)); }
static void runtime() {                                                      // the class library's complaint, the counters, "delete"
    callee(0xBF6713, {"invalidParameter", "x x"});
    m32(0xCE221C) = madeUp({"InterlockedIncrement", "x x i", 1, Gives::Eax, [](Cpu& c, Answer& a) { a.eax = ++m32(argument(c, 0)); }});
    m32(0xCE2220) = madeUp({"InterlockedDecrement", "x x i", 1, Gives::Eax, [](Cpu& c, Answer& a) { a.eax = --m32(argument(c, 0)); }});
    deleteEffect = madeUp({"delete", "i x"});
}
// a std::vector at `at` (first, last, room at +4, +8, +C) with room for 8 elements
static u32 vector(u32 at, u32 stride, u32 count) {
    const u32 first = arena(stride * 8); m32(at + 4) = first; m32(at + 8) = first + stride * count; m32(at + 12) = first + stride * 8; return first;
}
static const Callee kInsert{"insertCopies", "i x i i i p8", 4}, kErase{"erase", "i x o8 i i i i", 5}, kSetVisibility{"setVisibility", "i x f", 1};

TWIN(growPlaces) {
    callee(0x822560, {"resize", "i x i i f", 3});
    const u32 self = arena(0x34); s32 most = static_cast<s32>(number(9));
    // every fourth round: a product just below a whole number, which 24 bits round up to it and 53 bits do not; and no places yet, so that the count shows
    const bool isBeside = chance(0.25f); s32 whole = 0;
    if (isBeside) do { most = static_cast<s32>(1 + number(40)); whole = 1 + static_cast<s32>(number(most)); }
        while (!(static_cast<double>(static_cast<float>(whole) / static_cast<float>(most + 1)) * (most + 1) < whole && static_cast<float>(whole) / static_cast<float>(most + 1) * static_cast<float>(most + 1) == static_cast<float>(whole)));
    m32(self + 0x2C) = most;
    if (!isBeside && chance(0.85f)) vector(self + 8, 8, number(9));
    // the interesting damages lie where (most + 1) * damage is a whole number or one bit beside it
    float damage = real(-0.5f, 1.5f);
    if (chance(0.7f)) { damage = static_cast<float>(number(most + 2)) / static_cast<float>(most + 1); if (chance()) damage = std::nextafter(damage, chance() ? 2.0f : -2.0f); }
    if (isBeside) damage = static_cast<float>(whole) / static_cast<float>(most + 1);
    both({0x822770, "growPlaces", 1, Pops::All, Gives::Nothing}, self, 0, {bits(damage)});
}

TWIN(resizePlaces) {
    runtime(); callee(0x81E8C0, kInsert); callee(0x81DBD0, kErase);
    const u32 self = arena(16); u32 count = number(9);
    if (chance(0.9f)) {
        const u32 first = vector(self, 8, number(9));
        if (chance(0.15f)) { m32(self + 8) = first - 8 * (1 + number(3)); if (chance(0.7f)) count = 0u - 1 - number(4); }        // a broken list: ends before it starts
    }
    both({0x822560, "resizePlaces", 3, Pops::All, Gives::Nothing}, self, 0, {count, chance() ? effect() : 0, bits(real(0, 10))});
}

TWIN(step) {
    unreached(0x8228D2, "the loop has just made the same test on the same words");
    unreached(0x8228D7, "the loop has just made the same test on the same words");
    unreached(0x822A7F, "no kinds: the exe divides by zero and ends; only a class file with MaxNumber above 0 and an empty Effect list gets here");
    runtime(); callee(0x815370, kSetVisibility); callee(0x867B10, {"stopAllParts", "i x"});
    callee(0x923BE0, {"health", "i x", 0, Gives::Float});
    if (chance(0.3f)) { through(0x822770); through(0x822560); callee(0x81E8C0, kInsert); callee(0x81DBD0, kErase); }
    else callee(0x822770, {"growPlaces", "i x f", 1});
    const u32 self = arena(0x34), unit = arena(0x540), hull = arena(0xB0), other = arena(0x540), turn = arena(4);
    m32(self + 0x28) = unit; m32(self + 0x2C) = number(6); mf(self + 4) = real(0, 1);
    for (u32 u : {unit, other}) { m32(u + 0x538) = hull; m32(u + 0x4A4) = arena(16); }
    mf(hull + 0xA0) = real(50, 250); mf(hull + 0xA4) = real(5, 40); mf(hull + 0xA8) = real(5, 50);
    const float seconds = chance(0.2f) ? 0.0f : real(0, 1);
    mf(self + 0x30) = chance(0.2f) ? 30.0f : chance(0.7f) ? real(0, 29) : real(28, 40);
    m8(unit + 0xC8) = chance() ? 1 : 0; mf(unit + 0x100) = real(-20, 5);
    const float height = chance(0.2f) ? -5.0f : chance(0.8f) ? real(-4.9f, 10) : real(-10, -5); if (m8(unit + 0xC8)) mf(unit + 0x100) = height;
    callee(0x414DB0, {"refreshWorld", "i x", 0, Gives::Nothing, [height](Cpu& c, Answer&) { m8(c.ecx + 0xC8) = 1; mf(c.ecx + 0x100) = height; }});
    const u32 places = chance(0.95f) ? vector(self + 8, 8, number(5)) : 0;
    if (places) for (u32 i = 0; i < 8; ++i) { m32(places + 8 * i) = chance(0.7f) ? effect() : 0; mf(places + 8 * i + 4) = chance(0.2f) ? seconds : real(-0.5f, 1.5f); }
    const u32 kinds = vector(self + 0x18, 4, 1 + number(6)); for (u32 i = 0; i < 8; ++i) m32(kinds + 4 * i) = chance(0.8f) ? counted(8, 1 + number(3)) : 0;
    callee(0xBD2F10, {"randomBetween", "i x f f", 2, Gives::Float});
    const bool listEnds = chance(0.25f);                                     // the list gets shorter during the call: the only way to the check behind it
    callee(0xBD2FC0, {"randomBits", "i x", 0, Gives::Eax, [=](Cpu&, Answer&) { if (listEnds) m32(self + 0x20) = kinds + 4; }});
    // the new effect; now and then the place has got another effect or the same one meanwhile (the exe asks for both)
    const u32 made[4] = {effect(), effect(), effect(), effect()}, late = effect(); const u32 how = number(6);
    callee(0x8687C0, {"startOnNode", "o4 i i q64 i i i", 5, Gives::Eax, [=](Cpu& c, Answer& a) {
        const u32 fresh = how == 0 ? 0 : made[m32(turn)++ & 3]; m32(c.ecx) = fresh; a.eax = c.ecx;
        if (places && how == 1) m32(places) = late;
        if (places && how == 2) for (u32 i = 0; i < 4; ++i) m32(places + 8 * i) = fresh;
    }});
    both({0x8227E0, "step", 1, Pops::All, Gives::Nothing}, self, 0, {bits(seconds)});
}

TWIN(showEffects) {
    callee(0x815370, kSetVisibility);
    const u32 unit = arena(0xB68); m8(0xF87152) = chance(0.2f); m8(unit + 0x2F0) = chance(0.2f) ? 1 + number(255) : 0;
    const float seen = chance(0.3f) ? 1.0f : real(0, 1); mf(unit + 0x2F4) = seen;
    mf(unit + 0x9D0) = chance(0.3f) ? seen : chance(0.2f) ? 1.0f : chance(0.1f) ? std::numeric_limits<float>::quiet_NaN() : chance() ? 10.0f : real(0, 1);
    for (u32 at : {0x9E8u, 0x9ECu, 0x9F0u, 0x9F4u, 0xA00u, 0xA04u, 0xA08u, 0xA0Cu, 0xB44u, 0xB48u, 0xB4Cu, 0xB50u, 0xB54u, 0xB58u, 0xB5Cu, 0xB60u, 0xB64u}) m32(unit + at) = chance(0.7f) ? arena(16) : 0;
    const u32 funnels = arena(16); m32(unit + 0xA14) = funnels; m32(unit + 0xA18) = number(6) - 1; for (u32 i = 0; i < 4; ++i) m32(funnels + 4 * i) = chance(0.7f) ? arena(16) : 0;
    both({0x815AA0, "showEffects", 1, Pops::All, Gives::Nothing}, unit, 0, {bits(chance() ? 1.0f : chance() ? 0.0f : real(0, 1))});
}
