// particle_model_construct.cpp - a new running particle system: the model in the scene with its two meshes (sprites, and pictures that bend what is
// behind them), each with a material and corners that are written anew every frame, then its layers and its flying emitters.
#include "particle_model.h"
#include "../shared/owners.h"
#include "../render/render_calls.h"
#include "../hot_entry.h"
#include "../guest_field.h"
#include <algorithm>
#include <cstring>

namespace effects_particle_model_construct {
namespace {
using namespace ::game;
using namespace ::effects;
namespace exe = ::game::exe;
namespace text = ::game::exe::var::text;
using render::Material;
using render::Section;
using render::Texture;
using render::VertexStream;

// ---- counted objects, through the game's imports; function 0 of the class table deletes
void addUser(CountedObject* object) { call(global<u32>(exe::var::imports::interlockedIncrement), 0, {&object->users}); }
void dropUser(CountedObject* object) {
    if (object && call<s32>(global<u32>(exe::var::imports::interlockedDecrement), 0, {&object->users}) == 0) callVirtual(object, 0);
}
template <class T> T* newObject() { return call<T*>(exe::fn::crt::newMemory, 0, {static_cast<u32>(sizeof(T))}); }

// ---- what all particle models share
u32 resources() { return global<u32>(owners::particleShadersPlace()); }
void* renderer() { return owners::renderer<Ref<void>>().get(); }
struct ShadowService { u32 table; float depthSampleOffset[2]; };
Ref<ShadowService> shadows() { return owners::renderService<Ref<ShadowService>>(); }
Texture* shadowOfMap() { return call<Texture*>(exe::fn::effects::mapShadow, shadows()); }
Texture* shadowOfShips() { return call<Texture*>(exe::fn::effects::shipShadow, shadows()); }

// ---- values of the model that the shaders read for themselves
struct ParameterName : String {                                           // one of the exe's texts as a string of the game
    explicit ParameterName(u32 text) {
        const char* const letters = x32::gp<const char>(text);
        construct();
        call(exe::fn::other::BSP_NativeString_Resize, this, {static_cast<s32>(std::strlen(letters)), true});
        if (characters) call(exe::fn::other::memcpy, 0, {characters, letters, length + 1});
    }
    ~ParameterName() {
        if (!characters) return;
        void* const pool = call<void*>(exe::fn::app::BSP_SizedStoragePool_GetSingleton, 0);
        call(exe::fn::other::BSP_SizedStoragePool_ReturnBlock, pool, {characters, length + 1, true});
    }
    ParameterName(const ParameterName&) = delete;
    ParameterName& operator=(const ParameterName&) = delete;
};
void bindMatrix(Material* material, u32 text, const Matrix& value) {
    const ParameterName name(text);
    call(exe::fn::render::matrix, material, {&name, &value});
}
void setToIdentity(Matrix& matrix) {
    const Matrix identity = Matrix::of({{{1, 0, 0}, {0, 1, 0}, {0, 0, 1}}, {0, 0, 0}});
    call(exe::fn::other::BSP_Matrix_Copy4x4X87, &matrix, {&identity});
}
void bindMatrices(ParticleModel* self, Material* material) {
    if (!self->isLocal) {
        setToIdentity(self->lastWorld);
        setToIdentity(self->lastInverse);
    }
    bindMatrix(material, text::cCustWorldMat, self->lastWorld);
    bindMatrix(material, text::cCustInvWorldMat, self->lastInverse);
}

// ---- a mesh with one section
// `mesh` is a place in the model: as the exe, it is read again for every call
void shareIndexes(const Ref<CountedObject>& mesh) {
    const u32 indexes = call(exe::fn::files::BSP_NativeParticleResources_GetIndexStream, resources());
    call(exe::fn::menu::setNumbers, mesh, {indexes});
}
Section* newEmptySection() {
    Section* const section = call<Section*>(exe::fn::menu::createSection, 0);
    section->primitive = render::kTriangleList;
    section->baseVertex = section->vertexCount = section->firstIndex = section->primitiveCount = 0;
    return section;
}
void* roomForMaterial() {
    constexpr u32 kMaterialBytes = 272;
    return call<void*>(exe::fn::material::take, kMaterialBytes);
}
Material* copyInto(void* room, Material* from) { return call<Material*>(exe::fn::material::copyConstruct, room, {from}); }
Material* newSpriteMaterial(const SystemKind& kind) {
    void* const room = roomForMaterial();
    if (!room) return nullptr;
    return copyInto(room, call<Material*>(exe::fn::render::BSP_NativeParticleResources_GetMaterialVariant, resources(), {kind.lightsPixels, kind.isSoft}));
}
Material* newDistortingMaterial() {
    void* const room = roomForMaterial();
    if (!room) return nullptr;
    return copyInto(room, call<Material*>(exe::fn::render::BSP_NativeParticleResources_GetSecondaryMaterial, resources()));
}
// a stream for the corners, and the section into the mesh; the mesh holds both from now on
void finishMesh(const Ref<CountedObject>& mesh, Section* section) {
    constexpr int kCreateVertexStream = 23;
    constexpr u32 kNoCornersYet = 0, kForOneFrameFlag = 0x1000;           // their number is known in each frame only
    void* const device = renderer();
    const u32 layout = call(exe::fn::render::BSP_NativeParticleResources_GetVertexDescriptor, resources());
    auto* const corners = callVirtual<VertexStream*>(device, kCreateVertexStream, {kNoCornersYet, kForOneFrameFlag, layout});
    call(exe::fn::menu::setCorners, mesh, {0, corners});
    dropUser(corners);
    call(exe::fn::menu::rebuildLayout, section, {mesh});
    call(exe::fn::menu::appendSection, mesh, {section});
    dropUser(section);
}

void makeSprites(ParticleModel* self, const SystemKind& kind) {
    constexpr float kKeepDetail = -1.0f;                                  // ? the range of sizes at which the mesh is drawn: as the mesh has it
    setRef<CountedObject>(self->spriteMesh, render::newGeometry());
    call(exe::fn::menu::setMesh, self, {0, self->spriteMesh, kKeepDetail, kKeepDetail});
    shareIndexes(self->spriteMesh);
    Section* const section = newEmptySection();
    Material* const material = newSpriteMaterial(kind);
    render::setTexture(material, 1, shadowOfMap());
    render::setTexture(material, 2, shadowOfShips());
    call(exe::fn::section::setMaterial, section, {material});
    bindMatrices(self, material);
    {
        const ParameterName name(text::cColorBurn);
        call(exe::fn::effects::numberOfMaterial, material, {&name, guestField(self->kind, offsetof(SystemKind, colourBurn))});
    }
    {
        const ParameterName name(text::cDepthSampleOffset);
        call(exe::fn::material::registerFloat2Parameter, material, {&name, shadows()->depthSampleOffset});
    }
    dropUser(material);
    finishMesh(self->spriteMesh, section);
}
void makeDistorting(ParticleModel* self) {                                // drawn by the pass that bends the picture, not a mesh of the model
    setRef<CountedObject>(self->distortingMesh, render::newGeometry());
    shareIndexes(self->distortingMesh);
    Section* const section = newEmptySection();
    Material* const material = newDistortingMaterial();
    render::setTexture(material, 1, shadowOfShips());
    call(exe::fn::section::setMaterial, section, {material});
    bindMatrices(self, material);
    dropUser(material);
    finishMesh(self->distortingMesh, section);
}

// ---- layers and emitters
Layer* newLayer(ParticleModel* self, LayerKind* kind) {
    Layer* const memory = newObject<Layer>();
    return memory ? call<Layer*>(exe::fn::effects::BSP_NativeParticleEmitter_Construct, memory, {self, kind}) : nullptr;
}
void append(Array<Ref<Layer>>& layers, Layer* layer) {
    if (layers.count == layers.capacity) call(exe::fn::effects::BSP_NativeParticleEmitterPointers_Reserve, &layers, {std::max(layers.capacity * 2, 1)});
    if (Ref<Layer>* const place = layers.place(layers.count)) setRef(*place, layer);
    ++layers.count;
}
EmitterPool* newEmitters(ParticleModel* self) {
    EmitterPool* const memory = newObject<EmitterPool>();
    return memory ? call<EmitterPool*>(exe::fn::models::BSP_NativeParticleModelArrays_Construct, memory, {self, self->kind->mostEmitters}) : nullptr;
}

struct Unknown1E4 { float unknown1E4, unknown1E8; s32 unknown1EC; };      // ?
static_assert(offsetof(ParticleModel, unknown1E4) == 0x1E4 && sizeof(Unknown1E4) == sizeof(ParticleModel::unknown1E4));
static_assert(offsetof(ParticleModel, unknown1A6) == 0x1A6 && offsetof(ParticleModel, unknown1FC) == 0x1FC && offsetof(ParticleModel, lastWorld) == 0x218);

// AF74A0
ParticleModel* construct(ParticleModel* self, SystemKind* kind) {
    constexpr u32 kViews = 27;                                            // bit set: every view but the shadows (hot::kShadow)
    constexpr float kMostNumber = 10000.0f;
    call(exe::fn::effects::generatedModel, self, {&kind->name});
    self->table = exe::vtable::EffectsModel;
    self->layers = {};
    self->intensity = 1.0f;
    self->isRunning = 1;
    self->hasStarted = 0;
    auto& unknown = reinterpret_cast<Unknown1E4&>(self->unknown1E4);
    unknown.unknown1E4 = 0.0f;
    setRef(self->kind, kind);
    call(exe::fn::effects::BSP_NativeParticleVariant_Prepare, kind);
    addUser(kind);
    setToIdentity(self->startMatrix);
    self->isLocal = self->kind->isLocal;
    self->isFakeLocal = self->kind->isFakeLocal;

    makeSprites(self, *kind);
    makeDistorting(self);

    self->time = self->timeLeft = 0.0f;
    self->distance = 0.0f;
    self->stepTime = 1.0f / static_cast<float>(self->kind->stepsPerSecond);
    for (s32 i = 0; i < self->kind->layerCount; ++i) append(self->layers, newLayer(self, self->kind->layers[i].get()));
    setRef(self->emitters, newEmitters(self));

    std::memset(&self->unknown1A6[2], 0, 8);                              // ? two words, 1A8 and 1AC
    ++global<s32>(exe::var::effects::modelCount);
    self->opacity = 1.0f;
    self->geometryIsReady = 0;
    unknown.unknown1E8 = 1.0f;
    unknown.unknown1EC = 0;
    self->distorting = self->sprites = self->floating = 0;
    self->unknown1FC = static_cast<u32>(static_cast<s32>(randomBetween(0.0f, kMostNumber)));               // ? a number by chance
    auto* const node = reinterpret_cast<hot::Node*>(self);
    node->views = kViews;
    for (hot::Node* child = node->firstChild.get(); child; child = child->next.get()) call(exe::fn::models::BSP_NativeNode_SetHierarchyMask, child, {kViews});
    call(exe::fn::models::BSP_FoliageGroupManager_RegisterWeakModel, owners::particleWorld<Ref<void>>(), {self});
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::effects::NativeParticleModel_Construct), "effects_particle_model_construct", "construct", GAME_MEMBER(construct)},
};
const bool installed = install(rows);
}  // namespace
}  // namespace effects_particle_model_construct
