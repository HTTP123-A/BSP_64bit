// xsceneae1a10y_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsceneae1a10y_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xsceneae1a10y {
namespace {
// AE1A10
s32 BushCell_CullAndEmitLod(BushCell* self, Object_2* object, s32 arg2) {
    Object_3 local{};
    local.field_0 = self->field_0;
    local.field_4 = self->field_4;
    local.field_8 = self->field_8;
    Vector3f vector3f{};
    vector3f.field_0 = self->field_C;
    vector3f.field_4 = self->field_10;
    auto* aabb_0 = object->aabb_0.get();
    vector3f.field_8 = self->field_14;
    const s32 classifyPlaneSet = exe::Aabb_ClassifyPlaneSet(aabb_0, &object->field_4, &local, &vector3f);
    if (classifyPlaneSet != 2) {
        if (classifyPlaneSet == 1 || self->field_34 == 0) {
            const s32 value = self->field_30 - self->field_2C + 1;
            auto* create = exe::DrawSection_Create();
            vector3f.field_0 = float(double(local.field_0) - object->field_118);
            vector3f.field_4 = float(double(local.field_4) - object->field_11C);
            vector3f.field_8 = float(double(local.field_8) - object->field_120);
            const u32 value2 = bitsOf(exe::Vector3f_Length(&vector3f));
            at<double>(&local, 0) = floatOf(value2);
            const double scalar0C = exe::FoliageSystem_GetScalar0C(g_F8C210);
            const s32 value3 = !(at<double>(&local, 0) > scalar0C) ? object->field_110 : object->field_10C;
            exe::DrawSection_SetMaterial(create, value3);
            create->primitiveType = 4;
            create->threshold = self->field_2C;
            create->actualFileTypeIds0109db58 = self->field_2C;
            create->adoptedSubstreams = value;
            create->depth = highProductUnsigned(0xAAAAAAABu, u32(value)) >> 1;
            create->depthOffset = floatOf(value2);
            exe::DrawSection_AppendVertexStream(create, object->field_104);
            exe::DrawSection_SetVertexLayout(create, object->field_124);
            exe::Geometry_AppendDrawSection(object->geometry_108, create);
            letGo(create);
            if (object->field_114 != 0) {
                const s32 value4 = (((((((value2 & 0xFF00FFFFu) | 0xFF0000u) & 0xFFFF00FFu) | 0xFF00u) & 0xFFFFFF00u) | 0xFFu) & 0xFFFFFFu) | 0xFF000000u;
                exe::FoliageEntryNode_DrawBox(self, value4, 0);
            }
            return arg2 + value;
        }
        auto* bushCell_1C = self->bushCell_1C.get();
        if (bushCell_1C) arg2 = exe::BushCell_CullAndEmitLod(bushCell_1C, object, arg2) + arg2;
        auto* bushCell_20 = self->bushCell_20.get();
        if (bushCell_20) arg2 += exe::BushCell_CullAndEmitLod(bushCell_20, object, arg2);
        auto* bushCell_24 = self->bushCell_24.get();
        if (bushCell_24) arg2 += exe::BushCell_CullAndEmitLod(bushCell_24, object, arg2);
        auto* bushCell_28 = self->bushCell_28.get();
        if (bushCell_28) {
            const s32 value5 = arg2 + exe::BushCell_CullAndEmitLod(bushCell_28, object, arg2);
            return value5;
        }
    }
    return arg2;
}

// AE47E0
s32 FoliageCell_CullAndEmit(FoliageCell* self, Camera* camera, Object_9* object, LogicalVertex* logicalVertex, Object_11* object2, s32 arg5, Geometry* geometry, s32 arg7, s32 cullAndEmit, s32 arg9, s32 arg10) {
    s32 value = exe::PlaneSet_GetCount(exe::Camera_GetFrustum(camera)) - 1;
    s32 value2{};
    if (value < 0) {
        value2 = 0;
    }
    else {
        value2 = 0;
        for (;;) {
            auto* plane = exe::Camera_GetPlane(camera, value);
            const s32 classifyPlane = exe::FoliageCell_ClassifyPlane(self, plane->field_0, plane->field_4, plane->field_8, plane->field_C, object);
            if (classifyPlane == 0) return cullAndEmit;
            value2 += classifyPlane;
            const s32 value3 = value - 1;
            if (value - 1 < 0) break;
            value = value3;
        }
    }
    auto* result = callVirtual<Transform*>(object, 16);
    if (!(result->flags & 2)) exe::Transform_RefreshWorldMatrix(result);
    if (value2 == 6) {
        const s32 value4 = self->field_4C - self->field_48 + 1;
        auto* allocateStaticSlot = exe::DrawSectionPool_AllocateStaticSlot();
        DrawSection* construct{};
        if (!allocateStaticSlot) {
            construct = nullptr;
        }
        else {
            construct = exe::DrawSection_Construct(allocateStaticSlot);
        }
        exe::DrawSection_SetVertexLayout(construct, arg5);
        construct->primitiveType = 4;
        exe::DrawSection_SetMaterial(construct, arg7);
        const s32 result2 = callVirtual<s32>(logicalVertex, 8);
        const s32 result3 = callVirtual<s32>(logicalVertex, 9);
        auto* allocateCpuSlot = exe::LogicalVertexStream_AllocateCpuSlot();
        Object_11* constructShared{};
        if (!allocateCpuSlot) {
            constructShared = nullptr;
        }
        else {
            const s32 value5 = self->field_48 * 32;
            constructShared = exe::D3D9LogicalVertexStream_ConstructShared(allocateCpuSlot, result2, result3, exe::LogicalVertex_GetPhysical(logicalVertex), value5);
        }
        self->field_54.address = addressOf(constructShared);
        constructShared->field_54 = INT32_MIN;
        exe::DrawSection_AppendVertexStream(construct, object2);
        exe::DrawSection_AppendVertexStream(construct, self->field_54);
        construct->depth = arg10;
        construct->threshold = 0;
        construct->actualFileTypeIds0109db58 = 0;
        construct->adoptedSubstreams = arg9;
        exe::DrawSection_SetInstanceCount(construct, value4);
        exe::Geometry_AppendDrawSection(geometry, construct);
        const s32 global_CE2220 = g_CE2220;
        if (call<s32>(u32(global_CE2220), 0, {&construct->references}) == 0) callVirtual(construct, 0 /* InvokeDeletingDestructor */);
        auto* child_54 = self->field_54.get();
        if (child_54) {
            if (call<s32>(u32(global_CE2220), 0, {&child_54->field_4}) == 0) callVirtual(child_54, 0);
            self->field_54.address = 0;
        }
        return value4 + cullAndEmit;
    }
    if (self->field_24 != 0) {
        auto* foliageCell_2C = self->foliageCell_2C.get();
        if (foliageCell_2C) {
            cullAndEmit = exe::FoliageCell_CullAndEmit(foliageCell_2C, camera, object, logicalVertex, object2, arg5, geometry, arg7, cullAndEmit, arg9, arg10);
        }
        auto* foliageCell_30 = self->foliageCell_30.get();
        if (foliageCell_30) {
            cullAndEmit = exe::FoliageCell_CullAndEmit(foliageCell_30, camera, object, logicalVertex, object2, arg5, geometry, arg7, cullAndEmit, arg9, arg10);
        }
        auto* foliageCell_34 = self->foliageCell_34.get();
        if (foliageCell_34) {
            cullAndEmit = exe::FoliageCell_CullAndEmit(foliageCell_34, camera, object, logicalVertex, object2, arg5, geometry, arg7, cullAndEmit, arg9, arg10);
        }
        auto* foliageCell_38 = self->foliageCell_38.get();
        if (!foliageCell_38) return cullAndEmit;
        const s32 cullAndEmit2 = exe::FoliageCell_CullAndEmit(foliageCell_38, camera, object, logicalVertex, object2, arg5, geometry, arg7, cullAndEmit, arg9, arg10);
        return cullAndEmit2;
    }
    const s32 value6 = self->field_4C - self->field_48 + 1;
    auto* create = exe::DrawSection_Create();
    exe::DrawSection_SetVertexLayout(create, arg5);
    create->primitiveType = 4;
    exe::DrawSection_SetMaterial(create, arg7);
    const s32 result4 = callVirtual<s32>(logicalVertex, 8);
    const s32 result5 = callVirtual<s32>(logicalVertex, 9);
    auto* allocateCpuSlot2 = exe::LogicalVertexStream_AllocateCpuSlot();
    Object_11* constructShared2{};
    if (!allocateCpuSlot2) {
        constructShared2 = nullptr;
    }
    else {
        const s32 value7 = self->field_48 * 32;
        constructShared2 = exe::D3D9LogicalVertexStream_ConstructShared(allocateCpuSlot2, result4, result5, exe::LogicalVertex_GetPhysical(logicalVertex), value7);
    }
    self->field_54.address = addressOf(constructShared2);
    constructShared2->field_54 = INT32_MIN;
    exe::DrawSection_AppendVertexStream(create, object2);
    exe::DrawSection_AppendVertexStream(create, self->field_54);
    create->threshold = 0;
    create->actualFileTypeIds0109db58 = 0;
    create->depth = arg10;
    create->adoptedSubstreams = arg9;
    exe::DrawSection_SetInstanceCount(create, value6);
    exe::Geometry_AppendDrawSection(geometry, create);
    const s32 global_CE22202 = g_CE2220;
    if (call<s32>(u32(global_CE22202), 0, {&create->references}) == 0) callVirtual(create, 0 /* InvokeDeletingDestructor */);
    auto* child_542 = self->field_54.get();
    if (child_542) {
        if (call<s32>(u32(global_CE22202), 0, {&child_542->field_4}) == 0) callVirtual(child_542, 0);
        self->field_54.address = 0;
    }
    return value6 + cullAndEmit;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::models::BSP_BushCell_CullAndEmitLod), "auto_scene", "BushCell_CullAndEmitLod", GAME_MEMBER(BushCell_CullAndEmitLod)},
    {EXE_ROW(fn::ocean::BSP_FoliageCell_CullAndEmit), "auto_scene", "FoliageCell_CullAndEmit", GAME_MEMBER(FoliageCell_CullAndEmit)},
};
// k3_00AE47E0 moved to scene/foliage.cpp (17/12 lane B: lane E2 made that row the winner, auto text pinned off; was K3_BYPASS)
extern "C" const x32::Fn k3a_00AE1A10 = GAME_MEMBER(BushCell_CullAndEmitLod); extern "C" void k3_00AE1A10(x32::Cpu& c) { k3a_00AE1A10(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
