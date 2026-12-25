// cases_material.cpp - own/effects/material_effect_draw.cpp against the frozen translation
// modules: own/effects/material_effect_draw.cpp
// lifted: B45360 B44D60 B451D0
#include "twin.h"
#include <cctype>
#include <cstring>
using namespace twin;
namespace {
constexpr u32 kEffectBytes = 0x178, kPasses = 0xC8, kFaded = 0x100, kShadowPass = 0x138, kParameters = 0xC4;
constexpr int kViews = 14;
bool sameText(u32 a, u32 b) {
    for (;; ++a, ++b) { if (std::tolower(m8(a)) != std::tolower(m8(b))) return false; if (!m8(a)) return true; }
}
u32 text(const char* s) { const u32 at = arena(static_cast<u32>(strlen(s)) + 1); memcpy(&m8(at), s, strlen(s) + 1); return at; }
void setString(u32 at, const char* s) { m32(at) = static_cast<u32>(strlen(s)); m32(at + 4) = *s ? text(s) : 0; }
}  // namespace

TWIN(drawEntry) {
    const u32 effect = arena(kEffectBytes), parameters = arena(0x40), entry = arena(0x28), camera = arena(0x200), node = arena(0x180);
    fill(effect, kEffectBytes); fill(entry, 0x28);
    m8(effect + 8) = chance() ? static_cast<u8>(1 + number(255)) : 0;
    m32(effect + kParameters) = parameters; m8(parameters + 0x16) = chance() ? static_cast<u8>(1 + number(255)) : 0;
    for (int i = 0; i < kViews; ++i) m32(effect + kPasses + 4 * i) = chance(0.25f) ? 0 : arena(16);
    m32(effect + kFaded) = chance(0.25f) ? 0 : arena(16);
    m32(effect + kShadowPass) = chance() ? 0 : arena(16);
    m32(entry + 0x1C) = number(1 << 16); m32(entry + 0x0C) = node; m32(entry + 0x10) = camera;
    m32(camera + 0x198) = chance(0.4f) ? 0 : chance() ? oneOf<u32>({2, 6}) : number(kViews);
    if (chance(0.05f)) m32(entry + 0x18) = 0x7FC00000; else mf(entry + 0x18) = chance(0.6f) ? real(0, 1) : oneOf({1.0f, 1.5f, 0.0f, -1.0f, 0.99999994f});
    // node and renderer
    m32(node) = arena(4 * 19); m32(m32(node) + 4 * 18) = madeUp({"node bounds", "i x", 0, Gives::Eax, [=](Cpu&, Answer& r) { r.eax = node + 0x13C; }});
    const u32 renderer = arena(4), slots = arena(4 * 51); m32(renderer) = slots; m32(0xF8D394) = renderer;
    m32(slots + 4 * 50) = madeUp({"renderer: show a sphere", "i x i i i", 3, Gives::Nothing});
    // the lights
    if (chance(0.75f)) {
        const u32 list = arena(0x24), end = arena(12), first = chance(0.15f) ? end : arena(12), last = arena(12);
        const u32 lightTable = table({0, 0, 0, madeUp({"light: is it of this kind", "i x i", 1, Gives::Al})});
        const u32 sun = arena(4), other = arena(4); m32(sun) = m32(other) = lightTable;
        m32(node + 0x170) = list; fill(list, 0x1C); m32(list + 0x1C) = end; m32(list + 0x20) = chance(0.2f) ? 0 : 1 + number(3);
        m32(end) = first; m32(first + 8) = sun; if (first != end) { m32(first) = last; m32(last) = end; m32(last + 8) = other; }
    }
    callee(0xBF6713, {"invalidParameter", "x x", 0, Gives::Nothing});
    callee(0xB7AAE0, {"the word for a sun", "x x", 0, Gives::Eax, [](Cpu&, Answer& r) { r.eax &= 0xFFFF; }});
    const u32 nextKind = number(kViews), nextOpacity = chance() ? 0x3F000000 : 0x3F800000; const bool changes = chance(0.4f);      // a draw that changes what the next turn reads
    callee(0xB44750, {"bindGeometryAndDraw", "i x i i", 2, Gives::Nothing, [=](Cpu&, Answer&) { if (changes) { m32(camera + 0x198) = nextKind; m32(entry + 0x18) = nextOpacity; } }});
    // eax: the function is slot 5 of the class table; it leaves the view kind, a loop count or the answer of the last call there, by the way it took: no result
    both({0xB45360, "MaterialEffect_DispatchEntry", 1, Pops::All, Gives::Nothing}, effect, 0, {entry});
}

TWIN(bindParameter) {
    static const char* const kNames[] = {"", "", "colour", "COLOUR", "colouR2", "fog", "Fog", "sun", "waveTime"};
    const auto someName = [] { return kNames[number(static_cast<u32>(std::size(kNames)))]; };
    const u32 effect = arena(kEffectBytes), material = arena(0x104); fill(effect, kEffectBytes); fill(material, 0x104);
    m32(material + 0x100) = number(5);
    const auto map = [&] {
        const u32 at = arena(0x80), count = number(4), rows = arena(count * 32 + 4); fill(at, 0x78); fill(rows, count * 32);
        m32(at + 0x78) = rows; m32(at + 0x7C) = count;
        for (u32 i = 0; i < count; ++i) { m32(rows + 32 * i) = chance(0.25f) ? oneOf<u32>({0xFFFFFFFFu, 0xFFFFFFFEu, 0x80000000u}) : number(96); setString(rows + 32 * i + 0x14, someName()); }
        return at;
    };
    const bool used = !chance(0.1f);
    for (int i = 0; i < kViews; ++i) {
        const u32 pass = used && chance() ? arena(0x78) : 0; m32(effect + kPasses + 4 * i) = pass;
        if (pass) { m32(pass + 0x70) = map(); m32(pass + 0x74) = map(); }
    }
    const u32 made = arena(0x84), mine = arena(0x84), letters = arena(64); fill(made, 0x84); fill(mine, 0x84); fill(letters, 64);
    setString(mine, someName());
    u32 name = arena(8); setString(name, someName());
    const u32 parameter = chance(0.4f) ? 0 : mine;
    if (parameter && chance(0.3f)) name = parameter;                      // the parameter's own name: nothing to copy
    callee(0xB5B820, {"name of a shader constant", "i x", 0, Gives::Eax, [](Cpu& c, Answer& r) { r.eax = c.ecx + 0x14; }});
    callee(0xB5B870, {"register of a shader constant", "i x", 0, Gives::Eax, [](Cpu& c, Answer& r) { r.eax = m32(c.ecx); }});
    callee(0xBF7FBF, {"stricmp", "x x i i", 2, Gives::Eax, [](Cpu& c, Answer& r) { r.eax = sameText(argument(c, 0), argument(c, 1)) ? 0 : 1; }, Pops::None});
    callee(0xB18790, {"a new parameter", "i x", 0, Gives::Eax, [=](Cpu&, Answer& r) { r.eax = made; }});
    callee(0x41DD40, {"string resize", "i x i i", 2, Gives::Nothing, [=](Cpu& c, Answer&) { const u32 n = argument(c, 0); m32(c.ecx) = n; m32(c.ecx + 4) = n ? letters : 0; if (n) m8(letters + n) = 0; }});
    callee(0xBF7680, {"memcpy", "x x i i i", 3, Gives::Nothing, [](Cpu& c, Answer&) { memcpy(&m8(argument(c, 0)), &m8(argument(c, 1)), argument(c, 2)); }, Pops::None});
    unreached(0xB44DF4, "the shortcut before it: lengths are equal and only one of them is 0"); unreached(0xB44E68, "the same for the pixel shader");
    unreached(0xB44EFD, "no memory for a parameter: the exe then writes its name through a null pointer");
    both({0xB44D60, "MaterialEffect_BindParameterRegisters", 6, Pops::All, Gives::Eax}, effect, 0, {material, parameter, name, arena(64), 1 + number(16), number(2) | number(1 << 24) << 8});
}

TWIN(attachGenerator) {
    const u32 effect = arena(kEffectBytes), parameters = arena(0x40), section = arena(0x60), source = arena(4);
    fill(effect, kEffectBytes); fill(parameters, 0x40); m32(effect + kParameters) = parameters;
    setString(parameters + 0x28, oneOf({"", "building", "Building", "generic", "GENERIC", "generic", "grass"}));
    const u32 generator = arena(28), binding = arena(16), users = 1 + number(2), bindingUsers = number(2); fill(generator, 28); fill(binding, 16);
    const u32 generatorMemory = chance(0.15f) ? 0 : generator, bindingMemory = chance(0.2f) ? 0 : binding;
    const u32 generatorTable = table({madeUp({"generator: delete", "i x", 0, Gives::Nothing})}), bindingTable = table({madeUp({"binding: delete", "i x", 0, Gives::Nothing})});
    m32(0x108FD30) = number(1000);
    callee(0x425850, {"equalsCStringInsensitive", "i x i", 1, Gives::Al, [](Cpu& c, Answer& r) { r.eax = sameText(m32(c.ecx + 4), argument(c, 0)); }});
    callee(0xBF681B, {"new", "x x i", 1, Gives::Eax, [=](Cpu& c, Answer& r) { r.eax = argument(c, 0) == 28 ? generatorMemory : bindingMemory; }, Pops::None});
    const auto construct = [=](Cpu& c, Answer& r) { m32(c.ecx) = generatorTable; m32(c.ecx + 4) = users; r.eax = c.ecx; };
    callee(0xB450D0, {"building generator", "i x i i", 2, Gives::Eax, construct});
    callee(0xB44FD0, {"generic generator", "i x i i", 2, Gives::Eax, construct});
    callee(0xB41780, {"binding: set generator", "i x i", 1, Gives::Nothing});
    callee(0xB417E0, {"section: set binding", "i x i", 1, Gives::Nothing, [=](Cpu& c, Answer&) {      // checks the finished binding, then gives it a table of ours
        const u32 b = argument(c, 0); m32(section + 0x5C) = b; if (b) { m32(section) = m32(b); m32(b) = bindingTable; m32(b + 4) += bindingUsers; }
    }});
    m32(0xCE2220) = madeUp({"interlockedDecrement", "x x i", 1, Gives::Eax, [](Cpu& c, Answer& r) { r.eax = --m32(argument(c, 0)); }});
    both({0xB451D0, "MaterialEffect_AttachInstanceGenerator", 2, Pops::All, Gives::Nothing}, effect, 0, {section, source});      // both callers (B85610, scene/nodes.cpp) drop eax
}
