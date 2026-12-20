// xscript40ee00_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xscript40ee00_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xscript40ee00 {
namespace {
// 40EE00
void DYN_Vector4_SetCapacity(s32 extra, Object_25* object) {
    object->field_8 = extra;
    auto* child_0 = object->field_0.get();
    object->field_0.address = addressOf(exe::operator_new((highProductUnsigned(u32(extra), 4u) != 0u ? -1 : 0) | extra * 4));
    for (s32 i = 0; i < object->field_4; ++i) object->field_0.get()[i] = child_0[i];
    if (child_0) exe::free(child_0);
}

// 4391A0
s32 function_4391A0(Object_24* self, s32 index) {
    checked::checkIndex<4>(self, index);
    return s32(u32(self->field_4) + u32(index) * 4);
}

// 59ADC0
s32 Color_StaticWhite() {
    if (g_E19528 & 1) return s32(game::exe::var::data::data_E19518);
    global<u32>(game::exe::var::data::data_E19528) |= 1;
    g_E19518 = 1.0f;
    g_E1951C = 1.0f;
    g_E19520 = 1.0f;
    g_E19524 = 1.0f;
    return s32(game::exe::var::data::data_E19518);
}

// 63BCD0
void function_63BCD0(Object_13* self) {
    const s32 value_8 = self->field_8;
    checked::checkIteratorRange(self->field_4, value_8);
    const s32 value_4 = self->field_4;
    checked::checkIteratorRange(value_4, self->field_8);
    u32 local[2]{};
    exe::function_63AD10(self, local, self, value_4, self, value_8);
}

// 6EC240
void MCatapult_PoseLaunchingPlane(MCatapult* self) {
    auto* node_3BC = self->node_3BC.get();
    float local{};
    struct { Object_33 part; u8 rest[20]; } local2_{};
    Object_33& local2 = local2_.part;
    if (node_3BC) {
        if (!self->node_3C8) {
            auto* localMatrix = exe::Node_GetLocalMatrix(node_3BC);
            auto* p = &localMatrix->field_30;
            local2.field_0 = localMatrix->field_30.x;
            local2.field_4 = p->y;
            local2.field_8 = p->z;
            local = -0.0f - self->field_4B4;
            exe::Matrix_Copy4x4X87(&local2.field_5C, exe::Matrix_BuildRotationY(&local2.field_9C, &local));
            local2.field_C = -0.0f - self->field_4B8;
            exe::Matrix_Copy4x4X87(&local2.field_1C, exe::Matrix_BuildRotationX(&local2.field_11C, &local2.field_C));
            s32* p2 = pointer<s32>(self->node_3BC->table + 56);
            auto* multiply4x4 = exe::Matrix_Multiply4x4(&local2.field_1C, &local2.field_DC, &local2.field_5C);
            call(u32(*p2), self->node_3BC, {multiply4x4});
            callVirtual(self->node_3BC.get(), 11 /* SetLocalPosition */, {&local2});
        }
        else {
            auto* localMatrix2 = exe::Node_GetLocalMatrix(node_3BC);
            auto* p3 = &localMatrix2->field_30;
            local2.field_0 = localMatrix2->field_30.x;
            local2.field_4 = p3->y;
            local2.field_8 = p3->z;
            local = -0.0f - self->field_4B4;
            exe::Matrix_Copy4x4X87(&local2.field_5C, exe::Matrix_BuildRotationY(&local2.field_9C, &local));
            callVirtual(self->node_3BC.get(), 14 /* SetLocalMatrix */, {&local2.field_5C});
            callVirtual(self->node_3BC.get(), 11 /* SetLocalPosition */, {&local2});
            auto* localMatrix3 = exe::Node_GetLocalMatrix(self->node_3C8);
            auto* p4 = &localMatrix3->field_30;
            local2.field_0 = localMatrix3->field_30.x;
            local2.field_4 = p4->y;
            local2.field_8 = p4->z;
            local = -0.0f - self->field_4B8;
            exe::Matrix_Copy4x4X87(&local2.field_5C, exe::Matrix_BuildRotationX(&local2.field_9C, &local));
            callVirtual(self->node_3C8.get(), 14 /* SetLocalMatrix */, {&local2.field_5C});
            callVirtual(self->node_3C8.get(), 11 /* SetLocalPosition */, {&local2});
        }
    }
    auto* child_4A8 = self->field_4A8.get();
    if (child_4A8) {
        auto* child_3D0 = child_4A8->field_3D0.get();
        if (child_3D0 && child_3D0->field_900 == 3) {
            local2.field_1C.row = 1.0f;
            local2.field_1C.field_4 = 0.0f;
            local2.field_1C.field_8 = 0.0f;
            local2.field_1C.w0 = 0.0f;
            local2.field_1C.up.field_0 = 0.0f;
            local2.field_1C.up.field_4 = 1.0f;
            local2.field_1C.up.field_8 = 0.0f;
            local2.field_1C.w1 = 0.0f;
            local2.field_1C.forward.field_0 = 0.0f;
            local2.field_1C.forward.field_4 = 0.0f;
            local2.field_1C.forward.field_8 = 1.0f;
            local2.field_48 = 0.0f;
            local2.field_4C = 0.0f;
            local2.field_50 = 0.0f;
            local2.field_54 = 0.0f;
            local2.field_58 = 1.0f;
            exe::Matrix_Copy4x4X87(&local2.field_5C, &local2.field_1C);
            const float x_E8 = self->field_3F4->field_E8;
            local2.field_8C = 0.0f;
            const float x_4CC = self->field_4CC;
            local2.field_90 = x_E8;
            const float x = -0.0f - self->field_4B4;
            local2.field_94 = x_4CC;
            local2.field_C = x;
            exe::Matrix_Copy4x4X87(&local2.field_1C, exe::Matrix_BuildRotationY(&local2.field_DC, &local2.field_C));
            local = -0.0f - self->field_4B8;
            exe::Matrix_Copy4x4X87(&local2.field_9C, exe::Matrix_BuildRotationX(&local2.field_11C, &local));
            exe::Matrix_Copy4x4X87(&local2.field_5C, exe::Matrix_Multiply4x4(exe::Matrix_Multiply4x4(&local2.field_5C, &local2.field_19C, &local2.field_9C), &local2.field_15C, &local2.field_1C));
            auto* child_4A82 = self->field_4A8.get();
            local2.field_10 = self->field_A4 + local2.field_8C;
            local2.field_14 = self->field_A8 + local2.field_90;
            local2.field_18 = self->field_AC + local2.field_94;
            local2.field_8C = local2.field_10;
            local2.field_90 = local2.field_14;
            local2.field_94 = local2.field_18;
            callVirtual(child_4A82->field_3D0.get(), 34, {&local2.field_5C});
        }
    }
}

// 7B91C0
bool WeaponController_HasOrdnanceOfKind(WeaponController* self, s32 arg1, s32 arg2) {
    auto* p = &self->field_974;
    for (s32 i = 0; i < self->field_994; ++i) {
        auto* result = callVirtual<Object_31*>(p[i].get(), 136, {arg2});
        if (result && callVirtual<bool>(result, 2, {arg1})) return true;
    }
    return false;
}

// 862CD0
// to polish: block left with break
void GunneryTargetRecord_Update(GunneryTargetRecord* self) {
    auto* entityPose_1C = self->entityPose_1C.get();
    if (entityPose_1C) {
        auto* entityPose_18 = self->entityPose_18.get();
        if (entityPose_18) {
            const float global_F876A4 = g_F876A4;
            auto* child_390 = entityPose_18->field_390.get();
            self->field_14.address = addressOf(child_390);
            const s32 worldValid = entityPose_1C->worldValid;
            Object_18 local{};
            local.field_C = global_F876A4;
            if (worldValid == 0) child_390 = exe::EntityPose_RefreshWorld(entityPose_1C, child_390);
            auto* entityPose_182 = self->entityPose_18.get();
            if (entityPose_182->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_182, child_390);
            Vector3 vector3{};
            vector3.field_0 = entityPose_182->field_FC - entityPose_1C->field_FC;
            vector3.field_4 = entityPose_182->field_100 - entityPose_1C->field_100;
            vector3.field_8 = entityPose_182->field_104 - entityPose_1C->field_104;
            const float lengthFloatThreshold = exe::Vector3_LengthFloatThreshold(&vector3);
            float x = lengthFloatThreshold / self->entityPose_18->field_490;
            if (0.0f > x) {
                x = 0.0f;
            }
            else if (x > 1.0f) x = 1.0f;
            Object_21* child_14{};
            do {
                child_14 = self->field_14.get();
                float x2{};
                if (self->field_88 == 0) {
                    const float x_C = local.field_C;
                    auto* object = as<Object_23>(advance(g_E19994.get(), s32(addressOf(child_14)) * 40));
                    if (!(x_C - self->field_84 > object->field_28)) break;
                    const float x_70 = self->field_70;
                    x2 = (x_C - self->field_80) / object->field_2C * object->field_C * x + x_70;
                }
                else {
                    self->field_84 = local.field_C;
                    const s32 value = s32(addressOf(child_14)) * 5;
                    auto* object_22 = g_E19994.get();
                    auto* object2 = as<Object_21>(advance(object_22, value * 8));
                    vector3.field_C = at<float>(object_22, value * 8 + 24);
                    auto* entityPose_1C2 = self->entityPose_1C.get();
                    const s32 worldValid2 = entityPose_1C2->worldValid;
                    const float x_C2 = vector3.field_C;
                    const float x3 = x_C2 + (x - 0.0f) * (object2->field_1C - x_C2) / (1.0f - 0.0f);
                    vector3.field_C = x * x * object2->field_20;
                    if (worldValid2 == 0) exe::EntityPose_RefreshWorld(entityPose_1C2, object2);
                    vector3.field_0 = self->field_60 - entityPose_1C2->field_FC;
                    vector3.field_4 = self->field_64 - entityPose_1C2->field_100;
                    vector3.field_8 = self->field_68 - entityPose_1C2->field_104;
                    const float lengthFloatThreshold2 = exe::Vector3_LengthFloatThreshold(&vector3);
                    const float x4 = lengthFloatThreshold2 * vector3.field_C;
                    self->field_88 = 0;
                    x2 = x4 + self->field_70 * x3;
                }
                self->field_70 = x2;
                auto* object_222 = g_E19994.get();
                const s32 value2 = s32(self->field_14.address) * 40;
                float x5 = at<float>(object_222, value2 + 12);
                const float x6 = at<float>(object_222, value2 + 16) * lengthFloatThreshold;
                if (x5 > x6) x5 = x6;
                float x_702 = self->field_70;
                if (!(x5 > x_702)) x_702 = x5;
                self->field_70 = x_702;
                const float x7 = at<float>(g_E19994, value2 + 36);
                vector3.field_C = x7;
                const float uniformFloatRange = exe::Random_UniformFloatRange(1, -0.0f - x7, vector3.field_C);
                exe::Math_AddWrappedAngle(self->field_6C, uniformFloatRange);
                auto* vector3f = &self->field_74;
                vector3f->field_8 = self->field_70;
                vector3f->field_0 = 0.0f;
                vector3f->field_4 = 0.0f;
                const s32 value_6C = self->field_6C;
                vector3.field_0 = 0.0f;
                vector3.field_4 = 1.0f;
                vector3.field_8 = 0.0f;
                child_14 = exe::Vector3f_RotateAboutAxis(vector3f, vector3f, &vector3, value_6C);
            } while (false);
            auto* entityPose_1C3 = self->entityPose_1C.get();
            if (entityPose_1C3->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_1C3, child_14);
            auto* matrix2 = &self->field_20;
            local.field_0 = entityPose_1C3->field_FC - self->field_50;
            local.field_4 = 0.0f;
            local.field_8 = entityPose_1C3->field_104 - self->field_58;
            struct { Matrix part; u8 rest[20]; } matrix_{};
            Matrix& matrix = matrix_.part;
            struct { Matrix4f part; u8 rest[60]; } matrix4f_{};
            Matrix4f& matrix4f = matrix4f_.part;
            exe::Matrix_Copy4x4X87(&matrix, exe::Matrix4f_InvertGeneral(&matrix4f, matrix2));
            auto* result = exe::Vector3f_TransformDirectionOptionalNormalize(&vector3, &local, &matrix, 0);
            auto* entityPose_1C4 = self->entityPose_1C.get();
            const s32 worldValid3 = entityPose_1C4->worldValid;
            local.field_0 = result->field_0;
            local.field_8 = result->field_8;
            local.field_4 = 0.0f;
            if (worldValid3 == 0) exe::EntityPose_RefreshWorld(entityPose_1C4, result);
            auto* result2 = exe::Vector3f_TransformDirectionOptionalNormalize(&vector3, &local, &entityPose_1C4->world, 0);
            auto* entityPose_1C5 = self->entityPose_1C.get();
            const s32 worldValid4 = entityPose_1C5->worldValid;
            local.field_0 = result2->field_0;
            local.field_4 = result2->field_4;
            local.field_8 = result2->field_8;
            if (worldValid4 == 0) result2 = exe::EntityPose_RefreshWorld(entityPose_1C5, result2);
            vector3.field_0 = entityPose_1C5->field_FC + local.field_0;
            vector3.field_4 = entityPose_1C5->field_100 + local.field_4;
            vector3.field_8 = entityPose_1C5->field_104 + local.field_8;
            self->field_60 = vector3.field_0;
            self->field_64 = vector3.field_4;
            self->field_68 = vector3.field_8;
            auto* entityPose_1C6 = self->entityPose_1C.get();
            if (entityPose_1C6->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_1C6, result2);
            exe::Matrix_Copy4x4X87(matrix2, &entityPose_1C6->world);
            self->field_80 = local.field_C;
        }
    }
}

// A4D422
s32 function_A4D422(s32 arg1) {
    return call<s32>(imported(kImport_xlive_1082), 0, {arg1});
}

// A4D560
s32 XUserGetSigninInfo(s32 arg1, s32 arg2, s32 arg3) {
    return call<s32>(imported(kImport_xlive_5267), 0, {arg1, arg2, arg3});
}

// A4D596
s32 XUserWriteAchievements(s32 arg1, s32 arg2, s32 arg3) {
    return call<s32>(imported(kImport_xlive_5278), 0, {arg1, arg2, arg3});
}

// A4D5A2
void XLiveUpdateSystem(s32 arg1) {
    call(imported(kImport_xlive_5024), 0, {arg1});
}

// A4D5A8
void XInviteGetAcceptedInfo(s32 arg1, s32 arg2) {
    call(imported(kImport_xlive_5315), 0, {arg1, arg2});
}

// A4D5AE
s32 XNotifyGetNext(s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    return call<s32>(imported(kImport_xlive_651), 0, {arg1, arg2, arg3, arg4});
}

// A4D5B4
s32 XNotifyCreateListener(s32 arg1, s32 arg2) {
    return call<s32>(imported(kImport_xlive_5270), 0, {arg1, arg2});
}

// A4D5BA
s32 XShowSigninUI(s32 users, s32 flags) {
    return call<s32>(imported(kImport_xlive_5260), 0, {users, flags});
}

// A4D5C0
s32 XShowMessageBoxUI(s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9) {
    return call<s32>(imported(kImport_xlive_5266), 0, {arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9});
}

// A6EEA0
s32 findindex(Object_1* object, s32 arg1, Object_2* object2) {
    const s32 value_8 = object->field_8;
    if (value_8 == 0) return -1;
    if (value_8 == 3) {
        const double value_0 = object->field_0;
        const s32 value = s32(std::rint(value_0));
        if (double(value) == value_0 && value > 0 && value <= object2->field_1C) return value - 1;
    }
    auto* mainposition = exe::mainposition(object, object2);
    for (;;) {
        auto* p = as<s32>(advance(mainposition, 16));
        if (exe::luaO_rawequalObj(p, object) != 0 || (mainposition->field_18 == 11 && object->field_8 >= 4 && *p == part<s32>(object->field_0, 0))) {
            const s32 value2 = (s32(addressOf(mainposition) - object2->field_10.address) >> 5) + object2->field_1C;
            return value2;
        }
        mainposition = mainposition->field_1C.get();
        if (!mainposition) {
            exe::function_A6B6D0(arg1, kText_invalid_key_to_next);
            return 0;
        }
    }
}

// A6EF60
// to polish: 5 places without a name
s32 luaH_next(s32 value, Object_2* object, Object_1* object2) {
    const s32 findindex = exe::findindex(object2, value, object);
    const s32 value_1C = object->field_1C;
    s32 value2 = findindex + 1;
    if (value2 < value_1C) {
        Object_4* object3 = pointer<Object_4>(value2 * 16 + object->field_C + 8);
        bool leave{};
        for (;;) {
            leave = false;
            if (object3->field_0 != 0) break;
            ++value2;
            object3 = advance(object3, 16);
            if (value2 >= value_1C) {
                leave = true;
                break;
            }
        }
        if (!leave) {
            object2->field_8 = 3;
            object2->field_0 = double(value2 + 1);
            Object_5* object4 = pointer<Object_5>(value2 * 16 + object->field_C);
            object2->field_10 = object4->field_0;
            object2->field_14 = object4->field_4;
            object2->field_18 = object4->field_8;
            return 1;
        }
    }
    s32 value3 = value2 - value_1C;
    const s32 value4 = 1u << s32(object->field_7 & 0x1Fu);
    if (value3 >= value4) return 0;
    auto* child_10 = object->field_10.get();
    auto* object5 = as<Object_8>(advance(child_10, value3 * 32 + 8));
    while (object5->field_0 == 0) {
        ++value3;
        object5 = advance(object5, 32);
        if (value3 >= value4) return 0;
    }
    const s32 value5 = value3 * 32;
    part<s32>(object2->field_0, 0) = at<s32>(child_10, value5 + 16);
    part<s32>(object2->field_0, 4) = at<s32>(child_10, value5 + 20);
    object2->field_8 = at<s32>(child_10, value5 + 24);
    auto* child_102 = object->field_10.get();
    auto* object6 = as<Object_7>(&child_102->items_0[value5]);
    object2->field_10 = at<s32>(child_102, value5);
    object2->field_14 = object6->field_4;
    object2->field_18 = object6->field_8;
    return 1;
}

// B13030
void RenderDiagnostics_SetCommandLabel(RenderDiagnostics* self, String* string) {
    auto* string2 = &self->field_684;
    string2->assign(*string);
}

// B13510
void RenderDiagnostics_ResetCommandLabel() {
    if (g_F8D39C != 0) {
        String string{};
        exe::NativeString_Assign(&string, s32(game::exe::var::rdata::passName));
        auto* characters = string.characters.get();
        const s32 length2 = string.length;
        String* string2 = pointer<String>(g_F8D39C + 1668);
        if (string2 != &string) {
            exe::NativeString_Resize(string2, length2, 1);
            if (length2 != 0) std::memcpy(string2->characters.get(), characters, u32(string2->length));
        }
        if (characters) {
            auto* singleton = exe::SizedStoragePool_GetSingleton(0);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, length2 + 1, 1);
        }
    }
}

// B51B20
s32 RenderBatch_GetCount(RenderBatch* self) {
    return self->field_10;
}

// BE5A50
Object_27* FileStore_FindNativeName(FileStore* self, Object_27* object, s32 arg2) {
    const s32 lowerBoundNativeName = exe::FileStore_LowerBoundNativeName(self, arg2);
    Object_28 local{};
    local.field_4 = lowerBoundNativeName;
    checked::checkIterator(addressOf(self) != 0);
    const s32 value_4 = self->field_4;
    local.fileStore_0.address = addressOf(self);
    Object_28 local2{};
    Object_28* object2{};
    if (lowerBoundNativeName != value_4 && !exe::NativeString_LessCaseInsensitive(arg2, lowerBoundNativeName + 12)) {
        object2 = &local;
    }
    else {
        local2.field_4 = self->field_4;
        local2.fileStore_0.address = addressOf(self);
        object2 = &local2;
    }
    const s32 value_42 = object2->field_4;
    object->fileStore_0.address = object2->fileStore_0.address;
    object->field_4 = value_42;
    return object;
}

// ---- functions whose arguments come in registers
void enter_40EE00(Cpu& c) { enterPrivate(c, 0, [&] { return DYN_Vector4_SetCapacity(incoming<s32>(c.eax), incoming<Object_25*>(c.esi)); }); }
void enter_A6EEA0(Cpu& c) { enterPrivate(c, 2, [&] { return findindex(incoming<Object_1*>(c.edi), incomingArgument<s32>(c, 0), incomingArgument<Object_2*>(c, 1)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::other::DYN_Vector4_SetCapacity_0040EE00), "lanec_script", "DYN_Vector4_SetCapacity", enter_40EE00},
    {EXE_ROW(fn::menu::fn_4391A0), "lanec_script", "function_4391A0", GAME_MEMBER(function_4391A0)},
    {EXE_ROW(fn::other::BSP_Color_StaticWhite_0059adc0), "lanec_script", "Color_StaticWhite", GAME_STDCALL(Color_StaticWhite)},
    {EXE_ROW(fn::AI::fn_63BCD0), "lanec_script", "function_63BCD0", GAME_MEMBER(function_63BCD0)},
    {EXE_ROW(fn::script::MCatapult_PoseLaunchingPlane), "lanec_script", "MCatapult_PoseLaunchingPlane", GAME_MEMBER(MCatapult_PoseLaunchingPlane)},
    {EXE_ROW(fn::armedPlane::hasOrdnance), "lanec_script", "WeaponController_HasOrdnanceOfKind", GAME_MEMBER(WeaponController_HasOrdnanceOfKind)},
    {EXE_ROW(fn::weapons::BSP_GunneryTargetRecord_Update), "lanec_script", "GunneryTargetRecord_Update", GAME_MEMBER(GunneryTargetRecord_Update)},
    {EXE_ROW(fn::network::fn_A4D422), "lanec_script", "function_A4D422", GAME_STDCALL(function_A4D422)},
    {EXE_ROW(fn::other::XUserGetSigninInfo), "lanec_script", "XUserGetSigninInfo", GAME_STDCALL(XUserGetSigninInfo)},
    {EXE_ROW(fn::other::XUserWriteAchievements), "lanec_script", "XUserWriteAchievements", GAME_STDCALL(XUserWriteAchievements)},
    {EXE_ROW(fn::network::XLiveUpdateSystem), "lanec_script", "XLiveUpdateSystem", GAME_STDCALL(XLiveUpdateSystem)},
    {EXE_ROW(fn::other::XInviteGetAcceptedInfo), "lanec_script", "XInviteGetAcceptedInfo", GAME_STDCALL(XInviteGetAcceptedInfo)},
    {EXE_ROW(fn::other::XNotifyGetNext), "lanec_script", "XNotifyGetNext", GAME_STDCALL(XNotifyGetNext)},
    {EXE_ROW(fn::other::XNotifyCreateListener), "lanec_script", "XNotifyCreateListener", GAME_STDCALL(XNotifyCreateListener)},
    {EXE_ROW(fn::other::XShowSigninUI), "lanec_script", "XShowSigninUI", GAME_STDCALL(XShowSigninUI)},
    {EXE_ROW(fn::other::XShowMessageBoxUI), "lanec_script", "XShowMessageBoxUI", GAME_STDCALL(XShowMessageBoxUI)},
    {s32(game::exe::fn::other::findindex), "lanec_script", "findindex", enter_A6EEA0},
    {EXE_ROW(fn::script::luaH_next), "lanec_script", "luaH_next", GAME_REGISTERS(luaH_next)},
    {EXE_ROW(fn::renderDiagnostics::setCommandLabel), "lanec_script", "RenderDiagnostics_SetCommandLabel", GAME_MEMBER(RenderDiagnostics_SetCommandLabel)},
    {EXE_ROW(fn::renderDiagnostics::resetCommandLabel), "lanec_script", "RenderDiagnostics_ResetCommandLabel", GAME_STDCALL(RenderDiagnostics_ResetCommandLabel)},
    {EXE_ROW(fn::render::BSP_RenderBatch_GetCount), "lanec_script", "RenderBatch_GetCount", GAME_MEMBER(RenderBatch_GetCount)},
    {EXE_ROW(fn::files::BSP_FileStore_FindNativeName), "lanec_script", "FileStore_FindNativeName", GAME_MEMBER(FileStore_FindNativeName)},
};
extern "C" const x32::Fn k3a_00B13030 = GAME_MEMBER(RenderDiagnostics_SetCommandLabel); extern "C" void k3_00B13030(x32::Cpu& c) { k3a_00B13030(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B51B20 = GAME_MEMBER(RenderBatch_GetCount); extern "C" void k3_00B51B20(x32::Cpu& c) { k3a_00B51B20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0063BCD0 = GAME_MEMBER(function_63BCD0); extern "C" void k3_0063BCD0(x32::Cpu& c) { k3a_0063BCD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BE5A50 = GAME_MEMBER(FileStore_FindNativeName); extern "C" void k3_00BE5A50(x32::Cpu& c) { k3a_00BE5A50(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
