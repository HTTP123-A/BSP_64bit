// xai9a9c80e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai9a9c80e_calls.h"
#include "own/weapons/director/state/orders.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xai9a9c80e {
namespace {
// 9A9C80
EntityPose* BotTaskDogfight_Slot48Value(BotTaskDogfight* self) {
    return self->field_3F8.entityPose_B4.get();
}

// 9A9CC0
s32 BotTaskDogfight_IsCommandStillValid(BotTaskDogfight* self) {
    auto* child_C = self->field_3F8.field_C.get();
    if (!child_C) return 2;
    auto* result = callVirtual<WeaponDirector*>(child_C, 69);
    const s32 currentCommand = exe::WeaponDirector_CurrentCommand(result);
    if (currentCommand == game::exe::var::ai::land || currentCommand == game::exe::var::attackMoveOrder) {
        auto* resolveObject = as<EntityPose>(::weapons::director::activeTarget(result).resolve());
        if (resolveObject && (resolveObject == self->field_3F8.entityPose_CC.get() || resolveObject == self->field_3F8.entityPose_B4.get())) {
            return 1;
        }
    }
    return 0;
}

// 9A9D30
bool BotTaskDogfight_InGoAwayState(BotTaskDogfight* self) {
    return self->field_310.get() == &self->field_6A4;
}

// 9A9D50
void BotTaskDogfight_SwitchState(BotTaskDogfight* self, Object_4* object) {
    if (self->field_310.get() != object) {
        auto* child_310 = self->field_310.get();
        if (object != child_310) {
            if (child_310) callVirtual(child_310, 2);
            self->field_310.address = addressOf(object);
            callVirtual(object, 1);
        }
    }
}

// 9A9D90
void BotTaskDogfight_EnterEngaged(BotTaskDogfight* self) {
    if (self->field_3F8.field_C->field_370 != 0) {
        if (self->field_3F8.field_D0 == 0) {
            exe::BotTaskDogfight_SwitchState(self, &self->field_6E4);
            return;
        }
        auto* object = &self->field_6A4;
        object->field_18 = 0;
        object->field_34 = 0.0f;
        exe::BotTaskDogfight_SwitchState(self, object);
        return;
    }
    auto* object2 = &self->field_5E4;
    if (self->field_310.get() != object2) {
        auto* child_310 = self->field_310.get();
        if (object2 != child_310) {
            if (child_310) callVirtual(child_310, 2);
            self->field_310.address = addressOf(object2);
            callVirtual(object2, 1);
        }
    }
}

// 9AA3B0
Object_11* BotTaskDogfight_TargetRecord(BotTaskDogfight* self, Object_10* task, Object_11* out) {
    auto* entityPose_B4 = self->field_3F8.entityPose_B4.get();
    if (!entityPose_B4) {
        entityPose_B4 = self->field_3F8.entityPose_CC.get();
        if (!entityPose_B4) {
            out->field_C = 0;
            return out;
        }
    }
    if (entityPose_B4->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_B4, task);
    out->field_0 = entityPose_B4->field_FC;
    out->field_C = 1;
    out->field_4 = entityPose_B4->field_100;
    out->field_8 = entityPose_B4->field_104;
    return out;
}

// 9AA5C0
void BotTaskDogfight_Save(BotTaskDogfight* self, ArchiveWriterRef* archiveWriterRef) {
    exe::BotTask_SaveBase(self, archiveWriterRef);
    auto* botApproachDogfight = &self->field_3F8;
    exe::BotApproachDogfight_Save(botApproachDogfight, archiveWriterRef);
    Object_13 local{};
    exe::ArchiveWriterRef_Open(archiveWriterRef, &local, 0, kText_state_moveTo);
    exe::BotApproach_SaveAltitudeLeg(&botApproachDogfight->field_118, local.field_0, local.field_4, local.field_8);
    exe::BotStateRegistry_WriteCurrent(advance(&self->field_3F8, 260), &self->field_30C, archiveWriterRef);
}

// 9AA630
void BotTaskDogfight_SelectTarget(BotTaskDogfight* self) {
    if (!self->field_CC) return;
    self->field_E4 = exe::Random_UniformFloatRange(1, 1.0f, 3.0f);
    auto* child_CC = self->field_CC.get();
    if (child_CC->field_3CC <= 1) {
        exe::BotTaskDogfight_SetTarget(self, child_CC->entityPose_3D0);
        return;
    }
    float x = 0.0f;
    s32 value = 0;
    s32 value2 = 976;
    EntityPose* entityPose_3D0 = nullptr;
    Vector3f vector3f{};
    Vec3 place{};
    Vector3 vector3{};
    Vector3 vector32{};
    bool pilotTargetIs{};
    EntityPose* entityPose{};
    bool leave{};
    for (;;) {
        auto* entityPose2 = value >= 0 && value < 5 ? pointer<EntityPose>(at<s32>(self->field_CC, value2)) : nullptr;
        value2 += 4;
        ++value;
        if (!entityPose2) break;
        if (entityPose2->worldValid == 0) child_CC = exe::EntityPose_RefreshWorld(entityPose2, child_CC);
        const s32 value_5C = entityPose2->field_5C;
        vector3f.field_0 = entityPose2->field_FC;
        vector3f.field_4 = entityPose2->field_100;
        vector3f.field_8 = entityPose2->field_104;
        if (value_5C != 0 && entityPose2->field_5D == 0 && entityPose2->field_60 == 0 && entityPose2->field_5E == 0) {
            child_CC = pointer<Object_10>(exe::Game_PointOutsideMapBounds(g_E188A8, &vector3f));
            if (u8(addressOf(child_CC)) == 0) {
                auto* entityPose_4 = self->entityPose_4.get();
                if (entityPose_4->clearedOnRefresh == u8(addressOf(child_CC))) {
                    exe::EntityPose_RefreshWorld(entityPose_4, child_CC);
                    entityPose_4->clearedOnRefresh = 1;
                    exe::Matrix_BuildOrthogonalScaledAffineInverse(&entityPose_4->field_110, &entityPose_4->world);
                }
                auto* transformAffinePoint = exe::Vector3f_TransformAffinePoint(&vector3f, &place, &entityPose_4->field_110);
                auto* entityPose_42 = self->entityPose_4.get();
                if (entityPose_42->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_42, transformAffinePoint);
                vector3.field_0 = vector3f.field_0 - entityPose_42->field_FC;
                vector3.field_4 = vector3f.field_4 - entityPose_42->field_100;
                vector3.field_8 = vector3f.field_8 - entityPose_42->field_104;
                const float lengthFloatThreshold = exe::Vector3_LengthFloatThreshold(&vector3);
                const float x2 = self->field_14->field_230 * 0.8f;
                const float x3 = !(0.0f > place.z) ? 1.0f : 0.1f;
                s32 value4{};
                float x4{};
                s32 value5{};
                float x5{};
                if (x2 > lengthFloatThreshold) {
                    x4 = 0.8f * x2;
                    x5 = 1e+02f;
                    value4 = 0x3f000000;
                    value5 = 0x3f800000;
                }
                else {
                    x4 = 3.0f * x2;
                    x5 = x2 * 1.2f;
                    value4 = 0x3f800000;
                    value5 = floatBits(0.25f);
                }
                const float x6 = exe::Math_InterpolateClamped(x5, value4, x4, value5, lengthFloatThreshold) * x3;
                const float z = place.z;
                const float x7 = !(1.0f > z) ? place.z : 1.0f;
                vector32.field_0 = place.x / x7;
                const float x8 = !(1.0f > z) ? place.z : 1.0f;
                vector32.field_8 = 0.0f;
                vector32.field_4 = place.y / x8;
                float x9 = exe::Math_InterpolateClamped(0.25f, 1.0f, 1.5f, s32(floatBits(0.2f)), exe::Vector3_LengthFloatThreshold(&vector32)) * x6;
                s32 value6 = 0;
                s32 value3 = 976;
                for (;;) {
                    child_CC = pointer<Object_10>(pilotTargetIs);
                    leave = false;
                    do {
                        if (value6 >= 0 && value6 < 5) {
                            child_CC = self->field_C.get();
                            entityPose = pointer<EntityPose>(at<s32>(child_CC, value3));
                        }
                        else {
                            entityPose = nullptr;
                        }
                        ++value6;
                        value3 += 4;
                        if (!entityPose) {
                            leave = true;
                            break;
                        }
                    } while (entityPose == self->entityPose_4.get());
                    if (leave) break;
                    pilotTargetIs = exe::Unit_PilotTargetIs(entityPose, entityPose2);
                    if (pilotTargetIs) x9 *= 0.7f;
                }
                if (self->entityPose_B4.get() != entityPose2) x9 = exe::Random_UniformFloatRange(1, s32(floatBits(0.8f)), 1.0f) * x9;
                if (x9 > x) {
                    x = x9;
                    entityPose_3D0 = entityPose2;
                }
            }
        }
    }
    if (!entityPose_3D0) entityPose_3D0 = self->field_CC->entityPose_3D0.get();
    exe::BotTaskDogfight_SetTarget(self, entityPose_3D0);
}

// 9AAA80
bool BotTaskDogfight_EarlyAimEdge(BotTaskDogfight* self) {
    const double value_DC = self->field_3F8.field_DC;
    Object_18 local2{};
    local2.field_0 = float(value_DC);
    if (value_DC > 0.0) {
        const double value_E0 = self->field_3F8.field_E0;
        Math math{};
        math.field_0 = float(value_E0);
        if (1.0 > value_E0) {
            auto* unit_4 = self->field_3F8.unit_4.get();
            auto* entityPose_CC = self->field_3F8.entityPose_CC.get();
            float local{};
            local = self->field_344;
            auto* child_14 = self->field_3F8.field_14.get();
            const s32 value_0 = bitsOf(local2.field_0);
            auto* gunTarget = exe::Unit_FindGunTarget(unit_4, value_0, child_14->field_220, local, child_14->field_20C, math.field_0, entityPose_CC, s32(floatBits(0.05f)));
            if (gunTarget) {
                auto* planeClass_8 = self->field_3F8.planeClass_8.get();
                const double result = callVirtualFloat(self->field_3F8.unit_4.get(), 14);
                const double levelFlightSpeed = exe::PlaneClass_LevelFlightSpeed(planeClass_8);
                const double interpolateClamped = exe::Math_InterpolateClamped(exe::PlaneClass_StallRangeSpeed(planeClass_8), 0, levelFlightSpeed, s32(floatBits(1.6f)), result);
                auto* unit_42 = self->field_3F8.unit_4.get();
                local2.field_8 = float(interpolateClamped);
                Object_10* refreshWorld{};
                if (unit_42->poseIsFresh == 0) refreshWorld = exe::EntityPose_RefreshWorld(unit_42, 0);
                if (gunTarget->worldValid == 0) exe::EntityPose_RefreshWorld(gunTarget, refreshWorld);
                Vector3 vector3{};
                vector3.field_0 = float(double(gunTarget->field_FC) - unit_42->worldPosition);
                vector3.field_4 = float(double(gunTarget->field_100) - unit_42->field_100);
                vector3.field_8 = float(double(gunTarget->field_104) - unit_42->field_104);
                const double value_4 = vector3.field_4;
                if (!(value_4 > 0.0)) {
                    exe::BotTaskDogfight_SetTarget(&self->field_3F8, gunTarget);
                    return true;
                }
                local2.field_0 = float(value_4);
                vector3.field_4 = float(0.0);
                local = exe::Vector3_LengthFloatThreshold(&vector3);
                at<double>(&local2, 0) = local2.field_0;
                math.field_0 = float(1.0);
                const double maxFloatByRef = exe::Math_MaxFloatByRef(&math, &local);
                local2.field_0 = float(at<double>(&local2, 0) / maxFloatByRef);
                local2.field_0 = float(std::atan(local2.field_0));
                if (local2.field_8 > local2.field_0) {
                    exe::BotTaskDogfight_SetTarget(&self->field_3F8, gunTarget);
                    return true;
                }
            }
            return false;
        }
    }
    exe::Plane_NeighboursClearTarget(self->field_3F8.unit_4);
    return false;
}

// 9AB220
// to polish: 3 places without a name
s32 BotTaskDogfight_Describe(BotTaskDogfight* self, s32 arg1) {
    Object_22 local{};
    const s32 describeAvoidFlags = exe::BotTask_DescribeAvoidFlags(self, &local);
    exe::BotTask_BuildDebugString(arg1, describeAvoidFlags, exe::BotStateRegistry_NameOrUndefined(advance(&self->field_3F8, 260), self->field_310));
    if (local.field_18 >= 16u) exe::free(local.field_4);
    auto* child_310 = self->field_310.get();
    local.field_18 = 15u;
    local.field_14 = 0;
    part<u8>(local.field_4, 0) = 0;
    struct { Object_23 part; u8 rest[255]; } local2_{};
    Object_23& local2 = local2_.part;
    if (child_310 == &self->field_6A4) {
        const s32 value = self->field_6E0 == 0 ? kText_goaway : kText_follow;
        exe::FormatString256(&local2, value);
        exe::STL_String_AppendPtrCount(arg1, &local2, s32(std::strlen(as<char>(&local2))));
    }
    if (self->field_35D == 0) return arg1;
    exe::FormatString256(&local2, kText_autoaim);
    auto* object = &local2;
    for (;;) {
        auto* object2 = advance(object, 1);
        if (object->field_0 == 0) {
            exe::STL_String_AppendPtrCount(arg1, &local2, s32(addressOf(object2) - addressOf(advance(&local2, 1))));
            return arg1;
        }
        object = object2;
    }
}

// 9AB3D0
BotTaskDogfight* BotTaskDogfight_ConstructFromStream(BotTaskDogfight* self, s32 arg1, s32 arg2) {
    exe::BotTask_ConstructBaseFromStream(self, arg1, arg2, 2);
    auto* botApproachDogfight = &self->field_3F8;
    exe::BotTaskDogfight_ConstructApproachBlockFromStream(botApproachDogfight, arg1, arg2);
    auto* botStateRegistry = as<BotStateRegistry>(advance(&self->field_3F8, 260));
    self->field_0 = kTable_BotTaskDogfight;
    botApproachDogfight->field_0 = kTable_BotTaskDogfight_;
    botStateRegistry->profileWord00 = kTable_BotTaskDogfight__;
    exe::BotApproach_BindToTask(botApproachDogfight, self);
    exe::BotStateRegistry_ReadCurrent(botStateRegistry, &self->field_30C, arg2);
    return self;
}

// 9AB490
s32 BotTaskDogfight_CreateForSquadron(BotTaskDogfight* self, Object_25* object) {
    const s32 value = !object ? 0 : object->field_9D4;
    if (value == 0) return 0;                                              // memreview: a plane without a squadron
    auto* allocate2 = as<BotTaskDogfight>(allocate(1880u));
    if (!allocate2) return 0;
    return exe::BotTaskDogfight_Construct(allocate2, self, value);
}

// ---- functions whose arguments come in registers
void enter_9AA3B0(Cpu& c) { enterPrivate(c, 1, [&] { return BotTaskDogfight_TargetRecord(incoming<BotTaskDogfight*>(c.ecx), incoming<Object_10*>(c.eax), incomingArgument<Object_11*>(c, 0)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::BotTaskDogfight_Slot48Value), "auto_ai", "BotTaskDogfight_Slot48Value", GAME_MEMBER(BotTaskDogfight_Slot48Value)},
    {EXE_ROW(fn::ai::BotTaskDogfight_IsCommandStillValid), "auto_ai", "BotTaskDogfight_IsCommandStillValid", GAME_MEMBER(BotTaskDogfight_IsCommandStillValid)},
    {EXE_ROW(fn::ai::BotTaskDogfight_InGoAwayState), "auto_ai", "BotTaskDogfight_InGoAwayState", GAME_MEMBER(BotTaskDogfight_InGoAwayState)},
    {EXE_ROW(fn::ai::BSP_BotTaskDogfight_SwitchState), "auto_ai", "BotTaskDogfight_SwitchState", GAME_MEMBER(BotTaskDogfight_SwitchState)},
    {EXE_ROW(fn::ai::BotTaskDogfight_EnterEngaged), "auto_ai", "BotTaskDogfight_EnterEngaged", GAME_MEMBER(BotTaskDogfight_EnterEngaged)},
    {s32(game::exe::fn::ai::BSP_BotTaskDogfight_TargetRecord), "auto_ai", "BotTaskDogfight_TargetRecord", enter_9AA3B0},
    {EXE_ROW(fn::ai::BotTaskDogfight_Save), "auto_ai", "BotTaskDogfight_Save", GAME_MEMBER(BotTaskDogfight_Save)},
    {EXE_ROW(fn::ai::BSP_BotTaskDogfight_SelectTarget), "auto_ai", "BotTaskDogfight_SelectTarget", GAME_MEMBER(BotTaskDogfight_SelectTarget)},
    {EXE_ROW(fn::ai::BotTaskDogfight_EarlyAimEdge), "auto_ai", "BotTaskDogfight_EarlyAimEdge", GAME_MEMBER(BotTaskDogfight_EarlyAimEdge)},
    {EXE_ROW(fn::ai::BotTaskDogfight_Describe), "auto_ai", "BotTaskDogfight_Describe", GAME_MEMBER(BotTaskDogfight_Describe)},
    {EXE_ROW(fn::ai::BSP_BotTaskDogfight_ConstructFromStream), "auto_ai", "BotTaskDogfight_ConstructFromStream", GAME_MEMBER(BotTaskDogfight_ConstructFromStream)},
    {EXE_ROW(fn::ai::BSP_BotTaskDogfight_CreateForSquadron), "auto_ai", "BotTaskDogfight_CreateForSquadron", GAME_REGISTERS(BotTaskDogfight_CreateForSquadron)},
};
extern "C" const x32::Fn k3a_009A9D50 = GAME_MEMBER(BotTaskDogfight_SwitchState); extern "C" void k3_009A9D50(x32::Cpu& c) { k3a_009A9D50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009AA630 = GAME_MEMBER(BotTaskDogfight_SelectTarget); extern "C" void k3_009AA630(x32::Cpu& c) { k3a_009AA630(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009AB3D0 = GAME_MEMBER(BotTaskDogfight_ConstructFromStream); extern "C" void k3_009AB3D0(x32::Cpu& c) { k3a_009AB3D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009AB490 = GAME_REGISTERS(BotTaskDogfight_CreateForSquadron); extern "C" void k3_009AB490(x32::Cpu& c) { k3a_009AB490(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
