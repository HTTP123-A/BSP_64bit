// cases_foam.cpp - own/effects/foam_trail.cpp and own/effects/fog_and_lens_setters.cpp against the frozen translation
// modules: own/effects/foam_trail.cpp own/effects/fog_and_lens_setters.cpp own/shared/memory.cpp
// lifted: 872790 BAD6F0 BAC670 B84FA0 B84C40 B84D00 B84D10 B84D20 B84D30 B84D40 B84D50 B84D60 452B80 B0D020 BBDDD0 7404D0
#include "twin.h"
#include "own/camera_input/lens.h"
#include <cstdlib>
#include <cstring>
using namespace twin;
static optics::LensFog g_lens;                                             // our own half of the fog: the exe has none, the test looks at it itself
static const void* g_lensOf = nullptr;
optics::LensFog& optics::fog(const void* shell) { g_lensOf = shell; return g_lens; }

namespace {
constexpr u32 kIncrement = 0xCE221C, kDecrement = 0xCE2220, kEnter = 0xCE2218, kLeave = 0xCE2210;      // import slots
void countImports() {
    m32(kIncrement) = madeUp({"InterlockedIncrement", "x x i", 1, Gives::Eax, [](Cpu& c, Answer& a) { a.eax = ++m32(argument(c, 0)); }});
    m32(kDecrement) = madeUp({"InterlockedDecrement", "x x i", 1, Gives::Eax, [](Cpu& c, Answer& a) { a.eax = --m32(argument(c, 0)); }});
}
void poolCallees(u32 pool) {
    callee(0x419CC0, {"pool", "x x", 0, Gives::Eax, [=](Cpu&, Answer& a) { a.eax = pool; }});
    callee(0xBD1510, {"giveBack", "i x i i i", 3, Gives::Nothing});
}
}  // namespace

// ---- the foam. part {.. running +C, effect +10, kind +14, waiting +1C, forwards +20, time +24, idle +28, start +2C, stop +30, trail +34}
TWIN(updateFoam) {
    const u32 part = arena(0x38), effect = arena(0x114), kind = arena(0xBC), other = arena(0x114), game = arena(0x19F4), ocean = arena(0xAC);
    const u32 nodes = arena(3 * 0x130), memory = arena(16), trail = arena(16), trail2 = arena(16), seen = arena(16), calls = arena(8), worlds = arena(4 * 64);
    fill(part, 0x38); fill(game, 0x19F4); fill(worlds, 256);
    const float dt = oneOf({0.25f, 0.5f, 0.033f, 0.0f});
    for (u32 e : {effect, other}) {
        for (u32 i = 0; i < 0x110; i += 4) mf(e + i) = real(-3, 3);
        mf(e + 0x54) = oneOf({0.1f, 0.10000001f, 0.099999994f, 0.0f, -2.0f, 0.05f, 2.0f, 4.0f, real(-1, 5)});
        mf(e + 0x50) = oneOf({0.25f, 0.5f, 0.500001f, 1.0f, real(0.05f, 3)});
    }
    for (int i = 0; i < 3; ++i) {
        const u32 node = nodes + 0x130 * i; fill(node, 0xF0); m8(node + 0x5C) = static_cast<u8>(chance() ? m8(node + 0x5C) | 2 : m8(node + 0x5C) & ~2);
        for (u32 k = 0; k < 64; k += 4) mf(node + 0xF0 + k) = real(-900, 900);
    }
    m32(effect + 0x110) = nodes; m32(other + 0x110) = nodes + 0x130;
    for (u32 i = 0; i < 0xBC; i += 4) mf(kind + i) = real(0.1f, 9);
    m32(kind + 0x20) = chance(0.7f); m32(kind + 0x24) = chance(0.7f) ? 0x100 : 0; m8(kind + 0xA0) = static_cast<u8>(number(256));
    mf(kind + 0x7C) = oneOf({mf(effect + 0x54), 0.01f, 0.1f, -4.0f, 1.0f}); mf(kind + 0x78) = oneOf({0.25f, 0.5f, 0.75f, 0.0f, 2.0f});
    mf(kind + 0x84) = oneOf({mf(effect + 0x54), 0.1f, 1.0f, 5.0f, -4.0f}); mf(kind + 0x80) = oneOf({0.25f, 0.5f, 0.75f, 2.0f});
    m8(part + 0xC) = oneOf<u8>({0, 1, 1, 1, 1, 2}); m32(part + 0x10) = effect; m32(part + 0x14) = kind; m32(part + 0x1C) = chance() ? oneOf<u32>({1, 0x100}) : 0;
    m32(part + 0x20) = chance() ? oneOf<u32>({1, 0x100}) : 0;
    mf(part + 0x24) = real(0, 100); mf(part + 0x28) = real(0, 5); mf(part + 0x2C) = oneOf({0.0f, 0.25f, 0.5f, 1.0f, -0.25f, -0.5f, -1.0f}); mf(part + 0x30) = oneOf({0.0f, 0.25f, 0.5f, 1.0f});
    m32(part + 0x34) = chance(0.8f) ? trail : 0;
    floats(part + 0x24, 4);

    m32(0xE188A8) = game; m32(game + 0x19F0) = ocean; m32(ocean + 0xA8) = arena(4); m32(0xF8769C) = number(3);
    m32(kEnter) = madeUp({"EnterCriticalSection", "x x i", 1, Gives::Nothing, [=](Cpu&, Answer&) { m32(seen) = m32(0xF8769C) + 100; }});
    m32(kLeave) = madeUp({"LeaveCriticalSection", "x x i", 1, Gives::Nothing, [=](Cpu&, Answer&) { m32(seen + 8) = m32(0xF8769C) + 100; m32(seen + 12) = m32(part + 0x34); }});
    const bool hasMemory = !chance(0.15f), changes = chance(0.4f);
    callee(0xBAC660, {"memory for a trail", "i x", 0, Gives::Eax, [=](Cpu&, Answer& a) { m32(seen + 4) = m32(0xF8769C) + 100; a.eax = hasMemory ? memory : 0; }});
    callee(0xBAD6F0, {"construct", "i x i i i i i", 5, Gives::Eax, [=](Cpu&, Answer& a) { a.eax = trail; }});
    // one of the calls that set the new trail up changes what is read next
    const u32 at = 1 + number(13), what = number(3);
    const auto step = [=](Cpu&, Answer&) {
        if (++m32(calls) != at || !changes) return;
        if (what == 0) m32(part + 0x34) = trail2;
        if (what == 1) m32(part + 0x10) = other;
        if (what == 2) m32(part + 0x1C) = 1;
    };
    for (u32 set : {0xBA9900u, 0xBA9920u, 0xBA9940u, 0xBA99C0u, 0xBA99E0u, 0xBA9A00u, 0xBA9A20u, 0xBA9A40u, 0xBA9A70u}) callee(set, {"set a value", "i x f", 1, Gives::Nothing, step});
    callee(0xBA9A60, {"SetLocalSpace", "i x i", 1, Gives::Nothing, step});
    callee(0xBA9A90, {"SetWidthEndpoints", "i x f f", 2, Gives::Nothing, step});
    const u32 curve = arena(4), no = madeUp({"another slot", "x x"}); m32(curve) = table({no, no, madeUp({"value of the curve", "i x f", 1, Gives::Float})}); m32(kind + 0x8C) = curve;

    const u32 refreshDoes = number(6);
    callee(0xB6DB70, {"refreshWorld", "i x", 0, Gives::Nothing, [=](Cpu& c, Answer&) {
        const u32 n = m32(calls + 4)++; for (u32 k = 0; k < 64; k += 4) mf(c.ecx + 0xF0 + k) = static_cast<float>(m32(worlds + 64 * (n & 3) + k) % 1000); m32(c.ecx + 0x5C) |= 2;
        if (refreshDoes == 0) m32(part + 0x10) = other;
        if (refreshDoes == 1) m32(m32(part + 0x10) + 0x110) = nodes + 0x260;
        if (refreshDoes == 2) { mf(part + 0x24) = 7; mf(m32(part + 0x10) + 0x58) = 8; mf(m32(part + 0x10) + 0x50) = 0.3f; mf(m32(part + 0x10) + 0x68) = 9; }
        if (refreshDoes == 3) m32(part + 0x34) = trail2;
        if (refreshDoes == 4) m32(c.ecx + 0x5C) &= ~2u;                     // still not fresh: the second look asks again
    }});
    const u32 stepDoes = number(8);
    callee(0xBAABB0, {"step of the trail", "i x p64 f p12 p12 f f", 6, Gives::Nothing, [=](Cpu&, Answer&) {
        if (stepDoes == 0) m8(part + 0xC) = 1; if (stepDoes == 1) m8(part + 0xC) = 0; if (stepDoes == 2) mf(part + 0x30) = 1.5f; if (stepDoes == 3) mf(kind + 0x84) = 9;
    }});
    const u32 partTable = arena(4 * 13); m32(part) = partTable; for (int i = 0; i < 12; ++i) m32(partTable + 4 * i) = no;
    const bool forgets = chance(0.2f);
    m32(partTable + 48) = madeUp({"stop", "i x", 0, Gives::Nothing, [=](Cpu& c, Answer&) { m32(seen + 12) = 50 + m8(c.ecx + 0xC); if (forgets) m32(part + 0x34) = 0; }});
    const bool counts = chance(0.3f);
    callee(0xBAA510, {"IsComplete", "i x", 0, Gives::Al, [=](Cpu&, Answer& a) { a.eax = (a.eax & ~0xFFu) | (a.eax >> 9 & 1); if (counts) mf(part + 0x28) = 30; }});
    // eax: a slot of the class table; it leaves an answer of the last call or an address there, by the way it took: no result (the row before this one gave none either)
    both({0x872790, "RegisteredType4Effect_Update", 2, Pops::All, Gives::Nothing}, part, 0, {bits(dt), arena(4)});
}

TWIN(appendPoint) {
    const u32 curve = arena(0x1C), points = arena(12 * 8), larger = arena(12 * 20), count = number(7);
    fill(curve, 0x1C); for (u32 i = 0; i < 24; ++i) mf(points + 4 * i) = real(-2, 2);
    m32(curve + 8) = points; m32(curve + 0xC) = count; m32(curve + 0x10) = chance() ? count : count + 1 + number(3); m32(curve + 0x14) = count;
    if (count > 1 && chance(0.2f)) m32(curve + 0x14) = count - 1;          // the two numbers differ: which one is looked at
    float time = real(-1, 9);
    if (const u32 n = m32(curve + 0x14)) {
        const u32 last = points + 12 * (n - 1);
        if (chance(0.6f)) { mf(last) = 0; time = oneOf({0.001f, 0.00099999993f, 0.0010000002f, 0.0f, -1.0f, 0.5f}); }
        floats(last + 8, 1); floats(larger + 12 * (n - 1) + 8, 1);
    }
    const bool noMemory = count == 0 && chance(0.3f);
    if (noMemory) m32(curve + 8) = 0;
    callee(0xBABFE0, {"reserve", "i x i", 1, Gives::Nothing, [=](Cpu& c, Answer&) {
        if (noMemory) return;
        memcpy(&m8(larger), &m8(m32(c.ecx)), 12 * m32(c.ecx + 4)); m32(c.ecx) = larger; m32(c.ecx + 8) = argument(c, 0);
    }});
    both({0xBAC670, "TracerParameterCurve_AppendPoint", 2, Pops::All, Gives::Nothing}, curve, 0, {bits(time), bits(real(-3, 3))});      // no result: the row before this one gave none either
}

constexpr u32 kSmall = 0x1000;                                             // words that only travel through: never by chance an address of a stack
TWIN(constructTrail) {
    const u32 self = arena(0x7AC), strip = arena(0x48), geometry = arena(0x64), waves = arena(0x18), materials = arena(3 * 0x110), seen = arena(0x20), count = arena(8);
    const u32 letters = arena(64), names = arena(16 * 5), meshes = arena(2 * 0xBC), section = arena(0x1C), stream = arena(4), renderers = arena(8), shaderName = arena(8), pool = arena(4);
    fill(self, 0x7AC); fill(strip, 0x48); fill(geometry, 0x64); fill(section, 0x1C); fill(materials, 3 * 0x110);
    m32(strip + 4) = number(4); m32(strip + 0xC) = geometry; m32(strip + 0x10) = number(60); m32(strip + 0x14) = kSmall + 1; m32(strip + 0x30) = number(5000); m32(strip + 0x34) = number(5000); m32(strip + 0x30) = number(5000); m32(strip + 0x34) = number(5000); m32(geometry + 0x60) = kSmall + 2;
    for (int i = 0; i < 3; ++i) m32(materials + 0x110 * i + 0x7C) = kSmall + 3 + i;
    const auto small = [](Cpu&, Answer& a) { a.eax &= 0xFFFFFF; };
    countImports(); poolCallees(pool);
    const u32 deleted = table({madeUp({"delete", "i x"})});
    const bool noName = chance(0.15f);
    callee(0x41DD40, {"string resize", "p8 x i i", 2, Gives::Nothing, [=](Cpu& c, Answer&) { m32(c.ecx) = argument(c, 0); m32(c.ecx + 4) = noName ? 0 : letters; }});
    callee(0xBF7680, {"memcpy", "x x i i i", 3, Gives::Nothing, [](Cpu& c, Answer&) { memcpy(&m8(argument(c, 0)), &m8(argument(c, 1)), argument(c, 2)); }, Pops::None});
    callee(0xB75030, {"GeneratedModel_Construct", "i x p8", 1, Gives::Nothing});
    callee(0xBAC310, {"resize the points", "p12 x i", 1, Gives::Nothing});
    const bool hasMaterial = !chance(0.2f); const u32 changesMaterialAt = !hasMaterial ? 1 : number(8);
    const auto useMaterial = [=](Cpu&, Answer&) { if (++m32(count) == changesMaterialAt) m32(self + 0x1BC) = materials + 0x220; };
    callee(0xB18780, {"memory for a material", "i x", 0, Gives::Eax, [=](Cpu&, Answer& a) { a.eax = hasMaterial ? materials : 0; }});
    callee(0xB18900, {"construct a material", "i x i", 1, Gives::Eax, [=](Cpu&, Answer& a) { a.eax = materials + 0x110; }});
    callee(0xB18A40, {"setOwner", "i x i i", 2, Gives::Nothing, useMaterial});
    callee(0xB189F0, {"setTextureSlot", "i x i i", 2, Gives::Nothing, useMaterial});
    if (const char* name = oneOf<const char*>({"static", "water_static_1", "water", "stati", "", nullptr})) {
        const u32 at = arena(static_cast<u32>(strlen(name)) + 1); memcpy(&m8(at), name, strlen(name) + 1); m32(shaderName) = static_cast<u32>(strlen(name)); m32(shaderName + 4) = at;
    }
    callee(0xB172D0, {"name of the shader", "i x", 0, Gives::Eax, [=](Cpu&, Answer& a) { a.eax = shaderName; }});
    callee(0xBF9440, {"strstr", "x x i i", 2, Gives::Eax, [](Cpu& c, Answer& a) {
        const char *t = reinterpret_cast<char*>(&m8(argument(c, 0))), *at = strstr(t, reinterpret_cast<char*>(&m8(argument(c, 1)))); a.eax = at ? argument(c, 0) + static_cast<u32>(at - t) : 0;
    }, Pops::None});
    const u32 empty = number(16) & number(16);                             // which of the names get no memory
    callee(0x41E870, {"string from a text", "o8 x i", 1, Gives::Eax, [=](Cpu& c, Answer&) { const u32 n = m32(count + 4)++; m32(c.ecx) = 5 + n; m32(c.ecx + 4) = empty >> n & 1 ? 0 : names + 16 * n; }});
    callee(0xB18AC0, {"parameter of four floats", "i x p8 i i", 3, Gives::Eax, [=](Cpu& c, Answer& a) { useMaterial(c, a); small(c, a); }});
    const bool hasMesh = !chance(0.2f);
    callee(0xB73B60, {"memory for a mesh", "i x", 0, Gives::Eax, [=](Cpu&, Answer& a) { a.eax = hasMesh ? meshes : 0; }});
    callee(0xB73D70, {"construct a mesh", "i x", 0, Gives::Eax, [=](Cpu&, Answer& a) { a.eax = meshes + 0xBC; }});
    m32(meshes + 0xBC) = deleted; m32(meshes + 0xBC + 4) = 1 + number(2); m32(section) = deleted; m32(section + 4) = 1 + number(2);
    const u32 no = madeUp({"another slot", "x x"}), slots = arena(4 * 24); for (int i = 0; i < 23; ++i) m32(slots + 4 * i) = no;
    m32(slots + 4 * 23) = madeUp({"renderer: make vertices", "i x i i i", 3, Gives::Eax, small}); m32(renderers) = m32(renderers + 4) = slots; m32(0xF8D394) = renderers;
    const bool changes = chance(0.5f);
    callee(0xB73260, {"vertex stream", "i x i", 1, Gives::Eax, [=](Cpu&, Answer& a) { a.eax = stream; if (changes) { m32(0xF8D394) = renderers + 4; m32(strip + 0x30) = 11; } }});
    m32(stream) = table({no, no, no, no, no, no, no, no, no, madeUp({"stream: its layout", "i x", 0, Gives::Eax, [=](Cpu& c, Answer& a) { small(c, a); if (changes) { m32(0xF8D394) = renderers; m32(strip + 0x30) = 12; } }})});
    callee(0xB73BB0, {"set the vertices", "i x i i", 2, Gives::Nothing}); callee(0xB73B70, {"set the indices", "i x i", 1, Gives::Nothing});
    callee(0x533FA0, {"create a section", "x x", 0, Gives::Eax, [=](Cpu&, Answer& a) { a.eax = section; }});
    callee(0xB865A0, {"rebuild the layout", "p28 x i", 1, Gives::Nothing}); callee(0xB864C0, {"material of a section", "i x i", 1, Gives::Nothing});
    callee(0xB73C60, {"append a section", "i x i", 1, Gives::Nothing}); callee(0xB75170, {"set the mesh", "i x i i f f", 4, Gives::Nothing});
    callee(0xB9A4B0, {"scene of the waves", "i x", 0, Gives::Eax, small}); callee(0xB6D890, {"into the scene", "i x i", 1, Gives::Nothing}); callee(0xB74390, {"bounds", "i x i", 1, Gives::Nothing});
    unreached(0xBAD907, "a trail has no strip before its constructor sets one: there is never an old one to let go, and a trail without a strip ends the exe four lines before");
    both({0xBAD6F0, "NativeTracer_Construct", 5, Pops::All, Gives::Eax}, self, 0, {waves, number(1 << 30), arena(4), arena(4), strip});
}

// ---- the fog
TWIN(fogColours) {
    const u32 fog = arena(0x94), colour = arena(16); fill(fog, 0x94); fill(colour, 16);
    if (chance()) both({0xB84C40, "SystemFogOwner_SetColor08", 1, Pops::All, Gives::Nothing}, fog, 0, {colour});
    else both({0xB84FA0, "SystemFogOwner_SetDirectionalColor28", 2, Pops::All, Gives::Nothing}, fog, 0, {colour, number(4)});
}
TWIN(fogNumbers) {
    static const struct { u32 va; float optics::LensFog::*ours; } kSetters[] = {
        {0xB84D00, &optics::LensFog::density}, {0xB84D10, &optics::LensFog::start}, {0xB84D20, &optics::LensFog::end}, {0xB84D30, &optics::LensFog::height},
        {0xB84D40, &optics::LensFog::verticalDensity}, {0xB84D50, &optics::LensFog::bottom}, {0xB84D60, &optics::LensFog::top}};
    const u32 fog = arena(0x94); fill(fog, 0x94);
    const auto& s = kSetters[number(7)];
    const float value = real(-500, 9000); g_lens = {}; g_lensOf = nullptr;
    both({s.va, "SystemFogOwner_SetScalar", 1, Pops::All, Gives::Nothing}, fog, 0, {bits(value)});
    optics::LensFog wanted; wanted.*s.ours = value;
    if (memcmp(&wanted, &g_lens, sizeof wanted) || g_lensOf != &m8(fog)) { std::printf("FAIL fogNumbers: %06X left another state in optics::fog\n", s.va); std::exit(1); }
}

// ---- the lens, the clouds
TWIN(lens) {
    const u32 service = arena(0x270), flare = arena(8), seen = arena(8); fill(service, 0x270); fill(flare, 8);
    const u32 on = oneOf<u32>({0, 1, 0x80, 0x100, 0xFFFFFF00, 0xFF});
    if (chance()) {
        both({0xB0D020, "RenderService_SetLensEffect", 6, Pops::All, Gives::Nothing}, service, 0, {on, bits(real(0, 1)), bits(real(1, 2)), bits(real(2, 3)), bits(real(3, 4)), bits(real(4, 5))});
        return;
    }
    m32(0xF8D39C) = service;
    callee(0xB0D020, {"SetLensEffect", "i x i f f f f f", 6, Gives::Nothing, [=](Cpu&, Answer&) { m32(seen) = m32(flare); m32(seen + 4) = m32(flare + 4); }});
    both({0x452B80, "LensFlare_SetEnabled", 1, Pops::All, Gives::Nothing}, flare, 0, {on});
}
TWIN(clouds) {
    const u32 sky = arena(0x40); fill(sky, 0x40); m32(sky + 0x3C) = chance(0.3f) ? 0 : arena(4);
    callee(0xBBD310, {"CloudManager_Update", "i x i f", 2, Gives::Nothing});
    both({0xBBDDD0, "Atmosphere_UpdateClouds", 2, Pops::All, Gives::Nothing}, sky, 0, {arena(4), bits(real(0, 1))});
}

// ---- list {table, users, decals {first, count, room}}; decal {table, users .. ? +10, link +1C, chain +20}
TWIN(destructDecals) {
    const u32 list = arena(0x14), count = number(5), first = arena(4 * 8), second = arena(4 * 8), deletes = arena(4), resizes = arena(4);
    fill(list, 0x14); m32(list + 8) = first; m32(list + 0xC) = count;
    countImports();
    const u32 changesAt = number(12), change = number(3);
    const u32 vtable = table({madeUp({"delete", "i x", 0, Gives::Nothing, [=](Cpu& c, Answer&) {
        m32(c.ecx + 4) = 0xDEAD; if (++m32(deletes) != changesAt) return;
        if (change == 0) m32(list + 8) = second; if (change == 1) m32(list + 0xC) = 8; if (change == 2) m32(list + 0xC) = 0;
    }})});
    const auto counted = [&](u32 bytes) { const u32 at = arena(bytes); fill(at, bytes); m32(at) = vtable; m32(at + 4) = 1 + number(2); return at; };
    for (u32 i = 0; i < 16; ++i) {
        const u32 decal = counted(0x24); m32((i < 8 ? first : second) + 4 * (i & 7)) = decal;
        for (u32 at : {0x10u, 0x1Cu, 0x20u}) m32(decal + at) = chance(0.25f) ? 0 : counted(8);
    }
    const u32 breaks = number(4);
    callee(0xB85B30, {"unlink", "i x i", 1, Gives::Nothing, [=](Cpu&, Answer&) { if (const u32 decal = m32(m32(list + 8)); decal && breaks == 0) m32(decal + 0x20) = 0; }});
    if (chance(0.2f)) { m32(first) = m32(first + 4); m32(m32(first) + 4) = 9; }                                          // one decal twice in the list
    callee(0x73FC70, {"resize", "p12 x i", 1, Gives::Nothing, [=](Cpu& c, Answer&) { m32(c.ecx + 4) = 0; if (++m32(resizes) == 2) m32(c.ecx) = second + 4; }});
    callee(0xBF6989, {"free", "x x i", 1, Gives::Nothing, {}, Pops::None});
    callee(0xBD30F0, {"end of a counted object", "i x", 0, Gives::Nothing});
    unreached(0x7405DA, "a place of the list without a decal: the exe reads its parts before it looks whether there is one");
    both({0x7404D0, "DecalListCFF230_Destruct", 0, Pops::All, Gives::Nothing}, list, 0, {});   // a destructor
}
