// field_settings.cpp - what a mission says about its sea: colours, foam, wind, pictures of the small waves, fog under water.
#include "../shared/owners.h"
#include "ocean_types.h"
#include "../exe/addresses.h"

namespace game::ocean {
namespace {
template <auto FIELD> void set(WaveField* self, const Vec4* value) { self->*FIELD = *value; }
void setUnderWaterGlow(WaveField* self, const Vec3* colour) { self->underWaterGlow = *colour; }
void setUnderWaterIndex(WaveField* self, float index) { self->underWaterIndex = index; }

void setLayers(WaveField* self, const Vec4* size, const Vec4* speed) {
    self->layerScale = {1 / size->x, 1 / size->y, 1 / size->z, size->w};
    self->layerSpeed = *speed;
}
void setWind(WaveField* self, float angle, float speed) {
    call(::game::exe::fn::ocean::spectrumWind, self->spectrum, {angle, speed});
    self->windAngle = angle;
    self->wind = {std::cos(angle), std::sin(angle)};
}
void setPatch(WaveField* self, float unknown, float size, float speed) {
    self->unknown18 = unknown;
    self->size = self->patchSize = size;
    self->speed = speed;
    self->inversePatchSize = 1 / size;
}
void setSpectrum(WaveField* self, Spectrum* spectrum) {
    self->spectrum.set(spectrum);
    if (spectrum) setRef(spectrum->field, self);
}

// ---- pictures
Texture* load(const String& name) { return owners::renderer<Ref<Renderer>>().get()->loadTexture(name); }
enum WaterSlot { kSkySlot = 2, kSmallWavesSlot = 5 };
template <WaterSlot SLOT> void setWaterTexture(WaveField* self, const String* name) {
    Texture* texture = load(*name);
    setTexture(self->aboveMaterial.get(), SLOT, texture);
    setTexture(self->underMaterial.get(), SLOT, texture);
    letGo(texture);
}
void setFoam(WaveField* self, bool hasFoam, float b, float a, float c, float d, float sizeX, float sizeZ, const String* texture, const String* second) {
    self->hasFoam = hasFoam;
    FoamLook& look = self->foam;
    look.unknown88 = a;
    look.unknown8C = b;
    look.unknown90 = c;
    look.unknown94 = d;
    look.sizeX = sizeX;
    look.sizeZ = sizeZ;
    look.texture.assign(texture->view());
    look.secondTexture.assign(second->view());
    Model* model = self->foamModel.get();
    if (!model) return;
    setScene(model, hasFoam ? self->scene.get() : nullptr);
    if (!hasFoam) setParent(model, nullptr);
    for (int slot = 0; slot < 2; ++slot) {
        Texture* picture = load(slot == 0 ? look.texture : look.secondTexture);
        setTexture(sectionOf(model)->material.get(), slot, picture);
        letGo(picture);
    }
}
void setUnderWaterFog(WaveField* self, CountedObject* fog, float red, float green, float blue, float alpha) {
    self->underWaterFog.set(fog);
    self->fogColour = {red, green, blue, alpha};
}

// ---- the pictures of what is above and below the water: as large as the window wants, with one common depth
Size* reflectionSize(Size* size) {
    *size = {512, 512};
    return size;
}
void createPictures(WaveField* self, Format format, const Size* size) {
    clearAll(self->reflection, self->refraction);
    self->depth.set(nullptr);
    const Format depth = format == kColour5 ? kDepth16 : kDepth24;        // both 16 or both 32 bits
    adopt(self->reflection, owners::renderer<Ref<Renderer>>().get()->texture(*size, 1, format, kTarget));
    const auto screenNow = [] {                                           // 0xB9DC20 asks the screen once for the width, once for the height
        const u32 width = owners::renderer<Ref<Renderer>>().get()->screen().width;
        return Size{width, owners::renderer<Ref<Renderer>>().get()->screen().height};
    };
    adopt(self->refraction, owners::renderer<Ref<Renderer>>().get()->texture(screenNow(), 1, kHalf4, kTarget));
    adopt(self->depth, owners::renderer<Ref<Renderer>>().get()->depth(screenNow(), depth));
}

x32::Rep rows[] = {
    {0xB99E60, "ocean_settings", "reflectionTint", GAME_MEMBER(set<&WaveField::reflectionTint>)},
    {0xB99E90, "ocean_settings", "skyReflection", GAME_MEMBER(set<&WaveField::skyReflection>)},
    {0xB99EC0, "ocean_settings", "localReflectionTint", GAME_MEMBER(set<&WaveField::localReflectionTint>)},
    {0xB99F00, "ocean_settings", "sprayTint", GAME_MEMBER(set<&WaveField::sprayTint>)},
    {0xB99F60, "ocean_settings", "refractionTint", GAME_MEMBER(set<&WaveField::refractionTint>)},
    {0xB99F90, "ocean_settings", "underWaterTint", GAME_MEMBER(set<&WaveField::underWaterTint>)},
    {0xB9A180, "ocean_settings", "refractionShine", GAME_MEMBER(set<&WaveField::refractionShine>)},
    {0xB99FC0, "ocean_settings", "setUnderWaterGlow", GAME_MEMBER(setUnderWaterGlow)},
    {0xB9A2C0, "ocean_settings", "setUnderWaterIndex", GAME_MEMBER(setUnderWaterIndex)},
    {0xB9A3F0, "ocean_settings", "setLayers", GAME_MEMBER(setLayers)},
    {0xB9A450, "ocean_settings", "setWind", GAME_MEMBER(setWind)},
    {0xB9A4C0, "ocean_settings", "setPatch", GAME_MEMBER(setPatch)},
    {0xB9DD90, "ocean_settings", "setSpectrum", GAME_MEMBER(setSpectrum)},
    {0xB9DB50, "ocean_settings", "setSky", GAME_MEMBER(setWaterTexture<kSkySlot>)},
    {0xB9DE30, "ocean_settings", "setSmallWaves", GAME_MEMBER(setWaterTexture<kSmallWavesSlot>)},
    {0xB9E8B0, "ocean_settings", "setFoam", GAME_MEMBER(setFoam)},
    {0xB9DBB0, "ocean_settings", "setUnderWaterFog", GAME_MEMBER(setUnderWaterFog)},
    {0xB9A3B0, "ocean_settings", "reflectionSize", GAME_STDCALL(reflectionSize)},
    {0xB9DC20, "ocean_settings", "createPictures", GAME_MEMBER(createPictures)},
};
const bool installed = install(rows);
}  // namespace
}  // namespace game::ocean
