// xrenderb4c700y_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrenderb4c700y_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xrenderb4c700y {
namespace {
// B4C700
GeneratedModel* D3D9Renderer_CreateGeneratedModel(D3D9Renderer* self, s32 extra, Material* material, s32 arg2, u32 arg3, s32 arg4, s32 arg5) {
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
    auto* result = callVirtual<Object_6*>(g_F8D394.get(), 14, {extra});
    auto* object_7 = g_F8D394.get();
    s32 value{};
    u32 value2{};
    if (arg3 == 0u) {
        value2 = 0u;
        value = 4096;
    }
    else {
        value2 = arg3;
        value = 1;
    }
    auto* result2 = callVirtual<Object_8*>(object_7, 23, {value2, value, result});
    letGo(result);
    exe::Geometry_SetVertexStream(construct2, 0, result2);
    letGo(result2);
    auto* forEffectName = exe::Material_CreateForEffectName(material);
    if (arg5 != 0) {
        auto* object_72 = g_F8D394.get();
        const s32 value3 = arg3 <= 65535u ? 101 : 102;
        exe::Geometry_SetIndexStream(construct2, callVirtual<s32>(object_72, 24, {arg5, 1, value3}));
    }
    auto* create = exe::DrawSection_Create();
    create->primitiveType = arg2;
    create->threshold = 0;
    create->adoptedSubstreams = arg3;
    create->actualFileTypeIds0109db58 = 0;
    create->depth = arg4;
    exe::DrawSection_RebuildVertexLayout(create, construct2);
    exe::DrawSection_SetMaterial(create, forEffectName);
    exe::Geometry_AppendDrawSection(construct2, create);
    const s32 global_CE2220 = g_CE2220;
    if (forEffectName && call<s32>(u32(global_CE2220), 0, {advance(forEffectName, 4)}) == 0) callVirtual(forEffectName, 0);
    if (call<s32>(u32(global_CE2220), 0, {&create->references}) == 0) callVirtual(create, 0 /* InvokeDeletingDestructor */);
    if (construct2 && call<s32>(u32(global_CE2220), 0, {&construct2->field_4}) == 0) callVirtual(construct2, 0);
    return construct;
}

// B729A0
Object_12* D3D9LogicalIndexStream_Clone(D3D9LogicalIndexStream* self) {
    auto* object_7 = g_F8D394.get();
    const s32 result = callVirtual<s32>(self, 8);
    const s32 result2 = callVirtual<s32>(self, 6);
    auto* result3 = callVirtual<Object_12*>(object_7, 24, {callVirtual<s32>(self, 7), result2, result});
    const s32 result4 = callVirtual<s32>(self, 3, {callVirtual<s32>(self, 7), 0, 0});
    const s32 result5 = callVirtual<s32>(result3, 3, {callVirtual<s32>(self, 7), 0, 0});
    const s32 result6 = callVirtual<s32>(self, 8);
    const s32 value = result6 - 101;
    const s32 value2 = result6 == 101 ? 2 : (value == 1 ? 4 : 0);
    std::memcpy(pointer<void>(result5), pointer<void>(result4), u32(callVirtual<s32>(self, 7) * value2));
    callVirtual(self, 4);
    callVirtual(result3, 4);
    return result3;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::BSP_D3D9Renderer_CreateGeneratedModel), "auto_render", "D3D9Renderer_CreateGeneratedModel", GAME_REGISTERS(D3D9Renderer_CreateGeneratedModel)},
    {EXE_ROW(fn::render::D3D9LogicalIndexStream_Clone), "auto_render", "D3D9LogicalIndexStream_Clone", GAME_MEMBER(D3D9LogicalIndexStream_Clone)},
};
extern "C" const x32::Fn k3a_00B4C700 = GAME_REGISTERS(D3D9Renderer_CreateGeneratedModel); extern "C" void k3_00B4C700(x32::Cpu& c) { k3a_00B4C700(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
