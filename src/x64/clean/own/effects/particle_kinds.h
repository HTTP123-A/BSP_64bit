// particle_kinds.h - what the particle files (*.par) describe, in their own words:
//   ParticleSystem            SystemKind: switches, distances, one sphere around all
//     Layer NAME              LayerKind: how many particles at most, the order of drawing
//     Emitter NAME TYPE       EmitterKind: a flying point that is not seen; Cone, Sphere and SmartArea say where and how fast new ones begin
//       Emitter NAME TYPE     further points that it sets free
//       Particle NAME TYPE    ParticleKind: what is seen: Sprite, Axial, Floating, Object, Tracer
// Every line in a block is "Param NAME values". A value that may change over the life is "Param NAME CHANCE curve", CHANCE in percent, see curves.h.
// The module effect_cpp calls an EmitterKind "ParticleDefinition" and a ParticleKind "EmissionDefinition".
#pragma once
#include "curves.h"

#ifndef FIELD_AT
#define FIELD_AT(TYPE, FIELD, OFFSET) static_assert(offsetof(TYPE, FIELD) == OFFSET)
#endif

namespace effects {
struct SystemKind;
struct EmitterKind;

// the chance part of a curve: the files give percent; the game multiplies by the double 0.01
inline float spreadOf(float percent) { return static_cast<float>(percent * 0.01); }
// the values of a line "Param NAME CHANCE curve", taken from the line word by word in the game's order; lives on the stack while
// the line is used. Every reader of the game takes them so, also where it then does not use the chance
struct CurveParam {
    float percent;
    CurveKeys keys;
    explicit CurveParam(const PoolText& line) {
        { const PoolText rest = restOf(line, 2); percent = wordOf(rest, 0).number(); }
        keys.construct();
        keys.startFlat(0.0f, 0.0f);
        { const PoolText rest = restOf(line, 2); keys.read(restOf(rest, 1).get()); }
    }
    ~CurveParam() { keys.destroy(); }
    CurveParam(const CurveParam&) = delete;
    CurveParam& operator=(const CurveParam&) = delete;
    float spread() const { return spreadOf(percent); }
    float first() const { return keys.first(); }
    s32 firstWhole() const { return static_cast<s32>(keys.first()); }
};
Curve* makeCurve(CurveKeys& keys, float spread);
// the names of the curves of a kind and where they go
template <class KIND> struct CurveName { const char* name; Ref<Curve> KIND::* place; };
template <class KIND, size_t N> bool takeCurve(KIND* kind, const CurveName<KIND> (&names)[N], const char* name, CurveKeys& keys, float spread) {
    for (const CurveName<KIND>& n : names) {
        if (compareNames(n.name, name) != 0) continue;
        setRef(kind->*n.place, makeCurve(keys, spread));                  // as the game: a curve named twice loses the first one (not ended)
        return true;
    }
    return false;
}
// memreview: a block of a file that leaves a curve out (or spells it wrong). Every user looks at the curves of its kind without a test (AFFA70); the game read
// address 0Ah in the first step of the effect. A kind that is not told lives 1 s, is white and not transparent; everything else is 0.
Curve* curveOf(float value);
void tellMissing(const String& kind, const char* curve);
inline float missingValue(const char* curve) {
    for (const char* one : {"Lifetime", "Alpha", "Color_R", "Color_G", "Color_B", "TileLength"}) if (compareNames(one, curve) == 0) return 1.0f;
    return 0.0f;
}
template <class KIND> void giveMissing(KIND* kind, Ref<Curve>& place, const char* name) {
    if (place) return;
    tellMissing(kind->name, name);
    setRef(place, curveOf(missingValue(name)));
}
template <class KIND, class BASE, size_t N> void giveMissing(KIND* kind, const CurveName<BASE> (&names)[N]) {
    for (const CurveName<BASE>& n : names) giveMissing(kind, kind->*n.place, n.name);
}
template <class KIND, size_t N> void endCurves(KIND* kind, const CurveName<KIND> (&names)[N]) {
    for (const CurveName<KIND>& n : names) endCurve(kind->*n.place);
}

struct LayerKind : CountedObject {
    String name;
    Ref<SystemKind> system;
    String material;                                                      // "ParticleSprite.mvfm" ...: set by the kind of its particles
    u32 unknown1C;
    s32 mostParticles;
    u8 isSorted, unknown25[3];
    s32 priority;                                                         // order of drawing
    u8 unknown2C, unknown2D[3];
    float appearsAt, appearsWithin, vanishesAt, vanishesWithin;           // by distance from the camera
    void construct(const String& newName, SystemKind* owner);
    void destroy();
    void read(TextFile& file);
    float visibleAt(float distance) const;
};
FIELD_AT(LayerKind, mostParticles, 0x20); static_assert(sizeof(LayerKind) == 0x40);

struct Picture {                                                          // place in the texture
    struct Corner { float u, v; } from, to;
    u16 half[4], unknown18[2];
};
static_assert(sizeof(Picture) == 0x1C);
struct ParticleKind : CountedObject {
    enum Shape : s32 { kSprite, kFloating, kObject, kTracer };            // axial ones count as sprites
    String name;
    Shape shape;
    Ref<SystemKind> system;
    Ref<EmitterKind> emitter;
    Ref<Curve> life;
    float longestLife;
    float share;                                                          // how many of these are born, beside the other kinds of the emitter
    u8 stops, turnsEitherWay, unknown2A[2];                               // stops: ends with the effect ?
    Ref<Curve> speed, verticalSpeed, wind, opacity, red, green, blue, inheritedSpeed;
    u8 isAnimated, unknown4D[3];
    s32 firstPicture, lastPicture;
    float unknown58;
    Ref<Curve> pictureSpeed;
    u8 startsAnywhere, randomPictures, picturesRepeat, picturesFade;
    u8 hasLight, distorts, unknown66[2];
    Array<Picture> pictures;
    s32 layer;                                                            // its number in the system
    u8 unknown78, unknown79[3];
    s32 isAdditive;

    void construct(const String& newName, SystemKind* owner, EmitterKind* from);
    void destroy();
    bool readSwitch(const char* text);                                    // "NAME value": a line without a curve
    bool readCurve(const char* param, CurveKeys& keys, float spread);
    bool loadPictures(const char* texture);
    void addPicture(const Picture::Corner& from, const Picture::Corner& to);
    void limitPictures();
    s32 pictureNumber(s32 wanted) const;
    void setShader(const char* shader);
    void nameMaterial(const char* file);
};
FIELD_AT(ParticleKind, life, 0x1C); FIELD_AT(ParticleKind, speed, 0x2C); FIELD_AT(ParticleKind, isAnimated, 0x4C); FIELD_AT(ParticleKind, pictureSpeed, 0x5C);
FIELD_AT(ParticleKind, pictures, 0x68); static_assert(sizeof(ParticleKind) == 0x80);
struct SpriteKind : ParticleKind {
    Ref<Curve> angle, turning, size;
    float largestSize;
    void setSize(Curve* curve);
};
static_assert(sizeof(SpriteKind) == 0x90);
struct FloatingKind : ParticleKind { Ref<Curve> angle, turning, size; };  // lies flat on the water
static_assert(sizeof(FloatingKind) == 0x8C);
struct AxialKind : ParticleKind {                                         // turns about an axis only: streaks
    enum Alignment : s32 { kCentre, kBottom, kTop, kLeft, kRight };
    u8 followsWay, unknown81[3];
    float elevation, heading;                                             // degrees
    Ref<Curve> length, width;
    Vec3 axis;
    Alignment alignment;                                                  // which part of it stays in place when its size changes
    void findAxis();
    void setAlignment(const char* name);
};
static_assert(sizeof(AxialKind) == 0xA4);
struct ModelNode;
struct ObjectKind : ParticleKind {                                        // small 3D models: splinters
    Ref<Curve> turning, size;
    float sizeAtStart;
    Array<Counted<CountedObject>> models;                                 // one of them is taken by chance
    void setSize(Curve* curve);
    void loadModels(const char* file);
};
static_assert(sizeof(ObjectKind) == 0x98);
struct TracerKind : ParticleKind {                                        // a bullet with a glowing tail
    float mostPieces, shortestPiece, pieceLife;
    Ref<Curve> bulletRadius;
    float bulletLife;
    Ref<Curve> bulletFade;
    Ref<Ref<void>> pictureList;
    u32 pictureCount, pictureRoom;
    Ref<void> headPicture, tailPicture;
    float tailLength;
    u8 showsBullet, unknownB1[3];
    Ref<Curve> outer[3], glow[3], tail[3];                                // red, green, blue
    Ref<Curve> width, widthSpeed, widthSpeedAtEnd, tileLength;
    void addPicture(void* picture);
    void loadTracerPictures(const char* texture);
};
FIELD_AT(TracerKind, pictureList, 0x98); FIELD_AT(TracerKind, outer, 0xB4); FIELD_AT(TracerKind, tileLength, 0xE4); static_assert(sizeof(TracerKind) == 0xE8);

struct EmitterKind : CountedObject {
    static constexpr s32 kMostEmitters = 4, kMostParticles = 5;
    enum Per : s32 { kPerSecond, kPerMeter };
    String name;
    Ref<SystemKind> system;
    u8 unknown14, restarts, unknown16[2];                                 // restarts: begins again at the end of its life ("Looping")
    float share;
    u8 stops, followsWay, unknown1E[2];
    Ref<Curve> life, particleRate, emitterRate, speed, verticalSpeed, inheritedSpeed, wind;
    Ref<EmitterKind> emitters[kMostEmitters];
    s32 emitterCount;
    float emitterShares;                                                  // the sum
    Ref<ParticleKind> particles[kMostParticles];
    s32 particleCount;
    float particleShares;
    Ref<EmitterKind> parent;                                              // null: stands at the place of the effect
    Per particlesPer, emittersPer;
    u8 isListed, unknown7D[3];                                            // the list of the shares of all emitters (debug) takes those with 1

    void construct(const String& newName, SystemKind* owner, EmitterKind* from, u8 flag);
    void destroy();
    bool readSwitch(const char* text);
    bool readCurve(const char* param, CurveKeys& keys, float spread);
    void add(EmitterKind* kind);
    void add(ParticleKind* kind);
    void prepare();
    void readBlock(TextFile& file, void* kind, bool (*readOwn)(void* kind, const char* name, CurveKeys& keys, float spread));    // B02210 / B02FD0 / B03EC0
};
FIELD_AT(EmitterKind, share, 0x18); FIELD_AT(EmitterKind, life, 0x20); FIELD_AT(EmitterKind, emitters, 0x3C); FIELD_AT(EmitterKind, particles, 0x54);
FIELD_AT(EmitterKind, parent, 0x70); static_assert(sizeof(EmitterKind) == 0x80);
struct ConeKind : EmitterKind { Ref<Curve> innerSpeed, outerSpeed, angle, innerRadius, outerRadius; };                                                              // inner: along the axis
struct SphereKind : EmitterKind { Ref<Curve> newSpeed, innerRadius, outerRadius; };
struct AreaKind : EmitterKind { Ref<Curve> newSpeed, radius, speedOverRadius, angleOverRadius; };
static_assert(sizeof(ConeKind) == 0x94 && sizeof(SphereKind) == 0x8C && sizeof(AreaKind) == 0x90);

struct SystemKind : CountedObject {
    static constexpr s32 kMostEmitters = 8, kMostLayers = 8;
    String name;
    Ref<EmitterKind> emitters[kMostEmitters];
    s32 emitterCount;
    Ref<LayerKind> layers[kMostLayers];
    s32 layerCount;
    s32 mostEmitters, stepsPerSecond;
    float largestParticle;                                                // ? share of the picture
    u8 isLocal, isFakeLocal, isLooping, unknown67;                        // local: particles move with the effect
    float innerDistance, outerDistance;                                   // ?
    u8 isUnderWater, unknown71[3];
    float colourBurn;
    u8 lightsPixels, isSoft, isReflected;
    u8 takesSceneLight;                                                   // ours (25.12), in a byte the game leaves free: "Param SceneLight 1"
    Vec3 centre;
    float radius, extraRadius;

    void construct(const String& newName);
    void destroy();
    bool read(TextFile& file);
    void readParam(const PoolText& line);
    void readBounds(TextFile& file);
    void prepare();
    s32 findLayer(const char* wanted, s32 length) const;                  // 0 if there is none
};
FIELD_AT(SystemKind, emitterCount, 0x30); FIELD_AT(SystemKind, layers, 0x34); FIELD_AT(SystemKind, isLocal, 0x64); FIELD_AT(SystemKind, centre, 0x7C);
static_assert(sizeof(SystemKind) == 0x90);

EmitterKind* createEmitter(const String& name, const String& type, SystemKind* system, EmitterKind* parent, TextFile& file);
ParticleKind* createParticle(const String& name, const String& type, EmitterKind* emitter, TextFile& file);

// ---- pictures that follow each other: NAME000.dds, NAME001.dds ... The file names the first one
struct PictureSeries {
    Word prefix, extension;
    bool isSeries;
    explicit PictureSeries(const char* texture);
    Word operator[](int number) const;
    int count() const;                                                    // as many as the atlas holds in a row
};
void* findPicture(const char* name);                                      // in the atlas of all small textures
Picture pictureFrom(const void* found);                                   // its corners, as the sprites have them
inline const Picture::Corner* cornersOf(const void* picture) { return reinterpret_cast<const Picture::Corner*>(static_cast<const u8*>(picture) + 0x14); }        // two
}  // namespace effects
