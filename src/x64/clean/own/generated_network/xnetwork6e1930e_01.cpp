// xnetwork6e1930e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork6e1930e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetwork6e1930e {
namespace {
// 6E1930
// to polish: 7 places without a name
EntityPose* SessionMessage_BOMB_CREATE_CreateEntity(SessionMessage* self) {
    struct { Object_4 part; u8 rest[28]; } local_{};
    Object_4& local = local_.part;
    exe::Transform_SetIdentity(self, &local.field_C);
    BulletClass bulletClass{};
    auto* acquireAndFinalise = exe::BulletClass_AcquireAndFinalise(&bulletClass, self->field_1E);
    auto* acquireAndFinalise2 = (*acquireAndFinalise).get();
    const s32 value = at<u16>(self, 28);
    const s32 value_B0 = self->field_B0;
    local.field_0 = self->field_24;
    local.field_4 = self->field_28;
    local.field_8 = self->position;
    const s32 result = callVirtual<s32>(acquireAndFinalise2, 8, {value, value_B0, &local, &local.field_2C, 0, 0, 0});
    auto* entityPose = result == 0 ? nullptr : pointer<EntityPose>(result - 784);
    auto* child_0 = bulletClass.field_0.get();
    if (child_0) {
        letGo(child_0);
        bulletClass.field_0.address = 0;
    }
    entityPose->field_58 = self->field_C4;
    exe::Matrix_Copy4x4X87(&entityPose->local, &local.field_C);
    entityPose->field_318 = self->field_110;
    entityPose->field_31C = self->field_114;
    entityPose->field_320 = self->field_118;
    entityPose->field_458 = self->field_11C;
    const s32 value_11E = self->field_11E;
    s32 value3{};
    if (u16(value_11E) == 0) {
        value3 = 0;
    }
    else {
        const s32 value2 = u16(value_11E);
        if (value2 >= g_F89A10) {
            value3 = at<s32>(g_F89AA8, (value2 - g_F89A60) * 16 + 12);
        }
        else {
            value3 = at<s32>(g_F89A54, (value2 - g_F89A0C) * 16 + 12);
        }
    }
    exe::Projectile_BindOwner(&entityPose->field_310, value3);
    const s32 result2 = callVirtual<s32>(self, 8 /* IsType */, {entityPose});
    if (entityPose->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose, result2);
    exe::Matrix_Copy4x4X87(&entityPose->field_418, &entityPose->world);
    auto* simObject = &entityPose->field_3E4;
    call(u32(at<s32>(pointer<u8>(entityPose->field_3E4.table), 12)), simObject);
    const s32 source = self->source;
    const s32 global_F876B0 = g_F876B0;
    const s32 value4 = source - global_F876B0;
    bulletClass.field_4 = value4;
    if (source - global_F876B0 < 0) {
        exe::SimObject_RunFixedSteps_Provisional(simObject, -value4);
        callVirtual(simObject, 1, {g_F876AC});
        return entityPose;
    }
    if (value4 > 0) entityPose->field_410 -= float(bulletClass.field_4) * 0.05f;
    return entityPose;
}

// 6E38E0
bool Session_ModeFieldIsZeroOrOne(Session* self) {
    const s32 role = self->role;
    if (role != 0 && role != 1) return false;
    return true;
}

// 6E3A60
SessionMessage* SessionMessage_BOMBPLATFORM_RELOAD_Construct(SessionMessage* self, s32 arg1) {
    exe::SessionMessage_ConstructBase(self, 178);
    self->name = 0;
    self->field_1A = 0;
    self->direction = 0;
    at<s32>(self, 32) = arg1;
    self->field_4 = 1;
    self->table = kText_Jn;
    return self;
}

// 6E3AA0
s32 SessionMessage_BOMBPLATFORM_RELOAD_IsType(s32 arg1) {
    if (arg1 != 178 && arg1 != 73 && arg1 != 70) return 0;
    return 1;
}

// 6E3B80
s32 SessionMessage_MULTIBOMBPLATFORM_GENERATE_IsType(s32 arg1) {
    if (arg1 != 179 && arg1 != 70) return 0;
    return 1;
}

// 6E47E0
SessionMessage* SessionMessage_BOMBPLATFORM_FIRE_Construct(SessionMessage* self, u32, s32 arg2, Matrix* matrix, Vec3* to, Vec3* to2) {
    exe::SessionMessage_ConstructBase(self, 177);
    self->name = 0;
    self->field_1A = 0;
    self->direction = 0;
    self->entries = u16(arg2);
    self->field_4 = 1;
    self->table = kTable_SessionMessage;
    self->field_24 = matrix->place;
    auto* object = &self->field_30;
    self->field_28 = matrix->field_34;
    self->position = matrix->field_38;
    exe::Matrix_ExtractNormalizedBasisAngles(matrix, object, &object->field_4, &object->field_8);
    self->field_3C = to->x;
    self->field_40 = to->y;
    self->field_44 = to->z;
    self->field_48 = to2->x;
    self->field_4C = to2->y;
    self->field_50 = to2->z;
    return self;
}

// 6E4870
s32 SessionMessage_BOMBPLATFORM_FIRE_IsType(s32 arg1) {
    if (arg1 != 177 && arg1 != 73 && arg1 != 70) return 0;
    return 1;
}

// 6E6270
void* Session_ModeFilterMatches(Session* self) {
    if (!self) return nullptr;
    if (self == pointer<Session>(0x1)) return pointer<void>(g_E188A8->field_1FE4 == 0);
    if (self == pointer<Session>(0x2)) return as<void>(advance(self, (g_E188A8->field_1FE4 != 0 ? -1 : 0)));
    if (self == pointer<Session>(0x3)) return pointer<void>((g_E188A8->field_1FE4 != 0 ? -1 : 0) + 2);
    if (self != pointer<Session>(0x4)) return pointer<void>((self == pointer<Session>(0x5)) * 2 + 1);
    return pointer<void>((g_E188A8->field_1FE4 != 0 ? -1 : 0) + 3);
}

// 6EB9C0
SessionMessage* SessionMessage_VEHICLE_ADD_LAUNCHED_Construct(SessionMessage* self, Object_15* object) {
    exe::SessionMessage_ConstructBase(self, 124);
    self->name = 0;
    self->field_1A = 0;
    self->direction = 0;
    self->field_4 = 1;
    self->table = kTable_SessionMessage_;
    self->entries = object->field_174;
    return self;
}

// 6EBA00
s32 SessionMessage_VEHICLE_ADD_LAUNCHED_IsType(s32 arg1) {
    if (arg1 != 124 && arg1 != 73 && arg1 != 70) return 0;
    return 1;
}

// 6EBA90
SessionMessage* SessionMessage_PLANE_TAKEOFF_Construct(SessionMessage* self, s32 arg1) {
    exe::SessionMessage_ConstructBase(self, 198);
    self->name = 0;
    self->field_1A = 0;
    self->direction = 0;
    part<u8>(self->entries, 0) = u8(arg1);
    self->field_4 = 1;
    self->table = kTable_SessionMessage__;
    return self;
}

// 6EBAE0
s32 SessionMessage_PLANE_TAKEOFF_IsType(s32 arg1) {
    if (arg1 != 198 && arg1 != 73 && arg1 != 70) return 0;
    return 1;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::SessionMessage_BOMB_CREATE_CreateEntity), "auto_network", "SessionMessage_BOMB_CREATE_CreateEntity", GAME_MEMBER(SessionMessage_BOMB_CREATE_CreateEntity)},
    {EXE_ROW(fn::session::decides), "auto_network", "Session_ModeFieldIsZeroOrOne", GAME_MEMBER(Session_ModeFieldIsZeroOrOne)},
    {EXE_ROW(fn::rack::reloadMessage), "auto_network", "SessionMessage_BOMBPLATFORM_RELOAD_Construct", GAME_MEMBER(SessionMessage_BOMBPLATFORM_RELOAD_Construct)},
    {EXE_ROW(fn::network::SessionMessage_BOMBPLATFORM_RELOAD_IsType), "auto_network", "SessionMessage_BOMBPLATFORM_RELOAD_IsType", GAME_STDCALL(SessionMessage_BOMBPLATFORM_RELOAD_IsType)},
    {EXE_ROW(fn::network::SessionMessage_MULTIBOMBPLATFORM_GENERATE_IsType), "auto_network", "SessionMessage_MULTIBOMBPLATFORM_GENERATE_IsType", GAME_STDCALL(SessionMessage_MULTIBOMBPLATFORM_GENERATE_IsType)},
    {EXE_ROW(fn::rack::fireMessage), "auto_network", "SessionMessage_BOMBPLATFORM_FIRE_Construct", GAME_MEMBER(SessionMessage_BOMBPLATFORM_FIRE_Construct)},
    {EXE_ROW(fn::network::SessionMessage_BOMBPLATFORM_FIRE_IsType), "auto_network", "SessionMessage_BOMBPLATFORM_FIRE_IsType", GAME_STDCALL(SessionMessage_BOMBPLATFORM_FIRE_IsType)},
    {EXE_ROW(fn::session::modeFilterMatches), "auto_network", "Session_ModeFilterMatches", GAME_MEMBER(Session_ModeFilterMatches)},
    {EXE_ROW(fn::rack::planeAddedMessage), "auto_network", "SessionMessage_VEHICLE_ADD_LAUNCHED_Construct", GAME_MEMBER(SessionMessage_VEHICLE_ADD_LAUNCHED_Construct)},
    {EXE_ROW(fn::network::SessionMessage_VEHICLE_ADD_LAUNCHED_IsType), "auto_network", "SessionMessage_VEHICLE_ADD_LAUNCHED_IsType", GAME_STDCALL(SessionMessage_VEHICLE_ADD_LAUNCHED_IsType)},
    {EXE_ROW(fn::rack::takeOffMessage), "auto_network", "SessionMessage_PLANE_TAKEOFF_Construct", GAME_MEMBER(SessionMessage_PLANE_TAKEOFF_Construct)},
    {EXE_ROW(fn::network::SessionMessage_PLANE_TAKEOFF_IsType), "auto_network", "SessionMessage_PLANE_TAKEOFF_IsType", GAME_STDCALL(SessionMessage_PLANE_TAKEOFF_IsType)},
};
extern "C" const x32::Fn k3a_006EB9C0 = GAME_MEMBER(SessionMessage_VEHICLE_ADD_LAUNCHED_Construct); extern "C" void k3_006EB9C0(x32::Cpu& c) { k3a_006EB9C0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
