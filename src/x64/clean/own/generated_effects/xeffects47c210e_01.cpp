// xeffects47c210e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xeffects47c210e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xeffects47c210e {
namespace {
// 47C210
Matrix* Matrix_MultiplyInto(Matrix* self, s32 arg1) {
    u32 local[16]{};
    exe::Matrix_Copy4x4X87(self, exe::Matrix_Multiply4x4(self, local, arg1));
    return self;
}

// 47D250
// to polish: 4 places without a name
Record54* Record54_Copy(Record54* self, Object_3* object) {
    part<s32>(self->items_0, 0) = object->field_0;
    part<s32>(self->items_0, 4) = object->field_4;
    part<float>(self->items_0, 8) = object->field_8;
    part<float>(self->items_0, 12) = object->field_C;
    part<float>(self->items_0, 16) = object->field_10;
    part<float>(self->items_0, 20) = object->field_14;
    part<float>(self->items_0, 24) = object->field_18;
    part<float>(self->items_0, 28) = object->field_1C;
    part<float>(self->items_0, 32) = object->field_20;
    part<float>(self->items_0, 36) = object->field_24;
    part<float>(self->items_0, 40) = object->field_28;
    part<float>(self->items_0, 44) = object->field_2C;
    part<float>(self->items_0, 48) = object->field_30;
    part<float>(self->items_0, 52) = object->field_34;
    part<float>(self->items_0, 56) = object->field_38;
    part<float>(self->items_0, 60) = object->field_3C;
    part<float>(self->items_0, 64) = object->field_40;
    part<float>(self->items_0, 68) = object->field_44;
    part<float>(self->items_0, 72) = object->field_48;
    self->items_0[76] = object->field_4C;
    part<s32>(self->items_0, 80) = object->field_50;
    return self;
}

// 47EB20
s32 function_47EB20(Bad_alloc_std* self) {
    if (!self) {
        self = nullptr;
    }
    else if (0xFFFFFFFFu / addressOf(self) < 84u) {
        s32 local{};
        local = 0;
        struct { Exception_std part; u8 rest[8]; } exception_std_{};
        Exception_std& exception_std = exception_std_.part;
        exe::exception(&exception_std, &local);
        exception_std.field_0 = kTable_bad_alloc_std;
        exe::throwException(&exception_std, s32(game::exe::var::rdata::rdata_E03CC0));
        return {};
    }
    return addressOf(allocate(u32(s32(addressOf(self)) * 84)));
}

// 480BF0
void SceneEntity_StopBlastEffect(SceneEntity* self) {
    auto* pointEffect_180 = self->pointEffect_180.get();
    if (pointEffect_180) {
        exe::PointEffect_StopChildren(pointEffect_180);
        pointEffect_180->field_9 = 1;
    }
}

// 481C90
Vector3* Vector3_ComponentMin(Vector3* self, Vec3* to, Vec3* to2) {
    const float z = to->z;
    float z2 = to2->z;
    if (z2 > z) z2 = z;
    const float y = to->y;
    float y2 = to2->y;
    if (y2 > y) y2 = y;
    const float x = to->x;
    const float x2 = to2->x;
    if (!(x2 > x)) {
        self->field_0 = x2;
        self->field_4 = y2;
        self->field_8 = z2;
        return self;
    }
    self->field_0 = x;
    self->field_4 = y2;
    self->field_8 = z2;
    return self;
}

// 4841F0
Record54* function_4841F0(Object_3* self, Object_3* object, Record54* record54, u32, u32, u32) {
    for (; self != object; ++self) {
        if (record54) exe::Record54_Copy(record54, self);
        record54 = advance(record54, 84);
    }
    return record54;
}

// 486950
void function_486950(Record54* record54, Record54* record542, s32 arg3) {
    for (; record54 != record542; record54 = advance(record54, 84)) exe::Record54_CopyAssign(record54, arg3);
}

// 486C30
void function_486C30(Record54* self, s32 i, Object_3* object, u32, u32, u32) {
    for (; i != 0; --i) {
        if (self) exe::Record54_Copy(self, object);
        self = advance(self, 84);
    }
}

// 48A1E0
void SoldierEntity_SpawnMuzzleEffect(SoldierEntity* self, s32 arg1) {
    if (self->field_170->field_24 != 0) {
        auto* pointEffect_0 = self->field_180.pointEffect_0.get();
        auto* effectReference = &self->field_180;
        if (!pointEffect_0 || exe::PointEffect_IsFinished(pointEffect_0)) {
            auto* pointEffect_02 = effectReference->pointEffect_0.get();
            if (pointEffect_02 && pointEffect_02->field_9 != 0) pointEffect_02 = exe::EffectReference_AdoptWithoutRetain(effectReference, 0);
            auto* entityPose_1ED4 = g_E188A8->entityPose_1ED4.get();
            Object_11 local{};
            PointEffect pointEffect{};
            Vector3 vector3{};
            PointEffect pointEffect2{};
            struct { Matrix part; u8 rest[12]; } matrix_{};
            Matrix& matrix = matrix_.part;
            struct { Matrix part; u8 rest[4]; } matrix2_{};
            Matrix& matrix2 = matrix2_.part;
            if (entityPose_1ED4) {
                if (entityPose_1ED4->worldValid == 0) pointEffect_02 = exe::EntityPose_RefreshWorld(entityPose_1ED4, pointEffect_02);
                if (self->field_C8 == 0) exe::EntityPose_RefreshWorld(self, pointEffect_02);
                pointEffect.field_4 = self->field_FC - entityPose_1ED4->field_FC;
                vector3.field_C = self->field_100 - entityPose_1ED4->field_100;
                auto* camera_19FC = g_E188A8->camera_19FC.get();
                pointEffect.field_0 = self->field_104 - entityPose_1ED4->field_104;
                vector3.field_0 = pointEffect.field_4;
                vector3.field_4 = vector3.field_C;
                vector3.field_8 = pointEffect.field_0;
                pointEffect.field_0 = exe::Camera_GetFovAspectProduct(camera_19FC);
                pointEffect.field_4 = float(std::sin(double(pointEffect.field_0)));
                pointEffect.field_0 = pointEffect.field_4;
                auto* singleton = exe::SoldierGlobals_GetSingleton(0);
                const float lengthFloatThreshold = exe::Vector3_LengthFloatThreshold(&vector3);
                if (!(lengthFloatThreshold * pointEffect.field_0 > singleton->field_8)) {
                    const bool result = callVirtual<bool>(self, 23, {58});
                    vector3.field_0 = 0.0f;
                    vector3.field_8 = 0.0f;
                    if (!result) {
                        vector3.field_4 = 1.5707964f;
                        exe::Matrix_Copy4x4X87(&matrix, exe::Matrix_BuildFromEulerYXZ(&matrix2, &vector3));
                        auto* child_170 = self->field_170.get();
                        const float x = child_170->field_18.x;
                        auto* child_178 = self->field_178.get();
                        local.field_10 = 0;
                        matrix.place = x;
                        const float y = child_170->field_18.y;
                        local.field_C = 0;
                        matrix.field_34 = y;
                        const float z = child_170->field_18.z;
                        local.field_8 = 1;
                        local.matrix_4.address = addressOf(&matrix);
                        matrix.field_38 = z;
                        const s32 value_C = child_178->field_160->field_C;
                        local.matrix_0.address = addressOf(&matrix);
                        pointEffect2.field_0 = floatOf(addressOf(&local));
                        exe::function_440490(&local, &child_170->field_14);
                        exe::RetainedReference_Assign(effectReference, exe::PointEffect_CreateWithParentMatrix(&pointEffect2, value_C, local.matrix_0, local.matrix_4, local.field_8, local.field_C, local.field_10));
                        exe::RefPtrSlot_Release(&pointEffect2);
                        auto* pointEffect_03 = effectReference->pointEffect_0.get();
                        if (pointEffect_03) pointEffect_03->field_9 = 1;
                    }
                    else {
                        vector3.field_4 = -1.5707964f;
                        exe::Matrix_Copy4x4X87(&matrix, exe::Matrix_BuildFromEulerYXZ(&matrix2, &vector3));
                        if (arg1 == 1) {
                            auto* child_1702 = self->field_170.get();
                            auto* p = &child_1702->field_18;
                            pointEffect.field_0 = child_1702->field_18.x + 0.3f;
                            vector3.field_C = p->y + 0.37f;
                            pointEffect.field_4 = p->z + 0.15f;
                            matrix.place = pointEffect.field_0;
                            matrix.field_34 = vector3.field_C;
                            matrix.field_38 = pointEffect.field_4;
                        }
                        else {
                            auto* child_1703 = self->field_170.get();
                            if (arg1 == 2) {
                                auto* p2 = &child_1703->field_18;
                                pointEffect.field_0 = child_1703->field_18.x + 0.3f;
                                vector3.field_C = p2->y - 0.2f;
                                pointEffect.field_4 = 0.2f + p2->z;
                                matrix.place = pointEffect.field_0;
                                matrix.field_34 = vector3.field_C;
                                matrix.field_38 = pointEffect.field_4;
                            }
                            else {
                                auto* p3 = &child_1703->field_18;
                                matrix.place = child_1703->field_18.x;
                                matrix.field_34 = p3->y;
                                matrix.field_38 = p3->z;
                            }
                        }
                        vector3.field_0 = 3.1415927f;
                        vector3.field_4 = 0.0f;
                        vector3.field_8 = 0.0f;
                        exe::Matrix_MultiplyInto(&matrix, exe::Matrix_BuildFromEulerYXZ(&matrix2, &vector3));
                        auto* child_1704 = self->field_170.get();
                        const s32 value_C2 = self->field_178->field_160->field_C;
                        local.field_10 = 0;
                        local.field_C = 0;
                        local.field_8 = 1;
                        local.matrix_4.address = addressOf(&matrix);
                        local.matrix_0.address = addressOf(&matrix);
                        pointEffect.field_0 = floatOf(addressOf(&local));
                        exe::function_440490(&local, &child_1704->field_14);
                        exe::RetainedReference_Assign(effectReference, exe::PointEffect_CreateWithParentMatrix(&pointEffect, value_C2, local.matrix_0, local.matrix_4, local.field_8, local.field_C, local.field_10));
                        exe::RefPtrSlot_Release(&pointEffect);
                    }
                }
            }
        }
    }
}

// 48D330
void* function_48D330(u32 value, Record54* record54, s32 arg2, Object_3* object) {
    exe::function_486C30(record54, arg2, object, value, object, value & 0xFFFFFF00u);
    return as<void>(advance(record54, arg2 * 84));
}

// 48E100
Object_20* function_48E100(Object_19* self, Object_20* object, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    checked::checkIteratorOwner(arg2, arg4);
    if (arg3 != arg5) self->field_8 = exe::STL_Record54Range_Copy(arg5, self->field_8, arg3);
    object->field_4 = arg3;
    object->field_0 = arg2;
    return object;
}

// 490400
void function_490400() {
    CharacterString characterString{};
    characterString.field_18 = 15;
    characterString.field_14 = 0;
    characterString.field_4 = 0;
    exe::CharacterString_AssignCounted(&characterString, kText_vector_T_too_long, 18);
    struct { Logic_error_std part; u8 rest[36]; } logic_error_std_{};
    Logic_error_std& logic_error_std = logic_error_std_.part;
    exe::NativeLegacyLogicError_Construct(&logic_error_std, &characterString);
    logic_error_std.field_0 = kTable_length_error_std;
    exe::throwException(&logic_error_std, s32(game::exe::var::rdata::rdata_D83F98));
    return;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_Matrix_MultiplyInto), "auto_effects", "Matrix_MultiplyInto", GAME_MEMBER(Matrix_MultiplyInto)},
    {EXE_ROW(fn::other::BSP_Record54_Copy), "auto_effects", "Record54_Copy", GAME_MEMBER(Record54_Copy)},
    {EXE_ROW(fn::effects::fn_47EB20), "auto_effects", "function_47EB20", GAME_MEMBER(function_47EB20)},
    {EXE_ROW(fn::soldier::stops), "auto_effects", "SceneEntity_StopBlastEffect", GAME_MEMBER(SceneEntity_StopBlastEffect)},
    {EXE_ROW(fn::effects::Vector3_ComponentMin), "auto_effects", "Vector3_ComponentMin", GAME_REGISTERS(Vector3_ComponentMin)},
    {EXE_ROW(fn::effects::fn_4841F0), "auto_effects", "function_4841F0", GAME_REGISTERS(function_4841F0)},
    {EXE_ROW(fn::effects::fn_486950), "auto_effects", "function_486950", GAME_CDECL(function_486950)},
    {EXE_ROW(fn::effects::fn_486C30), "auto_effects", "function_486C30", GAME_REGISTERS(function_486C30)},
    {EXE_ROW(fn::other::BSP_SoldierEntity_SpawnMuzzleEffect), "auto_effects", "SoldierEntity_SpawnMuzzleEffect", GAME_MEMBER(SoldierEntity_SpawnMuzzleEffect)},
    {EXE_ROW(fn::effects::fn_48D330), "auto_effects", "function_48D330", GAME_MEMBER(function_48D330)},
    {EXE_ROW(fn::effects::fn_48E100), "auto_effects", "function_48E100", GAME_MEMBER(function_48E100)},
    {EXE_ROW(fn::effects::fn_490400), "auto_effects", "function_490400", GAME_STDCALL(function_490400)},
};
extern "C" const x32::Fn k3a_0048A1E0 = GAME_MEMBER(SoldierEntity_SpawnMuzzleEffect); extern "C" void k3_0048A1E0(x32::Cpu& c) { k3a_0048A1E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0047C210 = GAME_MEMBER(Matrix_MultiplyInto); extern "C" void k3_0047C210(x32::Cpu& c) { k3a_0047C210(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0047EB20 = GAME_MEMBER(function_47EB20); extern "C" void k3_0047EB20(x32::Cpu& c) { k3a_0047EB20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00480BF0 = GAME_MEMBER(SceneEntity_StopBlastEffect); extern "C" void k3_00480BF0(x32::Cpu& c) { k3a_00480BF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004841F0 = GAME_REGISTERS(function_4841F0); extern "C" void k3_004841F0(x32::Cpu& c) { k3a_004841F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00486950 = GAME_CDECL(function_486950); extern "C" void k3_00486950(x32::Cpu& c) { k3a_00486950(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00486C30 = GAME_REGISTERS(function_486C30); extern "C" void k3_00486C30(x32::Cpu& c) { k3a_00486C30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0048D330 = GAME_MEMBER(function_48D330); extern "C" void k3_0048D330(x32::Cpu& c) { k3a_0048D330(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0048E100 = GAME_MEMBER(function_48E100); extern "C" void k3_0048E100(x32::Cpu& c) { k3a_0048E100(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00490400 = GAME_STDCALL(function_490400); extern "C" void k3_00490400(x32::Cpu& c) { k3a_00490400(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0047D250 = GAME_MEMBER(Record54_Copy); extern "C" void k3_0047D250(x32::Cpu& c) { k3a_0047D250(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
