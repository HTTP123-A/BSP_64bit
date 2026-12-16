// environment.cpp - the sea of a mission: the waves, light beams, dust and the fog under water, made from the settings of the scene file.
#include "ocean_types.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::ocean {
namespace {
constexpr u32 kTable = 0xD04390;
struct Fog : CountedObject {};
struct FogLook { Vec4 colour; Vec4 directional[4]; };
struct Environment : CountedObject {
    float fog68, fog6C, fog70, fog78, fog74, fog7C, fog88, fog90, fog8C, fog80, fog84;
    FogLook look; Vec4 underWater;
    u8 a[0xA8 - 0x94]; Ref<WaveField> field; Ref<Beams> beams; Ref<Dust> dust; Counted<Fog> fog;
};
AT(Environment, look, 0x34); AT(Environment, underWater, 0x84); AT(Environment, field, 0xA8); AT(Environment, fog, 0xB4);
struct SeaSettings {
    float foamA, foamC, foamB; u8 hasFoam, a[3];
    float foamD, foamSizeX, foamSizeZ; String foamTexture, secondFoamTexture;
    float patchUnknown, patchSize, patchSpeed, layer[3];
    u8 b[8]; float windAngle, windSpeed, waveAmplitude, smallHeight, heightScale;             // angle in half turns
    u8 c[0x80 - 0x60]; FogLook fog;
    float fog68, fog6C, fog70, fog78, fog74, fog7C;
    u8 d[4]; float aboveDetail, underDetail;
    u8 e[0x104 - 0xF4]; float fog80, fog84, fog88, fog8C, fog90;
    Vec4 underWaterFog;
    u8 f[0x144 - 0x128]; Vec4 sky, localReflection, reflection, refraction, underWaterTint;
    Vec3 underWaterGlow; Vec4 spray;
    float unknown40, look0A, look0B, look1A, look1B, look0C, look0D; Vec3 sprayLook;
    float look2[3]; Vec4 refractionShine; float underWaterIndex;
    u8 g[0x210 - 0x1F8]; String skyTexture;
    u8 h[0x22C - 0x218]; float unknown34, unknown38;
    u8 i[0x260 - 0x234]; Vec4 layerSize, layerSpeed; String smallWaves;
};
AT(SeaSettings, foamTexture, 0x1C); AT(SeaSettings, patchUnknown, 0x2C); AT(SeaSettings, windAngle, 0x4C); AT(SeaSettings, fog, 0x80); AT(SeaSettings, fog68, 0xD0); AT(SeaSettings, aboveDetail, 0xEC);
AT(SeaSettings, fog80, 0x104); AT(SeaSettings, underWaterFog, 0x118); AT(SeaSettings, sky, 0x144); AT(SeaSettings, spray, 0x1A0); AT(SeaSettings, sprayLook, 0x1CC); AT(SeaSettings, underWaterIndex, 0x1F4);
AT(SeaSettings, unknown34, 0x22C); AT(SeaSettings, layerSize, 0x260); AT(SeaSettings, smallWaves, 0x280);

namespace set {                                                           // the setters of the game for the field and the fog
constexpr u32 kAmplitude = 0xB96C50, kWind = 0xB9A450, kFoam = 0xB9E8B0, kPatch = 0xB9A4C0, kLayers = 0xB9A3F0, kSmallWaves = 0xB9DE30, kSky = 0xB9DB50, kUnderWaterFog = 0xB9DBB0;
constexpr u32 kLook3 = 0xB9A0D0, kLook0 = 0xB9A030, kLook1 = 0xB9A130, kLook2 = 0xB9A080;
constexpr u32 kFogColour = 0xB84C40, kFogDirection = 0xB84FA0;
constexpr u32 kFog74 = 0xB84D30, kFog78 = 0xB84D40, kFog68 = 0xB84D00, kFog6C = 0xB84D10, kFog70 = 0xB84D20, kFog7C = 0xB84D50, kFog80 = 0xB84D60, kFog84 = 0xB84D80, kFog88 = 0xB84DC0, kFog8C = 0xB84DE0, kFog90 = 0xB84E00;
constexpr u32 kShadowLook = 0xE1891C;
}  // namespace set

void applyWaves(WaveField* field, const SeaSettings& s) {
    call(set::kAmplitude, field->spectrum, {s.waveAmplitude, s.smallHeight});
    call(set::kWind, field, {s.windAngle * 3.14159274f, s.windSpeed});
    field->heightScale = s.heightScale;
    call(set::kFoam, field, {static_cast<u32>(s.hasFoam), s.foamB, s.foamA, s.foamC, s.foamD, s.foamSizeX, s.foamSizeZ, &s.foamTexture, &s.secondFoamTexture});
    call(set::kPatch, field, {s.patchUnknown, s.patchSize, s.patchSpeed});
    call(set::kLayers, field, {&s.layerSize, &s.layerSpeed});
    call(set::kSmallWaves, field, {&s.smallWaves});
}
void applyFog(Environment* self, const SeaSettings& s) {
    self->look = s.fog;
    self->underWater = s.underWaterFog;
    self->fog68 = s.fog68; self->fog6C = s.fog6C; self->fog70 = s.fog70; self->fog78 = s.fog78; self->fog74 = s.fog74; self->fog7C = s.fog7C;
    self->fog80 = s.fog80; self->fog84 = s.fog84; self->fog88 = s.fog88; self->fog8C = s.fog8C; self->fog90 = s.fog90;
    Fog* fog = self->fog.get();
    call(set::kFogColour, fog, {&self->look.colour});
    for (int i = 0; i < 4; ++i) call(set::kFogDirection, fog, {&self->look.directional[i], i});
    const std::pair<u32, float> numbers[] = {
        {set::kFog74, s.fog74}, {set::kFog78, s.fog78}, {set::kFog68, s.fog68}, {set::kFog6C, s.fog6C}, {set::kFog70, s.fog70}, {set::kFog7C, s.fog7C},
        {set::kFog80, s.fog80}, {set::kFog84, s.fog84}, {set::kFog88, s.fog88}, {set::kFog8C, s.fog8C}, {set::kFog90, s.fog90}};
    for (const auto& [setter, value] : numbers) call(setter, fog, {value});
}
void applyColours(Environment* self, WaveField* field, const SeaSettings& s) {
    call(set::kLook3, field, {s.layer[0], s.layer[1], s.layer[2]});
    field->skyReflection = s.sky;
    field->localReflectionTint = s.localReflection;
    field->sprayTint = s.spray;
    field->reflectionTint = s.reflection;
    field->refractionTint = s.refraction;
    field->underWaterTint = s.underWaterTint;
    field->underWaterGlow = s.underWaterGlow;
    call(set::kLook0, field, {s.look0A, s.look0B, s.look0C, s.look0D});
    call(set::kLook1, field, {s.look1A, s.look1B});
    field->spray = {s.sprayLook.x, s.sprayLook.y, s.sprayLook.z, 1};
    call(set::kLook2, field, {s.look2[0], s.look2[1], s.look2[2]});
    const Vec4& under = self->underWater;
    call(set::kUnderWaterFog, field, {self->fog, under.x, under.y, under.z, under.w});
    field->refractionShine = s.refractionShine;
    field->underWaterIndex = s.underWaterIndex;
    call(set::kSky, field, {&s.skyTexture});
    const Vec3& shadow = global<Vec3>(set::kShadowLook);
    field->shadowLook = {shadow.x, shadow.y, shadow.z, 1};
    field->unknown34 = s.unknown34;
    field->unknown38 = s.unknown38;
    field->unknown40 = s.unknown40;
    field->reflectionCamera->detail = s.aboveDetail;
    field->refractionCamera->detail = s.underDetail;
}
void applySettings(Environment* self, const SeaSettings* settings) {
    applyWaves(self->field.get(), *settings);
    applyFog(self, *settings);
    applyColours(self, self->field.get(), *settings);
}

// ---- life
Environment* construct(Environment* self, Scene* scene, u32 isSimple) {
    constexpr u32 kCreateField = 0xBA6FB0, kStartSpectrum = 0xB97100, kSetSpectrum = 0xB9DD90, kStartFog = 0xB84E50, kFogSize = 0x94;
    self->table = kTable;
    self->users = 1;
    self->beams.address = self->dust.address = 0;
    global<s32>(calls::kQuality) = 0;
    setRef(self->field, callRegisters<WaveField*>(kCreateField, scene, isSimple));
    auto* spectrum = call<Spectrum*>(kStartSpectrum, allocate(sizeof(Spectrum)));
    call(kSetSpectrum, self->field, {spectrum});
    self->fog.address = call(kStartFog, allocate(kFogSize));
    letGo(spectrum);
    return self;
}
template <class T> void end(Ref<T>& object) {                             // each has one owner only
    if (!object) return;
    callVirtual(object.get(), 1, {1});
    object.address = 0;
}
void destruct(Environment* self) {
    constexpr int kDelete = 1;
    self->table = kTable;
    self->fog.set(nullptr);
    if (self->field) callVirtual(&self->field->watched, kDelete, {1});
    self->field.address = 0;
    end(self->beams);
    end(self->dust);
    call(calls::kEndCounted, self);
}
void initializeDust(Environment* self, const Scene* scene, const LayerSettings* settings) {
    constexpr u32 kStart = 0xBA43B0, kAssign = 0x78D940, kInitialize = 0xBA44F0;
    end(self->dust);
    Counted<Handle> handle{};
    if (scene) handle.address = scene->handle.address;
    auto* dust = static_cast<Dust*>(allocate(sizeof(Dust)));
    call(kStart, dust, {&handle});
    setRef(self->dust, dust);
    if (settings) call(kAssign, dust, {settings});
    call(kInitialize, dust);
}
void initializeBeams(Environment* self, const Scene* scene, const LayerSettings* settings) {
    constexpr u32 kStartBeams = 0xBA3A60, kAssign = 0x78D9F0, kInitialize = 0xBA3BD0;
    end(self->beams);
    Counted<Handle> sceneHandle{}, fieldHandle{};
    if (scene) sceneHandle.address = scene->handle.address;
    if (self->field) fieldHandle.address = self->field->watched.handle.address;
    auto* beams = static_cast<Beams*>(allocate(sizeof(Beams)));
    call(kStartBeams, beams, {&sceneHandle, &fieldHandle});
    setRef(self->beams, beams);
    if (settings) call(kAssign, beams, {settings});
    call(kInitialize, beams);
}

x32::Rep rows[] = {
    {0x78C9B0, "ocean_environment", "applySettings", GAME_MEMBER(applySettings)},
    {0x78DAA0, "ocean_environment", "construct", GAME_MEMBER(construct)},
    {0x78D5D0, "ocean_environment", "destruct", GAME_MEMBER(destruct)},
    {0x78DBA0, "ocean_environment", "initializeDust", GAME_MEMBER(initializeDust)},
    {0x78DCF0, "ocean_environment", "initializeBeams", GAME_MEMBER(initializeBeams)},
};
extern "C" const x32::Fn k3a_0078C9B0 = GAME_MEMBER(applySettings); extern "C" void k3_0078C9B0(x32::Cpu& c) { k3a_0078C9B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0078DAA0 = GAME_MEMBER(construct); extern "C" void k3_0078DAA0(x32::Cpu& c) { k3a_0078DAA0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}  // namespace game::ocean
