// xai8fcd60e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai8fcd60e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xai8fcd60e {
namespace {
// 8FCD60
s32 read_AAGunnerBot_parameters(RobotConfig* self, LuaObject* luaObject, s32 arg2) {
    struct { LuaObject part; u8 rest[16]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    auto* byName = exe::LuaObject_GetByName(luaObject, &luaObject2, kText_AngleDiffErrorRatio);
    auto* object = as<Object_3>(advance(self, arg2 * 16));
    object->field_C = exe::LuaObject_GetNumber(byName);
    exe::LuaObject_Destruct(&luaObject2, 0);
    object->field_10 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(luaObject, &luaObject2, kText_Dist2AngleErrRatio));
    exe::LuaObject_Destruct(&luaObject2, 0);
    object->field_14 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(luaObject, &luaObject2, kText_ConstAngleError));
    exe::LuaObject_Destruct(&luaObject2, 0);
    struct { LuaObject part; u8 rest[16]; } luaObject3_{};
    LuaObject& luaObject3 = luaObject3_.part;
    object->field_18 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(luaObject, &luaObject3, kText_BulletThrowMul));
    return exe::LuaObject_Destruct(&luaObject3, 0);
}

// 8FCEA0
// to polish: 2 places without a name
bool validate_AAGunnerBot_parameters(RobotConfig* self) {
    auto* object = &self->field_14;
    s32 value = 0;
    for (;;) {
        if (!(at<float>(object, -8) >= 0.0f) || !(at<float>(object, -4) >= 0.0f) || !(object->field_0 >= 0.0f)) return false;
        ++value;
        object = advance(object, 16);
        if (value >= 6) return true;
    }
}

// 8FCF30
s32 read_ArtillerySubDirectorBot_parameters(RobotConfig* self, LuaObject* luaObject, s32 arg2) {
    struct { LuaObject part; u8 rest[16]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    auto* byName = exe::LuaObject_GetByName(luaObject, &luaObject2, kText_MaxErrorRadius);
    auto* object = as<Object_5>(advance(self, arg2 * 40));
    object->field_C = exe::LuaObject_GetNumber(byName);
    exe::LuaObject_Destruct(&luaObject2, 0);
    object->field_10 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(luaObject, &luaObject2, kText_ErrorRangeMul));
    exe::LuaObject_Destruct(&luaObject2, 0);
    object->field_14 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(luaObject, &luaObject2, kText_MinErrorMul));
    exe::LuaObject_Destruct(&luaObject2, 0);
    object->field_18 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(luaObject, &luaObject2, kText_ApproachMulMin));
    exe::LuaObject_Destruct(&luaObject2, 0);
    object->field_1C = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(luaObject, &luaObject2, kText_ApproachMulMax));
    exe::LuaObject_Destruct(&luaObject2, 0);
    object->field_20 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(luaObject, &luaObject2, kText_DeviationMul));
    exe::LuaObject_Destruct(&luaObject2, 0);
    object->field_24 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(luaObject, &luaObject2, kText_AngleChange));
    exe::LuaObject_Destruct(&luaObject2, 0);
    object->field_28 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(luaObject, &luaObject2, kText_ErrorDistIncStartTime));
    exe::LuaObject_Destruct(&luaObject2, 0);
    object->field_2C = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(luaObject, &luaObject2, kText_ErrorDistIncFullTime));
    exe::LuaObject_Destruct(&luaObject2, 0);
    struct { LuaObject part; u8 rest[16]; } luaObject3_{};
    LuaObject& luaObject3 = luaObject3_.part;
    object->field_30 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(luaObject, &luaObject3, kText_BulletThrowMul));
    return exe::LuaObject_Destruct(&luaObject3, 0);
}

// 8FD230
// to polish: 3 places without a name
bool validate_ArtillerySubDirectorBot_parameters(RobotConfig* self) {
    auto* object = &self->field_14;
    s32 value = 0;
    while (at<float>(object, -8) >= 0.0f) {
        const float x = at<float>(object, -4);
        if (!(x >= 0.0f) || !(1.0f >= x)) break;
        const float x_0 = object->field_0;
        if (!(x_0 >= 0.0f) || !(1.0f >= x_0)) break;
        const float x_4 = object->field_4;
        if (!(x_4 >= 0.0f) || !(1.0f > x_4)) break;
        const float x_8 = object->field_8;
        if (!(x_8 >= 0.0f) || !(1.0f > x_8)) break;
        const float x_C = object->field_C;
        if (!(x_C >= 0.0f) || !(1e+02f > x_C) || !(object->field_14 >= 0.0f) || !(object->field_18 >= 0.0f)) break;
        const float x_10 = object->field_10;
        if (!(x_10 >= 0.0f) || !(6.2831855f >= x_10)) break;
        ++value;
        object = advance(object, 40);
        if (value >= 6) return true;
    }
    return false;
}

// 8FD580
// to polish: 5 places without a name
bool validate_ArtilleryGunnerBot_parameters(RobotConfig* self) {
    auto* object = as<Object_6>(&self->field_14.field_8);
    s32 value = 0;
    while (at<float>(object, -12) >= 1.0f && at<float>(object, -16) >= 0.0f && object->field_0 >= 0.0f && object->field_4 >= 0.0f && object->field_8 >= 0.0f) {
        const float x = at<float>(object, -4);
        if (!(x >= 0.0f) || !(1.0f >= x) || !(at<float>(object, -8) >= 0.0f)) break;
        ++value;
        object = advance(object, 28);
        if (value >= 6) return true;
    }
    return false;
}

// 8FD640
s32 read_TorpedoBot_parameters(RobotConfig* self, LuaObject* luaObject, s32 arg2) {
    struct { LuaObject part; u8 rest[16]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    auto* byName = exe::LuaObject_GetByName(luaObject, &luaObject2, kText_AngleErrMin);
    auto* object = as<Object_7>(advance(self, arg2 * 20));
    object->field_C = exe::LuaObject_GetNumber(byName);
    exe::LuaObject_Destruct(&luaObject2, 0);
    object->field_10 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(luaObject, &luaObject2, kText_AngleErrMax));
    exe::LuaObject_Destruct(&luaObject2, 0);
    object->field_14 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(luaObject, &luaObject2, kText_FireTargetAccuracy));
    exe::LuaObject_Destruct(&luaObject2, 0);
    object->field_18 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(luaObject, &luaObject2, kText_AnyTargetAccuracy));
    exe::LuaObject_Destruct(&luaObject2, 0);
    struct { LuaObject part; u8 rest[16]; } luaObject3_{};
    LuaObject& luaObject3 = luaObject3_.part;
    object->field_1C = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(luaObject, &luaObject3, kText_BulletThrowMul));
    return exe::LuaObject_Destruct(&luaObject3, 0);
}

// 8FD7D0
// to polish: 3 places without a name
bool validate_TorpedoBot_parameters(RobotConfig* self) {
    auto* object = &self->field_14;
    s32 value = 0;
    for (;;) {
        const float x = at<float>(object, -8);
        if (!(x >= 0.0f) || !(at<float>(object, -4) >= x) || !(object->field_0 >= 0.0f) || !(object->field_4 >= 0.0f)) return false;
        ++value;
        object = advance(object, 20);
        if (value >= 6) return true;
    }
}

// 8FD880
s32 read_DepthChargeBot_parameters(RobotConfig* self, LuaObject* luaObject, s32 arg2) {
    struct { LuaObject part; u8 rest[16]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    auto* byName = exe::LuaObject_GetByName(luaObject, &luaObject2, kText_AttackDist);
    auto* object = as<Object_7>(advance(self, arg2 * 20));
    object->field_C = exe::LuaObject_GetNumber(byName);
    exe::LuaObject_Destruct(&luaObject2, 0);
    object->field_10 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(luaObject, &luaObject2, kText_BulletThrowMul));
    exe::LuaObject_Destruct(&luaObject2, 0);
    object->field_14 = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(luaObject, &luaObject2, kText_ContinuousFireTime), 0.5f);
    exe::LuaObject_Destruct(&luaObject2, 0);
    struct { LuaObject part; u8 rest[16]; } luaObject3_{};
    LuaObject& luaObject3 = luaObject3_.part;
    object->field_18 = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByIndex(exe::LuaObject_GetByName(luaObject, &luaObject3, kText_FireDelay), &luaObject2, 1), 0);
    exe::LuaObject_Destruct(&luaObject3, exe::LuaObject_Destruct(&luaObject2, 0));
    struct { LuaObject part; u8 rest[16]; } luaObject4_{};
    LuaObject& luaObject4 = luaObject4_.part;
    struct { LuaObject part; u8 rest[16]; } luaObject5_{};
    LuaObject& luaObject5 = luaObject5_.part;
    object->field_1C = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByIndex(exe::LuaObject_GetByName(luaObject, &luaObject5, kText_FireDelay), &luaObject4, 2), 0.5f);
    return exe::LuaObject_Destruct(&luaObject5, exe::LuaObject_Destruct(&luaObject4, 0));
}

// 8FDA60
// to polish: 2 places without a name
bool validate_DepthChargeBot_parameters(RobotConfig* self) {
    auto* object = as<Object_9>(&self->field_14.field_4);
    s32 value = 0;
    while (at<float>(object, -12) > 0.0f && at<float>(object, -4) >= 0.0f) {
        const float x_0 = object->field_0;
        if (!(x_0 >= 0.0f) || !(object->field_4 >= x_0)) break;
        ++value;
        object = advance(object, 20);
        if (value >= 6) return true;
    }
    return false;
}

// 8FDAF0
void GunBot_WorldDirectionToGunAngles(GunBot* self, Vec3* to, s32 arg1, float* to2) {
    Direction direction{};
    direction.x = self->field_0 - to->x;
    direction.y = self->field_4 - to->y;
    direction.field_8 = self->field_8 - to->z;
    Vector3f vector3f{};
    exe::Vector3f_TransformDirectionOptionalNormalize(&vector3f, &direction, arg1, 0);
    const float length2 = exe::Vector3f_Length(&vector3f);
    const float x = !(length2 > 0.0f) ? 0.0f : 1.0f / length2;
    direction.x = vector3f.field_0 * x;
    direction.y = vector3f.field_4 * x;
    direction.field_8 = x * vector3f.field_8;
    exe::Direction_ToPitchYaw(&direction, to2 + 1, to2);
    *to2 = -0.0f - *to2;
}

// 8FDBA0
void GunBot_ClearFireTargetBallisticClass(GunBot* self) {
    exe::GunBot_ClearFireTarget(self);
    const s32 value_1AC = self->field_50->field_1AC;
    if (value_1AC == 8 || exe::PartySlot_IsAiHeld(value_1AC)) callVirtual(self->field_68.get(), 122, {0});
}

// 8FDBE0
// to polish: 9 places without a name
void AAFlakBot_RollError(AAFlakBot* self) {
    auto* object = as<Object_16>(advance(g_E1999C.get(), self->field_34 * 32));
    const float uniformFloatRange = exe::Random_UniformFloatRange(1, 0, 1e+02f);
    float x{};
    if (object->field_C * 1e+02f > uniformFloatRange) {
        const float uniformFloatRange2 = exe::Random_UniformFloatRange(1, object->field_10, object->field_14);
        const u32 nextU32 = exe::RandomThreads_NextU32(1);
        const s32 value = self->field_34 * 32;
        const float x2 = float((nextU32 & 1 ? 2 : 0) - 1) * uniformFloatRange2 * 3.1415927f / 1.8e+02f;
        self->actFireState = x2;
        auto* object_15 = g_E1999C.get();
        const float uniformFloatRange3 = exe::Random_UniformFloatRange(1, at<s32>(object_15, value + 16), at<s32>(object_15, value + 20));
        const u32 nextU322 = exe::RandomThreads_NextU32(1);
        const s32 value2 = self->field_34 * 32;
        const float x3 = float((nextU322 & 1 ? 2 : 0) - 1) * uniformFloatRange3 * 3.1415927f / 1.8e+02f;
        self->fireDelay = x3;
        auto* object_152 = g_E1999C.get();
        const float uniformFloatRange4 = exe::Random_UniformFloatRange(1, at<s32>(object_152, value2 + 28), at<s32>(object_152, value2 + 32));
        x = float((exe::RandomThreads_NextU32(1) & 1 ? 2 : 0) - 1) * uniformFloatRange4;
    }
    else {
        const float uniformFloatRange5 = exe::Random_UniformFloatRange(1, object->field_14, object->field_18);
        const u32 nextU323 = exe::RandomThreads_NextU32(1);
        const s32 value3 = self->field_34 * 32;
        const float x4 = float((nextU323 & 1 ? 2 : 0) - 1) * uniformFloatRange5 * 3.1415927f / 1.8e+02f;
        self->actFireState = x4;
        auto* object_153 = g_E1999C.get();
        const float uniformFloatRange6 = exe::Random_UniformFloatRange(1, at<s32>(object_153, value3 + 20), at<s32>(object_153, value3 + 24));
        const u32 nextU324 = exe::RandomThreads_NextU32(1);
        const s32 value4 = self->field_34 * 32;
        const float x5 = float((nextU324 & 1 ? 2 : 0) - 1) * uniformFloatRange6 * 3.1415927f / 1.8e+02f;
        self->fireDelay = x5;
        auto* object_154 = g_E1999C.get();
        const float uniformFloatRange7 = exe::Random_UniformFloatRange(1, at<s32>(object_154, value4 + 32), at<s32>(object_154, value4 + 36));
        x = float((exe::RandomThreads_NextU32(1) & 1 ? 2 : 0) - 1) * uniformFloatRange7;
    }
    self->horzAngleError = x;
    self->vertAngleError = g_F876A4;
    auto* allocate2 = as<Object_17>(allocate(8u));
    if (!allocate2) {
        allocate2 = nullptr;
    }
    else {
        const float horzAngleError = self->horzAngleError;
        allocate2->table = kTable_GunShotCommand;
        allocate2->field_4 = horzAngleError;
    }
    auto* child_68 = self->field_68.get();
    if (allocate2) {
        auto* child_41C = child_68->field_41C.get();
        if (child_41C) {
            callVirtual(child_41C, 0, {1});
            child_68->field_41C.address = 0;
        }
        child_68->field_41C.address = addressOf(allocate2);
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::read_AAGunnerBot_parameters), "auto_ai", "read_AAGunnerBot_parameters", GAME_MEMBER(read_AAGunnerBot_parameters)},
    {EXE_ROW(fn::ai::validate_AAGunnerBot_parameters), "auto_ai", "validate_AAGunnerBot_parameters", GAME_MEMBER(validate_AAGunnerBot_parameters)},
    {EXE_ROW(fn::ai::read_ArtillerySubDirectorBot_parameters), "auto_ai", "read_ArtillerySubDirectorBot_parameters", GAME_MEMBER(read_ArtillerySubDirectorBot_parameters)},
    {EXE_ROW(fn::ai::validate_ArtillerySubDirectorBot_parameters), "auto_ai", "validate_ArtillerySubDirectorBot_parameters", GAME_MEMBER(validate_ArtillerySubDirectorBot_parameters)},
    {EXE_ROW(fn::ai::validate_ArtilleryGunnerBot_parameters), "auto_ai", "validate_ArtilleryGunnerBot_parameters", GAME_MEMBER(validate_ArtilleryGunnerBot_parameters)},
    {EXE_ROW(fn::ai::read_TorpedoBot_parameters), "auto_ai", "read_TorpedoBot_parameters", GAME_MEMBER(read_TorpedoBot_parameters)},
    {EXE_ROW(fn::ai::validate_TorpedoBot_parameters), "auto_ai", "validate_TorpedoBot_parameters", GAME_MEMBER(validate_TorpedoBot_parameters)},
    {EXE_ROW(fn::ai::read_DepthChargeBot_parameters), "auto_ai", "read_DepthChargeBot_parameters", GAME_MEMBER(read_DepthChargeBot_parameters)},
    {EXE_ROW(fn::ai::validate_DepthChargeBot_parameters), "auto_ai", "validate_DepthChargeBot_parameters", GAME_MEMBER(validate_DepthChargeBot_parameters)},
    {EXE_ROW(fn::weapons::BSP_GunBot_WorldDirectionToGunAngles), "auto_ai", "GunBot_WorldDirectionToGunAngles", GAME_REGISTERS(GunBot_WorldDirectionToGunAngles)},
    {EXE_ROW(fn::ai::GunBot_ClearFireTargetBallisticClass), "auto_ai", "GunBot_ClearFireTargetBallisticClass", GAME_MEMBER(GunBot_ClearFireTargetBallisticClass)},
    {EXE_ROW(fn::crew::newError), "auto_ai", "AAFlakBot_RollError", GAME_MEMBER(AAFlakBot_RollError)},
};
extern "C" const x32::Fn k3a_008FDAF0 = GAME_REGISTERS(GunBot_WorldDirectionToGunAngles); extern "C" void k3_008FDAF0(x32::Cpu& c) { k3a_008FDAF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008FDBE0 = GAME_MEMBER(AAFlakBot_RollError); extern "C" void k3_008FDBE0(x32::Cpu& c) { k3a_008FDBE0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
