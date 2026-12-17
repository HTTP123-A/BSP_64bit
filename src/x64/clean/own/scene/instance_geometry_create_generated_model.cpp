// by hand: fix_scene, 15.12.2026; the judge: proven
#include "instance_geometry_create_generated_model_calls.h"

namespace game::scene_instance_geometry_create_generated_model {
namespace {
// B4C8D0
GeneratedModel* InstanceGeometry_CreateGeneratedModel(InstanceGeometry* self, InstanceGenerator* instanceGenerator, Object_3* object, Object_4* object2) {
    auto* allocateCanonicalSlot = exe::NativeModelPool_AllocateCanonicalSlot();
    GeneratedModel* construct{};
    if (!allocateCanonicalSlot) {
        construct = nullptr;
    }
    else {
        construct = exe::GeneratedModel_Construct(allocateCanonicalSlot, self);
    }
    auto* allocationContextEntry = exe::MeshObject_AllocationContextEntry();
    Geometry* construct2{};
    if (!allocationContextEntry) {
        construct2 = nullptr;
    }
    else {
        construct2 = exe::MeshObject_Construct(allocationContextEntry);
    }
    exe::GeneratedModel_SetGeometry(construct, 0, construct2, -1.0f, -1.0f);
    auto* object_8 = g_F8D394.get();
    auto* result = callVirtual<Object_9*>(object_8, 23, {0, 4096, exe::InstanceGenerator_GetInstanceDeclaration(instanceGenerator)});
    exe::Geometry_SetVertexStream(construct2, 0, object2->field_3C);
    exe::Geometry_SetVertexStream(construct2, 1, result);
    result->field_54 = INT32_MIN;
    letGo(result);
    auto* allocateRawSlot = exe::Material_AllocateRawSlot();
    Object_11* cloneConstruct{};
    if (!allocateRawSlot) {
        cloneConstruct = nullptr;
    }
    else {
        cloneConstruct = exe::Material_CloneConstruct(allocateRawSlot, object2->field_20);
    }
    exe::Geometry_SetIndexStream(construct2, object->field_60);
    auto* create = exe::DrawSection_Create();
    create->primitiveType = object2->field_8;
    create->threshold = object2->field_C;
    create->actualFileTypeIds0109db58 = object2->field_14;
    create->depth = object2->field_18;
    create->adoptedSubstreams = object2->field_10;
    exe::DrawSection_SetMaterial(create, cloneConstruct);
    exe::Geometry_AppendDrawSection(construct2, create);
    exe::DrawSection_AppendVertexStream(create, exe::Geometry_GetVertexStream(construct2, 0));
    exe::DrawSection_AppendVertexStream(create, exe::Geometry_GetVertexStream(construct2, 1));
    exe::DrawSection_SetVertexLayout(create, exe::InstanceGenerator_GetCombinedLayout(instanceGenerator));
    const s32 global_CE2220 = g_CE2220;
    if (cloneConstruct && call<s32>(u32(global_CE2220), 0, {advance(cloneConstruct, 4)}) == 0) callVirtual(cloneConstruct, 0);
    if (call<s32>(u32(global_CE2220), 0, {&create->references}) == 0) callVirtual(create, 0 /* InvokeDeletingDestructor */);
    if (construct2 && call<s32>(u32(global_CE2220), 0, {&construct2->field_4}) == 0) callVirtual(construct2, 0);
    return construct;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::InstanceGeometry_CreateGeneratedModel), "scene_instance_geometry_create_generated_model", "InstanceGeometry_CreateGeneratedModel", GAME_REGISTERS(InstanceGeometry_CreateGeneratedModel)},
};
const bool installed = install(rows);
}  // namespace
}
