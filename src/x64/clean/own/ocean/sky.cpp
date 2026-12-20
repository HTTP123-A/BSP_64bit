// sky.cpp - colours of the sky, objects of the weather, and the pictures of moving light and surf that the game paints itself.
#include "ocean_types.h"
#include "own/effects/cloud_puffs.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::ocean {
namespace {
// ---- painted textures: light on the sea floor, surf. The factory of each is known by name
struct Factory { u32 table; };
template <u32 TABLE> void registerFactory(Factory* self, const String* name) {
    self->table = TABLE;
    callVirtual(call<const void*>(::game::exe::fn::ocean::factoryRegistry, 0), 1, {name, self});
}
struct Factories { Ref<Factory> caustics, surf[3]; };
template <u32 TABLE, u32 OWN_TABLE> Ref<Factory> makeFactory(std::string_view name) {
    const OwnedString key(name);
    auto* factory = static_cast<Factory*>(allocate(sizeof(Factory)));
    registerFactory<TABLE>(factory, &key);
    factory->table = OWN_TABLE;
    return {addressOf(factory)};
}
Factories* constructFactories(Factories* self) {
    constexpr std::string_view kNames[3] = {"ShoreWaveTextureSource0", "ShoreWaveTextureSource1", "ShoreWaveTextureSource2"};
    self->caustics = makeFactory<::game::exe::vtable::OceanCaustics, ::game::exe::vtable::OwnCaustics>("CausticsTextureSource");
    for (int i = 0; i < 3; ++i) self->surf[i] = makeFactory<::game::exe::vtable::OceanSurf, ::game::exe::vtable::OwnSurf>(kNames[i]);
    return self;
}
void createFactories() {
    global<u32>(::game::exe::var::ocean::factories) = addressOf(constructFactories(static_cast<Factories*>(allocate(sizeof(Factories)))));
}
void* createSurfSource() {
    constexpr u32 kSourceSize = 0x34;
    auto* source = static_cast<u32*>(allocate(kSourceSize));
    call(::game::exe::fn::ocean::startSource, source);
    *source = ::game::exe::vtable::OceanSource;
    return source;
}
bool isTextureSource(u32 type) {
    for (u32 at = ::game::exe::var::ocean::firstType; at != ::game::exe::var::ocean::endType; at += 4) if (global<u32>(at) == type) return true;
    return false;
}
void ignoreConstants(u32, u32, u32, u32, u32) {}

// ---- the sky: a strip of colours, sampled between its points
Vec4* mix(Vec4* out, const Vec4* from, const Vec4* to, const float* part) {
    const auto between = [t = *part](float a, float b) { return a + (b - a) * t; };
    *out = {between(from->x, to->x), between(from->y, to->y), between(from->z, to->z), between(from->w, to->w)};
    return out;
}
struct Colour { u8 blue, green, red, alpha; };
Vec4* sampleStrip(Vec4* out, const Array<Colour>* strip, float at, bool isRing) {
    const s32 count = strip->count;
    const float place = static_cast<float>(static_cast<double>(count) * at - 0.5);
    const s32 first = static_cast<s32>(place);
    const s32 next = static_cast<s32>(static_cast<u32>(first) + 1);
    const s32 second = isRing ? next % count : next < 0 ? 0 : std::min(next, static_cast<s32>(static_cast<u32>(count) - 1));
    const auto colourAt = [&](s32 i) {
        const Colour c = *strip->place(i);
        return Vec4{static_cast<float>(c.red) / 255, static_cast<float>(c.green) / 255, static_cast<float>(c.blue) / 255, static_cast<float>(c.alpha) / 255};
    };
    const Vec4 a = colourAt(first), b = colourAt(second);
    const float part = static_cast<float>(static_cast<double>(place) - first);
    mix(out, &a, &b, &part);
    return out;
}
void destroyStrip(Array<Colour>* self) {
    self->count = 0;
    release(self->items.get());
}

// ---- weather
struct WeatherObject : CountedObject { u32 unknown8; Vec3 unknownC; float unknown18, unknown1C; };
static_assert(sizeof(WeatherObject) == 0x20);
WeatherObject* constructWeatherBase(WeatherObject* self) {
    self->users = 1;
    self->table = ::game::exe::vtable::RefCountedBase;
    return self;
}
WeatherObject* constructWeather(WeatherObject* self, u32 unknown8, const Vec3* unknownC, float unknown18, float unknown1C) {
    *self = {{::game::exe::vtable::Puff, 1}, unknown8, *unknownC, unknown18, unknown1C};
    return self;
}
WeatherObject* createWeather(void*, u32 unknown8, const Vec3* unknownC, float unknown18, float unknown1C) {
    constexpr u32 kRoom = 0x38;
    return constructWeather(static_cast<WeatherObject*>(allocate(kRoom)), unknown8, unknownC, unknown18, unknown1C);
}
// the puffs of a kind of cloud are the "layers" the exe draws: its list lies in the kind's owner (effects/cloud_puffs.h)
void drawLayers(::effects::CloudKind* self, u32 buffer) { ::effects::puffsOf(self).writeQuads(buffer); }
u32 layerNumber(::effects::CloudKind* self, s32 i) {
    u32 number = 0;
    ::effects::puffsOf(self).numberAt(i, number);                          // a place outside the list (the exe reads a wild word there): 0
    return number;
}

x32::Rep rows[] = {
    {0xBBC5F0, "ocean_sky", "registerCaustics", GAME_MEMBER(registerFactory<::game::exe::vtable::OceanCaustics>)},
    {0xBBC740, "ocean_sky", "registerSurf", GAME_MEMBER(registerFactory<::game::exe::vtable::OceanSurf>)},
    {0xBBC900, "ocean_sky", "constructFactories", GAME_MEMBER(constructFactories)},
    {0xBBCB40, "ocean_sky", "createFactories", GAME_STDCALL(createFactories)},
    {0xBBC810, "ocean_sky", "createSurfSource", GAME_STDCALL(createSurfSource)},
    {0xBBC690, "ocean_sky", "isTextureSource", GAME_STDCALL(isTextureSource)},
    {0xBBCBD0, "ocean_sky", "ignoreConstants", GAME_STDCALL(ignoreConstants)},
    {0xBBF280, "ocean_sky", "mix", GAME_REGISTERS(mix)},
    {0xBBF440, "ocean_sky", "sampleStrip", GAME_REGISTERS(sampleStrip)},
    {0xBBF690, "ocean_sky", "destroyStrip", GAME_MEMBER(destroyStrip)},
    {0xBC7B60, "ocean_sky", "constructWeatherBase", GAME_MEMBER(constructWeatherBase)},
    {0xBC6430, "ocean_sky", "constructWeather", GAME_MEMBER(constructWeather)},
    {0xBC03C0, "ocean_sky", "createWeather", GAME_MEMBER(createWeather)},
    {0xBC33B0, "ocean_sky", "drawLayers", GAME_MEMBER(drawLayers)},
    {0xBC3410, "ocean_sky", "layerNumber", GAME_MEMBER(layerNumber)},
};
extern "C" const x32::Fn k3a_00BBCB40 = GAME_STDCALL(createFactories); extern "C" void k3_00BBCB40(x32::Cpu& c) { k3a_00BBCB40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BBF440 = GAME_REGISTERS(sampleStrip); extern "C" void k3_00BBF440(x32::Cpu& c) { k3a_00BBF440(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BC33B0 = GAME_MEMBER(drawLayers); extern "C" void k3_00BC33B0(x32::Cpu& c) { k3a_00BC33B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BC3410 = GAME_MEMBER(layerNumber); extern "C" void k3_00BC3410(x32::Cpu& c) { k3a_00BC3410(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BBF280 = GAME_REGISTERS(mix); extern "C" void k3_00BBF280(x32::Cpu& c) { k3a_00BBF280(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}  // namespace game::ocean
