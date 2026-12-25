// cases_models.cpp - own/effects/material_construct.cpp, sinking_spray.cpp and particle_model_construct.cpp against the frozen translation
// modules: own/effects/material_construct.cpp own/effects/sinking_spray.cpp own/effects/particle_model_construct.cpp
// lifted: B18900 B19000 933BB0 818970 AF74A0
#include "twin.h"
#include <cstring>
using namespace twin;
namespace {
constexpr u32 kRenderer = 0xF8D394, kShadows = 0xF8D39C, kScript = 0xF8D434, kResources = 0xF8C280, kParticleWorld = 0xF8C274, kGame = 0xE188A8;
u32 text(const char* s) { const u32 at = arena(static_cast<u32>(strlen(s)) + 1); memcpy(&m8(at), s, strlen(s) + 1); return at; }
void setString(u32 at, const char* s) { m32(at) = static_cast<u32>(strlen(s)); m32(at + 4) = *s ? text(s) : 0; }

u32 deleteObject;
void runtime() {                                                             // the class library's complaint, the counters, "delete", the pool of the strings
    callee(0xBF6713, {"invalidParameter", "x x"});
    m32(0xCE221C) = madeUp({"InterlockedIncrement", "x x i", 1, Gives::Eax, [](Cpu& c, Answer& a) { a.eax = ++m32(argument(c, 0)); }});
    m32(0xCE2220) = madeUp({"InterlockedDecrement", "x x i", 1, Gives::Eax, [](Cpu& c, Answer& a) { a.eax = --m32(argument(c, 0)); }});
    deleteObject = madeUp({"delete", "i x"});
}
u32 counted(u32 bytes, u32 users) { const u32 at = arena(bytes); m32(at) = table({deleteObject}); m32(at + 4) = users; return at; }
u32 counted(u32 bytes = 16) { return counted(bytes, 1 + number(3)); }
// the strings of the game: blocks of our own, one after the other; each block is filled before it is given out, as raw memory is
void strings(bool hasMemory = true) {
    const u32 blocks = arena(16 * 64), next = arena(4), pool = arena(4); fill(blocks, 16 * 64);
    callee(0x41DD40, {"string resize", "o8 x i i", 2, Gives::Nothing, [=](Cpu& c, Answer&) {
        const u32 n = argument(c, 0); m32(c.ecx) = n; m32(c.ecx + 4) = n && hasMemory ? blocks + 64 * (m32(next)++ & 15) : 0; if (m32(c.ecx + 4)) m8(m32(c.ecx + 4) + n) = 0;
    }});
    callee(0xBF7680, {"memcpy", "x x i i i", 3, Gives::Nothing, [](Cpu& c, Answer&) { memcpy(&m8(argument(c, 0)), &m8(argument(c, 1)), argument(c, 2)); }, Pops::None});
    callee(0x419CC0, {"pool of the strings", "x x", 0, Gives::Eax, [=](Cpu&, Answer& a) { a.eax = pool; }});
    callee(0xBD1510, {"back to the pool", "i x i i i", 3});
}
}  // namespace

TWIN(material) {
    runtime();
    unreached(0xB189C1, "a new material has no effect yet, there is nothing to let go");
    const u32 self = arena(0x110), effect = counted(0xB8), other = counted(0xB8), given = chance(0.2f) ? 0 : effect; fill(self, 0x110); fill(effect + 8, 0xB0);
    const u32 how = number(4);
    m32(0xCE221C) = madeUp({"InterlockedIncrement", "x x i", 1, Gives::Eax, [=](Cpu& c, Answer& a) {
        a.eax = ++m32(argument(c, 0)); if (how == 0) m32(self + 0x7C) = 0; if (how == 1) m32(self + 0x7C) = other;      // the exe asks the material again for its effect
    }});
    callee(0xB17840, {"the light of a material", "i x", 0, Gives::Nothing, [](Cpu& c, Answer&) { for (u32 i = 0; i < 0x44; i += 4) m32(c.ecx + i) = 0x11110000 + i; }});
    both({0xB18900, "Material_ConstructWithEffect", 1, Pops::All, Gives::Eax}, self, 0, {given});
}

TWIN(refreshTextures) {
    unreached(0xB19061, "the loop has just made the same test on the same words");
    runtime(); strings();
    static const char* const kNames[] = {"", "white.tga", "error.tga", "sea_foam_01.dds", "x"};
    const auto someName = [](u32 at) { setString(at, kNames[number(static_cast<u32>(std::size(kNames)))]); };
    const u32 self = arena(0xC4), script = arena(4), renderer = arena(4); fill(self, 0xC4); m32(kScript) = script;
    u32 textures[13]; for (u32& t : textures) t = counted(); textures[12] = 0;
    m16(self + 0x94) = static_cast<u16>(number(12)); m16(self + 0x38) = static_cast<u16>(number(12));
    for (u32 i = 0; i < 11; ++i) { someName(self + 0x3C + 8 * i); m32(self + 0x0C + 4 * i) = textures[number(13)]; }
    // what the script answers: mostly nothing; a text of length 0 may have its block all the same. Now and then the list has got shorter meanwhile
    const u32 answers = arena(8 * 11), shorter = chance(0.3f) ? number(11) : 99, calls = arena(4);
    for (u32 i = 0; i < 11; ++i) { if (chance(0.4f)) someName(answers + 8 * i); if (chance(0.1f)) { m32(answers + 8 * i) = 0; m32(answers + 8 * i + 4) = text("left"); } }
    callee(0xB1BC70, {"name from the script", "i x o8 i", 2, Gives::Nothing, [=](Cpu& c, Answer&) {
        const u32 i = (argument(c, 1) - self - 0x3C) / 8; m32(argument(c, 0)) = m32(answers + 8 * i); m32(argument(c, 0) + 4) = m32(answers + 8 * i + 4);
        if (i == shorter && m32(calls)++ == 0) m16(self + 0x94) = static_cast<u16>(shorter & 1 ? i : 0);
    }});
    const u32 loaded = arena(4 * 11); for (u32 i = 0; i < 11; ++i) m32(loaded + 4 * i) = chance(0.3f) ? m32(self + 0x0C + 4 * i) : textures[number(13)];
    const u32 turn = arena(4); m32(renderer) = arena(4 * 26); m32(kRenderer) = renderer;
    m32(m32(renderer) + 4 * 25) = madeUp({"renderer: load a texture", "i x p8 i", 2, Gives::Eax, [=](Cpu&, Answer& a) { a.eax = m32(loaded + 4 * m32(turn)++); if (a.eax) ++m32(a.eax + 4); }});
    both({0xB19000, "MaterialEffectBase_RefreshTextures", 0, Pops::All, Gives::Nothing}, self, 0, {});      // slot 6 of the class table; the device (render/card.cpp) drops eax
}

TWIN(sprayAboveHull) {
    runtime();
    const u32 self = arena(0x30), physics = arena(0x50), settings = arena(0x730), game = arena(0x19F0), frame = arena(48), effect = counted(), elsewhere = arena(4);
    m32(self + 0x2C) = physics; m32(kGame) = game; m32(game + 0x19EC) = arena(16);
    m32(settings + 0x72C) = chance(0.2f) ? 0 : counted();
    const u32 bits = chance(0.7f) ? 5 * number(0x33333334) : number(0xFFFFFFFF);
    callee(0xBD2FC0, {"random bits", "i x", 0, Gives::Eax, [=](Cpu&, Answer& a) { a.eax = bits; }});
    callee(0x424C40, {"settings", "x x", 0, Gives::Eax, [=](Cpu&, Answer& a) { a.eax = settings; }});
    const u32 box = arena(24); for (u32 i = 0; i < 6; ++i) mf(box + 4 * i) = real(-100, 100);
    callee(0xC31F90, {"box of the body", "i x o12 o12", 2, Gives::Nothing, [=](Cpu& c, Answer&) { memcpy(&m8(argument(c, 0)), &m8(box), 12); memcpy(&m8(argument(c, 1)), &m8(box + 12), 12); }});
    const float x = real(-20, 20), z = real(-100, 100); const u32 turn = arena(4);
    callee(0xBD2F10, {"randomBetween", "i x f f", 2, Gives::Float, [=](Cpu&, Answer& a) { a.st0 = m32(turn)++ == 0 ? x : z; }});
    for (u32 i = 0; i < 9; ++i) mf(frame + 4 * i) = real(-1, 1);
    mf(frame + 36) = real(-900, 900); mf(frame + 40) = real(-60, 60); mf(frame + 44) = real(-900, 900);
    if (chance(0.3f)) { mf(frame + 4) = mf(frame + 28) = 0; mf(frame + 40) = oneOf({0.0f, -0.0f, -1e-20f, 1e-20f}); }                 // at the water, and just beside it
    if (chance(0.04f)) m32(frame + 40) = 0x7FC00000;
    callee(0xC32000, {"frame of the body", "i x", 0, Gives::Eax, [=](Cpu&, Answer& a) { a.eax = frame; }});
    const u32 how = number(5);                                               // the exe takes the new effect from where eax points, and lets go of what its own place holds
    callee(0x868420, {"startAtMatrix", "o4 i i q64 i i", 4, Gives::Eax, [=](Cpu& c, Answer& a) {
        m32(c.ecx) = how == 0 || how == 2 ? 0 : effect; m32(elsewhere) = how == 1 ? 0 : effect; a.eax = how == 1 || how == 2 ? elsewhere : c.ecx;
    }});
    both({0x933BB0, "ShipSystems_SinkSprayEffect", 0, Pops::All, Gives::Nothing}, self, 0, {});             // its three callers (ships/motion.cpp, updates.cpp, 825F20) drop eax
}

TWIN(stopEffects) {
    static const char* const kSame = "the loop has just made the same test on the same words";
    for (u32 label : {0x818D44u, 0x818D49u, 0x818D78u, 0x818D7Du}) unreached(label, kSame);
    runtime();
    const u32 unit = arena(0x1124); fill(unit, 0x1124);
    constexpr u32 kPlace = 12;                                               // in an effect of this test: where it is held
    const auto put = [](u32 place) { const u32 e = chance(0.75f) ? counted() : 0; m32(place) = e; if (e) m32(e + kPlace) = place; };
    for (u32 at : {0x9E8u, 0x9ECu, 0x9F0u, 0x9F4u}) put(unit + at);
    for (u32 i = 0; i < 4; ++i) { put(unit + 0xA00 + 4 * i); put(unit + 0xB44 + 4 * i); put(unit + 0xBA4 + 4 * i); put(unit + 0xBB4 + 4 * i); }
    for (u32 i = 0; i < 5; ++i) put(unit + 0xB54 + 4 * i);
    const u32 funnels = arena(16); for (u32 i = 0; i < 4; ++i) put(funnels + 4 * i);
    m32(unit + 0xA14) = funnels; m32(unit + 0xA18) = number(5);
    const u32 list = arena(32), moved = arena(32), count = number(6); for (u32 i = 0; i < 8; ++i) { put(list + 4 * i); put(moved + 4 * i); }
    const bool hasList = chance(0.9f); m32(unit + 0x1118) = hasList ? list : 0; m32(unit + 0x111C) = hasList ? list + 4 * count : 0;
    if (hasList && chance(0.05f)) m32(unit + 0x111C) = list + 4 * count + 3;
    // the end of an effect may change where it was held: the exe looks there again
    const u32 how = number(8), other = counted(), stops = arena(4), when = number(12);
    callee(0x867B10, {"stopAllParts", "i x", 0, Gives::Nothing, [=](Cpu& c, Answer&) {
        const u32 place = m32(c.ecx + kPlace); const bool isListed = place >= list && place < list + 32;
        if (how == 0) { if (m32(stops)++ == when) m32(place) = 0; }
        else if (how == 1) { if (m32(stops)++ == when) { m32(place) = other; ++m32(other + 4); } }
        else if (how == 2 && isListed) m32(unit + 0x111C) = m32(unit + 0x1118);                              // the list has ended
        else if (how == 3 && isListed) { m32(unit + 0x1118) = moved; m32(unit + 0x111C) = moved + 4 * count; }     // it has moved
    }});
    both({0x818970, "ShipUnit_StopWreckEffects", 0, Pops::All, Gives::Nothing}, unit, 0, {});               // callers: 8250.. of unit_entity, 819880, 822560e_01: none takes eax
}

TWIN(particleModel) {
    runtime(); strings(!chance(0.1f));
    const u32 self = arena(0x2DC), kind = counted(0x90), kind2 = counted(0x90), service = arena(12), resources = arena(4), world = arena(4); fill(self, 0x2DC);
    m32(kShadows) = service; m32(kResources) = resources; m32(kParticleWorld) = world; m32(0xF8D2C8) = number(100);
    for (u32 k : {kind, kind2}) {
        fill(k + 8, 0x88); if (chance()) m8(k + 0x64) = 0;
        const u32 layers = number(9); for (u32 i = 0; i < 8; ++i) m32(k + 0x34 + 4 * i) = arena(4); m32(k + 0x54) = layers;
        m32(k + 0x58) = number(200); m32(k + 0x5C) = chance(0.05f) ? 0 : 1 + number(120);
    }
    const bool swaps = chance(0.25f), fewer = chance(0.2f);
    callee(0xB75030, {"generated model", "i x i", 1, Gives::Nothing, [](Cpu& c, Answer&) { m32(c.ecx) = 0x12345678; }});
    callee(0xAF40E0, {"prepare the kind", "i x", 0, Gives::Nothing, [=](Cpu&, Answer&) { if (swaps) m32(self + 0x18C) = kind2; }});   // the exe reads the kind from the model again
    callee(0x4134F0, {"copy a matrix", "i x p64", 1, Gives::Nothing, [](Cpu& c, Answer&) { memcpy(&m8(c.ecx), &m8(argument(c, 0)), 64); }});
    // ---- meshes, sections, materials
    const u32 turn = arena(4 * 8); const auto next = [=](u32 which) { return m32(turn + 4 * which)++; };
    const u32 meshes[2] = {chance(0.15f) ? 0 : arena(0xBC), chance(0.15f) ? 0 : arena(0xBC)}, sections[2] = {counted(0x60), counted(0x60)};
    const u32 rooms[2] = {chance(0.15f) ? 0 : arena(16), chance(0.15f) ? 0 : arena(16)}, materials[2] = {counted(), counted()}, streams[2] = {chance(0.15f) ? 0 : counted(), chance(0.15f) ? 0 : counted()};
    for (u32 s : sections) fill(s + 8, 0x58);
    callee(0xB73B60, {"room for a mesh", "i x", 0, Gives::Eax, [=](Cpu&, Answer& a) { a.eax = meshes[next(0) & 1]; }});
    callee(0xB73D70, {"construct a mesh", "i x", 0, Gives::Eax, [](Cpu& c, Answer& a) { a.eax = c.ecx + 0x10; }});
    callee(0xB75170, {"model: set a mesh", "i x i i f f", 4});
    const auto gives = [](u32 at) { return [at](Cpu&, Answer& a) { a.eax = at; }; };
    callee(0xAF10A0, {"shared indexes", "i x", 0, Gives::Eax, gives(arena(4))});
    callee(0xB73B70, {"mesh: set the indexes", "i x i", 1});
    callee(0x533FA0, {"new section", "x x", 0, Gives::Eax, [=](Cpu&, Answer& a) { a.eax = sections[next(1) & 1]; }});
    callee(0xB18780, {"room for a material", "i x", 0, Gives::Eax, [=](Cpu&, Answer& a) { a.eax = rooms[next(2) & 1]; }});
    callee(0xAF10F0, {"material by kind", "i x b b", 2, Gives::Eax, gives(arena(4))});
    callee(0xAF1120, {"second material", "i x", 0, Gives::Eax, gives(arena(4))});
    callee(0xB18B60, {"copy a material", "i x i", 1, Gives::Eax, [=](Cpu& c, Answer& a) { a.eax = c.ecx == rooms[0] ? materials[0] : materials[1]; }});
    callee(0xB0D140, {"map shadow", "i x", 0, Gives::Eax, gives(arena(4))}); callee(0xB0D130, {"ship shadow", "i x", 0, Gives::Eax, gives(arena(4))});
    callee(0xB189F0, {"material: set a texture", "i x i i", 2});
    callee(0xB864C0, {"section: set the material", "i x i", 1});
    callee(0xB18B40, {"material: matrix", "i x p8 i", 2}); callee(0xB18B20, {"material: number", "i x p8 i", 2}); callee(0xB18B00, {"material: two numbers", "i x p8 i", 2});
    const u32 renderer = arena(4), renderer2 = arena(4), slots = arena(4 * 24); m32(renderer) = m32(renderer2) = slots; m32(kRenderer) = renderer; const bool other = chance(0.2f); const u32 layout = arena(4);
    m32(slots + 4 * 23) = madeUp({"renderer: vertex stream", "i x i i i", 3, Gives::Eax, [=](Cpu&, Answer& a) { a.eax = streams[next(3) & 1]; }});
    callee(0xAF10B0, {"vertex layout", "i x", 0, Gives::Eax, [=](Cpu&, Answer& a) { a.eax = layout; if (other) m32(kRenderer) = renderer2; }});
    callee(0xB73BB0, {"mesh: set the corners", "i x i i", 2}); callee(0xB865A0, {"section: layout", "i x i", 1}); callee(0xB73C60, {"mesh: add a section", "i x i", 1});
    // ---- layers and emitters
    const u32 memory = arena(0x28 * 8), holes = number(256) & number(256), pool = chance(0.15f) ? 0 : arena(0x18), blocks = arena(4 * 64);
    callee(0xBF681B, {"new", "x x i", 1, Gives::Eax, [=](Cpu& c, Answer& a) { const u32 i = next(4); a.eax = argument(c, 0) == 0x18 ? pool : holes >> (i & 7) & 1 ? 0 : memory + 0x28 * (i & 7); }, Pops::None});
    callee(0xAFF5F0, {"construct a layer", "i x i i", 2, Gives::Eax, [=](Cpu& c, Answer& a) {
        a.eax = c.ecx + 4; const u32 now = m32(self + 0x18C); if (fewer && m32(now + 0x54) > 3) --m32(now + 0x54);
    }});
    const bool noRoom = chance(0.5f);                                        // only for one layer: the exe tests the place for null, and then counts on
    callee(0xAF6120, {"layers: more room", "i x i", 1, Gives::Nothing, [=](Cpu& c, Answer&) {
        if (noRoom && m32(m32(self + 0x18C) + 0x54) == 1) return;
        const u32 block = blocks + 64 * next(5), old = m32(c.ecx); if (old) memcpy(&m8(block), &m8(old), 4 * m32(c.ecx + 4)); m32(c.ecx) = block; m32(c.ecx + 8) = argument(c, 0);
    }});
    callee(0xAFD2E0, {"construct the emitters", "i x i i", 2, Gives::Eax, [](Cpu& c, Answer& a) { a.eax = c.ecx + 4; }});
    const float value = chance(0.2f) ? oneOf({0.0f, 0.99999994f, 1.0f, 9999.999f, 10000.0f}) : real(0, 10000);
    callee(0xBD2F10, {"randomBetween", "i x f f", 2, Gives::Float, [=](Cpu&, Answer& a) { a.st0 = value; }});
    // ---- the nodes below it
    u32 child = 0; for (u32 n = number(4); n; --n) { const u32 at = arena(0x40); m32(at + 0x3C) = child; child = at; } m32(self + 0x34) = child;
    const bool cuts = chance(0.2f);
    callee(0x7099C0, {"node: set the views", "i x i", 1, Gives::Nothing, [=](Cpu& c, Answer&) { if (cuts) m32(c.ecx + 0x3C) = 0; }});
    callee(0xAF0950, {"register the model", "i x i", 1});
    both({0xAF74A0, "NativeParticleModel_Construct", 1, Pops::All, Gives::Eax}, self, 0, {kind});
}
