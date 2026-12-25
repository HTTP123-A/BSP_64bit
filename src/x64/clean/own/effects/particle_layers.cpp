#include "../../../d3d9/frame_audit.h"
#include "own/camera_input/lens.h"
// particle_layers.cpp - the particles of a model, layer by layer: their places, their order from far to near, and what a model gives back at its end.
#include "../shared/owners.h"
#include "effect_parts.h"
#include "flame_share.h"
#include "../weapons/missiles/missile_look_marks.h"
#include "../scene/camera.h"
#include "../scene/sprite_bounds.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../shared/limits.h"
#include "../scene/pools.h"
#include "../exe/addresses.h"

namespace effects { namespace exe = ::game::exe; }   // names of src/game/exe/exe.tsv
namespace hot::sprite {                                                   // camera_particles.cpp / sprite_jobs.h ([perf] particle_jobs)
int modeFor(int count);
long long oldLoopBegins();
void oldLoopEnded(int count, long long began);
int drawStore(void* particles, const void* rows, int count, const void* space, float scale, int (*oldCall)(void* particle, float share, const void* space, float scale));
}
namespace effects {

// ---- the store of a layer
void ParticleStore::construct(ParticleModel* owner, Layer* in, s32 most) {
    std::memset(static_cast<void*>(this), 0, offsetof(ParticleStore, instances));
    table = exe::vtable::StoreBase;
    setRef(model, owner);
    setRef(layer, in);
    if (most <= 0) return;
    rows.make(most);
    for (s32 i = 0; i < most; ++i) rows[i].place = static_cast<u16>(i);
    setRef(particles, allocateArray<Particle>(most));
    std::memset(static_cast<void*>(particles.get()), 0, static_cast<size_t>(most) * sizeof(Particle));
    room = most;
}
void ParticleStore::destroy() {
    table = exe::vtable::StoreBase;
    for (s32 i = 0; i < count; ++i) call(exe::fn::effects::endParticle, &at(i), {1});
    release(particles.get());
    particles.address = 0;
    room = 0;
    rows.end();
}
void ParticleStore::stopSome() {
    for (s32 i = 0; i < count;) {
        if (!at(i).kind->stops) { ++i; continue; }
        call(exe::fn::effects::endParticle, &at(i), {0});
        std::swap(rows[i], rows[--count]);
    }
}
// 0xB05420: the game's own quicksort (not stable). Ties must end in the same order as in the game, or another particle is drawn first.
// The pivot is read again from the middle row on every pass, after swaps; only the place and the depth move (unused02 stays).
static void sortFarthestFirst(ParticleRow* rows, s32 low, s32 high) {
    for (;;) {
        s32 i = low, j = high;
        const ParticleRow& middle = rows[(low + high) >> 1];
        do {
            const float pivot = middle.depth;
            while (rows[i].depth > pivot) ++i;
            while (pivot > rows[j].depth) --j;
            if (i > j) break;
            std::swap(rows[i].place, rows[j].place);
            std::swap(rows[i].depth, rows[j].depth);
            ++i, --j;
        } while (i <= j);
        if (low < j) sortFarthestFirst(rows, low, j);
        if (i >= high) return;
        low = i;
    }
}
void ParticleStore::sort(const Matrix& view) {
    for (s32 i = 0; i < count; ++i) {
        const Vec3 place = at(i).place;
        rows[i].depth = place.x * view.right.v.z + place.y * view.up.v.z + place.z * view.front.v.z + view.place.v.z;
    }
    if (rows.count > 1 && count >= 2) sortFarthestFirst(rows.items.get(), 0, count - 1);
}
namespace {
constexpr int kDraw = 10;
// the game's draw of one particle: the loop below for all of them, camera_particles.cpp drawStore for those it leaves to the game (lights, random pictures)
int drawOne(void* particle, float share, const void* space, float scale) {
    Particle& p = *static_cast<Particle*>(particle);
    return callVirtual<s32>(p.kind.get(), kDraw, {&p, share, 0, static_cast<const Matrix*>(space), scale});
}
}  // namespace
void ParticleStore::draw(const Matrix& view, float scale) {
    drawn = 0;
    if (room == 0) return;
    const LayerKind& kindOfLayer = *layer->kind.get();
    if (!kindOfLayer.unknown2C) return;
    if (kindOfLayer.isSorted) sort(view);
    const int mode = hot::sprite::modeFor(count);                         // [perf] particle_jobs: -1 = as before (sprite_jobs.h)
    if (mode > 0 && !x32::call_check) {                                   // the phases: big stores of sprites only, the same bytes as the loop below
        const Matrix space = model->space();
        const int total = hot::sprite::drawStore(particles.get(), rows.items.get(), count, &space, scale, drawOne);
        if (total >= 0) { drawn = total; return; }
    }
    const long long began = mode >= 0 ? hot::sprite::oldLoopBegins() : 0;
    s32 total = 0;                                                        // 0xB05550 writes the sum once, after the loop
    for (s32 i = 0; i < count; ++i) {
        const Matrix space = model->space();                              // made again for every particle, as the exe does
        Particle& p = at(i);
        total += drawOne(&p, p.share(), &space, scale);
    }
    drawn = total;
    if (mode >= 0) hot::sprite::oldLoopEnded(count, began);
}

// ---- a layer
void Layer::construct(ParticleModel* owner, LayerKind* newKind) {
    table = exe::vtable::LayerGroup;
    users = 1;
    setRef(model, owner);
    kind.address = 0;
    static_cast<Counted<LayerKind>&>(kind).set(newKind);
    store.address = 0;
    std::memset(unknown14, 0, sizeof(unknown14));
    living = 0;
}
void Layer::destroy() {
    table = exe::vtable::LayerGroup;
    if (store) callVirtual(store.get(), 1, {1});
    store.address = 0;
    static_cast<Counted<LayerKind>&>(kind).set(nullptr);
    call(exe::fn::counted::end, this);
}
s32 Layer::draw(const Matrix& view, float distance, float scale) {
    if (!store) return 0;
    opacity = std::min(model->opacity, kind->visibleAt(distance));
    if (opacity < kFaintest) return 0;
    store->draw(view, scale);
    return store->drawn;
}

// ---- a model
void ParticleModel::destroy() {
    sprites::buffers.erase(this);
    flame_share::forget(::game::addressOf(this));
    weapons::missile::look::forgetModel(::game::addressOf(this));
    table = ::game::exe::vtable::EffectsModel;
    if (emitters) {
        emitters->destroy();
        release(emitters.get());
    }
    for (Ref<Layer>& layer : layers) static_cast<Counted<Layer>&>(layer).set(nullptr);
    static_cast<Counted<SystemKind>&>(kind).set(nullptr);
    static_cast<Counted<CountedObject>&>(distortingMesh).set(nullptr);
    static_cast<Counted<CountedObject>&>(spriteMesh).set(nullptr);
    --global<s32>(exe::var::effects::modelCount);
    call(exe::fn::effects::forgetModel, owners::particleWorld<u32>(), {this});
    release(layers.items.get());
    layers = {};
    call(exe::fn::effects::endModel, this);
}
namespace {
using ModelPool = Pool<PoolBlock<sizeof(ParticleModel), 32>>;
void giveModel(ModelPool* pool, void* model) { pool->give(model); }
void giveBackModel(void* model) { giveModel(&global<ModelPool>(exe::var::effects::modelPool), model); }
void* newModelMemory() { return global<ModelPool>(exe::var::effects::modelPool).take(); }
ParticleModel* deleteModel(ParticleModel* model, u32 flags) {
    model->destroy();
    if (flags & 1) global<ModelPool>(exe::var::effects::modelPool).give(model);
    return model;
}
u32 typeOfModel() { return global<u32>(exe::var::effects::modelTypes); }
u32 nameOfModelType() { return global<u32>(exe::var::effects::modelTypes + 0x10); }
bool modelIsType(const ParticleModel*, u32 wanted) {                      // its own type and the three it comes from
    const u32* types = &global<u32>(exe::var::effects::modelTypes);
    return std::find(types, types + 4, wanted) != types + 4;
}

// ---- the world of particles: buffers and materials of all models
struct ParticleWorld { u8 unknown00[0x1C]; Ref<SceneNode> camera; u8 unknown20[4]; Ref<CountedObject> floatingMesh; Ref<FloatingCorner> nextFloating; u32 unknown2C; Ref<Lock> lock; };
FIELD_AT(ParticleWorld, floatingMesh, 0x24); FIELD_AT(ParticleWorld, lock, 0x30);
struct VertexStreamLayout { u8 unknown00[0xCC]; u32 cornerBytes; };
void goForward(ParticleWorld* world, s32 corners) {
    constexpr int kLayout = 9;
    if (!world->floatingMesh || !world->nextFloating) return;
    void* geometry = call<void*>(exe::fn::effects::geometry, world->floatingMesh, {0});
    const auto* layout = callVirtual<const VertexStreamLayout*>(call<void*>(exe::fn::effects::vertexStream, geometry, {0}), kLayout);
    world->nextFloating.address += layout->cornerBytes * static_cast<u32>(corners);
}
CountedObject* floatingMeshOf(const ParticleWorld* world) { return world->floatingMesh.get(); }

// ---- one picture: all corners go into the buffers of the model
constexpr s32 kMostSprites = game::limits::kMostSpritesPerBuffer;               // places in a buffer, shared/limits.h
constexpr int kLockStream = 4, kUnlockStream = 5;
void* openBuffer(CountedObject* mesh, s32 sprites) { return callVirtual<void*>(call<void*>(exe::fn::effects::vertexStream, mesh, {0}), kLockStream, {sprites * 4, 0, 0}); }
void closeBuffer(CountedObject* mesh) { callVirtual(call<void*>(exe::fn::effects::vertexStream, mesh, {0}), kUnlockStream); }
struct MeshPart { u8 unknown00[0x10]; s32 corners; u32 unknown14; s32 triangles; };
void setCount(CountedObject* mesh, s32 sprites) {
    if (!mesh) return;
    auto* part = call<MeshPart*>(exe::fn::effects::part, mesh, {0});
    part->corners = sprites * 4;
    part->triangles = sprites * 2;
}
// the glow over the fire of a missile (weapons/missiles/missile_look.h): two additive pictures more at the end of the model's sprites, in its middle. The game's
// own shader draws them, so they are hidden behind a ship or a hill and are seen by an upscaler as every other particle; deep in the haze: look::drawnAt
void addMissileGlow(ParticleModel* model, SceneNode* camera, int row) {
    namespace look = weapons::missile::look;
    const void* const found = findPicture("p_glow_add.tga");             // a soft disc in the atlas of the particles (43 effects of the game use it). tr_glow_add is in the atlas of the trace lines
    if (!found || !model->nextSprite) return;
    const auto& toTail = look::marks[row].toTail;
    const Vec3 place = model->world().place.v + Vec3{toTail[0].load(std::memory_order_relaxed), toTail[1].load(std::memory_order_relaxed), toTail[2].load(std::memory_order_relaxed)};
    const Matrix& eye = camera->world();
    const float depth = dot(place - eye.place.v, eye.front.v);
    const float focal = look::focalOf(global<s32>(exe::var::menu::screenHeight), optics::camera(camera).angle);
    look::Haze haze;
    float lowHaze = 0.0f, share = 1.0f;                                   // the low haze over the sea takes a share by the height alone
    Vec3 at = place;
    if (const void* const fog = optics::camera(camera).fog) {
        const auto& f = optics::fog(fog);
        haze = {f.start, f.end, f.density};
        const Vec3 way = place - eye.place.v;
        const float distance = length(way);
        if (distance > 1.0f && !look::marks[row].isBehindLand.load(std::memory_order_relaxed)) share = look::drawnAt(haze, distance) / distance;
        at = eye.place.v + way * share;
        if (f.height > 0.0f) lowHaze = f.verticalDensity * std::clamp((f.height - at.y) / f.height, 0.0f, 1.0f);
        lowHaze = std::max(lowHaze, look::hazeAt(haze, distance * share));
    }
    const look::Glows glows = look::glowsOf(static_cast<look::Flame>(look::marks[row].flame.load(std::memory_order_relaxed)), depth, focal,
                                            look::night.load(std::memory_order_relaxed), share, lowHaze);
    const Vec3 centre = model->isLocal ? model->world().pose().toLocal(at) : at;
    const Picture shown = pictureFrom(found);
    constexpr u16 kOne = 15360;                                          // 1 as a half float
    constexpr float kQuarter = 0.785398163f;
    constexpr float kAngles[4] = {-3.0f * kQuarter, -kQuarter, 3.0f * kQuarter, kQuarter};   // as camera_particles writeCorners
    SpriteCorner* corner = model->nextSprite.get();
    for (int i = 0; i < glows.count && model->spritesLeft > 0; ++i, --model->spritesLeft) {
        for (int k = 0; k < 4; ++k, ++corner) {
            const int u = k & 1 ? 2 : 0, v = k & 2 ? 1 : 3;
            *corner = {centre, kAngles[k], glows.picture[i].colour, {1.0f, 1.0f, 1.0f}, 0.0f,
                       shown.half[u], shown.half[v], shown.half[u], shown.half[v], glows.picture[i].size, 0.0f, 0, kOne};
        }
    }
    setRef(model->nextSprite, corner);
    if (glows.count) look::marks[row].glowDrawn.store(1, std::memory_order_relaxed);
}
void drawLayers(ParticleModel* model, const Matrix* view, float scale) {
    for (Ref<Layer>& layer : model->layers) layer->draw(*view, model->distance, scale);
}
}  // namespace
void ParticleModel::buildFrame(SceneNode* camera) {
    auto& world = *owners::particleWorld<Ref<ParticleWorld>>().get();
    opacity = callFloat(exe::fn::effects::modelFade, this, {camera}) * intensity;
    const int glowRow = weapons::missile::look::glowRowOf(::game::addressOf(this));   // the fire of a missile: room for its glow
    const s32 livingSprites = std::min(sprites, kMostSprites);
    sprites = std::min(sprites + (glowRow >= 0 ? weapons::missile::look::kGlowPictures : 0), kMostSprites);
    distorting = std::min(distorting, kMostSprites);
    nextSprite.address = nextDistorting.address = 0;
    if (sprites || distorting) {
        const Guard guard(world.lock.get());
        if (sprites) setRef(nextSprite, static_cast<SpriteCorner*>(openBuffer(spriteMesh.get(), sprites)));
        if (distorting) {
            setRef(nextDistorting, static_cast<SpriteCorner*>(openBuffer(distortingMesh.get(), distorting)));
            call(exe::fn::effects::showDistortion, owners::renderService<u32>(), {this, distortingMesh});
        }
    }
    nextFloating.address = floating ? world.nextFloating.address : 0;
    distortingLeft = distorting;
    spritesLeft = sprites;
    floatingLeft = floating;

    const Matrix& cameraView = *call<const Matrix*>(exe::fn::cameraInput::viewOfCamera, camera);
    const Matrix view = isLocal ? Matrix::of(this->world().pose().then(cameraView.pose())) : cameraView;
    const float viewAngle = optics::camera(camera).angle;                    // ?
    const auto firstSprite=nextSprite, firstDistorting=nextDistorting;
    drawLayers(this, &view, 1.0f / viewAngle);
    if (const float share = flame_share::of(::game::addressOf(this)); share < 1.0f) {   // [crew] fire_shrink: a fire under water, towards its foot
        const Vec3 foot = isLocal ? Vec3{0.0f, 0.0f, 0.0f} : this->world().place.v;
        flame_share::drawIn(firstSprite.get(), 4 * (sprites - spritesLeft), foot.x, foot.y, foot.z, share);
        flame_share::drawIn(firstDistorting.get(), 4 * (distorting - distortingLeft), foot.x, foot.y, foot.z, share);
    }
    if (glowRow >= 0) {
        constexpr float kStillWalked = 0.0036f;                           // scene_walk.cpp drawParticles leaves out what is fainter; the layers above are drawn from 0.004 on
        addMissileGlow(this, camera, glowRow);
        opacity = std::max(opacity, kStillWalked);
    }
    sprites::update(this, spriteMesh.get(), firstSprite.get(), isLocal || isFakeLocal ? 0 : sprites - spritesLeft);
    if (frameaudit::enabled && !isLocal) {
        const auto& eye=*reinterpret_cast<const game::Camera*>(camera);
        auto& row=frameaudit::scene().rows[frameaudit::camera(camera,eye.kind)];
        auto inspect=[&](const SpriteCorner* quad,int count) {
            if (!quad || !(eye.known & game::kPlanesKnown) || eye.planes.count>16) return;
            for (int i=0;i<count;++i,quad+=4) {
                ++row.n[frameaudit::Particles];
                for (int j=0;j<eye.planes.count;++j) {
                    const auto& p=eye.planes.entries[j].plane;
                    bool outside=true;
                    for (int k=0;k<4;++k) {
                        const auto& q=quad[k];
                        float radius=std::abs(q.along)+std::abs(q.across);
                        if (!(dot(p.normal,q.centre)+radius < p.distance)) { outside=false; break; }
                    }
                    if (outside) { ++row.n[frameaudit::Offscreen]; break; }
                }
            }
        };
        inspect(firstSprite.get(),sprites-spritesLeft);
        inspect(firstDistorting.get(),distorting-distortingLeft);
    }
    geometryIsReady = 1;
    if (sprites || distorting) {
        const Guard guard(world.lock.get());
        if (sprites) closeBuffer(spriteMesh.get());
        if (distorting) closeBuffer(distortingMesh.get());
    }
    const s32 drawnSprites = sprites - spritesLeft, drawnDistorting = distorting - distortingLeft;
    floating -= floatingLeft;
    if (floating) goForward(&world, floating * 4);
    setCount(spriteMesh.get(), drawnSprites);
    setCount(distortingMesh.get(), drawnDistorting);
    sprites = livingSprites;
}

namespace flame_share {
int ofEffect(std::uint32_t effect, float share) {
    struct ModelPart : Part { Ref<ParticleModel> model; };                // effect_running_parts.cpp
    const Effect& e = *Ref<Effect>{effect}.get();
    int models = 0;
    for (const auto* parts : {&e.running, &e.fading})
        for (s32 i = 0; i < parts->count; ++i) {
            const Part* const part = parts->items.get()[i].get();
            if (!part || part->type != Part::kModel || !static_cast<const ModelPart*>(part)->model) continue;
            set(static_cast<const ModelPart*>(part)->model.address, share);
            ++models;
        }
    return models;
}
}  // namespace flame_share

namespace {
void buildFrameForView(ParticleModel* model) { model->buildFrame(owners::particleWorld<Ref<ParticleWorld>>()->camera.get()); }
struct ShaderSet { u32 table; Ref<CountedObject> parts[11]; };
CountedObject* materialFor(const ShaderSet* set, bool isSoft, bool isLit) { return set->parts[1 + 2 * isSoft + isLit].get(); }
void destroyShaders(ShaderSet* set) {
    set->table = exe::vtable::ShaderSet;
    // AF12A0: the first one is let go with no test and kept, then the sixth, then the others in order
    CountedObject* first = set->parts[0].get();
    if (_InterlockedDecrement(reinterpret_cast<WinLong*>(&first->users)) == 0) callVirtual(first, 0);
    static_cast<Counted<CountedObject>&>(set->parts[5]).set(nullptr);
    for (int i = 1; i < 11; ++i)
        if (i != 5) static_cast<Counted<CountedObject>&>(set->parts[i]).set(nullptr);
    call(exe::fn::effects::shaderSetEnd, set);
}
struct TraceCorner { float unknown[12]; };
TraceCorner* copyTraceCorner(TraceCorner* to, const TraceCorner* from) { *to = *from; return to; }

// ---- the game's functions
ParticleStore* constructStoreBase(ParticleStore* store, ParticleModel* model, Layer* layer, s32 most) { store->construct(model, layer, most); return store; }
ParticleStore* constructStore(ParticleStore* store, ParticleModel* model, Layer* layer, s32 most) {
    store->construct(model, layer, most);
    store->table = exe::vtable::EffectsStore;
    store->instances.address = 0;
    return store;
}
void destroyStoreBase(ParticleStore* store) { store->destroy(); }
void destroyStore(ParticleStore* store) {
    store->table = exe::vtable::EffectsStore;
    static_cast<Counted<CountedObject>&>(store->instances).set(nullptr);
    store->destroy();
}
struct OwnedParticles { Ref<Particle> items; s32 room; };
void endParticles(OwnedParticles* particles) {
    release(particles->items.get());
    *particles = {};
}
ParticleRow* constructRow(ParticleRow* row) { row->place = 0; row->depth = 0.0f; return row; }
void makeRows(CountedArray<ParticleRow>* rows, s32 wanted) { rows->make(wanted); }
void endRows(CountedArray<ParticleRow>* rows) { rows->end(); }
void stopSome(ParticleStore* store) { store->stopSome(); }
void stopLayer(Layer* layer) { if (layer->store) layer->store->stopSome(); }
void drawStore(ParticleStore* store, const Matrix* view, float scale) { store->draw(*view, scale); }
Layer* constructLayer(Layer* layer, ParticleModel* model, LayerKind* kind) { layer->construct(model, kind); return layer; }
void destroyLayer(Layer* layer) { layer->destroy(); }
s32 drawLayer(Layer* layer, const Matrix* view, float distance, float scale) { return layer->draw(*view, distance, scale); }
void destroyModel(ParticleModel* model) { model->destroy(); }
void buildFrame(ParticleModel* model, SceneNode* camera) { model->buildFrame(camera); }

x32::Rep rows[] = {
    {0xAF0520, "particle_layers", "buildFrameForView", GAME_STDCALL(buildFrameForView)},
    {0xAF0540, "particle_layers", "goForward", GAME_MEMBER(goForward)},
    {0xAF10F0, "particle_layers", "materialFor", GAME_MEMBER(materialFor)},
    {0xAF1130, "particle_layers", "floatingMeshOf", GAME_MEMBER(floatingMeshOf)},
    {0xAF12A0, "particle_layers", "destroyShaders", GAME_MEMBER(destroyShaders)},
    {0xAF1C20, "particle_layers", "copyTraceCorner", GAME_MEMBER(copyTraceCorner)},
    {0xAF5AF0, "particle_layers", "typeOfModel", GAME_STDCALL(typeOfModel)},
    {0xAF5B00, "particle_layers", "nameOfModelType", GAME_STDCALL(nameOfModelType)},
    {0xAF5E90, "particle_layers", "drawLayers", GAME_MEMBER(drawLayers)},
    {0xAF60B0, "particle_layers", "giveModel", GAME_MEMBER(giveModel)},
    {0xAF62F0, "particle_layers", "giveBackModel", GAME_MEMBER(giveBackModel)},
    {0xAF6B60, "particle_layers", "newModelMemory", GAME_STDCALL(newModelMemory)},
    {0xAF63A0, "particle_layers", "buildFrame", GAME_MEMBER(buildFrame)},
    {0xAF6C50, "particle_layers", "destroyModel", GAME_MEMBER(destroyModel)},
    {0xAF6DA0, "particle_layers", "modelIsType", GAME_MEMBER(modelIsType)},
    {0xAF7F40, "particle_layers", "deleteModel", GAME_MEMBER(deleteModel)},
    {0xAFF570, "particle_layers", "stopLayer", GAME_MEMBER(stopLayer)},
    {0xAFF5F0, "particle_layers", "constructLayer", GAME_MEMBER(constructLayer)},
    {0xAFF7F0, "particle_layers", "drawLayer", GAME_MEMBER(drawLayer)},
    {0xAFF8C0, "particle_layers", "destroyLayer", GAME_MEMBER(destroyLayer)},
    {0xB04900, "particle_layers", "constructRow", GAME_MEMBER(constructRow)},
    {0xB04A80, "particle_layers", "endParticles", GAME_MEMBER(endParticles)},
    {0xB04B50, "particle_layers", "makeRows", GAME_MEMBER(makeRows)},
    {0xB04C40, "particle_layers", "endRows", GAME_MEMBER(endRows)},
    {0xB04E30, "particle_layers", "constructStoreBase", GAME_MEMBER(constructStoreBase)},
    {0xB04FC0, "particle_layers", "destroyStoreBase", GAME_MEMBER(destroyStoreBase)},
    {0xB05070, "particle_layers", "stopSome", GAME_MEMBER(stopSome)},
    {0xB053D0, "particle_layers", "constructStore", GAME_MEMBER(constructStore)},
    {0xB05550, "particle_layers", "drawStore", GAME_MEMBER(drawStore)},
    {0xB05730, "particle_layers", "destroyStore", GAME_MEMBER(destroyStore)},
};
extern "C" const x32::Fn k3a_00AF63A0 = GAME_MEMBER(buildFrame); extern "C" void k3_00AF63A0(x32::Cpu& c) { k3a_00AF63A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AFF5F0 = GAME_MEMBER(constructLayer); extern "C" void k3_00AFF5F0(x32::Cpu& c) { k3a_00AFF5F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AF10F0 = GAME_MEMBER(materialFor); extern "C" void k3_00AF10F0(x32::Cpu& c) { k3a_00AF10F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AF1130 = GAME_MEMBER(floatingMeshOf); extern "C" void k3_00AF1130(x32::Cpu& c) { k3a_00AF1130(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}  // namespace effects
