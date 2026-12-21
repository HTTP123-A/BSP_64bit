// xplanes84dc50e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "own/ships/role_state.h"   // the power-up player of a flight lives in the owner of the role owner layer
#include "own/weapons/director/state/orders.h"
#include "own/weapons/director/state/progress.h"
#include "own/weapons/director/state/squadron.h"
#include "xplanes84dc50e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xplanes84dc50e {
namespace {
// 84DC50
// to polish: 3 places without a name
bool PlaneSquadronCommandBlock_MakeRoomForCommand(PlaneSquadronCommandBlock* self, Object_3* object, CommandTarget* commandTarget) {
    if (exe::WeaponDirector_MakeRoomForCommand(self, object, commandTarget)) return true;
    const s32 result = callVirtual<s32>(object, 3);
    if (result == 1 || result == 2 || (object == pointer<Object_3>(game::exe::var::ai::moveOrder) && exe::CommandTarget_ResolveObject(commandTarget))) {
        const s32 filledSlotCount = exe::WeaponDirector_FilledSlotCount(self);
        if (filledSlotCount > 0) {
            const s32 value = filledSlotCount - 1;
            const auto& last = ::weapons::director::ordersOf(self).slots[value];
            Object_3* object2 = pointer<Object_3>(last.order.address);
            const s32 result2 = callVirtual<s32>(object2, 3);
            if (result2 == 1 || result2 == 2) {
                const s32 result3 = callVirtual<s32>(object, 3);
                if (result3 == 1 || result3 == 2) {
                    exe::WeaponDirector_SendClearCommandSlot(self, value);
                    return true;
                }
            }
            if (object2 == pointer<Object_3>(game::exe::var::ai::moveOrder) && last.target.resolve()) {
                exe::WeaponDirector_SendClearCommandSlot(self, value);
                return true;
            }
        }
    }
    return false;
}

// 84DD20
bool PlaneSquadronCommandBlock_FilterSelfTargetCommand(PlaneSquadronCommandBlock* self, Object_3* object, CommandTarget* commandTarget) {
    if (commandTarget->isUnit != 0) {
        auto* resolveObject = exe::CommandTarget_ResolveObject(commandTarget);
        if (resolveObject == self->field_34.get()) {
            if (object == pointer<Object_3>(game::exe::var::ai::moveOrder)) return true;
            if (object == pointer<Object_3>(game::exe::var::ai::patrol)) {
                commandTarget->place = g_F87574;
                commandTarget->field_C = g_F87578;
                commandTarget->field_10 = g_F8757C;
                at<u16>(commandTarget, 0) = 0;
                commandTarget->unit = 0;
                commandTarget->isUnit = 0;
                commandTarget->unitId = 0;
                commandTarget->radius = 0.0f;
                return true;
            }
        }
    }
    return false;
}

// 84DDA0
// to polish: block left with break
u8 PlaneSquadronCommandBlock_BeginCommand(PlaneSquadronCommandBlock* self, s32 arg1) {
    auto& orders = ::weapons::director::ordersOf(self);
    auto* object = pointer<Object_3>((u8(arg1) == 0 ? orders.override : orders.slots[0]).order.address);
    const bool beginCommandBase = exe::WeaponDirector_BeginCommandBase(self, arg1);
    if (!beginCommandBase) return beginCommandBase;
    auto& progress = ::weapons::director::progressOf(self).queue;
    struct { Object_5 part; u8 rest[4]; } local_{};
    Object_5& local = local_.part;
    do {
        if (object == pointer<Object_3>(game::exe::var::ai::moveOrder)) {
            auto& target = orders.slots[0].target;
            auto* resolveObject = reinterpret_cast<Object_4*>(target.resolve());
            if (resolveObject) {
                auto* child_224 = self->field_224.get();
                if (resolveObject == child_224) {
                    auto* entityPose_3D0 = child_224->entityPose_3D0.get();
                    if (entityPose_3D0 && entityPose_3D0->field_184 != 0) {
                        progress.stage = ::weapons::kWaitsForNext;
                    }
                    else {
                        if (child_224 && child_224->field_3CC <= 1 && entityPose_3D0 && entityPose_3D0->field_900 == 6) {
                            auto* planeClass_35C = child_224->planeClass_35C.get();
                            local.field_0 = callVirtualFloat(entityPose_3D0, 14);
                            const double levelFlightSpeed = exe::PlaneClass_LevelFlightSpeed(planeClass_35C);
                            if (levelFlightSpeed * 0.5 > local.field_0) {
                                orders.slots[0].order.address = game::exe::var::ai::patrol;
                                target = ::weapons::OrderTarget::none();
                                progress.stage = ::weapons::kWaitsForNext;
                                break;
                            }
                        }
                        const s32 worldPositionRefreshed = exe::EntityPose_GetWorldPositionRefreshed(self->field_224->entityPose_3D0);
                        exe::World_ClampPointToMapBounds(g_E188A8, &local, worldPositionRefreshed);
                        auto* singleton = exe::GameTuning_GetSingleton(0);
                        const double uniformFloatRange = exe::Random_UniformFloatRange(1, 0, 1e+02f);
                        part<float>(local.field_0, 4) = float(uniformFloatRange + singleton->field_53C);
                        exe::ScenePropertyValue_ConstructVector3(::weapons::LentTarget(target).get(), &local, 0);
                        progress.stage = ::weapons::kWaitsForNext;
                    }
                }
            }
        }
    } while (false);
    if (g_E188A8->field_1FE4 == 2 || (object != pointer<Object_3>(game::exe::var::ship::moveCommand) && object != pointer<Object_3>(game::exe::var::ai::returnToMap))) return 1;
    auto& squadron = ::weapons::director::squadronOf(self);
    if (squadron.sentHome != 0) {
        auto* entityPose_3D02 = self->field_224->entityPose_3D0.get();
        if (entityPose_3D02 && entityPose_3D02->field_184 != 0) {
            callVirtual(self, 16 /* SendSubKind0Message */, {0});
            squadron.sentHome = 0;
            return 1;
        }
    }
    exe::UnitInstance_SendRoleTransfer(self->field_224->entityPose_3D0, 2, 0);
    SessionMessage sessionMessage{};
    exe::SessionMessage_ConstructBase(&sessionMessage, 87);
    sessionMessage.name = 0;
    sessionMessage.field_1A = 0;
    sessionMessage.field_4 = 1;
    sessionMessage.direction = 0;
    sessionMessage.vtable = kTable_SessionMessage87;
    exe::Session_RouteMessage(self->field_224->entityPose_3D0, &sessionMessage, 0, 0);
    sessionMessage.vtable = kTable_SessionMessageRoot;
    callVirtual(self, 16 /* SendSubKind0Message */, {0});
    squadron.sentHome = 0;
    return 1;
}

// 85D770
void Matrix_OrthonormalizeFromRowZ(Matrix* self) {
    auto* vector3f2 = &self->forward;
    const float length2 = exe::Vector3f_Length(vector3f2);
    const float x = !(length2 > 0.0f) ? 0.0f : 1.0f / length2;
    Vector3f vector3f{};
    vector3f.field_0 = vector3f2->field_0 * x;
    vector3f.field_4 = vector3f2->field_4 * x;
    vector3f.field_8 = x * vector3f2->field_8;
    vector3f2->field_0 = vector3f.field_0;
    vector3f2->field_4 = vector3f.field_4;
    vector3f2->field_8 = vector3f.field_8;
    const float x2 = vector3f2->field_4 * self->field_4 + vector3f2->field_0 * self->row + vector3f2->field_8 * self->field_8;
    vector3f.field_0 = vector3f2->field_0 * x2;
    vector3f.field_4 = vector3f2->field_4 * x2;
    vector3f.field_8 = x2 * vector3f2->field_8;
    self->row -= vector3f.field_0;
    self->field_4 -= vector3f.field_4;
    self->field_8 -= vector3f.field_8;
    const float length3 = exe::Vector3f_Length(self);
    const float x3 = !(length3 > 0.0f) ? 0.0f : 1.0f / length3;
    vector3f.field_0 = x3 * self->row;
    vector3f.field_4 = x3 * self->field_4;
    vector3f.field_8 = x3 * self->field_8;
    self->row = vector3f.field_0;
    self->field_4 = vector3f.field_4;
    self->field_8 = vector3f.field_8;
    auto* cross2 = exe::Vector3f_Cross(&vector3f, vector3f2, self);
    const float y = cross2->y;
    const float z = cross2->z;
    auto* vector3f3 = &self->up;
    vector3f3->field_0 = cross2->x;
    vector3f3->field_4 = y;
    vector3f3->field_8 = z;
    const float length4 = exe::Vector3f_Length(vector3f3);
    const float x4 = !(length4 > 0.0f) ? 0.0f : 1.0f / length4;
    vector3f.field_0 = vector3f3->field_0 * x4;
    vector3f.field_4 = vector3f3->field_4 * x4;
    vector3f.field_8 = x4 * vector3f3->field_8;
    vector3f3->field_0 = vector3f.field_0;
    vector3f3->field_4 = vector3f.field_4;
    vector3f3->field_8 = vector3f.field_8;
}

// 85D920
void Matrix_OrthonormalizeFromRowYThenX(Matrix* self) {
    auto* vector3f2 = &self->up;
    const float length2 = exe::Vector3f_Length(vector3f2);
    const float x = !(length2 > 0.0f) ? 0.0f : 1.0f / length2;
    Vector3f vector3f{};
    vector3f.field_0 = vector3f2->field_0 * x;
    vector3f.field_4 = vector3f2->field_4 * x;
    vector3f.field_8 = x * vector3f2->field_8;
    vector3f2->field_0 = vector3f.field_0;
    vector3f2->field_4 = vector3f.field_4;
    vector3f2->field_8 = vector3f.field_8;
    const float x2 = vector3f2->field_4 * self->field_4 + vector3f2->field_0 * self->row + vector3f2->field_8 * self->field_8;
    vector3f.field_0 = vector3f2->field_0 * x2;
    vector3f.field_4 = vector3f2->field_4 * x2;
    vector3f.field_8 = x2 * vector3f2->field_8;
    self->row -= vector3f.field_0;
    self->field_4 -= vector3f.field_4;
    self->field_8 -= vector3f.field_8;
    const float length3 = exe::Vector3f_Length(self);
    const float x3 = !(length3 > 0.0f) ? 0.0f : 1.0f / length3;
    vector3f.field_0 = x3 * self->row;
    vector3f.field_4 = x3 * self->field_4;
    vector3f.field_8 = x3 * self->field_8;
    self->row = vector3f.field_0;
    self->field_4 = vector3f.field_4;
    self->field_8 = vector3f.field_8;
    auto* cross2 = exe::Vector3f_Cross(&vector3f, self, vector3f2);
    const float y = cross2->y;
    const float z = cross2->z;
    auto* vector3f3 = &self->forward;
    vector3f3->field_0 = cross2->x;
    vector3f3->field_4 = y;
    vector3f3->field_8 = z;
    const float length4 = exe::Vector3f_Length(vector3f3);
    const float x4 = !(length4 > 0.0f) ? 0.0f : 1.0f / length4;
    vector3f.field_0 = vector3f3->field_0 * x4;
    vector3f.field_4 = vector3f3->field_4 * x4;
    vector3f.field_8 = x4 * vector3f3->field_8;
    vector3f3->field_0 = vector3f.field_0;
    vector3f3->field_4 = vector3f.field_4;
    vector3f3->field_8 = vector3f.field_8;
}

// 85DEA0
void Frame_TransposeAndInverseTranslation(Frame* self, Matrix* matrix) {
    exe::Matrix_Copy4x4X87(self, matrix);
    const float x_34 = self->field_34;
    Vec3 place{};
    place.x = self->field_30;
    self->field_30 = 0.0f;
    self->field_34 = 0.0f;
    place.y = x_34;
    const float x_38 = self->field_38;
    self->field_38 = 0.0f;
    const float x_10 = self->field_10;
    self->field_10 = self->ecx;
    self->ecx = x_10;
    const float objects = self->objects;
    self->objects = self->edx;
    self->edx = objects;
    const float x_24 = self->field_24;
    self->field_24 = self->field_18;
    place.z = x_38;
    self->field_18 = x_24;
    Vector3f vector3f{};
    auto* result = exe::Vector3f_TransformDirectionOptionalNormalize(&vector3f, &place, self, 0);
    const float x = -0.0f - result->y;
    const float x2 = -0.0f - result->z;
    self->field_30 = -0.0f - result->x;
    self->field_34 = x;
    self->field_38 = x2;
}

// 85E4D0
// to polish: block left with break
void Matrix_RotateByAngularVelocity(Matrix* self, Matrix* matrix, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    Object_14& local4 = argumentObject<Object_14>(1);
    const float x_0 = local4.field_0;
    const float x_4 = local4.field_4;
    const float x_8 = local4.field_8;
    Vec3 place{};
    place.x = x_0 * x_0 + x_4 * x_4 + x_8 * x_8;
    const float x = place.x;
    if (x > 1e-10) {
        place.x = std::sqrt(x);
        place.z = place.x;
    }
    else {
        place.z = 0.0f;
    }
    const float z = place.z;
    if (1e-08 > z) return;
    local4.field_0 /= z;
    const float x_02 = local4.field_0;
    local4.field_4 /= z;
    local4.field_8 /= z;
    if (local4.field_0 > 0.0f) {
        place.y = x_02;
    }
    else {
        place.y = -0.0f - x_02;
    }
    const float x_42 = local4.field_4;
    if (x_42 > 0.0f) {
        place.x = x_42;
    }
    else {
        place.x = -0.0f - x_42;
    }
    float x2{};
    float x3{};
    float x4{};
    do {
        const float x_82 = local4.field_8;
        if (place.y > place.x) {
            if (x_02 > 0.0f) {
                place.x = x_02;
            }
            else {
                place.x = -0.0f - x_02;
            }
            if (x_82 > 0.0f) {
                place.y = x_82;
            }
            else {
                place.y = -0.0f - x_82;
            }
            if (place.x > place.y) {
                x4 = 0.0f;
                x2 = 1.0f;
                x3 = 0.0f;
                break;
            }
        }
        if (x_42 > 0.0f) {
            place.x = x_42;
        }
        else {
            place.x = -0.0f - x_42;
        }
        if (x_02 > 0.0f) {
            place.y = x_02;
        }
        else {
            place.y = -0.0f - x_02;
        }
        if (place.x > place.y) {
            if (x_42 > 0.0f) {
                place.x = x_42;
            }
            else {
                place.x = -0.0f - x_42;
            }
            if (x_82 > 0.0f) {
                place.y = x_82;
            }
            else {
                place.y = -0.0f - x_82;
            }
            if (place.x > place.y) {
                x4 = 0.0f;
                x2 = 0.0f;
                x3 = 1.0f;
                break;
            }
        }
        x4 = 1.0f;
        x2 = 0.0f;
        x3 = 0.0f;
    } while (false);
    struct { Matrix part; u8 rest[4]; } matrix4_{};
    Matrix& matrix4 = matrix4_.part;
    struct { Matrix part; u8 rest[4]; } matrix5_{};
    Matrix& matrix5 = matrix5_.part;
    exe::Matrix_Copy4x4X87(&matrix4, exe::Matrix_BuildLookAt(&matrix5, game::exe::var::nowhere, &local4, x4, x2, x3));
    struct { Matrix part; u8 rest[4]; } matrix2_{};
    Matrix& matrix2 = matrix2_.part;
    exe::Matrix_Copy4x4X87(&matrix2, &matrix4);
    const float x_43 = matrix2.field_4;
    matrix2.field_4 = matrix2.up.field_0;
    place.x = place.z * local4.field_C;
    matrix2.up.field_0 = x_43;
    const float x_83 = matrix2.field_8;
    matrix2.field_8 = matrix2.forward.field_0;
    place.x = -place.x;
    matrix2.forward.field_0 = x_83;
    const float w0 = matrix2.w0;
    matrix2.w0 = matrix2.place;
    matrix2.place = w0;
    const float x_84 = matrix2.up.field_8;
    matrix2.up.field_8 = matrix2.forward.field_4;
    matrix2.forward.field_4 = x_84;
    const float w1 = matrix2.w1;
    matrix2.w1 = matrix2.field_34;
    matrix2.field_34 = w1;
    const float w2 = matrix2.w2;
    matrix2.w2 = matrix2.field_38;
    matrix2.field_38 = w2;
    struct { Matrix part; u8 rest[4]; } matrix3_{};
    Matrix& matrix3 = matrix3_.part;
    exe::Matrix_Copy4x4X87(&matrix5, exe::Matrix_BuildRotationZ(&matrix3, &place));
    std::memcpy(&matrix3, matrix, 64u);
    u32 local[16]{};
    u32 local2[16]{};
    u32 local3[16]{};
    exe::Matrix_Copy4x4X87(self, exe::Matrix_Multiply4x4(exe::Matrix_Multiply4x4(exe::Matrix_Multiply4x4(matrix, local3, &matrix4), local2, &matrix5), local, &matrix2));
    self->place = matrix3.place;
    self->field_34 = matrix3.field_34;
    self->field_38 = matrix3.field_38;
    exe::Matrix_OrthonormalizeFromRowX(self);
}

// 8EABB0
void PowerUpManager_OnAirSupportFlightSpawned(PowerUpManager* self, Observer* observer, Object_17* object) {
    Ref<Object_17> local{};
    local.address = addressOf(object);
    auto* local2 = local.get();
    if (g_E188A8->field_1FE4 == 1) {
        struct { SessionMessage67 part; u8 rest[44]; } sessionMessage67_{};
        SessionMessage67& sessionMessage67 = sessionMessage67_.part;
        const s32 constructFromName = exe::SessionMessage67_ConstructFromName(&sessionMessage67, self, local2->field_0, local2->field_4, 4, observer, 0);
        exe::function_76A9F0(&g_E188A8->field_1EF0, constructFromName, 0);
        exe::SessionMessage67_Destroy(&sessionMessage67);
    }
    auto* powerUpManager = g_F88C30.get();
    local.address = local2->field_0.address;
    exe::Observer_RegisterPair(observer, powerUpManager);
    ::units::roleOf(observer).powerUpPlayer = s32(addressOf(self));      // `self` is the player (ecx), as the generator typed it
    exe::STL_Map_Subscript(advance(powerUpManager, s32(addressOf(self)) * 12 + 332), &local)->observer_4.address = addressOf(observer);
    exe::free(local2);
}

// 8EAC80
// to polish: 9 places without a name
void PowerUpManager_BindPendingFlights(PowerUpManager* self) {
    if (self->field_144 > 0) {
        s32 value = 0;
        s32 value2 = 0;
        s32 local{};
        s32 i{};
        Object_20* object{};
        Object_21* child_140{};
        do {
            const s32 value3 = at<u16>(self->field_140, value + 8);
            s32 value4{};
            Object_22* object_22{};
            if (value3 >= g_F89A10) {
                value4 = value3 - g_F89A60;
                object_22 = g_F89AA8.get();
            }
            else {
                value4 = value3 - g_F89A0C;
                object_22 = g_F89A54.get();
            }
            Observer* observer = pointer<Observer>(at<s32>(object_22, value4 * 16 + 12));
            if (!observer) {
                ++value2;
                value += 12;
            }
            else {
                auto* child_1402 = self->field_140.get();
                PowerUpManager* powerUpManager = pointer<PowerUpManager>(at<s32>(child_1402, value));
                local = at<s32>(child_1402, value + 4);
                exe::Observer_RegisterPair(observer, self);
                ::units::roleOf(observer).powerUpPlayer = s32(addressOf(powerUpManager));   // the pending row's player (+0), as the generator typed it
                exe::STL_Map_Subscript(advance(self, s32(addressOf(powerUpManager)) * 12 + 332), &local)->observer_4.address = addressOf(observer);
                s32 value5 = value;
                for (i = value2; i < self->field_144 - 1; ++i) {
                    child_140 = self->field_140.get();
                    object = as<Object_20>(&child_140->items_0[value5]);
                    object->field_0 = at<s32>(child_140, value5 + 12);
                    object->field_4 = object->field_10;
                    object->field_8 = object->field_14;
                    value5 += 12;
                }
                --self->field_144;
                auto* object_24 = g_E198C4.get();
                if (object_24) {
                    auto* hudPowerupManagerScreen_C0 = object_24->hudPowerupManagerScreen_C0.get();
                    if (hudPowerupManagerScreen_C0->field_5 != 0) exe::HudPowerupManagerScreen_RebuildLists(hudPowerupManagerScreen_C0);
                }
            }
        } while (value2 < self->field_144);
    }
}

// 90C8E0
s32 MissionScoring_GetSlotPlaneScore(MissionScoring* self, s32 arg1, s32 arg2) {
    auto* object = advance(&self->items_40[0], s32(u32(arg1) * 0x284));
    Object_28 local{};
    exe::function_4C8B80(object, &local, arg2);
    auto* child_4 = object->field_4.get();
    checked::checkIteratorOwner(at<u32>(&local, 0), addressOf(object));
    auto* child_42 = local.field_4.get();
    if (child_42 != child_4) {
        checked::checkIteratorNode(at<u32>(&local, 0), addressOf(child_42));
        return child_42->field_14;
    }
    return 0;
}

// 90F1D0
void MissionScoring_SetSlotPlaneScore(MissionScoring* self, s32 arg1, s32 arg2, s32 arg3) {
    g_E198C4->field_B8->field_14 = 0;
    *exe::STL_CaseInsensitiveStringIntMap_Index(&self->items_40[arg1], arg2) = arg3;
}

// 90F200
void MissionScoring_AddSlotPlaneScore(MissionScoring* self, s32 arg1, s32 arg2, s32 arg3) {
    g_E198C4->field_B8->field_14 = 0;
    auto* index = exe::STL_CaseInsensitiveStringIntMap_Index(&self->items_40[arg1], arg2);
    *index += arg3;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::planes::PlaneSquadronCommandBlock_MakeRoomForCommand), "auto_planes", "PlaneSquadronCommandBlock_MakeRoomForCommand", GAME_MEMBER(PlaneSquadronCommandBlock_MakeRoomForCommand)},
    {EXE_ROW(fn::planes::PlaneSquadronCommandBlock_FilterSelfTargetComman), "auto_planes", "PlaneSquadronCommandBlock_FilterSelfTargetCommand", GAME_MEMBER(PlaneSquadronCommandBlock_FilterSelfTargetCommand)},
    {EXE_ROW(fn::planes::PlaneSquadronCommandBlock_BeginCommand), "auto_planes", "PlaneSquadronCommandBlock_BeginCommand", GAME_MEMBER(PlaneSquadronCommandBlock_BeginCommand)},
    {EXE_ROW(fn::other::BSP_Matrix_OrthonormalizeFromRowZ), "auto_planes", "Matrix_OrthonormalizeFromRowZ", GAME_MEMBER(Matrix_OrthonormalizeFromRowZ)},
    {EXE_ROW(fn::planes::Matrix_OrthonormalizeFromRowYThenX), "auto_planes", "Matrix_OrthonormalizeFromRowYThenX", GAME_MEMBER(Matrix_OrthonormalizeFromRowYThenX)},
    {EXE_ROW(fn::planes::Frame_TransposeAndInverseTranslation), "auto_planes", "Frame_TransposeAndInverseTranslation", GAME_REGISTERS(Frame_TransposeAndInverseTranslation)},
    {EXE_ROW(fn::other::BSP_Matrix_RotateByAngularVelocity), "auto_planes", "Matrix_RotateByAngularVelocity", GAME_REGISTERS(Matrix_RotateByAngularVelocity)},
    {EXE_ROW(fn::planes::PowerUpManager_OnAirSupportFlightSpawned), "auto_planes", "PowerUpManager_OnAirSupportFlightSpawned", GAME_REGISTERS(PowerUpManager_OnAirSupportFlightSpawned)},
    {EXE_ROW(fn::planes::PowerUpManager_BindPendingFlights), "auto_planes", "PowerUpManager_BindPendingFlights", GAME_MEMBER(PowerUpManager_BindPendingFlights)},
    {EXE_ROW(fn::missionScoring::getSlotPlaneScore), "auto_planes", "MissionScoring_GetSlotPlaneScore", GAME_MEMBER(MissionScoring_GetSlotPlaneScore)},
    {EXE_ROW(fn::missionScoring::setSlotPlaneScore), "auto_planes", "MissionScoring_SetSlotPlaneScore", GAME_MEMBER(MissionScoring_SetSlotPlaneScore)},
    {EXE_ROW(fn::missionScoring::addSlotPlaneScore), "auto_planes", "MissionScoring_AddSlotPlaneScore", GAME_MEMBER(MissionScoring_AddSlotPlaneScore)},
};
extern "C" const x32::Fn k3a_0085E4D0 = GAME_REGISTERS(Matrix_RotateByAngularVelocity); extern "C" void k3_0085E4D0(x32::Cpu& c) { k3a_0085E4D0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
