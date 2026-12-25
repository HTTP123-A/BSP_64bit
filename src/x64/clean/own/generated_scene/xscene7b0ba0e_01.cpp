// xscene7b0ba0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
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
    ::game::checked::checkIndex<12>(scenePath_8, arg2);
    auto* child_02 = scenePath_8->pointers.field_0.get();
    auto* p = as<Vec3>(advance(child_02, s32(u32(arg2) * 12)));
    to->x = p->x;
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
    ::game::checked::checkIndex<12>(scenePath_8, addressOf(p));
    auto* child_03 = scenePath_8->pointers.field_0.get();
    auto* p2 = as<Vec3>(advance(child_03, s32(u32(addressOf(p)) * 12)));
    to->x = p2->x;
    to->y = p2->y;
    to->z = p2->z;
    return to;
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
    {EXE_ROW(fn::path::lastPoint), "auto_scene", "PathCursor_FollowModeLastPoint", GAME_MEMBER(PathCursor_FollowModeLastPoint)},
    {EXE_ROW(fn::scene::fn_7B1560), "auto_scene", "function_7B1560", GAME_REGISTERS(function_7B1560)},
};
extern "C" const x32::Fn k3a_007B0BA0 = GAME_MEMBER(PathOwner_SaveEntityAndPoints); extern "C" void k3_007B0BA0(x32::Cpu& c) { k3a_007B0BA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007B1350 = GAME_MEMBER(PathCursor_FollowModeLastPoint); extern "C" void k3_007B1350(x32::Cpu& c) { k3a_007B1350(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007B1560 = GAME_REGISTERS(function_7B1560); extern "C" void k3_007B1560(x32::Cpu& c) { k3a_007B1560(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
