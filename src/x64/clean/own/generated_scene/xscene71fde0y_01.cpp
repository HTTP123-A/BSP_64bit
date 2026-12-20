// xscene71fde0y_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xscene71fde0y_calls.h"

namespace game::xscene71fde0y {
namespace {
// 71FDE0
// to polish: block left with break
void DirectorPathObject_AddPoint(DirectorPathObject* self, Object_3* object, s32 arg2, u32 arg3) {
    auto* point3Vector = &self->field_40;
    Vec3 place{};
    if (u8(arg2) == 0) {
        s32 value_4 = point3Vector->field_4;
        if (value_4 != 0) {
            const s32 value = (point3Vector->field_8 - value_4) / 12;
            value_4 = value;
        }
        Object_5* object2{};
        do {
            auto* followMode08 = self->followMode08.get();
            if (arg3 <= 9u) {
                const s32 value_1A4 = followMode08->items_1A4[s32(arg3)];
                if (value_1A4 != 0) {
                    object2 = pointer<Object_5>(value_1A4 + 16);
                    break;
                }
            }
            object2 = pointer<Object_5>(followMode08->items_1A4[0] + 16);
        } while (false);
        if (value_4 - object2->field_8 >= 8) return;
    }
    else {
        const s32 value_8 = point3Vector->field_8;
        ::game::checked::checkIteratorRange(point3Vector->field_4, value_8);
        const s32 value_42 = point3Vector->field_4;
        ::game::checked::checkIteratorRange(value_42, point3Vector->field_8);
        exe::STL_CheckedVector12_Erase(point3Vector, &place, point3Vector, value_42, point3Vector, value_8);
    }
    const s32 value_43 = point3Vector->field_4;
    Object_3 local{};
    local.field_0 = g_F87574;
    local.field_4 = g_F87578;
    local.field_8 = g_F8757C;
    Object_3 local2{};
    if (value_43 != 0) {
        const s32 value2 = (point3Vector->field_8 - value_43) / 12;
        if (value2 > 0) {
            auto* result = exe::function_59CAE0(point3Vector, &local2, 0);
            local.field_0 = result->x;
            local.field_4 = result->y;
            local.field_8 = result->z;
        }
    }
    Object_3 local3{};
    do {
        exe::Point3Vector_ClipToWorldBounds(point3Vector);
        if (exe::Game_PointOutsideMapBounds(g_E188A8, object)) {
            s32 value_44 = point3Vector->field_4;
            if (value_44 != 0) {
                const s32 value3 = (point3Vector->field_8 - value_44) / 12;
                value_44 = value3;
                if (value_44 >= 7) break;
            }
            float z{};
            do {
                local2.field_0 = object->field_0;
                local2.field_4 = object->field_4;
                local2.field_8 = object->field_8;
                if (u8(arg2) == 0) {
                    value_44 = point3Vector->field_4;
                    if (value_44 != 0) {
                        const s32 value4 = (point3Vector->field_8 - value_44) / 12;
                        value_44 = value4;
                        if (value_44 != 0) {
                            auto* result2 = exe::function_59CAE0(point3Vector, &local3, exe::function_59CAC0(point3Vector) - 1);
                            place.x = result2->x;
                            place.y = result2->y;
                            z = result2->z;
                            break;
                        }
                    }
                }
                auto* entityPose_34 = self->followMode08->entityPose_34.get();
                if (!entityPose_34) {
                    place.x = local.field_0;
                    place.y = local.field_4;
                    z = local.field_8;
                }
                else {
                    if (entityPose_34->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_34, value_44);
                    place.x = entityPose_34->field_FC;
                    place.y = entityPose_34->field_100;
                    z = entityPose_34->field_104;
                }
            } while (false);
            place.z = z;
            exe::Game_ClipSegmentToWorldBounds(g_E188A8, &place, &local2, &local);
            exe::MSVC_Vector12_PushBack(point3Vector, &local2);
            object = &local;
        }
    } while (false);
    Object_8* object3{};
    do {
        exe::MSVC_Vector12_PushBack(point3Vector, object);
        auto* followMode082 = self->followMode08.get();
        if (arg3 <= 9u) {
            const s32 value_1A42 = followMode082->items_1A4[s32(arg3)];
            if (value_1A42 != 0) {
                object3 = pointer<Object_8>(value_1A42 + 16);
                break;
            }
        }
        object3 = pointer<Object_8>(followMode082->items_1A4[0] + 16);
    } while (false);
    exe::Point3Vector_PruneFromIndex(point3Vector, object3->field_8);
    if (u8(arg2) != 0) {
        auto* followMode083 = self->followMode08.get();
        local3.field_8 = g_F87574;
        local3.field_C = g_F87578;
        local3.field_10 = g_F8757C;
        part<u16>(local3.field_0, 0) = 0;
        local3.field_4 = 0.0f;
        part<u8>(local3.field_0, 0) = 0;
        part<u16>(local3.field_0, 2) = 0;
        local3.field_14 = 0.0f;
        callVirtual(followMode083, 24, {game::exe::var::ai::followPath, &local3});
    }
    if (g_E188A8->sessionMode == 2) return;
    exe::UnitInstance_SendRoleTransfer(callVirtual<UnitInstance*>(self->followMode08->entityPose_34.get(), 79), 2, 0);
    auto* entityPose_342 = self->followMode08->entityPose_34.get();
    exe::SessionMessage_ConstructBase(&local3.field_18, 87);
    local3.field_30 = 0;
    local3.field_32 = 0;
    local3.field_1C = 1;
    local3.field_34 = 0;
    local3.field_18.vtable = kTable_SessionMessage87;
    exe::Session_RouteMessage(callVirtual<Session*>(entityPose_342, 79), &local3.field_18, 0, 0);
}

// 72CDD0
bool LineOfFirePredicate_Blocked(GunShotDecision* self, s32 extra, Vec3* to, Object_13* object, EntityPose* entityPose, u32) {
    if (!entityPose) return false;
    const s32 worldValid = entityPose->worldValid;
    Vec3 place2{};
    place2.x = to->x;
    place2.y = to->y;
    place2.z = to->z;
    if (worldValid == 0) exe::EntityPose_RefreshWorld(entityPose, extra);
    const float x_FC = entityPose->field_FC;
    Vec3 place{};
    place.y = entityPose->field_100;
    place.x = x_FC;
    place.z = entityPose->field_104;
    place2.y += 5.0f;
    place.y = 5.0f + place.y;
    if (5.0f > place.y) place.y = 5.0f;
    auto* singleton = exe::SpatialIndex_GetSingleton(0);
    auto* p = &self->field_4;
    if (!exe::SpatialIndex_QuerySegment(singleton, to, &place, 0, p, 68)) {
        auto* singleton2 = exe::SpatialIndex_GetSingleton(0);
        const s32 result = callVirtual<s32>(entityPose, 44);
        if (!exe::SpatialIndex_NearestUnitOnSegment(singleton2, &place2, &place, callVirtual<s32>(object, 44), result, p, 5)) {
            return false;
        }
        auto* p2 = (*p).get();
        if (!p2 || p2->field_54 != object->field_54) return false;
    }
    return true;
}

// ---- functions whose arguments come in registers
void enter_72CDD0(Cpu& c) { enterPrivate(c, 4, [&] { return LineOfFirePredicate_Blocked(incoming<GunShotDecision*>(c.ecx), incoming<s32>(c.eax), incomingArgument<Vec3*>(c, 0), incomingArgument<Object_13*>(c, 1), incomingArgument<EntityPose*>(c, 2), incomingArgument<u32>(c, 3)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::path::addPoint), "auto_scene", "DirectorPathObject_AddPoint", GAME_MEMBER(DirectorPathObject_AddPoint)},
    {s32(game::exe::fn::other::BSP_LineOfFirePredicate_Blocked), "auto_scene", "LineOfFirePredicate_Blocked", enter_72CDD0},
};
const bool installed = install(rows);
}  // namespace
}
