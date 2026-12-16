// xai8fbce0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai8fbce0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xai8fbce0e {
namespace {
// 8FBCE0
// to polish: 4 places without a name
void GunBot_IdleRestTimer(GunBot* self, float x1, TurningGun* turningGun) {
    if (self->field_39 != 0 || self->field_38 != 0) {
        self->field_54 = 0.0f;
        return;
    }
    self->field_54 += x1;
    const s32 value = at<s32>(pointer<u8>(self->field_50), 428);
    if (value == 8 || exe::PartySlot_IsAiHeld(value)) {
        const float x_54 = self->field_54;
        if (x_54 > self->field_30->field_4 && 3.4028235e+38f > x_54) {
            self->field_54 = 3.4028235e+38f;
            if (callVirtual<bool>(turningGun, 23, {34})) exe::TurningGun_AimToRestAngles(turningGun);
        }
    }
    const s32 value2 = at<s32>(pointer<u8>(self->field_50), 428);
    if (value2 != 8 && !exe::PartySlot_IsAiHeld(value2) && self->field_54 == 3.4028235e+38f) {
        self->field_54 = self->field_30->field_4 * 0.25f;
    }
}

// 8FBDC0
void GunBot_AttachLeadClass(GunBot* self, s32 arg1) {
    exe::GunBot_Attach(self, arg1);
    self->field_5C = self->field_50;
    self->field_60 = 0.0f;
    self->field_64 = 0.0f;
    self->field_68 = bitsOf(0.0f);
    self->field_6C = 0.0f;
    self->field_70 = 0.0f;
}

// 8FBE00
// to polish: 6 places without a name
u8 AAGunnerBot_AcceptsTarget(GunBot* self, Object_4* object) {
    if (!object) return 0;
    if (callVirtual<bool>(object, 23, {4})) {
        Object_5* object2 = pointer<Object_5>(at<s32>(pointer<u8>(at<s32>(pointer<u8>(at<s32>(pointer<u8>(self->field_5C), 852)), 116)), 52));
        float x_B8 = object2->field_B8;
        const float x_B0 = object2->field_B0;
        if (x_B0 > x_B8) x_B8 = x_B0;
        if (object->field_354->field_4C >= x_B8) return 0;
    }
    Ref<Object_4> local{};
    u32 local2{};
    u32 local3[3]{};
    if (!exe::Gun_TargetInFireWindow(self->field_5C, object, local3, &local2, &local)) return 0;
    return u8(callVirtual<s32>(pointer<void>(self->field_5C), 117, {object}));
}

// 8FBEC0
void GunBot_AttachTurretClass(GunBot* self, s32 arg1) {
    exe::GunBot_Attach(self, arg1);
    self->field_68 = self->field_50;
    self->field_58 = 0;
    self->field_70 = 0.0f;
    self->field_74 = 0.0f;
}

// 8FBEF0
// to polish: 4 places without a name
void GunBot_SetSkillTurretClass(GunBot* self, s32 arg1) {
    self->field_34 = arg1;
    const s32 value = arg1 * 36;
    self->field_88 = at<float>(g_E199A0, value + 16);
    self->field_8C = at<float>(g_E199A0, value + 20);
    self->field_84 = at<float>(g_E199A0, value + 12);
    self->field_90 = at<float>(g_E199A0, value + 24);
    self->field_6C = exe::Random_UniformFloatRange(1, self->field_88, self->field_8C);
}

// 8FBF70
u8 GunBot_AcceptsTargetTurretClass(GunBot* self, Object_4* object) {
    Ref<Object_4> local3{};
    local3.address = addressOf(object);
    auto* local32 = local3.get();
    u32 local{};
    u32 local2[3]{};
    if (local32 && exe::Gun_TargetInFireWindow(self->field_68, local32, local2, &local, &local3)) {
        return u8(callVirtual<s32>(pointer<void>(self->field_68), 117, {local32}));
    }
    return 0;
}

// 8FC060
void GunBot_AttachDepthChargeClass(GunBot* self, s32 arg1) {
    exe::GunBot_Attach(self, arg1);
    at<s32>(self, 88) = self->field_50;
    self->field_5C = bitsOf(0.0f);
}

// 8FC5A0
RobotConfig* CG_scalar_deleting_dtor(RobotConfig* self, u32 arg1) {
    self->field_0 = kTable_RobotConfig;
    const s32 value_8 = self->field_8;
    if (value_8 != 0) {
        exe::free(value_8);
        self->field_8 = 0;
    }
    if (arg1 & 1) exe::free_BF65AC(self);
    return self;
}

// 8FC6D0
s32 read_AAFlakBot_parameters(RobotConfig* self, LuaObject* luaObject, s32 arg2) {
    struct { LuaObject part; u8 rest[16]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    auto* byName = exe::LuaObject_GetByName(luaObject, &luaObject2, kText_GoodRatio);
    auto* object = as<Object_11>(advance(self, arg2 * 32));
    object->field_C = exe::LuaObject_GetNumber(byName);
    exe::LuaObject_Destruct(&luaObject2, 0);
    object->field_10 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(luaObject, &luaObject2, kText_AngleErrMin));
    exe::LuaObject_Destruct(&luaObject2, 0);
    object->field_14 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(luaObject, &luaObject2, kText_AngleErrMin));
    exe::LuaObject_Destruct(&luaObject2, 0);
    object->field_18 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(luaObject, &luaObject2, kText_AngleErrBad));
    exe::LuaObject_Destruct(&luaObject2, 0);
    object->field_1C = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(luaObject, &luaObject2, kText_DistErrMin));
    exe::LuaObject_Destruct(&luaObject2, 0);
    object->field_20 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(luaObject, &luaObject2, kText_DistErrMax));
    exe::LuaObject_Destruct(&luaObject2, 0);
    object->field_24 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(luaObject, &luaObject2, kText_DistErrBad));
    exe::LuaObject_Destruct(&luaObject2, 0);
    struct { LuaObject part; u8 rest[16]; } luaObject3_{};
    LuaObject& luaObject3 = luaObject3_.part;
    object->field_28 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(luaObject, &luaObject3, kText_BulletThrowMul));
    return exe::LuaObject_Destruct(&luaObject3, 0);
}

// 8FC930
// to polish: 4 places without a name
bool validate_AAFlakBot_parameters(RobotConfig* self) {
    auto* object = as<Object_12>(&self->field_10.field_4);
    s32 value = 0;
    for (;;) {
        const float x = at<float>(object, -8);
        if (!(x >= 0.0f) || !(1.0f >= x)) break;
        const float x_0 = object->field_0;
        if (!(object->field_4 >= x_0)) break;
        const float x2 = at<float>(object, -4);
        if (!(x_0 >= x2) || !(x2 >= 0.0f)) break;
        const float x_C = object->field_C;
        if (!(object->field_10 >= x_C)) break;
        const float x_8 = object->field_8;
        if (!(x_C >= x_8) || !(x_8 >= 0.0f)) break;
        ++value;
        object = advance(object, 32);
        if (value >= 6) return true;
    }
    return false;
}

// 8FCA10
s32 read_TailGunnerBot_parameters(RobotConfig* self, LuaObject* luaObject, s32 arg2) {
    struct { LuaObject part; u8 rest[16]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    auto* byName = exe::LuaObject_GetByName(luaObject, &luaObject2, kText_AimPeriodMin);
    auto* object = as<Object_13>(advance(self, arg2 * 36));
    object->field_10 = exe::LuaReference_GetFloatOrDefault(byName, s32(floatBits(0.2f)));
    exe::LuaObject_Destruct(&luaObject2, 0);
    object->field_14 = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(luaObject, &luaObject2, kText_AimPeriodMax), 0.5f);
    exe::LuaObject_Destruct(&luaObject2, 0);
    object->field_C = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(luaObject, &luaObject2, kText_AngleError), 1.5f);
    exe::LuaObject_Destruct(&luaObject2, 0);
    object->field_18 = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(luaObject, &luaObject2, kText_ShootRange), 8e+02f);
    exe::LuaObject_Destruct(&luaObject2, 0);
    object->field_1C = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(luaObject, &luaObject2, kText_BulletThrowMul), 1.0f);
    exe::LuaObject_Destruct(&luaObject2, 0);
    object->field_20 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(luaObject, &luaObject2, kText_SectionTargetChance));
    exe::LuaObject_Destruct(&luaObject2, 0);
    object->field_24 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(luaObject, &luaObject2, kText_EngineRoomWeight));
    exe::LuaObject_Destruct(&luaObject2, 0);
    object->field_28 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(luaObject, &luaObject2, kText_MagazineWeight));
    exe::LuaObject_Destruct(&luaObject2, 0);
    struct { LuaObject part; u8 rest[16]; } luaObject3_{};
    LuaObject& luaObject3 = luaObject3_.part;
    object->field_2C = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(luaObject, &luaObject3, kText_FueltankWeight));
    return exe::LuaObject_Destruct(&luaObject3, 0);
}

// 8FCCA0
bool validate_TailGunnerBot_parameters(RobotConfig* self) {
    auto* object = &self->field_10;
    s32 value = 0;
    while (at<float>(object, -4) >= 0.0f) {
        const float x_0 = object->field_0;
        if (!(x_0 >= 0.0f)) break;
        const float x_4 = object->field_4;
        if (!(x_4 >= 0.0f) || !(x_4 >= x_0) || !(object->field_8 >= 4e+02f)) break;
        ++value;
        object = advance(object, 36);
        if (value >= 6) return true;
    }
    return false;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::crew::rest), "auto_ai", "GunBot_IdleRestTimer", GAME_MEMBER(GunBot_IdleRestTimer)},
    {EXE_ROW(fn::ai::GunBot_AttachLeadClass), "auto_ai", "GunBot_AttachLeadClass", GAME_MEMBER(GunBot_AttachLeadClass)},
    {EXE_ROW(fn::ai::AAGunnerBot_AcceptsTarget), "auto_ai", "AAGunnerBot_AcceptsTarget", GAME_MEMBER(AAGunnerBot_AcceptsTarget)},
    {EXE_ROW(fn::ai::GunBot_AttachTurretClass), "auto_ai", "GunBot_AttachTurretClass", GAME_MEMBER(GunBot_AttachTurretClass)},
    {EXE_ROW(fn::ai::GunBot_SetSkillTurretClass), "auto_ai", "GunBot_SetSkillTurretClass", GAME_MEMBER(GunBot_SetSkillTurretClass)},
    {EXE_ROW(fn::ai::GunBot_AcceptsTargetTurretClass), "auto_ai", "GunBot_AcceptsTargetTurretClass", GAME_MEMBER(GunBot_AcceptsTargetTurretClass)},
    {EXE_ROW(fn::ai::GunBot_AttachDepthChargeClass), "auto_ai", "GunBot_AttachDepthChargeClass", GAME_MEMBER(GunBot_AttachDepthChargeClass)},
    {EXE_ROW(fn::ai::CG_scalar_deleting_dtor_8FC5A0), "auto_ai", "CG_scalar_deleting_dtor", GAME_MEMBER(CG_scalar_deleting_dtor)},
    {EXE_ROW(fn::ai::read_AAFlakBot_parameters), "auto_ai", "read_AAFlakBot_parameters", GAME_MEMBER(read_AAFlakBot_parameters)},
    {EXE_ROW(fn::ai::validate_AAFlakBot_parameters), "auto_ai", "validate_AAFlakBot_parameters", GAME_MEMBER(validate_AAFlakBot_parameters)},
    {EXE_ROW(fn::ai::read_TailGunnerBot_parameters), "auto_ai", "read_TailGunnerBot_parameters", GAME_MEMBER(read_TailGunnerBot_parameters)},
    {EXE_ROW(fn::ai::validate_TailGunnerBot_parameters), "auto_ai", "validate_TailGunnerBot_parameters", GAME_MEMBER(validate_TailGunnerBot_parameters)},
};
extern "C" const x32::Fn k3a_008FBCE0 = GAME_MEMBER(GunBot_IdleRestTimer); extern "C" void k3_008FBCE0(x32::Cpu& c) { k3a_008FBCE0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
