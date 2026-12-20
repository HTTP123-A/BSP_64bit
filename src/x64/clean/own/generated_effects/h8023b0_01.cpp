// by hand: fix_scene, 15.12.2026; the judge: weak
#include "own/auto/checked_iterators.h"
#include "h8023b0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h8023b0 {
namespace {
// 8023B0
constexpr u32 kPool = game::exe::var::data::data_F87478, kLightning = game::exe::var::ocean::lightning;
enum DeviceFunction { kGetDeclaration = 14, kGetLayout = 16, kMakeVertexBuffer = 23, kMakeIndexBuffer = 24, kGetTexture = 25 };
enum VertexBufferFunction { kLockVertices = 4, kUnlockVertices = 5 };
enum IndexBufferFunction { kLockIndices = 3, kUnlockIndices = 4 };
constexpr s32 kFormatIndex16 = 101, kTriangles = 4, kThunder = 75;
constexpr float kEverywhere[4] = {0.0f, 0.0f, 0.0f, 300000.0f};            // a ball

const char* textAt(u32 address) { return pointer<char>(address); }

RainModel* newModel() {
    void* room = exe::RainModelPool_Allocate(kPool);
    if (!room) return nullptr;
    OwnedString name;
    exe::NativeString_AssignText(&name, kText_RainModel);
    return exe::RainModel_Construct(room, &name);
}

float anywhere(float radius) {
    const float size = radius + radius;
    return exe::Random_UniformFloatRange(0.0f, size) - size * 0.5f;
}

void scatterDrops(RainModel* model, const RainParameters& rain, s32 count) {
    Drops& drops = model->drops;
    exe::Drops_Resize(&drops, count, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    for (u32 i = 0; drops.first && i < u32(s32(drops.last.address - drops.first.address) / 20); ++i) {
        checked::checkIndex<20>(&drops, i);
        auto* drop = advance(drops.first, s32(i * 20));
        drop->speed = exe::Random_UniformFloatRange(0.0f, rain.speedSpread) + rain.speed;
        checked::checkIndex<20>(&drops, i);
        drop = advance(drops.first, s32(i * 20));
        drop->length = exe::Random_UniformFloatRange(0.0f, rain.lengthSpread) + rain.length;
        checked::checkIndex<20>(&drops, i);
        drop = advance(drops.first, s32(i * 20));
        drop->place.y = anywhere(rain.boxRadius);
        checked::checkIndex<20>(&drops, i);
        drop = advance(drops.first, s32(i * 20));
        drop->place.x = anywhere(rain.boxRadius);
        checked::checkIndex<20>(&drops, i);
        drop = advance(drops.first, s32(i * 20));
        drop->place.z = anywhere(rain.boxRadius);
    }
}

IndexBuffer* makeIndices(Geometry* geometry, s32 count) {
    auto* buffer = callVirtual<IndexBuffer*>(g_device.get(), kMakeIndexBuffer, {count * 2 * 3, 1, kFormatIndex16});
    exe::Geometry_SetIndexStream(geometry, buffer);
    auto* index = callVirtual<u16*>(buffer, kLockIndices, {0, 0, 0});
    for (s32 i = 0; i < count; ++i) {
        for (const s32 corner : {0, 1, 2, 0, 2, 3}) *index++ = u16(4 * i + corner);
    }
    callVirtual(buffer, kUnlockIndices);
    return buffer;
}

// four corners for each drop, all at its place: the shader makes the streak
void fillVertices(VertexBuffer* buffer, const Drops& drops, const RainParameters& rain, s32 count) {
    auto* vertex = callVirtual<RainVertex*>(buffer, kLockVertices, {0, 0, 0});
    constexpr float kCorners[4][2] = {{0.0f, 0.0f}, {1.0f, 0.0f}, {1.0f, 1.0f}, {0.0f, 1.0f}};
    const float highestSpeed = rain.speedSpread + rain.speed;
    const float x = rain.wind.x * rain.wind.x, y = rain.wind.y * rain.wind.y, z = rain.wind.z * rain.wind.z;
    const float square = x + y + z;
    const float gust = std::sqrt(square) / 5.0f;
    for (s32 i = 0; i < count; ++i) {
        Vec3 wind = rain.wind;
        wind.x += exe::Random_UniformFloatRange(-gust, gust);
        wind.z += exe::Random_UniformFloatRange(-gust, gust);
        for (const auto& corner : kCorners) {
            checked::checkIndex<20>(&drops, i);
            vertex->place = advance(drops.first, s32(u32(i) * 20))->place;
            vertex->color = rain.color;
            checked::checkIndex<20>(&drops, i);
            const float part = advance(drops.first, s32(u32(i) * 20))->speed / highestSpeed;
            vertex->wind = {part * wind.x, wind.y * part, part * wind.z};
            vertex->u = corner[0];
            vertex->v = corner[1];
            checked::checkIndex<20>(&drops, i);
            vertex->width = advance(drops.first, s32(u32(i) * 20))->length * corner[0];
            checked::checkIndex<20>(&drops, i);
            vertex->height = advance(drops.first, s32(u32(i) * 20))->speed * -corner[1];
            ++vertex;
        }
    }
    callVirtual(buffer, kUnlockVertices);
}

void registerValue(Material* material, u32 name, Word value) {
    const OwnedString text(textAt(name));
    exe::Material_RegisterFloatParameter(material, &text, value);
}
void registerVector(Material* material, u32 name, const float* values) {
    const OwnedString text(textAt(name));
    exe::Material_RegisterFloat3Parameter(material, &text, values);
}

Material* makeMaterial(RainModel* model, const RainParameters& rain) {
    Material* material{};
    {
        const OwnedString name(textAt(kText_rain_mshd));
        material = exe::Material_CreateForEffectName(&name);
    }
    registerValue(material, kText_cLightningIntensity, kLightning);
    registerVector(material, kText_unitspeed, model->unitSpeed);
    registerValue(material, kText_time, &model->time);
    registerVector(material, kText_box_center, model->boxCenter);
    registerValue(material, kText_box_radius, &model->parameters.boxRadius);
    if (rain.texture.length != 0) {
        auto* texture = callVirtual<Texture*>(g_device.get(), kGetTexture, {&rain.texture, 0});
        exe::Material_SetTextureSlot(material, 0, texture);
        letGo(texture);
    }
    return material;
}

void addSection(Geometry* geometry, Declaration* declaration, Material* material, s32 dropCount) {
    void* room = exe::DrawSectionPool_AllocateStaticSlot();
    DrawSection* section = room ? exe::DrawSection_Construct(room) : nullptr;
    VertexStreams streams{};
    streams.declarations[0].address = addressOf(declaration);
    streams.count = 1;
    auto* layout = callVirtual<VertexLayout*>(g_device.get(), kGetLayout, {&streams});
    exe::DrawSection_AppendVertexStream(section, exe::Geometry_GetVertexStream(geometry, 0));
    exe::DrawSection_SetVertexLayout(section, layout);
    letGo(layout);
    letGo(declaration);
    exe::DrawSection_SetMaterial(section, material);
    letGo(material);
    exe::Geometry_AppendDrawSection(geometry, section);
    section->primitiveType = kTriangles;
    section->firstVertex = 0;
    section->firstIndex = 0;
    section->primitiveCount = dropCount * 2;
    section->vertexCount = s32(s64(float(g_vertexCount >> 2) * g_unitsPerDrop * 4.0));
    exe::MeshElement_SetBounds(section, kEverywhere);
    exe::MeshObject_ClearDrawSectionOwners(geometry);
    exe::Geometry_AppendDrawSection(geometry, section);
    letGo(section);
    letGo(geometry);
}

void moveToCamera(RainModel* model) {
    model->cameraWay = {};
    PlayerCamera* camera = g_game->playerCamera.get();
    if ((camera->flags & 2) == 0) exe::Transform_RefreshWorldMatrix(camera);
    model->cameraPlace = camera->place;
}

void assign(Ref<Effect>& to, Ref<Effect> from) {
    Effect* before = to.get();
    if (before == from.get()) return;
    to = from;
    hold(from.get());
    letGo(before);
}
void acquire(Ref<Effect>& to, u32 name) {
    const OwnedString text(textAt(name));
    Ref<Effect> handle{};
    assign(to, *exe::EffectHandle_AcquireByName(&handle, &text, 1));
    letGo(handle.get());
}

RainModel* RainEmitter_Build(const RainParameters* self) {
    RainModel* model = newModel();
    exe::RainModelParams_Assign(&model->parameters, self);
    const s32 count = s32(self->dropCount);
    scatterDrops(model, *self, count);

    void* room = exe::MeshObject_AllocationContextEntry();
    Geometry* geometry = room ? exe::MeshObject_Construct(room) : nullptr;
    exe::GeneratedModel_SetGeometry(model, 0, geometry, -1.0f, -1.0f);
    exe::NativeParticleGeometry_SetBounds(geometry, kEverywhere);
    Declaration* declaration{};
    {
        const OwnedString name(textAt(kText_pf43ccuf42uf42uf43_mvfm));
        declaration = callVirtual<Declaration*>(g_device.get(), kGetDeclaration, {&name});
    }
    g_vertexCount = count * 4;
    g_unitsPerDrop = 1.0f;
    auto* vertexBuffer = callVirtual<VertexBuffer*>(g_device.get(), kMakeVertexBuffer, {g_vertexCount, 1, declaration});
    exe::Geometry_SetVertexStream(geometry, 0, vertexBuffer);
    auto* indexBuffer = makeIndices(geometry, count);
    fillVertices(vertexBuffer, model->drops, *self, count);
    letGo(indexBuffer);
    letGo(vertexBuffer);
    addSection(geometry, declaration, makeMaterial(model, *self), count);

    exe::Node_PropagateRootRegistration(model, g_game->scene);
    moveToCamera(model);
    Ref<Effect> thunder{};
    assign(model->thunder, *exe::EffectHandle_Acquire(&thunder, kThunder, 1));
    letGo(thunder.get());
    acquire(model->cloud, kText_RainCloud);
    acquire(model->splashes, kText_RainSplashes);
    return model;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::effects::BSP_RainEmitter_Build), "auto_effects", "RainEmitter_Build", GAME_MEMBER(RainEmitter_Build)},
};
extern "C" const x32::Fn k3a_008023B0 = GAME_MEMBER(RainEmitter_Build); extern "C" void k3_008023B0(x32::Cpu& c) { k3a_008023B0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
