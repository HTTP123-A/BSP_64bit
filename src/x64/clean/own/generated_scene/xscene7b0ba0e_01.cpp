// xscene7b0ba0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscene7b0ba0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscene7b0ba0e {
namespace {
// 7B0BA0
s32 PathOwner_SaveEntityAndPoints(PathOwner* self, Object_3* archive) {
    exe::NetEntity_WriteReplicationState(self, archive);
    callVirtual(archive, 1, {0, kText_pathBaseEntity});
    exe::Point3PtrArray_SaveToArchive(&self->field_310, archive);
    return callVirtual<s32>(archive, 2);
}

// 7B0DD0
Vec3* function_7B0DD0(EntityPathSource* self, Vec3* to, s32 arg2) {
    auto* scenePath_8 = self->scenePath_8.get();
    auto* child_0 = scenePath_8->pointers.field_0.get();
    auto* child_02 = scenePath_8->pointers.field_0.get();
    const s32 value = arg2 * 3;
    auto* p = as<Vec3>(child_02 + value);
    to->x = at<float>(child_02, value * 4);
    to->y = p->y;
    to->z = p->z;
    return to;
}

// 7B0E30
s32 SimplePathSource_PointCount(EntityPathSource* self) {
    auto* scenePath_8 = self->scenePath_8.get();
    auto* child_0 = scenePath_8->pointers.field_0.get();
    if (!child_0) return 0;
    const s32 value = (scenePath_8->pointers.field_4 - s32(addressOf(child_0))) / 12;
    return value;
}

// 7B0E60
Vec3* PointList_LastPoint(EntityPathSource* self, Vec3* to) {
    auto* scenePath_8 = self->scenePath_8.get();
    auto* child_0 = scenePath_8->pointers.field_0.get();
    if (child_0) {
        Object_7* object = pointer<Object_7>((scenePath_8->pointers.field_4 - s32(addressOf(child_0))) / 12);
        child_0 = object;
    }
    void* p = as<void>(advance(child_0, -1));
    auto* child_02 = scenePath_8->pointers.field_0.get();
    auto* child_03 = scenePath_8->pointers.field_0.get();
    const s32 value = s32(addressOf(p)) * 3;
    auto* p2 = as<Vec3>(child_03 + value);
    to->x = at<float>(child_03, value * 4);
    to->y = p2->y;
    to->z = p2->z;
    return to;
}

// 7B1030
s32 AuthoredPathSource_PointCount(EntityPathSource* self) {
    auto* scenePath_8 = self->scenePath_8.get();
    const s32 value_4 = scenePath_8->pointers.field_4;
    auto* object = &scenePath_8->pointers;
    if (value_4 != 0) return object->field_8 - value_4 >> 2;
    return 0;
}

// 7B10A0
s32 AuthoredPathSource_GetPoint(EntityPathSource* self, s32 arg1, s32 arg2) {
    exe::ScenePath_TransformPointToWorld(self->scenePath_8, arg1, arg2);
    return arg1;
}

// 7B10C0
s32 AuthoredPathSource_LastPoint(EntityPathSource* self, s32 arg1) {
    auto* scenePath_8 = self->scenePath_8.get();
    const s32 value_4 = scenePath_8->pointers.field_4;
    if (value_4 != 0) {
        exe::ScenePath_TransformPointToWorld(scenePath_8, arg1, (scenePath_8->pointers.field_8 - value_4 >> 2) - 1);
        return arg1;
    }
    exe::ScenePath_TransformPointToWorld(scenePath_8, arg1, -1);
    return arg1;
}

// 7B1100
void AuthoredPathSource_NearestIndex(EntityPathSource* self, s32 arg1) {
    exe::ScenePath_NearestPointIndexWorld(self->scenePath_8, arg1, 0);
}

// 7B1170
s32 AuthoredPathSource_Save(EntityPathSource* self, Object_8* archive) {
    callVirtual(archive, 3, {0, kText_type, 0, kText_entity});
    auto* scenePath_8 = self->scenePath_8.get();
    const s32 value = scenePath_8 ? scenePath_8->field_14 : 0;
    return callVirtual<s32>(archive, 3, {0, kText_pathID, 4, value});
}

// 7B11F0
s32 EntityPathSource_StartIndexForPosition(OwnedPointsPathSource* self, Vec3* to, u32, s32 arg3) {
    const s32 result = callVirtual<s32>(self, 3);
    const s32 result2 = callVirtual<s32>(self, 5 /* NearestIndex */, {to});
    if (result < 2) return result2;
    s32 value{};
    if (u8(arg3) == 0) {
        if (result2 <= 0) return result2;
        value = result2 - 1;
    }
    else {
        if (result2 >= result - 1) return result2;
        value = result2 + 1;
    }
    struct { Object_11 part; u8 rest[4]; } local_{};
    Object_11& local = local_.part;
    auto* result3 = callVirtual<Vec3*>(self, 2, {&local, result2});
    Vector2f vector2f{};
    vector2f.field_8 = result3->x;
    vector2f.field_C = result3->z;
    auto* result4 = callVirtual<Vec3*>(self, 2, {&local, value});
    vector2f.field_10 = result4->x;
    const float x = to->x;
    vector2f.field_14 = result4->z;
    vector2f.field_0 = x;
    vector2f.field_4 = to->z;
    const float x_8 = vector2f.field_8;
    local.field_0 = vector2f.field_0 - x_8;
    const float x_C = vector2f.field_C;
    local.field_4 = vector2f.field_4 - x_C;
    vector2f.field_0 = vector2f.field_10 - x_8;
    vector2f.field_4 = vector2f.field_14 - x_C;
    const float reciprocalLength = exe::Vector2f_ReciprocalLength(&vector2f);
    vector2f.field_10 = vector2f.field_0 * reciprocalLength;
    vector2f.field_14 = reciprocalLength * vector2f.field_4;
    if (vector2f.field_14 * local.field_4 + vector2f.field_10 * local.field_0 > 0.0f) return value;
    return result2;
}

// 7B1350
Object_13* PathCursor_FollowModeLastPoint(PathCursor* self, Object_13* out) {
    if (self->forward10 == 1) {
        auto* index08 = self->index08.get();
        if (index08 && callVirtual<s32>(index08, 3) > 0) {
            u32 local[3]{};
            auto* result = callVirtual<Vec3*>(self, 1, {local, callVirtual<s32>(self->index08.get(), 3) - 1});
            out->field_0 = result->x;
            out->field_C = 1;
            out->field_4 = result->y;
            out->field_8 = result->z;
            return out;
        }
    }
    out->field_C = 0;
    return out;
}

// 7B1560
Object_15* function_7B1560(Vec3* self, Vec3* to, Object_15* object, u32, u32, u32) {
    for (; self != to; ++self) {
        if (object) {
            object->field_0 = self->x;
            object->field_4 = self->y;
            object->field_8 = self->z;
        }
        object = advance(object, 12);
    }
    return object;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_PathOwner_SaveEntityAndPoints_0077c160), "auto_scene", "PathOwner_SaveEntityAndPoints", GAME_MEMBER(PathOwner_SaveEntityAndPoints)},
    {EXE_ROW(fn::scene::function_7B0DD0), "auto_scene", "function_7B0DD0", GAME_MEMBER(function_7B0DD0)},
    {EXE_ROW(fn::scene::SimplePathSource_PointCount), "auto_scene", "SimplePathSource_PointCount", GAME_MEMBER(SimplePathSource_PointCount)},
    {EXE_ROW(fn::scene::PointList_LastPoint), "auto_scene", "PointList_LastPoint", GAME_MEMBER(PointList_LastPoint)},
    {EXE_ROW(fn::scene::AuthoredPathSource_PointCount), "auto_scene", "AuthoredPathSource_PointCount", GAME_MEMBER(AuthoredPathSource_PointCount)},
    {EXE_ROW(fn::scene::AuthoredPathSource_GetPoint), "auto_scene", "AuthoredPathSource_GetPoint", GAME_MEMBER(AuthoredPathSource_GetPoint)},
    {EXE_ROW(fn::scene::AuthoredPathSource_LastPoint), "auto_scene", "AuthoredPathSource_LastPoint", GAME_MEMBER(AuthoredPathSource_LastPoint)},
    {EXE_ROW(fn::scene::AuthoredPathSource_NearestIndex), "auto_scene", "AuthoredPathSource_NearestIndex", GAME_MEMBER(AuthoredPathSource_NearestIndex)},
    {EXE_ROW(fn::scene::AuthoredPathSource_Save), "auto_scene", "AuthoredPathSource_Save", GAME_MEMBER(AuthoredPathSource_Save)},
    {EXE_ROW(fn::scene::EntityPathSource_StartIndexForPosition), "auto_scene", "EntityPathSource_StartIndexForPosition", GAME_MEMBER(EntityPathSource_StartIndexForPosition)},
    {EXE_ROW(fn::path::lastPoint), "auto_scene", "PathCursor_FollowModeLastPoint", GAME_MEMBER(PathCursor_FollowModeLastPoint)},
    {EXE_ROW(fn::scene::fn_7B1560), "auto_scene", "function_7B1560", GAME_REGISTERS(function_7B1560)},
};
extern "C" const x32::Fn k3a_007B0BA0 = GAME_MEMBER(PathOwner_SaveEntityAndPoints); extern "C" void k3_007B0BA0(x32::Cpu& c) { k3a_007B0BA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007B1350 = GAME_MEMBER(PathCursor_FollowModeLastPoint); extern "C" void k3_007B1350(x32::Cpu& c) { k3a_007B1350(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007B1560 = GAME_REGISTERS(function_7B1560); extern "C" void k3_007B1560(x32::Cpu& c) { k3a_007B1560(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
