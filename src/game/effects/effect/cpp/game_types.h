// game_types.h - the game's objects that effects touch: scene nodes, effects and their parts, particles, sprites, ribbons, foam.
// The memory is the game's, so places are fixed: unknownXXX fills the gap that starts at XXX, AT() checks a place when compiling.
// "?" behind a name = guessed from its use.
#pragma once
#include "../../../ui/gui/gui_types.h"
#ifndef AT
#define AT(TYPE, FIELD, OFFSET) static_assert(offsetof(TYPE, FIELD) == OFFSET)
#endif

namespace effect {
using namespace gui;                                                         // Ptr32 (a 32-bit pointer in every build), Vec2, Vec3, NativeString
using Edx = int;                                                             // second register of the game's member functions, never used

struct Vec4 { float x, y, z, w; };
struct Sphere { Vec3 centre; float radius; };
struct Matrix {                                                              // rows; the last row is the position
    float m[16];
    Vec3& position() { return reinterpret_cast<Vec3&>(m[12]); }
    const Vec3& position() const { return reinterpret_cast<const Vec3&>(m[12]); }
};
static_assert(sizeof(Matrix) == 64);
inline constexpr Matrix kIdentity = {{1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1}};

struct RefCounted {                                                          // virtual function 0 deletes the object
    uint32_t vtable;
    int32_t references;
};
template <class T> struct Array {
    Ptr32<T> data;
    int32_t count, capacity;
    T* begin() const { return data; }
    T* end() const { return static_cast<T*>(data) + count; }
    T& operator[](int32_t i) const { return static_cast<T*>(data)[i]; }
};
static_assert(sizeof(Array<int>) == 12);
struct CountedLock { uint8_t section[0x18]; int32_t depth; };                // a critical section and how often it is held
struct LockOwner { uint32_t vtable; Ptr32<CountedLock> lock; };

// ---- 3D scene
enum NodeFlags : uint32_t { kWorldIsFresh = 2, kInverseIsFresh = 8 };
struct Node {
    uint32_t vtable;
    int32_t references;
    Sphere bounds;
    uint8_t unknown018[0x2C];
    uint8_t detached;                                                        // no longer part of the scene
    uint8_t unknown045[0x17];
    uint32_t flags;
    Matrix inverseWorld;                                                     // of a camera: the view
    uint8_t unknown0A0[4];
    uint32_t root;
    uint8_t unknown0A8[4];
    float opacity;
    Matrix local, world;
    uint8_t unknown130[0xC];
    Sphere worldBounds;
};
AT(Node, detached, 0x44); AT(Node, flags, 0x5C); AT(Node, root, 0xA4); AT(Node, world, 0xF0); static_assert(sizeof(Node) == 0x14C);
struct Camera : Node {
    uint8_t unknown14C[0x4C];
    int32_t drawKind;                                                        // ? which way the camera draws
};
AT(Camera, drawKind, 0x198);
struct PointLight : Node { uint8_t unknown14C[0xA0]; Vec3 place; float radius; };
AT(PointLight, place, 0x1EC);
struct WaveField;
struct Ocean { uint8_t unknown00[0xA8]; Ptr32<WaveField> waves; };
struct Messages;
struct Scene {                                                               // the running game: the few fields effects use
    uint8_t unknown0000[0x19EC];
    uint32_t root;
    Ptr32<Ocean> ocean;
    uint8_t unknown19F4[8];
    Ptr32<Camera> camera;
    uint8_t unknown1A00[0x7DC];
    Ptr32<Messages> messages;
};
AT(Scene, root, 0x19EC); AT(Scene, camera, 0x19FC); AT(Scene, messages, 0x21DC);

// ---- effects
struct PointEffect;
enum PartType : int32_t { kPlainPart = 0, kModelPart = 1, kSoundPart = 2, kTraceLinePart = 3, kFoamPart = 4 };      // 0 = splash, drops, storm
struct EffectInstance {                                                      // one running part of an effect: model, sound, splash, trace line ...
    uint32_t vtable;
    int32_t references;
    uint32_t eventVtable;                                                    // second base class
    uint8_t running;
    uint8_t unknown0D[3];
    Ptr32<PointEffect> owner;
    Ptr32<const void> definition;
    int32_t type;
};
static_assert(sizeof(EffectInstance) == 0x1C);
struct EffectComponent {                                                     // what an instance is made from
    uint32_t vtable;
    int32_t references;
    NativeString name;
    uint8_t atStart;                                                         // made together with the effect, when the camera is near enough
    uint8_t unknown11[3];
    int32_t startStep;                                                       // the others: number of the update at which they are made
    float range;
    uint8_t visible;                                                         // last answer of the distance test
    uint8_t unknown1D[3];
};
AT(EffectComponent, atStart, 0x10); AT(EffectComponent, range, 0x18); static_assert(sizeof(EffectComponent) == 0x20);
struct EffectTemplate {
    uint32_t vtable;
    int32_t references;
    Array<Ptr32<EffectComponent>> components;
    uint8_t unknown14[8];
    NativeString name;
};
AT(EffectTemplate, components, 8); AT(EffectTemplate, name, 0x1C);
using InstanceList = Array<Ptr32<EffectInstance>>;
struct PointEffect {                                                         // an effect placed in the world
    uint32_t vtable;
    int32_t references;
    uint8_t stopped;                                                         // makes no new instances
    uint8_t released;                                                        // nobody needs it any more, deleted when finished
    uint8_t restartPending;
    uint8_t unknown00B;
    InstanceList running;                                                    // one place per component
    InstanceList fading;                                                     // stopped, not finished yet
    int32_t value024;
    int32_t measuresVelocity, measuresMovement;
    Vec3 previousPosition, position;
    float sampleTime, sampleInterval;
    float value050, value054, value058;                                      // ? foam: strength per speed, speed, a value for every point
    Vec3 velocity;                                                           // per second
    Vec3 movement;                                                           // per sample
    uint8_t unknown074[0xC];
    float age;
    Ptr32<EffectTemplate> definition;
    int32_t updates;
    Ptr32<Node> parent;
    Matrix startMatrix;
    Matrix relativeMatrix;                                                   // to the parent, or to the world without one
    Ptr32<Node> node;
};
AT(PointEffect, fading, 0x18); AT(PointEffect, previousPosition, 0x30); AT(PointEffect, sampleTime, 0x48); AT(PointEffect, velocity, 0x5C);
AT(PointEffect, age, 0x80); AT(PointEffect, startMatrix, 0x90); AT(PointEffect, node, 0x110); static_assert(sizeof(PointEffect) == 0x114);
struct DeletionNode { Ptr32<DeletionNode> next, previous; Ptr32<PointEffect> effect; };
struct DeletionList { uint32_t unknown00; Ptr32<DeletionNode> head; uint32_t count; };              // std::list
struct LiveEffects {                                                         // the manager of all effects
    uint32_t unknown00;
    DeletionList toDelete;                                                   // given back by the job threads
    Array<Ptr32<PointEffect>> effects;
    Array<Ptr32<EffectInstance>> jobs;                                       // updated on the job threads
};
AT(LiveEffects, effects, 0x10); AT(LiveEffects, jobs, 0x1C);
struct EffectJob { uint32_t vtable, lifetimeVtable; };
struct ModelEffectOptions { uint32_t vtable; uint8_t standStill, value05; uint8_t unknown06[2]; };

// ---- particles
// a value over the share of a life (0 .. 100): constant, straight pieces or cubic pieces
struct StraightPiece { float from, to, value, slope, area; };                // area = under the curve up to from
struct CubicPiece { float from, to, area, cubic, square, slope, value; };
struct Curve {
    enum Kind : uint16_t { kConstant, kStraight, kCubic };
    float spread;                                                            // random share of the value, 0 = none
    union { float constant; uint32_t pieces; };
    uint16_t unknown08, kind;
};
AT(Curve, kind, 0xA);

struct ParticleModel;
struct NamedMaterial { uint32_t unknown00[2]; NativeString name; };
struct Picture { uint8_t unknown00[0x10]; uint16_t left, top, right, bottom, unknown18[2]; };       // place in the texture, half floats
static_assert(sizeof(Picture) == 28);
struct EmissionDefinition {                                                  // what particles leave behind: sprites, ribbons
    enum Kind : int32_t { kSprite = 0, kFloating = 1, kRibbon = 3 };         // ?
    uint32_t vtable;
    uint8_t unknown04[0xC];
    Kind kind;
    Ptr32<NamedMaterial> material;
    uint32_t unknown18;
    Ptr32<Curve> life;
    float longestLife;
    float share;                                                             // how many of these the particle makes
    uint8_t unknown28, turnsEitherWay;
    uint8_t unknown2A[2];
    Ptr32<Curve> ownSpeed, cameraSpeed, windSpeed, opacity, red, green, blue, particleSpeed;
    uint8_t animated, unknown4D[3];
    int32_t firstPicture, lastPicture;
    uint32_t unknown58;
    Ptr32<Curve> pictureSpeed;
    uint8_t startsAnywhere, randomPictures, picturesRepeat, unknown63, hasLight, inFront, unknown66[2];
    Ptr32<Picture> pictures;
    uint8_t unknown6C[8];
    int32_t emitter;                                                         // number of the emitter in the model
    uint32_t unknown78;
    uint32_t blend;
    Ptr32<Curve> angle, turning, size;
    float lightRadius;
};
AT(EmissionDefinition, kind, 0x10); AT(EmissionDefinition, life, 0x1C); AT(EmissionDefinition, ownSpeed, 0x2C); AT(EmissionDefinition, animated, 0x4C);
AT(EmissionDefinition, pictureSpeed, 0x5C); AT(EmissionDefinition, hasLight, 0x64); AT(EmissionDefinition, pictures, 0x68); AT(EmissionDefinition, emitter, 0x74);
AT(EmissionDefinition, blend, 0x7C); AT(EmissionDefinition, turning, 0x84); AT(EmissionDefinition, lightRadius, 0x8C);
constexpr uint32_t kAdditive = 1;

struct ParticleDefinition {                                                  // what a particle does
    uint32_t vtable;
    int32_t references;
    NativeString name;
    uint8_t unknown10[5];
    uint8_t restarts;                                                        // begins again at the end of its life
    uint8_t unknown16[2];
    float share;                                                             // how many of these a parent particle makes
    uint8_t endsWithEffect;
    uint8_t followsPath;                                                     // its matrix looks along the way
    uint8_t unknown1E[2];
    Ptr32<Curve> life, emissionRate, childRate, speed, gravity, drift, wind;
    Ptr32<ParticleDefinition> children[4];
    int32_t childCount;
    float childInterval;
    Ptr32<EmissionDefinition> emissions[5];
    int32_t emissionCount;
    float emissionInterval;
    int32_t moves;                                                           // 0 = stays at the model
    int32_t emitsByWay, childrenByWay;                                       // 1 = per distance, not per time
};
AT(ParticleDefinition, restarts, 0x15); AT(ParticleDefinition, share, 0x18); AT(ParticleDefinition, wind, 0x38); AT(ParticleDefinition, emissions, 0x54);
AT(ParticleDefinition, childrenByWay, 0x78);
struct Particle {
    Vec3 position, previous, start, velocity;
    float birth, age, life, percentPerSecond;
    uint8_t unknown040[8];
    Vec3 startVelocity, driftVelocity;
    Matrix matrix;
    Ptr32<ParticleDefinition> definition;
    Ptr32<ParticleModel> model;
    uint32_t unknown0A8;
    float gravityFactor, windFactor, opacity;
    float emissionRest[12];                                                  // parts of emissions not made yet
    float childRest[8];
};
AT(Particle, birth, 0x30); AT(Particle, matrix, 0x60); AT(Particle, gravityFactor, 0xAC); AT(Particle, childRest, 0xE8); static_assert(sizeof(Particle) == 0x108);
struct ParticlePool {
    Ptr32<ParticleModel> model;
    Ptr32<uint8_t> order;                                                    // numbers of the particles, the living ones first
    uint32_t unknown08;
    Ptr32<Particle> particles;
    int32_t capacity, count;
};
struct Emitter;
struct Emission {                                                            // one sprite or ribbon
    Vec3 place, start, direction, particleVelocity;
    union { float picture; Ptr32<struct RibbonModel> ribbon; };
    float pictureStart, nextPicture, pictureShare;
    float age, life;
    float cameraShare, windShare, angle, turnShare, size, opacity;           // random factors of the curves
    Ptr32<PointLight> light;
    Ptr32<EmissionDefinition> definition;
    Ptr32<Emitter> emitter;
};
AT(Emission, picture, 0x30); AT(Emission, age, 0x40); AT(Emission, light, 0x60); static_assert(sizeof(Emission) == 0x6C);
struct EmissionRow { uint16_t emission, unknown02; float key; };
struct EmissionContainer {
    uint32_t vtable;
    Ptr32<ParticleModel> model;
    Ptr32<Emitter> emitter;
    Ptr32<EmissionRow> rows;                                                 // the living ones first
    int32_t capacity;
    Ptr32<Emission> emissions;
    uint32_t unknown18;
    int32_t count;
    uint8_t unknown20[0x10];
};
AT(EmissionContainer, count, 0x1C); static_assert(sizeof(EmissionContainer) == 0x30);
struct EmitterDefinition { uint8_t unknown00[0x20]; uint32_t capacity; };
struct Emitter {
    uint8_t unknown00[8];
    Ptr32<ParticleModel> model;
    Ptr32<EmitterDefinition> definition;
    Ptr32<EmissionContainer> container;
    uint8_t unknown14[0xC];
    int32_t living;
    float opacity;
};
AT(Emitter, container, 0x10); AT(Emitter, living, 0x20);
struct ModelDefinition {
    uint8_t unknown00[0x10];
    Ptr32<ParticleDefinition> particles[8];
    int32_t particleCount;
    uint8_t unknown34[0x3C];
    uint8_t emitsWhile;                                                      // ? emits while the camera draws this way: 1 = the third way
};
AT(ModelDefinition, particleCount, 0x30); AT(ModelDefinition, emitsWhile, 0x70);
struct SpriteCorner {
    Vec3 centre;
    float angle;
    uint32_t colour;
    float one[3], pictureMix;
    uint16_t u, v, nextU, nextV;
    float size, turn;
    uint16_t zero, additive;
};
static_assert(sizeof(SpriteCorner) == 0x38);
struct ParticleModel : Node {
    uint8_t unknown14C[0x38];
    float time;
    float rest;                                                              // time not used for a step yet
    Ptr32<ModelDefinition> definition;
    Ptr32<ParticlePool> pool;
    Ptr32<Ptr32<Emitter>> emitters;
    int32_t emitterCount;
    uint32_t unknown19C;
    float stepTime;
    uint8_t running, started;
    uint8_t unknown1A6[0xA];
    uint8_t ownSpace;                                                        // particles live in the space of the node, not of the world
    uint8_t unknown1B1[7];
    int32_t spritesLeft;                                                     // places left in the vertex buffer, and the next one
    uint32_t unknown1BC;
    Ptr32<SpriteCorner> nextSprite;
    uint8_t unknown1C4[8];
    int32_t frontSpritesLeft;
    Ptr32<SpriteCorner> nextFrontSprite;
    uint8_t geometryReady;
    uint8_t unknown1D5[7];
    float strength;                                                          // ? set by setIntensity
    uint8_t unknown1E0[0x10];
    int32_t spritesInFront, sprites, floatingSprites;                        // living ones, for the size of the vertex buffers
    uint32_t unknown1FC;
    Vec3 velocity, lastPosition;
    Matrix lastWorld, lastInverse, startMatrix;
    float opacity;
};
AT(ParticleModel, time, 0x184); AT(ParticleModel, stepTime, 0x1A0); AT(ParticleModel, ownSpace, 0x1B0); AT(ParticleModel, spritesLeft, 0x1B8);
AT(ParticleModel, frontSpritesLeft, 0x1CC); AT(ParticleModel, geometryReady, 0x1D4); AT(ParticleModel, strength, 0x1DC); AT(ParticleModel, spritesInFront, 0x1F0);
AT(ParticleModel, velocity, 0x200); AT(ParticleModel, startMatrix, 0x298); static_assert(sizeof(ParticleModel) == 0x2DC);
struct ModelInstance : EffectInstance { Ptr32<ParticleModel> model; };
struct ModelChoice { EffectComponent base; uint32_t unknown20[2]; Ptr32<Ptr32<void>> files; uint32_t count; };
AT(ModelChoice, files, 0x28);

// ---- ribbons: a band of points that grow and die, behind a particle or as a trace line
struct Ribbon {
    uint32_t vtable;
    uint8_t animated, endless;
    uint8_t unknown06[2];
    int32_t firstPicture, lastPicture;
    float pictureSpeed, width;
    float growthAtStart, growthAtEnd;
    int32_t capacity;                                                        // points in the ring
    uint32_t unknown24;
    float life, value2C;
    uint8_t unknown30[0x10];
    uint32_t value40, value44, unknown48, value4C, value50, value54;
    uint8_t unknown58[0x28];
};
AT(Ribbon, capacity, 0x20); AT(Ribbon, life, 0x28); AT(Ribbon, value40, 0x40); static_assert(sizeof(Ribbon) == 0x80);
struct TraceLineDefinition { Ribbon ribbon; EffectComponent component; };
struct RibbonPoint { Vec3 at; float width, age; };
struct RibbonModel : Node {
    uint8_t unknown14C[0x38];
    Ptr32<Ribbon> ribbon;
    Ptr32<RibbonPoint> points;
    int32_t first, count;
    uint8_t mayEnd;
    uint8_t unknown195[0xB];
    float picture, time;
    uint32_t unknown1A8;
    float betweenPictures;
    int32_t thisPicture, nextPicture;
};
AT(RibbonModel, ribbon, 0x184); AT(RibbonModel, mayEnd, 0x194); AT(RibbonModel, picture, 0x1A0); static_assert(sizeof(RibbonModel) == 0x1B8);
struct TraceLineInstance : EffectInstance { Ptr32<RibbonModel> line; };

// ---- foam: the white band behind a ship
struct CurvePoint { float time, value, slope; };
struct SampledCurve {
    uint32_t vtable, unknown04;
    Ptr32<CurvePoint> points;
    uint32_t unknown0C[2];
    int32_t count;
    uint32_t current;                                                        // point used last time, the next question is mostly near it
};
AT(SampledCurve, count, 0x14);
struct FoamDefinition {
    EffectComponent base;
    int32_t forwards, backwards;                                             // works in this direction
    uint8_t unknown28[0x1C];
    float textureRate;
    uint8_t unknown48[0x10];
    float alphaScale, widthScale, heightScale;
    uint8_t unknown64[0x10];
    float fadeIn;
    float startDelay, startSpeed;                                            // starts after so many seconds faster than startSpeed
    float stopDelay, stopSpeed;                                              // stops after so many seconds slower than stopSpeed
    uint32_t unknown88;
    Ptr32<SampledCurve> width;
    uint8_t unknown90[8];
    uint32_t value98, value9C;
    uint8_t localSpace;
    uint8_t unknownA1[3];
    uint32_t valueA4;
    float widthOffset, widthScaler, boneLength;
    uint32_t unknownB4;
    float bones;
};
AT(FoamDefinition, textureRate, 0x44); AT(FoamDefinition, fadeIn, 0x74); AT(FoamDefinition, width, 0x8C); AT(FoamDefinition, localSpace, 0xA0); AT(FoamDefinition, bones, 0xB8);
struct FoamTrail {
    uint8_t unknown000[0x184];
    float widthAtStart, widthAtEnd;
    uint8_t unknown18C[0x75];
    uint8_t visible;                                                         // ?
    uint8_t unknown202[0x5AA];
};
AT(FoamTrail, widthAtStart, 0x184); AT(FoamTrail, visible, 0x201); static_assert(sizeof(FoamTrail) == 0x7AC);
struct FoamInstance : EffectInstance {
    uint32_t waiting;                                                        // no trail made yet
    uint32_t forwards;
    float time, idle;
    float startTime, stopTime;                                               // startTime below zero = backwards
    Ptr32<FoamTrail> trail;
};
AT(FoamInstance, waiting, 0x1C); AT(FoamInstance, trail, 0x34);

// ---- splash, drops, storm, rumble
struct WaterRing { uint8_t unknown00[0x20]; float timeLeft; };
struct SplashInstance : EffectInstance { Ptr32<WaterRing> ring; };
struct SplashDefinition { EffectComponent base; float values[3]; };
struct CameraDrops;
struct DropsDefinition {
    EffectComponent base;
    float life[2], size[2];                                                  // lowest and highest
    float gravity;
    float radius;                                                            // no drops further away
    uint32_t unknown38;
    float stickyPart;
    uint8_t bottomOnly, startAboveScreen, topOnly, ignoreCameraMove;
    int32_t count;
    uint32_t texture;
};
AT(DropsDefinition, gravity, 0x30); AT(DropsDefinition, bottomOnly, 0x40); AT(DropsDefinition, texture, 0x48);
struct DropsInstance : EffectInstance {
    Ptr32<CameraDrops> drops;
    uint8_t waiting;                                                         // not made yet
};
struct StormDefinition { EffectComponent base; uint32_t unknown20; uint8_t light[0x30]; uint8_t hasLightning; };
AT(StormDefinition, light, 0x24); AT(StormDefinition, hasLightning, 0x54);
struct Lightning { uint8_t unknown00[0x54]; };
struct StormInstance : EffectInstance { Ptr32<void> light; Ptr32<Lightning> lightning; };
struct RumbleDefinition { EffectComponent base; uint8_t unknown20[0xC]; float magnitude; };
AT(RumbleDefinition, magnitude, 0x2C);
struct Flare { uint8_t unknown00[0x48]; NativeString names[2]; };
struct FlareDefinition { EffectComponent base; uint32_t unknown20[2]; Array<Ptr32<Flare>> flares; };
AT(FlareDefinition, flares, 0x28);
}  // namespace effect
