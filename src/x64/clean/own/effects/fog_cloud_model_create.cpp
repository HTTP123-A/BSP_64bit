// by hand: fix_scene, 15.12.2026; the judge: proven
#include "fog_cloud_model_create_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::effects_fog_cloud_model_create {
namespace {
// 6F1440
enum DeviceFunction { kGetDeclaration = 14, kGetEffect = 18, kMakeVertexBuffer = 23, kMakeIndexBuffer = 24, kGetTexture = 25 };
enum VertexBufferFunction { kLockVertices = 4, kUnlockVertices = 5 };
enum IndexBufferFunction { kLockIndices = 3, kUnlockIndices = 4 };
constexpr s32 kCorners = 4, kIndices = 6, kFormatIndex16 = 101, kTriangles = 4;
constexpr float kHalfSize = 10.0f;

FogCloudModel* newModel() {
    auto* model = exe::FogCloudModelPool_AllocateSlot(game::exe::var::data::data_E199B0);
    if (!model) return nullptr;
    OwnedString name;
    exe::NativeString_AssignText(&name, game::exe::var::text::Tej);
    exe::GeneratedModel_Construct(model, &name);
    model->vtable = game::exe::var::rdata::rdata_CFAD10;
    return model;
}

// a square of 20 m at one height
void fillSquare(Geometry* geometry, float height, s32 color) {
    Declaration* declaration{};
    {
        const OwnedString name(pointer<char>(game::exe::var::text::simplecolor_mvfm));
        declaration = callVirtual<Declaration*>(g_device.get(), kGetDeclaration, {&name});
    }
    auto* vertexBuffer = callVirtual<VertexBuffer*>(g_device.get(), kMakeVertexBuffer, {kCorners, 1, declaration});
    letGo(declaration);
    exe::Geometry_SetVertexStream(geometry, 0, vertexBuffer);
    auto* indexBuffer = callVirtual<IndexBuffer*>(g_device.get(), kMakeIndexBuffer, {kIndices, 1, kFormatIndex16});
    exe::Geometry_SetIndexStream(geometry, indexBuffer);

    auto* index = callVirtual<u16*>(indexBuffer, kLockIndices, {0, 0, 0});
    for (const u16 corner : {0, 1, 2, 0, 2, 3}) *index++ = corner;
    callVirtual(indexBuffer, kUnlockIndices);

    auto* vertex = callVirtual<CloudVertex*>(vertexBuffer, kLockVertices, {0, 0, 0});
    for (s32 i = 0; i < kCorners; ++i) {
        const bool isRight = i == 1 || i == 2, isFar = i >= 2;
        vertex[i].place = {isRight ? kHalfSize : -kHalfSize, isFar ? kHalfSize : -kHalfSize, height};
        vertex[i].color = color;
        vertex[i].u = isRight ? 1.0f : 0.0f;
        vertex[i].v = isFar ? 1.0f : 0.0f;
    }
    callVirtual(vertexBuffer, kUnlockVertices);
}

Material* newMaterial() {
    s32 effect{};
    {
        const OwnedString name(pointer<char>(game::exe::var::text::alphachannel_mshd));
        effect = callVirtual<s32>(g_device.get(), kGetEffect, {&name});
    }
    auto* room = exe::Material_AllocateRawSlot();
    Material* material = room ? exe::Material_ConstructWithEffect(room, effect) : nullptr;
    s32 texture{};
    {
        const OwnedString name(pointer<char>(game::exe::var::text::cloud_dds));
        texture = callVirtual<s32>(g_device.get(), kGetTexture, {&name, 0});
    }
    exe::Material_SetTextureSlot(material, 0, texture);
    return material;
}

FogCloudModel* FogCloudModel_Create(float height, s32 color) {
    auto* model = newModel();
    auto* geometryRoom = exe::MeshObject_AllocationContextEntry();
    Geometry* geometry = geometryRoom ? exe::MeshObject_Construct(geometryRoom) : nullptr;
    exe::GeneratedModel_SetGeometry(model, 0, geometry, -1.0f, -1.0f);
    fillSquare(geometry, height, color);
    Material* material = newMaterial();
    auto* sectionRoom = exe::DrawSectionPool_AllocateStaticSlot();
    DrawSection* section = sectionRoom ? exe::DrawSection_Construct(sectionRoom) : nullptr;
    exe::DrawSection_SetMaterial(section, material);
    exe::Geometry_AppendDrawSection(geometry, section);

    auto* first = exe::MeshObject_GetElement(geometry, 0);
    first->primitiveType = kTriangles;
    first->firstVertex = 0;
    first->firstIndex = 0;
    first->vertexCount = kCorners;
    first->primitiveCount = kIndices / 3;
    exe::MeshObject_ClearDrawSectionOwners(geometry);
    exe::Geometry_AppendDrawSection(geometry, first);
    exe::Node_PropagateRootRegistration(model, g_game->root);
    return model;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::BSP_FogCloudModel_Create), "effects_fog_cloud_model_create", "FogCloudModel_Create", GAME_STDCALL(FogCloudModel_Create)},
};
extern "C" const x32::Fn k3a_006F1440 = GAME_STDCALL(FogCloudModel_Create); extern "C" void k3_006F1440(x32::Cpu& c) { k3a_006F1440(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
