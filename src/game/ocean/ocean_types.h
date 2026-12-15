// ocean_types.h - the sea: wave spectrum, the field of waves with its pictures, height generator, light beams and floating dust under water.
#pragma once
#include "../render/render_calls.h"

namespace game::ocean {
using namespace render;

// ---- the waves as 64 x 64 frequencies; what they make at a moment repeats every `size` metres
constexpr int kGrid = 64, kCells = kGrid * kGrid, kEdge = kGrid + 1;
struct Complex { float real, imaginary; };
struct WaveField;
struct Spectrum : CountedObject {
    Ref<WaveField> field;
    Vector<Complex> initial, height, shift, slope;                        // initial is 65 x 65: its mirror image is read, too
    Vector<float> frequency, choppiness;
    float windCosine, windSine, windSpeed, longest, shortest;             // waves longer or shorter than these are left out smoothly
    float amplitude, alignment;                                           // alignment: how strictly the waves follow the wind
    float smallHeight, unknown8C;
};
AT(Spectrum, initial, 0x0C); AT(Spectrum, choppiness, 0x5C); AT(Spectrum, windCosine, 0x6C); AT(Spectrum, amplitude, 0x80);
static_assert(sizeof(Spectrum) == 0x90);

struct Cell { float shiftX, depth, shiftZ, normal[3]; };
struct Level { s32 width, height; Ref<Cell> cells; };
struct Ring {                                                             // a wave that runs away from a splash
    Vec3 place;
    float radius, strength, speed, bornAt, life, left;
};
static_assert(sizeof(Ring) == 0x24);
struct Coverage {                                                         // a coast where the waves are damped: grey picture over a rectangle
    Ref<Node> owner;
    Array<u8> mask;
    Vec2 low, high, inverseSize;
    float width, height;
};
static_assert(sizeof(Coverage) == 0x30);
struct Floating { Ref<Node> owner, node; };                               // node follows owner
struct FoamLook { float unknown88, unknown8C, unknown90, unknown94, sizeX, sizeZ; String texture, secondTexture; };
struct HeightGenerator;

struct WaveField {
    u32 table;
    Watched watched;
    u8 hasSmallFloats, a[3]; Counted<Scene> scene;
    float unknown18, size, speed;
    float sampleScale;                                                    // of the heights asked for by ships and planes: one frame late on purpose, like the picture
    Vec3 waveScale;
    float unknown34, unknown38, lightning, unknown40;
    Vec4 layerScale, layerSpeed;                                          // of the two small wave pictures; scale as 1 / metres
    Vec2 wind;
    Vec2 scroll[3];
    u8 hasFoam, b[3];
    FoamLook foam;
    float patchSize, inversePatchSize, heightScale;
    Counted<Spectrum> spectrum;
    Counted<Scene> refractionScene;
    u8 c[4]; Ref<Camera> reflectionCamera;
    u8 isUnderWater, d[3];
    Ref<Camera> refractionCamera;
    u8 e[0xE4 - 0xD4]; Counted<Texture> reflection, refraction;
    u8 f[4]; Counted<CountedObject> unknownF0;
    u8 g[4], reflectsAll, isSimple, h[2];
    Size gridSize;
    float highestWave; Vec3 largest;
    u8 i[0x11C - 0x114]; Ref<Model> grid, foamModel;
    Counted<VertexStream> gridPoints;
    Counted<VertexLayout> gridLayout;
    Counted<Material> aboveMaterial, underMaterial;
    Vec4 corners[4];
    Matrix clipToWorld, unknown1B4, projector, lastProjector;
    Counted<Texture> heights, lastHeights;
    Array<u32> unknown27C;
    Counted<Surface> depth;
    Vec4 reflectionPlane;
    u8 j[0x2AC - 0x29C]; Counted<CountedObject> underWaterFog;
    Array<Level> levels;
    Counted<HeightGenerator> generator;
    Vec4 pixelSteps[9];
    Vec4 skyReflection;
    Vec3 underWaterGlow;
    Vec4 localReflectionTint, reflectionTint, refractionTint, underWaterTint, fogColour;
    u8 k[0x3DC - 0x3BC]; Vec4 sprayTint;
    u8 l[0x3FC - 0x3EC]; Vec4 refractionShine;
    float unknown40C, unknown410, underWaterIndex;
    u8 m[0x498 - 0x418]; Counted<Texture> shadow;
    Ref<Camera> shadowCamera;
    Ref<Model> heightModel;
    u8 n[0x4E4 - 0x4A4]; Counted<Scene> reflectionScene;
    Counted<CountedObject> unknown4E8; u8 o[4]; Counted<CountedObject> unknown4F0; u8 p[4];
    Array<Ref<Ring>> rings;
    Ref<Model> ringModel;
    u8 q[0x50C - 0x508]; Matrix refractionToPicture, reflectionToPicture;
    Vec4 look;
    float windAngle;
    Vec4 foamData, foamData1, spray;
    u8 r[0x5F4 - 0x5D0]; Array<Ref<Node>> terrains;
    Ref<Node> unknown600;
    Counted<FrameTargets> reflectionTargets, refractionTargets, shadowTargets;
    Counted<CountedObject> unknown610;
    Array<Floating> floating;
    Array<Coverage> coverage;
    Vec4 farCorners[4];
    Vec4 shadowLook;
    Matrix view;
};
AT(WaveField, size, 0x1C); AT(WaveField, lightning, 0x3C); AT(WaveField, layerScale, 0x44); AT(WaveField, scroll, 0x6C); AT(WaveField, foam, 0x88); AT(WaveField, spectrum, 0xBC);
AT(WaveField, isUnderWater, 0xCC); AT(WaveField, reflection, 0xE4); AT(WaveField, isSimple, 0xF9); AT(WaveField, gridSize, 0xFC); AT(WaveField, grid, 0x11C); AT(WaveField, corners, 0x134);
AT(WaveField, projector, 0x1F4); AT(WaveField, heights, 0x274); AT(WaveField, depth, 0x288); AT(WaveField, underWaterFog, 0x2AC); AT(WaveField, generator, 0x2BC); AT(WaveField, skyReflection, 0x350);
AT(WaveField, localReflectionTint, 0x36C); AT(WaveField, sprayTint, 0x3DC); AT(WaveField, refractionShine, 0x3FC); AT(WaveField, shadow, 0x498); AT(WaveField, reflectionScene, 0x4E4);
AT(WaveField, rings, 0x4F8); AT(WaveField, refractionToPicture, 0x50C); AT(WaveField, look, 0x58C); AT(WaveField, foamData, 0x5A0); AT(WaveField, spray, 0x5C0); AT(WaveField, terrains, 0x5F4);
AT(WaveField, reflectionTargets, 0x604); AT(WaveField, floating, 0x614); AT(WaveField, coverage, 0x620); AT(WaveField, farCorners, 0x62C); AT(WaveField, shadowLook, 0x66C);
static_assert(sizeof(WaveField) == 0x6BC);

// ---- draws the heights and slopes around the camera into textures
struct PictureSize { float unknown[4]; };
struct HeightGenerator : CountedObject {
    Counted<Scene> wavesScene; Ref<Camera> wavesCamera; Counted<Texture> waves; Counted<Surface> wavesSurface; Counted<FrameTargets> wavesTargets;
    Counted<Scene> blurScene; Ref<Node> unknown20; Ref<Camera> blurCamera; Counted<Material> blurMaterial; Counted<FrameTargets> blurTargets;
    Counted<Scene> heightScene; Ref<Camera> heightCamera; Ref<Node> unknown38; Counted<Material> heightMaterial; Counted<FrameTargets> heightTargets;
    Counted<Texture> vertexHeights; Counted<Surface> vertexSurface; Counted<Scene> vertexScene; Ref<Node> unknown50; Ref<Camera> vertexCamera; Counted<Material> vertexMaterial; Counted<FrameTargets> vertexTargets;
    Counted<Texture> copy; Counted<Surface> copySurface;
    Counted<Texture> targets[2]; Counted<Surface> targetSurfaces[2]; Counted<VertexStream> streams[2];
    u32 filled, shown;                                                    // numbers of the two streams
    Ref<WaveField> field;
    Vec4 look;
    float fineness, weights[6], unknownB8, unknownBC;
    Vec4 corners[4];
    Vec3 waveScale; Vec3 eye;
};
AT(HeightGenerator, blurScene, 0x1C); AT(HeightGenerator, heightScene, 0x30); AT(HeightGenerator, vertexHeights, 0x44); AT(HeightGenerator, vertexTargets, 0x5C); AT(HeightGenerator, targets, 0x68);
AT(HeightGenerator, streams, 0x78); AT(HeightGenerator, field, 0x88); AT(HeightGenerator, weights, 0xA0); AT(HeightGenerator, corners, 0xC0); AT(HeightGenerator, waveScale, 0x100);
static_assert(sizeof(HeightGenerator) == 0x118);

// ---- under water: shafts of light from the surface, and dust
struct LayerSettings { u32 count; float speed; String texture; Vec4 colour; float values[32]; };
static_assert(sizeof(LayerSettings) == 0xA0);
struct Beam { Vec3 place; float bornAt, endsAt; };                        // endsAt < 0: not yet decided
static_assert(sizeof(Beam) == 0x14);
struct Beams : Watched {
    Counted<Handle> scene, field;
    Ref<Model> model; Counted<Geometry> geometry; Counted<Section> section; Counted<IndexStream> indexes; Counted<VertexStream> points; Counted<VertexLayout> layout;
    LayerSettings settings;
    float fadeIn, fadeOut, inverseFadeIn, inverseFadeOut;
    u32 shown, count;
    Ref<Beam> memory; Ref<Ref<Beam>> beams;
    float before, now;
    u32 pointCount, indexCount;
};
AT(Beams, model, 0x14); AT(Beams, settings, 0x2C); AT(Beams, fadeIn, 0xCC); AT(Beams, shown, 0xDC); AT(Beams, before, 0xEC);
static_assert(sizeof(Beams) == 0xFC);
struct Dust : Watched {
    Counted<Handle> scene;
    Ref<Model> model; Counted<IndexStream> indexes; Counted<VertexStream> points; Counted<VertexLayout> layout;
    LayerSettings settings;
    float now; u32 pointCount, indexCount;
    Vec4 volumeSize, volumeCorner, firstTexture, secondTexture, eyeAndTime;
};
AT(Dust, settings, 0x20); AT(Dust, now, 0xC0); AT(Dust, volumeSize, 0xCC);
static_assert(sizeof(Dust) == 0x11C);

// ---- functions of other files of this folder
float sampleHeight(WaveField* self, float x, float z);
Vec2 sampleSlope(const WaveField& field, float x, float z);
void computeCorners(WaveField* self);
void updateRings(WaveField* self);
void buildGrid(WaveField* self);
Level* resizeLevel(Level* self, s32 width, s32 height);
void renderHeights(HeightGenerator* self, Texture* waves, Camera* eye);
void addCoverage(WaveField* self, Node* owner, Node* node);

namespace calls {
using namespace render::calls;
inline constexpr u32 kNow = 0x1090494, kQuality = 0xE130BC, kSharpness = 0xE14454, kSharpnessToo = 0xE144E8, kLightning = 0x10909B4;
inline constexpr u32 kBuildSpectrum = 0xB95750, kRayToSea = 0xB99C80, kProjector = 0xB9AE00, kReflections = 0xB9F0A0, kToSmallFloats = 0xC2DFCE, kUseSmallPicture = 0xB0D160;
inline constexpr u32 kFillPasses = 0xBA7530, kFieldBase = 0xBA1400, kFieldPictures = 0xBA5610;
inline constexpr u32 kRandom = 0xBA2C20, kRandomState = 0xE130C0, kPackColour = 0x4FB850;
inline constexpr u32 kFirstSettingsDust = 0x4C62A0, kFirstSettingsBeams = 0x4C63E0;
}  // namespace calls
}  // namespace game::ocean

namespace game {
template <> struct Element<ocean::Level> {
    static void begin(ocean::Level& l) { l = {}; }
    static void copy(ocean::Level& to, const ocean::Level& from) {
        to = {};
        ocean::resizeLevel(&to, from.width, from.height);
        std::memcpy(to.cells.get(), from.cells.get(), sizeof(ocean::Cell) * static_cast<size_t>(to.width) * static_cast<size_t>(to.height));
    }
    static void end(ocean::Level& l) { release(l.cells.get()); l = {}; }
    static void assign(ocean::Level& to, const ocean::Level& from) { if (&to != &from) { end(to); copy(to, from); } }
};
inline void copyBytes(Array<u8>& to, const Array<u8>& from) {
    to.resize(0);
    to.reserve(from.count);
    std::memcpy(to.items.get(), from.items.get(), static_cast<size_t>(from.count));
    to.count = from.count;
}
template <> struct Element<ocean::Coverage> {
    static void begin(ocean::Coverage& c) { c.owner.address = 0; c.mask = {}; }
    static void copy(ocean::Coverage& to, const ocean::Coverage& from) {
        to = from;
        to.mask = {};
        copyBytes(to.mask, from.mask);
    }
    static void end(ocean::Coverage& c) { c.mask.destroy(); }
    static void assign(ocean::Coverage& to, const ocean::Coverage& from) {
        const Array<u8> mask = to.mask;
        to = from;
        to.mask = mask;
        copyBytes(to.mask, from.mask);
    }
};
}  // namespace game
