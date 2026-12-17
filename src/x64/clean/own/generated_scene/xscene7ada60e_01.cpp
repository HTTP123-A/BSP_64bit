// xscene7ada60e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscene7ada60e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscene7ada60e {
namespace {
// 7ADA60
s32 PathSource_NearestIndex(OwnedPointsPathSource* self, Vec3* to) {
    if (callVirtual<s32>(self, 3) == 0) return -1;
    u32 local[3]{};
    auto* result = callVirtual<Vec3*>(self, 2, {local, 0});
    Vector3 vector3{};
    vector3.field_0 = to->x - result->x;
    vector3.field_4 = to->y - result->y;
    vector3.field_8 = to->z - result->z;
    float lengthFloatThreshold = exe::Vector3_LengthFloatThreshold(&vector3);
    if (callVirtual<s32>(self, 3) <= 1) return 0;
    s32 value = 1;
    s32 value2 = 0;
    for (;;) {
        auto* result2 = callVirtual<Vec3*>(self, 2, {local, 1});
        vector3.field_0 = to->x - result2->x;
        vector3.field_4 = to->y - result2->y;
        vector3.field_8 = to->z - result2->z;
        const float x_0 = vector3.field_0;
        const float x_4 = vector3.field_4;
        const float x_8 = vector3.field_8;
        const float x = x_0 * x_0 + x_4 * x_4 + x_8 * x_8;
        const float x2 = !(x > 1e-10) ? 0.0f : std::sqrt(x);
        if (lengthFloatThreshold > x2) {
            value2 = value;
            lengthFloatThreshold = x2;
        }
        ++value;
        if (value >= callVirtual<s32>(self, 3)) return value2;
    }
}

// 7ADB90
Vec3* PathCursor_PointAtIndex(RefHolderDB04* self, Vec3* out, s32 index) {
    auto* child_4 = self->field_4.get();
    if (!child_4) {
        out->x = g_F87574;
        out->y = g_F87578;
        out->z = g_F8757C;
        return out;
    }
    if (index < 0) index = self->field_8;
    Vec3 place{};
    callVirtual(child_4, 2, {&place, index});
    out->x = place.x;
    out->y = place.y;
    out->z = place.z;
    return out;
}

// 7ADC30
bool EntityCommand_SlotHasNoLegs(EntityCommand* self) {
    auto* child_4 = self->field_4.get();
    if (child_4 && callVirtual<s32>(child_4, 3) > 0) return false;
    return true;
}

// 7ADC60
bool EntityCommand_IsOnFinalLeg(EntityCommand* self) {
    auto* child_4 = self->field_4.get();
    if (!child_4 || callVirtual<s32>(child_4, 3) <= 0) return true;
    const s32 value_C = self->field_C;
    if (value_C == 1) {
        if (self->field_10 != 0) {
            const s32 result = callVirtual<s32>(self->field_4.get(), 3);
            if (self->field_8 == result - 1) return true;
            if (self->field_10 != 0) return false;
        }
        if (self->field_8 == 0) return true;
    }
    return false;
}

// 7ADCC0
s32 EntityCommand_PathCursorNextIndex(EntityCommand* self) {
    const s32 value_C = self->field_C;
    const s32 value = value_C - 1;
    s32 value_8 = self->field_8;
    s32 value2{};
    if (value_C != 1) {
        const s32 value3 = value - 1;
        if (value != 1) {
            const s32 value4 = u8(value3 - 1);
            if (value3 != 1) return value_8;
            if (self->field_10 != u8(value4)) {
                if (value_8 != callVirtual<s32>(self->field_4.get(), 3) - 1) return value_8 + 1;
                return 0;
            }
            if (value_8 != 0) {
                value2 = value_8 - 1;
                return value2;
            }
            value_8 = callVirtual<s32>(self->field_4.get(), 3);
            value2 = value_8 - 1;
            return value2;
        }
        if (value_8 == 0) {
            self->field_10 = 1;
            return 1;
        }
        if (value_8 == callVirtual<s32>(self->field_4.get(), 3) - 1) {
            self->field_10 = 0;
            return value_8 - 1;
        }
    }
    if (self->field_10 != 0) return value_8 + 1;
    value2 = value_8 - 1;
    return value2;
}

// 7AE930
// to polish: block left with break
float Point3PtrArray_DistanceToLine(Point3PtrArray* self, s32 arg1, Vector3f* vector3f) {
    const float length2 = exe::Vector3f_Length(vector3f);
    const float x = !(length2 > 0.0f) ? 0.0f : 1.0f / length2;
    const float x2 = vector3f->field_4 * x;
    const float x3 = x * vector3f->field_8;
    Object_10 local{};
    local.field_0 = vector3f->field_0 * x;
    local.field_4 = x2;
    local.field_8 = x3;
    auto* child_0 = self->field_8->items_0[0].get();
    Geometry geometry{};
    geometry.field_0 = child_0->x;
    geometry.field_4 = child_0->y;
    geometry.field_8 = child_0->z;
    float pointLineDistance = exe::Geometry_PointLineDistance(&geometry, arg1, &local);
    Vec3 place{};
    Vec3 place2{};
    Vec3 place3{};
    Geometry geometry2{};
    Vec3 place4{};
    Geometry geometry3{};
    Geometry geometry4{};
    Vec3* child_02{};
    Vec3* p{};
    Vec3* child_03{};
    Object_11* child_8{};
    for (s32 i = 1; i < exe::function_415870(self); ++i) {
        auto* child_04 = self->field_8->items_0[i].get();
        geometry2.field_0 = child_04->x;
        geometry2.field_4 = child_04->y;
        geometry2.field_8 = child_04->z;
        float pointLineDistance2 = exe::Geometry_PointLineDistance(&geometry2, arg1, &local);
        if (!(pointLineDistance > pointLineDistance2)) pointLineDistance2 = pointLineDistance;
        place.x = local.field_0;
        place.y = local.field_4;
        place.z = local.field_8;
        auto* child_82 = self->field_8.get();
        Vec3* p2 = pointer<Vec3>(at<s32>(child_82, i * 4 + -4));
        geometry.field_0 = p2->x;
        geometry.field_4 = p2->y;
        geometry.field_8 = p2->z;
        auto* child_05 = self->field_8->items_0[i].get();
        local.field_C = child_05->x;
        local.field_10 = child_05->y;
        local.field_14 = child_05->z;
        geometry.field_C = local.field_C - geometry.field_0;
        geometry.field_10 = local.field_10 - geometry.field_4;
        geometry.field_14 = local.field_14 - geometry.field_8;
        const float x_10 = geometry.field_10;
        const float x_C = geometry.field_C;
        const float x_14 = geometry.field_14;
        const float x4 = std::sqrt(x_10 * x_10 + x_C * x_C + x_14 * x_14);
        const float x5 = !(x4 > 0.0f) ? 0.0f : 1.0f / x4;
        do {
            place2.x = geometry.field_C * x5;
            place2.y = geometry.field_10 * x5;
            place2.z = x5 * geometry.field_14;
            child_03 = self->field_8->items_0[i].get();
            geometry3.field_0 = child_03->x;
            geometry3.field_4 = child_03->y;
            geometry3.field_8 = child_03->z;
            pointLineDistance = exe::Geometry_ClosestPointsBetweenLines(&geometry3, &place2, arg1, place.x, place.y, place.z, &geometry4, 0);
            if (pointLineDistance2 > pointLineDistance) {
                child_8 = self->field_8.get();
                child_02 = child_8->items_0[i].get();
                place3.x = child_02->x;
                place3.y = child_02->y;
                place3.z = child_02->z;
                p = pointer<Vec3>(at<s32>(self->field_8, i * 4 + -4));
                place4.x = p->x;
                place4.y = p->y;
                place4.z = p->z;
                if (exe::Geometry_PointProjectsOntoSegment(&geometry4, &place4, &place3)) break;
            }
            pointLineDistance = pointLineDistance2;
        } while (false);
    }
    return pointLineDistance;
}

// 7AED10
s32 Point3PtrArray_NearestPointIndex(Point3PtrArray* self, Vector4f* vector4f, float* to) {
    auto* child_0 = self->field_8->items_0[0].get();
    const float x = vector4f->field_0 - child_0->x;
    const float x2 = vector4f->field_4 - child_0->y;
    const float x3 = vector4f->field_8 - child_0->z;
    const float x4 = x * x + x2 * x2 + x3 * x3;
    float x5 = !(x4 > 1e-10) ? 0.0f : std::sqrt(x4);
    s32 value{};
    if (exe::function_415870(self) <= 1) {
        value = 0;
    }
    else {
        s32 value2 = 1;
        value = 0;
        do {
            auto* child_02 = self->field_8->items_0[value2].get();
            const float x6 = vector4f->field_4 - child_02->y;
            const float x7 = vector4f->field_0 - child_02->x;
            const float x8 = vector4f->field_8 - child_02->z;
            const float x9 = x6 * x6 + x7 * x7 + x8 * x8;
            const float x10 = !(x9 > 1e-10) ? 0.0f : std::sqrt(x9);
            if (x5 > x10) {
                x5 = x10;
                value = value2;
            }
            ++value2;
        } while (value2 < exe::function_415870(self));
    }
    if (to) *to = x5;
    return value;
}

// 7AF110
s32 PathComponent_SavePoints(Path* self, Object_14* archive) {
    callVirtual(archive, 1, {0, kText_pathBaseEntity});
    exe::Point3PtrArray_SaveToArchive(self, archive);
    return callVirtual<s32>(archive, 2);
}

// 7AF740
Vec3* ScenePath_PointToWorldCached(ScenePath* self, Vec3* to, s32 arg2) {
    auto* matrix = as<Matrix>(advance(self->entityPose_14.get(), 116));
    auto* p = self->slots.get()[arg2].get();
    const float y = p->y;
    const float z = p->z;
    Vector4f vector4f{};
    vector4f.field_0 = p->x;
    vector4f.field_4 = y;
    vector4f.field_8 = z;
    vector4f.field_C = 1.0f;
    u32 local[4]{};
    auto* transform = exe::Vector4f_Transform(&vector4f, local, matrix);
    const float x_4 = transform->field_4;
    const float x_8 = transform->field_8;
    const float x = 1.0f / transform->field_C;
    to->x = transform->field_0 * x;
    to->y = x_4 * x;
    to->z = x * x_8;
    return to;
}

// 7AF800
Vec3* ScenePath_TransformPointToWorld(ScenePath* self, s32 extra, Vec3* to, s32 arg2) {
    auto* entityPose_14 = self->entityPose_14.get();
    if (entityPose_14->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_14, extra);
    auto* matrix = &entityPose_14->world;
    auto* p = self->slots.get()[arg2].get();
    const float y = p->y;
    const float z = p->z;
    Vector4f vector4f{};
    vector4f.field_0 = p->x;
    vector4f.field_4 = y;
    vector4f.field_8 = z;
    vector4f.field_C = 1.0f;
    u32 local[4]{};
    auto* transform = exe::Vector4f_Transform(&vector4f, local, matrix);
    const float x_4 = transform->field_4;
    const float x_8 = transform->field_8;
    const float x = 1.0f / transform->field_C;
    to->x = transform->field_0 * x;
    to->y = x_4 * x;
    to->z = x * x_8;
    return to;
}

// 7B0900
void ScenePath_NearestPointIndexWorld(ScenePath* self, s32 extra, Vec3* to, float* to2) {
    auto* entityPose_14 = self->entityPose_14.get();
    if (entityPose_14->clearedOnRefresh == 0) {
        exe::EntityPose_RefreshWorld(entityPose_14, extra);
        entityPose_14->clearedOnRefresh = 1;
        exe::Matrix_BuildOrthogonalScaledAffineInverse(&entityPose_14->field_110, &entityPose_14->world);
    }
    Vector4f vector4f{};
    vector4f.field_0 = to->x;
    vector4f.field_4 = to->y;
    vector4f.field_8 = to->z;
    vector4f.field_C = 1.0f;
    u32 local[4]{};
    auto* transform = exe::Vector4f_Transform(&vector4f, local, &entityPose_14->field_110);
    vector4f.field_10 = transform->field_0;
    vector4f.field_14 = transform->field_4;
    vector4f.field_18 = transform->field_8;
    vector4f.field_1C = transform->field_C;
    const float x = 1.0f / vector4f.field_1C;
    vector4f.field_0 = vector4f.field_10 * x;
    vector4f.field_4 = vector4f.field_14 * x;
    vector4f.field_8 = x * vector4f.field_18;
    exe::Point3PtrArray_NearestPointIndex(self, &vector4f, to2);
}

// 7B0B40
s32 Path_SaveEntityAndPoints(Path* self, Object_14* archive) {
    exe::GameEntity_SaveThinkTimingRoles(self, archive);
    callVirtual(archive, 1, {0, kText_pathBaseEntity});
    exe::Point3PtrArray_SaveToArchive(&self->field_1E4, archive);
    return callVirtual<s32>(archive, 2);
}

// ---- functions whose arguments come in registers
void enter_7AF800(Cpu& c) { enterPrivate(c, 2, [&] { return ScenePath_TransformPointToWorld(incoming<ScenePath*>(c.ecx), incoming<s32>(c.eax), incomingArgument<Vec3*>(c, 0), incomingArgument<s32>(c, 1)); }); }
void enter_7B0900(Cpu& c) { enterPrivate(c, 2, [&] { return ScenePath_NearestPointIndexWorld(incoming<ScenePath*>(c.ecx), incoming<s32>(c.eax), incomingArgument<Vec3*>(c, 0), incomingArgument<float*>(c, 1)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::PathSource_NearestIndex), "auto_scene", "PathSource_NearestIndex", GAME_MEMBER(PathSource_NearestIndex)},
    {EXE_ROW(fn::other::BSP_PathCursor_PointAtIndex), "auto_scene", "PathCursor_PointAtIndex", GAME_MEMBER(PathCursor_PointAtIndex)},
    {EXE_ROW(fn::entityCommand::slotHasNoLegs), "auto_scene", "EntityCommand_SlotHasNoLegs", GAME_MEMBER(EntityCommand_SlotHasNoLegs)},
    {EXE_ROW(fn::entityCommand::isOnFinalLeg), "auto_scene", "EntityCommand_IsOnFinalLeg", GAME_MEMBER(EntityCommand_IsOnFinalLeg)},
    {EXE_ROW(fn::scene::EntityCommand_PathCursorNextIndex), "auto_scene", "EntityCommand_PathCursorNextIndex", GAME_MEMBER(EntityCommand_PathCursorNextIndex)},
    {EXE_ROW(fn::scene::Point3PtrArray_DistanceToLine), "auto_scene", "Point3PtrArray_DistanceToLine", GAME_MEMBER(Point3PtrArray_DistanceToLine)},
    {EXE_ROW(fn::other::BSP_Point3PtrArray_NearestPointIndex), "auto_scene", "Point3PtrArray_NearestPointIndex", GAME_MEMBER(Point3PtrArray_NearestPointIndex)},
    {EXE_ROW(fn::scene::PathComponent_SavePoints), "auto_scene", "PathComponent_SavePoints", GAME_MEMBER(PathComponent_SavePoints)},
    {EXE_ROW(fn::other::BSP_ScenePath_PointToWorldCached), "auto_scene", "ScenePath_PointToWorldCached", GAME_MEMBER(ScenePath_PointToWorldCached)},
    {s32(game::exe::fn::planes::pointOfPath), "auto_scene", "ScenePath_TransformPointToWorld", enter_7AF800},
    {s32(game::exe::fn::other::BSP_ScenePath_NearestPointIndexWorld), "auto_scene", "ScenePath_NearestPointIndexWorld", enter_7B0900},
    {EXE_ROW(fn::path::saveEntityAndPoints), "auto_scene", "Path_SaveEntityAndPoints", GAME_MEMBER(Path_SaveEntityAndPoints)},
};
extern "C" const x32::Fn k3a_007ADB90 = GAME_MEMBER(PathCursor_PointAtIndex); extern "C" void k3_007ADB90(x32::Cpu& c) { k3a_007ADB90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007ADC30 = GAME_MEMBER(EntityCommand_SlotHasNoLegs); extern "C" void k3_007ADC30(x32::Cpu& c) { k3a_007ADC30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007ADC60 = GAME_MEMBER(EntityCommand_IsOnFinalLeg); extern "C" void k3_007ADC60(x32::Cpu& c) { k3a_007ADC60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007AED10 = GAME_MEMBER(Point3PtrArray_NearestPointIndex); extern "C" void k3_007AED10(x32::Cpu& c) { k3a_007AED10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007AF740 = GAME_MEMBER(ScenePath_PointToWorldCached); extern "C" void k3_007AF740(x32::Cpu& c) { k3a_007AF740(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_007AF800 = &::game::xscene7ada60e::enter_7AF800; extern "C" void k3_007AF800(x32::Cpu& c) { k3a_007AF800(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_007B0900 = &::game::xscene7ada60e::enter_7B0900; extern "C" void k3_007B0900(x32::Cpu& c) { k3a_007B0900(c); }   // K3 direct target (batch 6: adapter of this module)
