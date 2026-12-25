// cases_small.cpp - own/effects/small_effect_steps.cpp against the frozen translation
// modules: own/effects/small_effect_steps.cpp
// lifted: 419210 4BCA50 8671A0 740E10 B85200
#include "twin.h"
#include <cstdlib>
#include <cstring>
using namespace twin;
TWIN(length2) {
    const u32 v = arena(8); mf(v) = real(-50, 50); mf(v + 4) = chance(0.1f) ? 0 : real(-50, 50);
    both({0x419210, "Vector2f_Length", 0, Pops::All, Gives::Float}, v, 0, {});
}
TWIN(effectiveMode) {
    const u32 game = arena(0x1FE8); fill(game + 0x600, 0x40);
    m32(game + 0x614) = chance(0.1f) ? 0xFFFFFFFFu : number(12);
    m8(game + 0x61C) = chance(0.6f) ? 0 : oneOf<u8>({1, 0x80, 0xFF});
    m32(game + 0x1FE4) = chance(0.6f) ? 0 : oneOf<u32>({1, 2, 0x100});
    both({0x4BCA50, "Game_GetEffectiveGameMode", 0, Pops::All, Gives::Eax}, game, 0, {});
}

// ---- the list: manager {table, allocator, head, count}; node {next, previous, effect}; effect {table, what its end does to the list, manager, spare node}
enum { kNext = 0, kPrevious = 4, kEffect = 8 };
static void append(u32 manager, u32 node) {
    const u32 head = m32(manager + 8), last = m32(head + kPrevious);
    m32(node + kNext) = head; m32(node + kPrevious) = last; m32(last + kNext) = node; m32(head + kPrevious) = node; ++m32(manager + 0xC);
}
TWIN(deleteWaitingEffects) {
    enum Does : u32 { kNothing, kTakesTheFront, kAppends };
    const u32 manager = arena(0x28), head = arena(12), complaints = arena(4);
    fill(manager, 0x28); m32(manager + 8) = head; m32(manager + 0xC) = 0; m32(head) = m32(head + 4) = head;
    const u32 gone = madeUp({"delete", "i x i", 1, Gives::Eax, [](Cpu& c, Answer&) {
        const u32 effect = c.ecx, list = m32(effect + 8), ring = m32(list + 8), front = m32(ring);
        if (m32(effect + 4) == kAppends) append(list, m32(effect + 12));
        if (m32(effect + 4) == kTakesTheFront && front != ring) {
            m32(m32(front + kPrevious)) = m32(front); m32(m32(front) + kPrevious) = m32(front + kPrevious); --m32(list + 0xC);
        }
    }});
    const u32 vtable = table({madeUp({"slot 0, not to be called", "x x"}), gone});
    const auto newEffect = [&] {
        const u32 effect = arena(16); m32(effect) = vtable; m32(effect + 4) = chance(0.7f) ? kNothing : 1 + number(2); m32(effect + 8) = manager; m32(effect + 12) = arena(12);
        return effect;
    };
    for (u32 n = number(6); n; --n) { const u32 node = arena(12); m32(node + kEffect) = chance(0.2f) ? 0 : newEffect(); append(manager, node); }
    if (chance(0.15f)) {                                                   // a broken count: more than the ring holds. The library's complaint ends the game; here it ends the loop
        m32(manager + 0xC) += 1 + number(2); if (chance()) m32(head + kEffect) = newEffect();
    }
    callee(0xBF6713, {"invalidParameter", "x x", 0, Gives::Nothing, [=](Cpu&, Answer&) { 
        if (++m32(complaints) >= 3) m32(manager + 0xC) = 0;
        if (m32(complaints) > 100) { std::puts("FAIL deleteWaitingEffects: the loop does not end"); std::exit(1); }
    }});
    callee(0xBF65AC, {"free", "x x i", 1, Gives::Nothing, {}, Pops::None});
    both({0x8671A0, "EffectManager_FlushPendingDeletes", 0, Pops::All, Gives::Nothing}, manager, 0, {});   // its three callers do not read eax
}

TWIN(updateDecals) {
    constexpr u32 kFlags = 0xE1AEB0, kNumber = 0xE1AEAC;
    const u32 manager = arena(12), text = chance(0.25f) ? 0 : arena(32), length = number(40), seen = arena(4);
    fill(manager, 12); m32(manager + 8) = number(5);
    m32(kFlags) = number(0x10000); m32(kNumber) = 1 + number(1000);
    callee(0x41E870, {"assign", "o8 x i", 1, Gives::Eax, [=](Cpu& c, Answer&) {
        m32(seen) = m32(kFlags);                                             // the flag is set by now
        m32(c.ecx) = length; m32(c.ecx + 4) = text; m32(kNumber) = 77;
    }});
    callee(0x419CC0, {"pool", "x x", 0, Gives::Eax, [=](Cpu&, Answer& a) { a.eax = manager; }});
    callee(0xBD1510, {"giveBack", "i x i i i", 3, Gives::Nothing});
    both({0x740E10, "DecalManager_Update", 1, Pops::All, Gives::Nothing}, manager, 0, {bits(real(0, 0.1f))});   // its one caller does not read eax
}

// ---- model {table .. first child +34h, next sibling +3Ch; the test's own: is it shown +40h, meshes +44h, where +48h}; mesh {sections, where}
static u32 newText(const char* text) { const u32 s = arena(8), at = text ? arena(static_cast<u32>(std::strlen(text)) + 1) : 0; if (text) { std::strcpy(reinterpret_cast<char*>(&m8(at)), text); m32(s) = static_cast<u32>(std::strlen(text)); } m32(s + 4) = at; return s; }
static u32 newModel(u32 vtable, int depth) {
    const u32 model = arena(0x4C); m32(model) = vtable; m32(model + 0x40) = chance(0.8f); const u32 meshes = number(4); m32(model + 0x44) = meshes; m32(model + 0x48) = arena(4 * meshes + 4);
    for (u32 i = 0; i < meshes; ++i) {
        const u32 sections = number(4), mesh = arena(8), where = arena(4 * sections + 4); m32(m32(model + 0x48) + 4 * i) = mesh; m32(mesh) = sections; m32(mesh + 4) = where;
        for (u32 k = 0; k < sections; ++k) {
            const u32 section = arena(0x24), material = arena(0x90), shader = arena(4); m32(where + 4 * k) = section; m32(section + 0x20) = material; m32(material + 0x7C) = shader; fill(material + 0x80, 16);
            m32(shader) = newText(oneOf<const char*>({"CEB6BC", "ship_CEB6BC", "ceb6bc", "sea", "", nullptr}));
        }
    }
    u32 last = model + 0x34;
    if (depth) for (u32 n = number(3); n; --n) { const u32 child = newModel(vtable, depth - 1); m32(last) = child; last = child + 0x3C; }
    return model;
}
TWIN(setColourByShader) {
    const u32 no = madeUp({"another slot", "x x"});
    const u32 vtable = table({no, no, no, madeUp({"isOfType", "i x i", 1, Gives::Al, [](Cpu& c, Answer& a) { a.eax = (a.eax & ~0xFFu) | m32(c.ecx + 0x40); }})});
    const u32 model = newModel(vtable, 2), part = newText(chance(0.15f) ? nullptr : "CEB6BC"), colour = arena(16); fill(colour, 16);
    callee(0xB74310, {"modelType", "i x", 0, Gives::Eax, [](Cpu&, Answer& a) { a.eax &= 0xFF; }});
    callee(0xB74650, {"meshes", "i x", 0, Gives::Eax, [](Cpu& c, Answer& a) { a.eax = m32(c.ecx + 0x44); }});
    callee(0xB74640, {"mesh", "i x i", 1, Gives::Eax, [](Cpu& c, Answer& a) { a.eax = m32(m32(c.ecx + 0x48) + 4 * argument(c, 0)); }});
    callee(0xB72B40, {"sections", "i x", 0, Gives::Eax, [](Cpu& c, Answer& a) { a.eax = m32(c.ecx); }});
    callee(0xB732C0, {"section", "i x i", 1, Gives::Eax, [](Cpu& c, Answer& a) { a.eax = m32(m32(c.ecx + 4) + 4 * argument(c, 0)); }});
    callee(0xB172D0, {"shaderName", "i x", 0, Gives::Eax, [](Cpu& c, Answer& a) { a.eax = m32(c.ecx); }});
    callee(0xB179F0, {"colourOf", "i x i", 1, Gives::Eax, [](Cpu& c, Answer& a) { a.eax = c.ecx + 0x80; }});
    callee(0xBF9440, {"strstr", "x x i i", 2, Gives::Eax, [](Cpu& c, Answer& a) {
        const char *t = reinterpret_cast<char*>(&m8(argument(c, 0))), *at = std::strstr(t, reinterpret_cast<char*>(&m8(argument(c, 1)))); a.eax = at ? argument(c, 0) + static_cast<u32>(at - t) : 0;
    }, Pops::None});
    through(0xB85200);                                                     // the models below: the exe calls itself, ours is an ordinary C++ call
    both({0xB85200, "Model_GetDiffuseColorByEffect", 1, Pops::All, Gives::Nothing}, model, part, {colour});   // its five callers do not read eax
}
