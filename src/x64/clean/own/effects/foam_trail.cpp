// foam_trail.cpp - the foam behind a ship: when it starts and stops, the band of water it is drawn with, and the curve of its width.
//   FoamPart (class table: one part of a running effect, type 4) waits until the ship has been fast enough for a while, then makes a FoamTrail and hands it
//   the place of the effect in every step; it stops when the ship has been slow for a while. FoamTrail ("SkinedWaterTracer") is the model of the band.
#include "own/shared/owners.h"
#include "own/shared/strings.h"
#include "own/exe/addresses.h"
#include <cmath>

namespace effects_foam_trail {
namespace {
using namespace ::game;
namespace fn = ::game::exe::fn;
namespace var = ::game::exe::var;

struct Matrix { float right[4], up[4], ahead[4]; Vec3 place; float w; };
static_assert(sizeof(Matrix) == 0x40 && offsetof(Matrix, place) == 0x30);
struct Vec4 { float x, y, z, w; };
struct Counted { u32 table; s32 users; };

// ---- counted objects, through the game's imports; function 0 of the class table deletes
void hold(Counted* object) { call(global<u32>(var::imports::interlockedIncrement), 0, {&object->users}); }
void letGo(Counted* object) { if (call(global<u32>(var::imports::interlockedDecrement), 0, {&object->users}) == 0) callVirtual(object, 0); }

// ---- a curve given by points; slope = rise per second behind the point
struct CurvePoint { float time, value, slope; };
struct CurvePoints { Ref<CurvePoint> first; s32 count, room; };
struct SampledCurve : Counted {
    CurvePoints points;
    s32 count;                                                               // the same number once more, for the reader of the curve
    u32 current;
};
static_assert(sizeof(CurvePoint) == 0xC && offsetof(SampledCurve, points) == 0x8 && offsetof(SampledCurve, count) == 0x14);

// BAC670
void appendPoint(SampledCurve* self, float time, float value) {
    constexpr float kLeastStepSeconds = 0.001f;                              // two points closer than this: a jump, no slope
    if (self->count != 0) {
        CurvePoint& last = self->points.first.get()[self->count - 1];
        const float step = time - last.time;
        last.slope = kLeastStepSeconds > step ? 0.0f : (value - last.value) / step;
    }
    CurvePoints& points = self->points;
    if (points.count == points.room) {
        const s32 wanted = points.room * 2;
        call(fn::effects::BSP_TracerParameterCurve_ReserveRecords, &points, {wanted > 1 ? wanted : 1});
    }
    if (CurvePoint* const place = points.first.get() + points.count) *place = {time, value, 0.0f};
    ++points.count;
    ++self->count;
}

// ---- the trail: a strip of water bent by bones, one for each point the ship has passed
constexpr s32 kBonesInBlock = 40;                                            // each block of bones is one parameter of the shader
struct Geometry { u8 unknown00[0x60]; Ref<void> indices; };
struct StripMesh : Counted {                                                 // the flat strip that all trails share
    float unknown08;                                                         // ?
    Ref<Geometry> geometry;
    s32 pointCount;
    Ref<void> shader;                                                        // the effect of the material
    u8 unknown18[0x18];
    s32 vertexCount, triangleCount;
    float bounds[4];                                                         // a sphere
};
AT(StripMesh, unknown08, 0x8); AT(StripMesh, pointCount, 0x10); AT(StripMesh, vertexCount, 0x30); AT(StripMesh, bounds, 0x38); AT(Geometry, indices, 0x60);
struct Material { u8 unknown000[0x7C]; Ref<void> shader; u8 unknown080[0x90]; };
static_assert(sizeof(Material) == 0x110 && offsetof(Material, shader) == 0x7C);
struct Mesh : Counted { u8 unknown08[0xB4]; };
static_assert(sizeof(Mesh) == 0xBC);
struct MeshSection : Counted { s32 primitiveKind, firstVertex, vertexCount, firstIndex, triangleCount; };
AT(MeshSection, primitiveKind, 0x8); AT(MeshSection, triangleCount, 0x18);
struct Waves;                                                                // the waves of the sea
struct TrailArray { Ref<void> first; s32 count, room; };

struct FoamTrail {
    u32 table;
    u8 unknown004[0x180];
    float widthAtStart, widthAtEnd;
    float unknown18C;                                                        // ? from the strip
    Ref<StripMesh> strip;
    TrailArray points, unknown1A0;
    s32 unknown1AC;
    u8 unknown1B0[4];
    float unknown1B4;
    Ref<void> lastPoint;
    Ref<Material> material;
    u8 unknown1C0, unknown1C1[0x17];
    float boneLength, unknown1DC;
    float widthScale, widthScaler, widthOffset;
    float lifeShare;                                                         // 1 / how long a point lives, 1/s
    float textureRate, alphaScale;
    s32 unknown1F8;
    float heightScale;
    u8 unknown200, visible, localSpace, unknown203;                          // ?
    float unknown204;
    u8 unknown208[8];
    float fadeIn;
    float unknown214;
    u8 unknown218[0xC];
    float unknown224[3];
    u8 unknown230[0x14];
    Ref<const Waves> waves;
    Ref<void> vertices;
    u8 unknown24C, unknown24D[3];
    u32 unknown250, unknown254;
    Vec4 parameters, zScale[2];                                              // these are read by the shader
    Vec4 bones[2][kBonesInBlock];
    u32 boneParameters[2];
    u32 unknown790, unknown794;
    u8 unknown798[0x14];
};
AT(FoamTrail, widthAtStart, 0x184); AT(FoamTrail, strip, 0x190); AT(FoamTrail, unknown1A0, 0x1A0); AT(FoamTrail, unknown1B4, 0x1B4); AT(FoamTrail, material, 0x1BC);
AT(FoamTrail, boneLength, 0x1D8); AT(FoamTrail, lifeShare, 0x1EC); AT(FoamTrail, heightScale, 0x1FC); AT(FoamTrail, visible, 0x201); AT(FoamTrail, fadeIn, 0x210);
AT(FoamTrail, unknown224, 0x224); AT(FoamTrail, waves, 0x244); AT(FoamTrail, unknown250, 0x250); AT(FoamTrail, parameters, 0x258); AT(FoamTrail, bones, 0x288);
AT(FoamTrail, boneParameters, 0x788); AT(FoamTrail, unknown794, 0x794); static_assert(sizeof(FoamTrail) == 0x7AC);

// a text of the exe as a String, until the end of the block
struct Text : String {
    explicit Text(u32 literal) { call(fn::other::BSP_NativeString_Assign, this, {literal}); }                     // constructs it
    Text(u32 literal, s32 length) {
        construct();
        call(fn::other::BSP_NativeString_Resize, this, {length, 1});
        if (characters) call(fn::other::memcpy, 0, {characters, literal, this->length + 1});
    }
    ~Text() {
        if (!characters) return;
        void* const pool = call<void*>(fn::app::BSP_SizedStoragePool_GetSingleton, 0);
        call(fn::other::BSP_SizedStoragePool_ReturnBlock, pool, {characters, length + 1, 1});
    }
    Text(const Text&) = delete;
    Text& operator=(const Text&) = delete;
};

void setDefaults(FoamTrail* self) {
    self->points = self->unknown1A0 = {};
    self->unknown1AC = 0;
    self->unknown1B4 = 0.0f;
    self->lastPoint.address = 0;
    self->unknown1C0 = 1;
    self->boneLength = 10.0f;
    self->unknown1DC = 1.0f;
    self->widthScale = 4.0f;
    self->widthScaler = 1.5f;
    self->widthOffset = 0.14f;
    self->lifeShare = 1.0f / 6.0f;
    self->textureRate = 0.066f;
    self->alphaScale = 0.8f;
    self->unknown1F8 = 0;
    self->heightScale = 1.0f;
    self->unknown200 = 1;
    self->visible = self->localSpace = 0;
    self->unknown204 = self->unknown214 = 0.0f;
    for (float& value : self->unknown224) value = 0.0f;
    self->vertices.address = 0;
    self->unknown254 = 0;
    for (u32& parameter : self->boneParameters) parameter = 0;
    self->unknown790 = self->unknown794 = 0;
}

void makeMaterial(FoamTrail* self, void* shader, void* firstTexture, void* secondTexture) {
    Material* const memory = call<Material*>(fn::material::take, sizeof(Material));
    setRef(self->material, memory ? call<Material*>(fn::render::BSP_Material_ConstructWithEffect, memory, {shader}) : nullptr);
    call(fn::menu::setOwner, self->material, {self, 0});
    call(fn::material::setTextureSlot, self->material, {0, firstTexture});
    call(fn::material::setTextureSlot, self->material, {1, secondTexture});
}

// tells the shader where a parameter of this trail lies
u32 addParameter(FoamTrail* self, u32 literal, Vec4* values, s32 count) {
    const Text name(literal);
    return call(fn::render::floats4, self->material, {&name, values, count});
}
void addParameters(FoamTrail* self) {
    const String* const shader = call<String*>(fn::render::effectName, self->material->shader);
    if (shader->characters && call(fn::other::strstr, 0, {shader->characters, var::text::static_}) != 0) {
        addParameter(self, var::text::cParams0, &self->parameters, 1);
        return;
    }
    self->boneParameters[0] = addParameter(self, var::text::BoneData0, self->bones[0], kBonesInBlock);
    self->boneParameters[1] = addParameter(self, var::text::BoneData1, self->bones[1], kBonesInBlock);
    addParameter(self, var::text::cZScale0, &self->zScale[0], 1);
    addParameter(self, var::text::cZScale1, &self->zScale[1], 1);
}

// a mesh with vertices of its own and the indices of the strip
Mesh* makeMesh(FoamTrail* self, const StripMesh* strip) {
    constexpr int kLayoutSlot = 9, kMakeVerticesSlot = 23;                   // class tables of a vertex stream and of the renderer
    constexpr s32 kTriangleList = 4;                                         // D3DPT_TRIANGLELIST
    Mesh* const memory = call<Mesh*>(fn::menu::allocateMesh, sizeof(Mesh));
    Mesh* const mesh = memory ? call<Mesh*>(fn::menu::constructMesh, memory) : nullptr;

    void* const stream = call<void*>(fn::effects::vertexStream, strip->geometry, {0});
    void* const renderer = owners::renderer<Ref<void>>().get();
    const s32 vertexCount = strip->vertexCount;
    const u32 layout = callVirtual(stream, kLayoutSlot);
    setRef(self->vertices, callVirtual<void*>(renderer, kMakeVerticesSlot, {vertexCount, 1, layout}));
    call(fn::menu::setCorners, mesh, {0, self->vertices});
    call(fn::menu::setNumbers, mesh, {strip->geometry->indices});

    auto* const section = call<MeshSection*>(fn::menu::createSection, 0);
    section->primitiveKind = kTriangleList;
    section->firstVertex = 0;
    section->vertexCount = strip->vertexCount;
    section->firstIndex = 0;
    section->triangleCount = strip->triangleCount;
    call(fn::menu::rebuildLayout, section, {mesh});
    call(fn::section::setMaterial, section, {self->material});
    call(fn::menu::appendSection, mesh, {section});
    letGo(section);
    return mesh;
}

// BAD6F0
FoamTrail* constructTrail(FoamTrail* self, const Waves* waves, u32 /*root*/, void* firstTexture, void* secondTexture, StripMesh* strip) {
    constexpr float kAnyDistance = -1.0f;                                    // ? both limits of the mesh
    {
        const Text name(var::text::SkinedWaterTracer, 17);
        call(fn::effects::generatedModel, self, {&name});
    }
    self->table = var::rdata::rdata_D63FA0;
    setDefaults(self);
    setRef(self->waves, waves);
    self->unknown18C = strip->unknown08;
    setRef(self->strip, strip);
    hold(strip);
    call(fn::effects::BSP_NativeTracerPoints_Resize, &self->points, {self->strip->pointCount});

    makeMaterial(self, strip->shader.get(), firstTexture, secondTexture);
    addParameters(self);
    Mesh* const mesh = makeMesh(self, strip);
    call(fn::menu::setMesh, self, {0, mesh, kAnyDistance, kAnyDistance});
    call(fn::ship::initModel, self, {call(fn::other::BSP_TaggedLeaf_ReadDword0014_00b9a4b0, waves)});             // into the scene of the waves
    call(fn::render::modelBounds, self, {strip->bounds});
    if (mesh) letGo(mesh);
    self->unknown250 = 0;
    self->unknown24C = 1;
    return self;
}

// ---- the foam of one effect
struct SceneNode {
    u8 unknown000[0x5C];
    u32 flags;
    u8 unknown060[0x90];
    Matrix world;
};
AT(SceneNode, flags, 0x5C); AT(SceneNode, world, 0xF0);
struct PointEffect {
    u8 unknown000[0x50];
    float strengthPerSpeed, speed;                                           // ? both; speed: ahead above 0
    float unknown058;                                                        // ? handed to every point of the trail
    u8 unknown05C[0xC];
    Vec3 movement;                                                           // in the last sample
    u8 unknown074[0x9C];
    Ref<SceneNode> node;
};
AT(PointEffect, strengthPerSpeed, 0x50); AT(PointEffect, movement, 0x68); AT(PointEffect, node, 0x110);
struct FoamKind {                                                            // from the effect file
    u8 unknown00[0x20];
    s32 forwards, backwards;                                                 // the ways of the ship that make foam
    u8 unknown28[0x1C];
    float textureRate;
    u8 unknown48[0x10];
    float alphaScale, widthScale, heightScale;
    u8 unknown64[0x10];
    float fadeIn;
    float startDelay, startSpeed;                                            // starts after so many seconds faster than startSpeed
    float stopDelay, stopSpeed;                                              // stops after so many seconds slower than stopSpeed
    u8 unknown88[4];
    Ref<SampledCurve> width;                                                 // over the life of a point, 0 .. 1
    u8 unknown90[8];
    Ref<void> textures[2];
    u8 localSpace, unknownA1[3];
    Ref<StripMesh> strip;
    float widthOffset, widthScaler, boneLength;
    u8 unknownB4[4];
    float life;                                                              // of a point, s, at strengthPerSpeed 1
};
AT(FoamKind, forwards, 0x20); AT(FoamKind, textureRate, 0x44); AT(FoamKind, alphaScale, 0x58); AT(FoamKind, fadeIn, 0x74); AT(FoamKind, stopDelay, 0x80);
AT(FoamKind, width, 0x8C); AT(FoamKind, textures, 0x98); AT(FoamKind, localSpace, 0xA0); AT(FoamKind, strip, 0xA4); AT(FoamKind, widthOffset, 0xA8); AT(FoamKind, life, 0xB8);
struct FoamPart {
    u32 table;
    u8 unknown04[8];
    u8 isRunning, unknown0D[3];
    Ref<const PointEffect> effect;
    Ref<const FoamKind> kind;
    u8 unknown18[4];
    s32 isWaiting;                                                           // no trail made yet
    s32 startedForwards;
    float time, idleTime;                                                    // s; idleTime: since the last foam was gone
    float startTime, stopTime;                                               // s; startTime below 0: going astern
    Ref<FoamTrail> trail;
};
AT(FoamPart, isRunning, 0xC); AT(FoamPart, effect, 0x10); AT(FoamPart, isWaiting, 0x1C); AT(FoamPart, time, 0x24); AT(FoamPart, trail, 0x34);
struct Ocean { u8 unknown00[0xA8]; Ref<const Waves> waves; };
struct Game { u8 unknown0000[0x19EC]; u32 root; Ref<Ocean> ocean; };
AT(Ocean, waves, 0xA8); AT(Game, root, 0x19EC); AT(Game, ocean, 0x19F0);

constexpr float kAheadSpeed = 0.1f;                                          // above this speed the ship goes ahead
constexpr int kStopSlot = 12, kValueSlot = 2;                                // class tables of a part of an effect and of a curve

FoamTrail* newTrail(const FoamKind& kind) {
    void* const memory = call<void*>(fn::effects::BSP_NativeTracerPool_AllocateStaticRawSlot, sizeof(FoamTrail));
    if (!memory) return nullptr;
    const Game* const game = owners::game<Ref<Game>>().get();
    return call<FoamTrail*>(fn::effects::BSP_NativeTracer_Construct, memory, {game->ocean->waves, game->root, kind.textures[0], kind.textures[1], kind.strip});
}
// sic: without memory for a trail the exe sets the values of a null object, which ends the game
void startTrail(FoamPart* self, const FoamKind& kind) {
    {
        const Guard lock(&global<Lock>(var::data::data_F87684));             // of the memory pool of the trails
        setRef(self->trail, newTrail(kind));
    }
    const Ref<FoamTrail>& trail = self->trail;                               // read again for each call
    call(fn::effects::BSP_RegisteredType4Tracer_SetReciprocal, trail, {kind.life / (1.0f / self->effect->strengthPerSpeed) + 0.5f});
    call(fn::effects::BSP_RegisteredType4Tracer_SetLocalSpace, trail, {kind.localSpace});
    call(fn::render::BSP_RegisteredType4Tracer_SetTextureRate, trail, {kind.textureRate});
    call(fn::effects::BSP_RegisteredType4Tracer_SetAlphaScale, trail, {kind.alphaScale});
    call(fn::effects::BSP_RegisteredType4Tracer_SetWidthScale, trail, {kind.widthScale});
    call(fn::effects::BSP_RegisteredType4Tracer_SetWidthScaler, trail, {kind.widthScaler});
    call(fn::effects::BSP_RegisteredType4Tracer_SetWidthOffset, trail, {kind.widthOffset});
    call(fn::models::BSP_RegisteredType4Tracer_SetBoneLength, trail, {kind.boneLength});
    call(fn::effects::BSP_RegisteredType4Tracer_SetHeightScale, trail, {kind.heightScale});
    call(fn::effects::BSP_RegisteredType4Tracer_SetFadeIn, trail, {kind.fadeIn});
    const SampledCurve* const width = kind.width.get();
    const float atEnd = callVirtualFloat(width, kValueSlot, {1.0f}), atStart = callVirtualFloat(width, kValueSlot, {0.0f});
    call(fn::effects::BSP_RegisteredType4Tracer_SetWidthEndpoints, trail, {atStart, atEnd});
}

// counts how long the ship has been fast enough in a direction that makes foam
void waitForSpeed(FoamPart* self, const FoamKind& kind, float speed, float seconds) {
    const bool isFast = speed > kind.startSpeed, isAhead = speed > kAheadSpeed;
    float& time = self->startTime;
    if (isFast && isAhead && kind.forwards) time = (time < 0.0f ? 0.0f : time) + seconds;
    else if (isFast && !isAhead && kind.backwards) time = (time > 0.0f ? 0.0f : time) - seconds;
    else time = 0.0f;
    if (!(std::fabs(time) > kind.startDelay)) return;
    self->startedForwards = time > 0.0f;
    self->isWaiting = 0;
    startTrail(self, kind);
}

Matrix worldOf(const SceneNode* node) {
    constexpr u32 kWorldIsFreshFlag = 0x2;
    if (!(node->flags & kWorldIsFreshFlag)) call(fn::node::refreshWorld, node);
    return node->world;
}
void stepTrail(FoamPart* self, const PointEffect* effect, const Vec3& movement, float strength) {
    const float forPoints = effect->unknown058;
    const Matrix placed = worldOf(effect->node.get());
    const Matrix world = worldOf(self->effect->node.get());                  // asked for twice, as the exe does
    call(fn::models::BSP_SkinedWaterTracer_Update, self->trail, {&world, self->time, &placed.place, &movement, strength, forPoints});
}

void stopWhenSlow(FoamPart* self, const FoamKind& kind, float speed, float seconds) {
    self->stopTime = kind.stopSpeed > speed ? self->stopTime + seconds : 0.0f;
    // foam made astern ends at once when the ship goes ahead. Our patch of the exe at 872B3F: the original ended the foam of a ship that stopped for a moment, too
    const bool hasTurned = speed > kAheadSpeed && !self->startedForwards;
    if (!(self->stopTime > kind.stopDelay) && !hasTurned) return;
    self->isRunning = 0;
    callVirtual(self, kStopSlot);
}

// 872790
void updateFoam(FoamPart* self, float seconds, const void* /*camera*/) {
    const FoamKind& kind = *self->kind.get();
    const Vec3 movement = self->effect->movement;
    const float speed = self->effect->speed;
    self->time += seconds;
    if (self->isWaiting && self->isRunning) waitForSpeed(self, kind, speed, seconds);
    if (self->isWaiting) return;

    const PointEffect* const effect = self->effect.get();
    const float strength = effect->strengthPerSpeed * speed;
    if (self->trail) stepTrail(self, effect, movement, strength > 1.0f ? 1.0f : strength);
    if (self->isRunning == 1) stopWhenSlow(self, kind, speed, seconds);
    const bool isSeen = self->trail && call<bool>(fn::models::BSP_SkinedWaterTracer_IsComplete, self->trail);     // sic: that name is wrong, it answers false when all foam is gone
    self->idleTime = isSeen ? 0.0f : self->idleTime + seconds;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::fx::foamUpdate), "effects_foam_trail", "updateFoam", GAME_MEMBER(updateFoam)},
    {EXE_ROW(fn::effects::BSP_NativeTracer_Construct), "effects_foam_trail", "constructTrail", GAME_MEMBER(constructTrail)},
    {EXE_ROW(fn::effects::BSP_TracerParameterCurve_AppendPoint), "effects_foam_trail", "appendPoint", GAME_MEMBER(appendPoint)},
};
// K3 direct targets; none for foamUpdate: own/fx/ship_wake.cpp wraps that address
extern "C" const x32::Fn k3a_00BAC670 = GAME_MEMBER(appendPoint); extern "C" void k3_00BAC670(x32::Cpu& c) { k3a_00BAC670(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BAD6F0 = GAME_MEMBER(constructTrail); extern "C" void k3_00BAD6F0(x32::Cpu& c) { k3a_00BAD6F0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}  // namespace effects_foam_trail
