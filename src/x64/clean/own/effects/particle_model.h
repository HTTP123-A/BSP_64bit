// particle_model.h - a running particle system: the model in the scene, its flying emitters, its layers and the particles in them.
//   ParticleModel -> EmitterPool   the points that fly and set particles free, not seen
//                 -> Layer         one for each LayerKind; its ParticleStore holds the particles
// The module effect_cpp has the steps of time for the same objects; it calls a FlyingEmitter "Particle" and a Particle "Emission".
#pragma once
#include "particle_kinds.h"
#include "../exe/addresses.h"

namespace effects { namespace exe = ::game::exe; }   // names of src/game/exe/exe.tsv
namespace effects {
struct ParticleModel;
struct Layer;

struct SceneNode {                                                        // the part of the game's scene node that is used here
    static constexpr u32 kWorldIsFresh = 2;
    u32 table;
    u8 unknown04[0x58];
    u32 flags;
    u8 unknown60[0x44];
    Ref<void> root;
    u8 unknownA8[8];
    Matrix local, worldMatrix;
    u8 unknown130[0x1C];
    const Matrix& world() const {
        if (!(flags & kWorldIsFresh)) call(exe::fn::node::refreshWorld, this);
        return worldMatrix;
    }
};
FIELD_AT(SceneNode, flags, 0x5C); FIELD_AT(SceneNode, root, 0xA4); FIELD_AT(SceneNode, local, 0xB0); FIELD_AT(SceneNode, worldMatrix, 0xF0);

struct ModelOfParticle { u8 unknown00[0xC]; Ref<SceneNode> node; };
struct Trace { u8 unknown000[0x190]; Ref<void> points; u8 unknown194, isEnding, unknown196[0x12], runsAlone; };                // the line behind a bullet
struct Particle {
    Vec3 place, start, direction, inherited;
    union { float picture; Ref<Matrix> turnAtStart; Ref<Trace> trace; };    // of a picture, an object, a tracer
    union { float pictureAtStart; Ref<ModelOfParticle> object; Ref<CountedObject> bullet; };
    float nextPicture, pictureShare;
    float age, life;
    float verticalShare, windShare, angle, turnShare, sizeShare, opacityShare;                                                // chance parts of the curves
    Ref<SceneNode> light;
    Ref<ParticleKind> kind;
    Ref<Layer> layer;
    float share() const { return std::min(age * 100.0f / life, 100.0f); }
};
FIELD_AT(Particle, picture, 0x30); FIELD_AT(Particle, age, 0x40); FIELD_AT(Particle, light, 0x60); static_assert(sizeof(Particle) == 0x6C);

struct FlyingEmitter {
    Vec3 place, before, start, velocity;
    float born, age, life, sharePerSecond;                                // share: 100 at the end of its life
    u32 unknown40, unknown44;
    Vec3 ownVelocity, inheritedVelocity;
    Matrix matrix;                                                        // of one that was set free by another: that one's way
    Ref<EmitterKind> kind;
    Ref<ParticleModel> model;
    float speedShare, verticalShare, windShare, opacity;
    float particlesLeft[12], emittersLeft[8];                             // parts of a birth that wait for the next step
    float share() const { const float s = age * sharePerSecond; return 100.0f > s ? s : 100.0f; }   // as the exe: not a number counts as the end
    void begin(ParticleModel* owner, EmitterKind* newKind, float time, Vec3 inheritedFrom);
    const Matrix& space() const;                                          // in which its directions are meant
};
FIELD_AT(FlyingEmitter, matrix, 0x60); FIELD_AT(FlyingEmitter, kind, 0xA0); FIELD_AT(FlyingEmitter, emittersLeft, 0xE8); static_assert(sizeof(FlyingEmitter) == 0x108);

// an array of the compiler's "new T[n]": the number of elements stands before the first one
template <class T> struct CountedArray {
    Ref<T> items;
    s32 count;
    void make(s32 wanted) {
        end();
        auto* memory = static_cast<s32*>(allocate(static_cast<u32>(wanted) * sizeof(T) + 4));
        *memory = count = wanted;
        std::memset(static_cast<void*>(memory + 1), 0, static_cast<size_t>(wanted) * sizeof(T));
        setRef(items, reinterpret_cast<T*>(memory + 1));
    }
    void end() {
        if (items) release(reinterpret_cast<s32*>(items.get()) - 1);
        items.address = 0;
        count = 0;
    }
    T& operator[](s32 i) const { return items.get()[i]; }
};
struct EmitterPool {
    Ref<ParticleModel> model;
    CountedArray<u8> order;                                               // numbers of places, the living ones first
    CountedArray<FlyingEmitter> places;
    s32 count;
    void construct(ParticleModel* owner, s32 most);
    void destroy() { places.end(); order.end(); }
    s32 room() const { return order.count - count; }
    FlyingEmitter& next() const { return places[order[count]]; }
    void append(const FlyingEmitter& emitter);
    s32 setFree(ParticleModel* owner, EmitterKind* kind, const FlyingEmitter* from, float wanted, float time);               // answers how many
};
static_assert(sizeof(EmitterPool) == 0x18);

struct ParticleRow { u16 place, unused02; float depth; };
struct ParticleStore {
    u32 table;
    Ref<ParticleModel> model;
    Ref<Layer> layer;
    CountedArray<ParticleRow> rows;                                       // the living ones first
    Ref<Particle> particles;
    s32 room, count;
    u32 unknown20, unknown24;
    s32 drawn;
    Ref<CountedObject> instances;                                         // ?
    Particle& at(s32 row) const { return particles.get()[rows[row].place]; }
    void construct(ParticleModel* owner, Layer* in, s32 most);
    void destroy();
    void stopSome();                                                      // those that end with the effect
    void draw(const Matrix& view, float scale);
private:
    void sort(const Matrix& view);                                        // the farthest first
};
FIELD_AT(ParticleStore, particles, 0x14); static_assert(sizeof(ParticleStore) == 0x30);
struct Layer : CountedObject {
    Ref<ParticleModel> model;
    Ref<LayerKind> kind;
    Ref<ParticleStore> store;
    u32 unknown14[3];
    s32 living;
    float opacity;                                                        // of all in it, by distance
    void construct(ParticleModel* owner, LayerKind* newKind);
    void destroy();
    s32 draw(const Matrix& view, float distance, float scale);
};
FIELD_AT(Layer, store, 0x10); FIELD_AT(Layer, living, 0x20); static_assert(sizeof(Layer) == 0x28);

// ---- corners in the vertex buffers
struct FloatingCorner {                                                   // lies on the water
    Vec3 centre;
    float angle;
    u32 colour;
    u16 u, v, nextU, nextV;
    float pictureMix, size;
};
static_assert(sizeof(FloatingCorner) == 0x24);
struct SpriteCorner {                                                     // for standing pictures and for streaks
    Vec3 centre;
    float angle;
    u32 colour;
    Vec3 axis;
    float pictureMix;
    u16 u, v, nextU, nextV;
    float along, across;
    u16 isStreak, isAdditive;                                             // half floats: 1 or 0
};
static_assert(sizeof(SpriteCorner) == 0x38);

struct ParticleModel : SceneNode {
    u8 unknown14C[0x38];
    float time, timeLeft;
    Ref<SystemKind> kind;
    Ref<EmitterPool> emitters;
    Array<Ref<Layer>> layers;
    float stepTime;
    u8 isRunning, hasStarted, unknown1A6[0xA];
    u8 isLocal, isFakeLocal, unknown1B2[2];
    Ref<CountedObject> spriteMesh;
    s32 spritesLeft, floatingLeft;                                        // room in the vertex buffers
    Ref<SpriteCorner> nextSprite;
    Ref<FloatingCorner> nextFloating;
    Ref<CountedObject> distortingMesh;
    s32 distortingLeft;
    Ref<SpriteCorner> nextDistorting;
    u8 geometryIsReady, unknown1D5[3];
    float opacity, intensity, distance;                                   // opacity = intensity, less when far away
    u8 unknown1E4[0xC];
    s32 distorting, sprites, floating;                                    // living ones
    u32 unknown1FC;
    Vec3 velocity, lastPlace;
    Matrix lastWorld, lastInverse, startMatrix;
    float unknown2D8;
    Matrix space() const {                                                // from its particles to the world
        return isLocal || isFakeLocal ? Matrix::of({{{1, 0, 0}, {0, 1, 0}, {0, 0, 1}}, {0, 0, 0}}) : local.times(startMatrix);
    }
    void destroy();
    void buildFrame(SceneNode* camera);                                   // writes all corners
};
FIELD_AT(ParticleModel, kind, 0x18C); FIELD_AT(ParticleModel, layers, 0x194); FIELD_AT(ParticleModel, isLocal, 0x1B0); FIELD_AT(ParticleModel, spriteMesh, 0x1B4);
FIELD_AT(ParticleModel, nextSprite, 0x1C0); FIELD_AT(ParticleModel, distortingLeft, 0x1CC); FIELD_AT(ParticleModel, opacity, 0x1D8); FIELD_AT(ParticleModel, distorting, 0x1F0);
FIELD_AT(ParticleModel, velocity, 0x200); FIELD_AT(ParticleModel, startMatrix, 0x298); static_assert(sizeof(ParticleModel) == 0x2DC);

// ---- tracers
struct TracerResources {                                                  // what all tracers share
    u32 table;
    Ref<CountedObject> material, drawing;
    Ref<void> glow, bullet, trail;                                        // pictures
};
struct TraceLook {                                                        // how the line of one bullet looks; the scene node of the line draws it
    u32 table;
    u8 isAnimated, picturesRepeat, unknown06[2];
    s32 firstPicture, lastPicture;
    float pictureSpeed, width, widthSpeed, widthSpeedAtEnd;
    s32 mostPieces;
    float shortestPiece, pieceLife, tileLength;
    u32 outerColour;
    u8 unknown34[0xC];
    Ref<CountedObject> material, drawing;
    u32 unknown48;
    Ref<u32> pictures;
    u32 pictureCount, pictureRoom;
    u8 showsBullet, unknown59[3];
    u32 tailPicture, headPicture, tailColour, glowColour;
    float tailLength, bulletRadius, bulletLife, bulletFade, untilFade;    // fade: the last seconds of its life
    void construct();
    void setPictures(const u32* from, u32 count);
};
FIELD_AT(TraceLook, mostPieces, 0x20); FIELD_AT(TraceLook, pictures, 0x4C); FIELD_AT(TraceLook, tailColour, 0x64); static_assert(sizeof(TraceLook) == 0x80);

SceneNode* newLight(const SystemKind& system);                            // null: the pool of lights is empty
Matrix* spaceOfObjects(const FlyingEmitter* from, Matrix* out);
inline Vec3 wind() { return global<Vec3>(exe::var::effects::wind); }
inline Lock* sceneLock() { return reinterpret_cast<Ref<Lock>*>(call<u8*>(exe::fn::effect::lockOwner, 0) + 4)->get(); }
inline float randomBetween(float low, float high) { return callFloat(exe::fn::random::between, 0, {low, high}); }
inline float randomFraction() { return callFloat(exe::fn::effects::randomFraction, 0); }
inline float randomValue(const Curve* curve) {                            // at birth
    const float factor = randomFactor(curve);
    return curve->at(0.0f) * factor;
}
constexpr float kDegree = 0.017453289f, kFullTurn = 6.28318548f, kFaintest = 0.004f;
}  // namespace effects
