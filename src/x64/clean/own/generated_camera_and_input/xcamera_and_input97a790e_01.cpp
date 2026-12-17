// xcamera_and_input97a790e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xcamera_and_input97a790e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xcamera_and_input97a790e {
namespace {
// 97A790
InputSubscription* InputSubscription_Construct(InputSubscription* self) {
    self->values.length = 0;
    self->values.characters.address = 0;
    auto* object = &self->field_10;
    self->vtable = kTable_InputSubscription;
    self->inputId = kTable_KillSubscription;
    auto* result = exe::function_96BA50();
    object->field_4.address = addressOf(result);
    result->field_11 = 1;
    auto* child_4 = object->field_4.get();
    child_4->field_4.address = addressOf(child_4);
    auto* child_42 = object->field_4.get();
    child_42->field_0.address = addressOf(child_42);
    auto* child_43 = object->field_4.get();
    child_43->field_8.address = addressOf(child_43);
    object->field_8 = 0;
    return self;
}

// 97A810
void InputSubscription_Destruct(InputSubscription* self) {
    auto* child_4 = self->field_10.field_4.get();
    auto* object = &self->field_10;
    u32 local[2]{};
    exe::function_971910(object, local, object, child_4->field_0, object, child_4);
    exe::free(object->field_4);
    object->field_4.address = 0;
    object->field_8 = 0;
    self->vtable = kTable_KillSubscription_;
    self->values.destroy();
}

// A8F3B0
// to polish: long
void ShadowMap_UpdateViewFromCamera(ShadowMap* self, Transform* transform) {
    struct { Matrix part; u8 rest[72]; } matrix_{};
    Matrix& matrix = matrix_.part;
    matrix.row = 1.0f;
    matrix.field_4 = 0.0f;
    matrix.field_8 = 0.0f;
    matrix.w0 = 0.0f;
    matrix.up = 0.0f;
    matrix.field_14 = 1.0f;
    matrix.field_18 = 0.0f;
    matrix.w1 = 0.0f;
    matrix.forward = 0.0f;
    matrix.field_24 = 0.0f;
    matrix.field_28 = 1.0f;
    matrix.w2 = 0.0f;
    matrix.place = 0.0f;
    matrix.field_34 = 0.0f;
    matrix.field_38 = 0.0f;
    matrix.one = 1.0f;
    exe::Matrix_Copy4x4X87(&self->field_44, &matrix);
    matrix.row = 1.0f;
    matrix.field_4 = 0.0f;
    matrix.field_8 = 0.0f;
    matrix.w0 = 0.0f;
    matrix.up = 0.0f;
    matrix.field_14 = 1.0f;
    matrix.field_18 = 0.0f;
    matrix.w1 = 0.0f;
    matrix.forward = 0.0f;
    matrix.field_24 = 0.0f;
    matrix.field_28 = 1.0f;
    matrix.w2 = 0.0f;
    matrix.place = 0.0f;
    matrix.field_34 = 0.0f;
    matrix.field_38 = 0.0f;
    matrix.one = 1.0f;
    exe::Matrix_Copy4x4X87(&self->field_44.field_40, &matrix);
    matrix.row = 1.0f;
    matrix.field_4 = 0.0f;
    matrix.field_8 = 0.0f;
    matrix.w0 = 0.0f;
    matrix.up = 0.0f;
    matrix.field_14 = 1.0f;
    matrix.field_18 = 0.0f;
    matrix.w1 = 0.0f;
    matrix.forward = 0.0f;
    matrix.field_24 = 0.0f;
    matrix.field_28 = 1.0f;
    matrix.w2 = 0.0f;
    matrix.place = 0.0f;
    matrix.field_34 = 0.0f;
    matrix.field_38 = 0.0f;
    matrix.one = 1.0f;
    exe::Matrix_Copy4x4X87(&self->field_C4, &matrix);
    matrix.row = 1.0f;
    matrix.field_4 = 0.0f;
    matrix.field_8 = 0.0f;
    matrix.w0 = 0.0f;
    matrix.up = 0.0f;
    matrix.field_14 = 1.0f;
    matrix.field_18 = 0.0f;
    matrix.w1 = 0.0f;
    matrix.forward = 0.0f;
    matrix.field_24 = 0.0f;
    matrix.field_28 = 1.0f;
    matrix.w2 = 0.0f;
    matrix.place = 0.0f;
    matrix.field_34 = 0.0f;
    matrix.field_38 = 0.0f;
    matrix.one = 1.0f;
    exe::Matrix_Copy4x4X87(&self->field_C4.field_40, &matrix);
    matrix.row = 1.0f;
    matrix.field_4 = 0.0f;
    matrix.field_8 = 0.0f;
    matrix.w0 = 0.0f;
    matrix.up = 0.0f;
    matrix.field_14 = 1.0f;
    matrix.field_18 = 0.0f;
    matrix.w1 = 0.0f;
    matrix.forward = 0.0f;
    matrix.field_24 = 0.0f;
    matrix.field_28 = 1.0f;
    matrix.w2 = 0.0f;
    matrix.place = 0.0f;
    matrix.field_34 = 0.0f;
    matrix.field_38 = 0.0f;
    matrix.one = 1.0f;
    exe::Matrix_Copy4x4X87(&self->field_144, &matrix);
    matrix.row = 1.0f;
    matrix.field_4 = 0.0f;
    matrix.field_8 = 0.0f;
    matrix.w0 = 0.0f;
    matrix.up = 0.0f;
    matrix.field_14 = 1.0f;
    matrix.field_18 = 0.0f;
    matrix.w1 = 0.0f;
    matrix.forward = 0.0f;
    matrix.field_24 = 0.0f;
    matrix.field_28 = 1.0f;
    matrix.w2 = 0.0f;
    matrix.place = 0.0f;
    matrix.field_34 = 0.0f;
    matrix.field_38 = 0.0f;
    matrix.one = 1.0f;
    exe::Matrix_Copy4x4X87(&self->field_144.field_40, &matrix);
    matrix.row = 1.0f;
    matrix.field_4 = 0.0f;
    matrix.field_8 = 0.0f;
    matrix.w0 = 0.0f;
    matrix.up = 0.0f;
    matrix.field_14 = 1.0f;
    matrix.field_18 = 0.0f;
    matrix.w1 = 0.0f;
    matrix.forward = 0.0f;
    matrix.field_24 = 0.0f;
    matrix.field_28 = 1.0f;
    matrix.w2 = 0.0f;
    matrix.place = 0.0f;
    matrix.field_34 = 0.0f;
    matrix.field_38 = 0.0f;
    matrix.one = 1.0f;
    exe::Matrix_Copy4x4X87(&self->field_1C4, &matrix);
    matrix.row = 1.0f;
    matrix.field_4 = 0.0f;
    matrix.field_8 = 0.0f;
    matrix.w0 = 0.0f;
    matrix.up = 0.0f;
    matrix.field_14 = 1.0f;
    matrix.field_18 = 0.0f;
    matrix.w1 = 0.0f;
    matrix.forward = 0.0f;
    matrix.field_24 = 0.0f;
    matrix.field_28 = 1.0f;
    matrix.w2 = 0.0f;
    matrix.place = 0.0f;
    matrix.field_34 = 0.0f;
    matrix.field_38 = 0.0f;
    matrix.one = 1.0f;
    exe::Matrix_Copy4x4X87(&self->field_1C4.field_40, &matrix);
    auto* object_10 = g_F8BBF0.get();
    if (object_10->field_C != 0 && object_10->field_D != 0) {
        exe::Camera_SetViewport(self->camera_20, self->field_10);
        exe::Camera_SetViewport(self->camera_24, self->field_14);
        exe::Camera_SetViewport(self->camera_28, self->field_18);
        exe::Camera_SetViewport(self->camera_2C, self->field_1C);
        auto* transform_30 = self->transform_30.get();
        const s32 global_CE2220 = g_CE2220;
        if (transform_30 != transform) {
            self->transform_30.address = addressOf(transform);
            hold(transform);
            if (transform_30 && call<s32>(u32(global_CE2220), 0, {&transform_30->field_4}) == 0) callVirtual(transform_30, 0);
        }
        auto* child_0 = self->field_C->field_0.get();
        const s32 overrideContextWord = exe::Render_GetOverrideContextWord();
        if (!call<bool>(u32(child_0->field_C), self->field_C, {overrideContextWord})) {
            self->field_38 = 0.0f;
            self->field_3C.field_0 = 1.0f;
            self->field_40 = 0.0f;
        }
        else {
            auto* normalize = exe::Vector3f_Normalize(&matrix.field_40, &self->field_C->field_1E0);
            self->field_38 = normalize->x;
            auto* math = &self->field_3C;
            self->field_3C.field_0 = normalize->y;
            self->field_40 = normalize->z;
            float maxFloatByRef{};
            if (math->field_0 >= 0.0f) {
                matrix.field_4C = exe::Math_TangentX87Float(0x3edf66f4);
                matrix.field_40.field_0 = self->field_38;
                maxFloatByRef = exe::Math_MaxFloatByRef(math, &matrix.field_4C);
            }
            else {
                const float tangentX87Float = exe::Math_TangentX87Float(0x3edf66f4);
                const float x_38 = self->field_38;
                matrix.field_4C = -tangentX87Float;
                matrix.field_40.field_0 = x_38;
                maxFloatByRef = exe::Math_MinFloatByRef(math, &matrix.field_4C);
            }
            const float x_40 = self->field_40;
            matrix.field_44 = maxFloatByRef;
            matrix.field_48 = x_40;
            auto* normalize2 = exe::Vector3f_Normalize(&matrix.field_68, &matrix.field_40);
            self->field_38 = normalize2->x;
            self->field_3C.field_0 = normalize2->y;
            self->field_40 = normalize2->z;
        }
        auto* transform_302 = self->transform_30.get();
        if (!(transform_302->flags & 2)) exe::Transform_RefreshWorldMatrix(transform_302);
        matrix.field_50 = transform_302->field_120;
        const float x_382 = self->field_38;
        matrix.field_54 = transform_302->field_124;
        matrix.field_58 = transform_302->field_128;
        matrix.field_40.field_0 = x_382 * 1e+05f;
        matrix.field_44 = self->field_3C.field_0 * 1e+05f;
        matrix.field_48 = 1e+05f * self->field_40;
        matrix.field_5C = matrix.field_40.field_0 + matrix.field_50;
        matrix.field_60 = matrix.field_44 + matrix.field_54;
        matrix.field_64 = matrix.field_48 + matrix.field_58;
        exe::Matrix_BuildLookAt(&matrix, &matrix.field_5C, &matrix.field_50, 0, 1.0f, 0);
        exe::Matrix_InvertOrthogonalScaledAffine(advance(&matrix, 116), &matrix);
        exe::FoliageSystem_RenderForCamera_Provisional(g_F8C210, transform, transform, 1.0f);
        exe::DirectionalShadowOwner_SubmitCascades(self);
        auto* transform_303 = self->transform_30.get();
        if (transform_303) {
            if (call<s32>(u32(global_CE2220), 0, {&transform_303->field_4}) == 0) callVirtual(transform_303, 0);
            self->transform_30.address = 0;
        }
    }
}

// A900F0
void InputDeviceTable_ResetSlots(InputDeviceTable* self) {
    auto* object = &self->field_4;
    s32 value = 3;
    s32 value2{};
    for (;;) {
        s32 value3 = 8;
        for (;;) {
            if (object->field_0) callVirtual(object->field_0.get(), 5);
            object = advance(object, 4);
            value2 = value3 - 1;
            if (value3 == 1) break;
            value3 = value2;
        }
        const s32 value4 = value - 1;
        if (value == 1) return;
        value = value4;
    }
}

// A904E0
// to polish: 2 places without a name
void InputDeviceTable_AttachDevice(InputDeviceTable* self, s32 slot, Object_15* actualDevice) {
    const s32 result = callVirtual<s32>(actualDevice, 2);
    if (slot == -1) {
        auto* object = as<Object_16>(advance(self, result * 32 + 4));
        slot = 0;
        while (object->field_0 != 0) {
            ++slot;
            object = advance(object, 4);
            if (u32(slot) >= 8u) break;
        }
    }
    actualDevice->field_8 = slot;
    at<s32>(&self->field_4, (slot + result * 8) * 4) = addressOf(actualDevice);
}

// A90530
bool InputBackend_ReadEvent(InputBackend* self, s32* to, s32* to2, s32* to3, Math* math) {
    *to = -1;
    *to2 = 0;
    auto* object = as<Object_20>(advance(&self->field_68, 8));
    *to3 = -1;
    math->field_0 = 0.0f;
    s32 value = 0;
    for (;;) {
        auto* child_0 = object->field_0.get();
        if (child_0 && object->field_4 - s32(addressOf(child_0)) >> 2 != 0) {
            auto* object2 = (*object->field_0.get()).get();
            if (object2) {
                const s32 result = callVirtual<s32>(object2, 12);
                if (result != -1) {
                    const float result2 = callVirtualFloat(object2, 9, {result});
                    const float x = !(result2 > 0.0f) ? -0.0f - result2 : result2;
                    if (x > exe::Math_AbsFloatByRef_Provisional(math)) {
                        *to = value;
                        *to2 = 0;
                        *to3 = result;
                        math->field_0 = result2;
                    }
                }
            }
        }
        ++value;
        object = advance(object, 36);
        if (value >= 3) return *to3 != -1;
    }
}

// A90DC0
void NativeInputBackendClass_Destroy(Object_22* self) {
    const s32 value_18 = self->field_18;
    if (value_18 != 0) exe::free(value_18);
    self->field_18 = 0;
    self->field_1C = 0;
    self->field_20 = 0;
    const s32 value_8 = self->field_8;
    if (value_8 != 0) exe::free(value_8);
    self->field_8 = 0;
    self->field_C = 0;
    self->field_10 = 0;
}

// A90E00
void NativeInputBackendGroups_Destroy(InputBackend* self) {
    self->field_0 = kTable_InputBackend;
    auto* object = &self->field_4;
    s32 value = 3;
    Object_23* child_0{};
    s32 value2{};
    for (;;) {
        s32 value3 = 8;
        for (;;) {
            if (object->field_0) callVirtual(object->field_0.get(), 5);
            child_0 = object->field_0.get();
            if (child_0) {
                letGo(child_0);
                object->field_0.address = 0;
            }
            object = advance(object, 4);
            value2 = value3 - 1;
            if (value3 == 1) break;
            value3 = value2;
        }
        const s32 value4 = value - 1;
        if (value == 1) {
            exe::destroyArray(&self->field_68, 36, 3, kFunction_NativeInputBackendClass_Destroy);
            exe::NativeInputBackendBase_Destroy(self);
            return;
        }
        value = value4;
    }
}

// A911A0
void function_A911A0() {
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

// A914C0
Object_26* NativeInputBackendClass_Construct(Object_26* self) {
    self->field_8 = 0;
    self->field_C = 0;
    self->field_10 = 0;
    self->field_18 = 0;
    self->field_1C = 0;
    self->field_20 = 0;
    return self;
}

// A91570
InputBackend* NativeInputBackendGroups_Construct(InputBackend* self) {
    exe::NativeInputBackendBase_Construct(self);
    auto* object = &self->field_68;
    self->field_0 = kTable_InputBackend;
    self->field_64 = 0;
    exe::function_BF7CD1(object, 36, 3, kFunction_NativeInputBackendClass_Construct, kFunction_NativeInputBackendClass_Destroy);
    self->field_D4 = 0;
    self->field_D8 = 0;
    self->field_DC = 0;
    self->field_DD = 0;
    auto* object2 = &self->field_4;
    s32 value = 3;
    for (;;) {
        object2->field_0.address = 0;
        object2->field_4 = 0;
        object2->field_8 = 0;
        object2->field_C = 0;
        object2->field_10 = 0;
        object2->field_14 = 0;
        object2->field_18 = 0;
        object2->field_1C = 0;
        object->field_0 = 0;
        object2 = advance(object2, 32);
        object = advance(object, 36);
        const s32 value2 = value - 1;
        if (value == 1) return self;
        value = value2;
    }
}

// A91620
void InputBackend_ActivateDeviceSlot_Provisional(InputBackend* self, s32 arg1, s32 arg2) {
    auto* object = as<Object_28>(advance(self, arg1 * 36 + 104));
    auto* child_4 = object->field_14.field_4.get();
    auto* object2 = &object->field_14;
    struct { Object_27 part; u8 rest[4]; } local_{};
    Object_27& local = local_.part;
    local.field_4.address = addressOf(self);
    local.field_0.address = at<s32>(&self->field_4, (arg2 + arg1 * 8) * 4);
    s32 value = 0;
    for (;;) {
        auto* child_8 = object2->field_8.get();
        if (child_4 == child_8) break;
        if (child_4->field_0 != -1) {
            const s32 result = callVirtual<s32>(local.field_0.get(), 13);
            if (child_4->field_0 != result) {
                child_4 = advance(child_4, 4);
                continue;
            }
        }
        value = 1;
        child_4 = advance(child_4, 4);
    }
    if (u8(value) != 0) {
        auto* child_42 = object->field_4.field_4.get();
        auto* object3 = &object->field_4;
        for (;;) {
            auto* child_82 = object3->field_8.get();
            if (child_42 == child_82 || child_42->field_0.get() == local.field_0.get()) break;
            child_42 = advance(child_42, 4);
        }
        auto* child_83 = object3->field_8.get();
        if (child_42 == child_83) {
            auto* child_43 = local.field_4.get();
            child_43->field_D4 = 1;
            auto* child_44 = object3->field_4.get();
            const s32 value2 = child_44 ? s32(object3->field_8.address - addressOf(child_44)) >> 2 : 0;
            const u32 value3 = child_44 ? u32(s32(object3->field_8.address - addressOf(child_44)) >> 2) : 0u;
            if (child_44 && value3 < u32(object3->field_C - s32(addressOf(child_44)) >> 2)) {
                auto* child_84 = object3->field_8.get();
                child_84->field_0.address = local.field_0.address;
                object3->field_8.address = addressOf(&child_84->field_4);
            }
            else {
                auto* child_85 = object3->field_8.get();
                exe::function_A91430(object3, &local.field_4, object3, child_85, &local);
            }
            const s32 value_D8 = child_43->field_D8;
            if (value_D8 != 0) callRegisters(u32(value_D8), arg1, value2);
        }
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::camera_and_input::InputSubscription_Construct), "auto_camera_and_input", "InputSubscription_Construct", GAME_MEMBER(InputSubscription_Construct)},
    {EXE_ROW(fn::camera_and_input::InputSubscription_Destruct), "auto_camera_and_input", "InputSubscription_Destruct", GAME_MEMBER(InputSubscription_Destruct)},
    {EXE_ROW(fn::render::BSP_ShadowMap_UpdateViewFromCamera), "auto_camera_and_input", "ShadowMap_UpdateViewFromCamera", GAME_MEMBER(ShadowMap_UpdateViewFromCamera)},
    {EXE_ROW(fn::camera::BSP_InputDeviceTable_ResetSlots), "auto_camera_and_input", "InputDeviceTable_ResetSlots", GAME_MEMBER(InputDeviceTable_ResetSlots)},
    {EXE_ROW(fn::camera::BSP_InputDeviceTable_AttachDevice), "auto_camera_and_input", "InputDeviceTable_AttachDevice", GAME_MEMBER(InputDeviceTable_AttachDevice)},
    {EXE_ROW(fn::camera_and_input::InputBackend_ReadEvent), "auto_camera_and_input", "InputBackend_ReadEvent", GAME_MEMBER(InputBackend_ReadEvent)},
    {EXE_ROW(fn::camera::BSP_NativeInputBackendClass_Destroy), "auto_camera_and_input", "NativeInputBackendClass_Destroy", GAME_MEMBER(NativeInputBackendClass_Destroy)},
    {EXE_ROW(fn::camera::BSP_NativeInputBackendGroups_Destroy), "auto_camera_and_input", "NativeInputBackendGroups_Destroy", GAME_MEMBER(NativeInputBackendGroups_Destroy)},
    {EXE_ROW(fn::camera_and_input::function_A911A0), "auto_camera_and_input", "function_A911A0", GAME_STDCALL(function_A911A0)},
    {EXE_ROW(fn::camera::BSP_NativeInputBackendClass_Construct), "auto_camera_and_input", "NativeInputBackendClass_Construct", GAME_MEMBER(NativeInputBackendClass_Construct)},
    {EXE_ROW(fn::camera::BSP_NativeInputBackendGroups_Construct), "auto_camera_and_input", "NativeInputBackendGroups_Construct", GAME_MEMBER(NativeInputBackendGroups_Construct)},
    {EXE_ROW(fn::inputDevices::takeInUse), "auto_camera_and_input", "InputBackend_ActivateDeviceSlot_Provisional", GAME_MEMBER(InputBackend_ActivateDeviceSlot_Provisional)},
};
extern "C" const x32::Fn k3a_00A8F3B0 = GAME_MEMBER(ShadowMap_UpdateViewFromCamera); extern "C" void k3_00A8F3B0(x32::Cpu& c) { k3a_00A8F3B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A900F0 = GAME_MEMBER(InputDeviceTable_ResetSlots); extern "C" void k3_00A900F0(x32::Cpu& c) { k3a_00A900F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A904E0 = GAME_MEMBER(InputDeviceTable_AttachDevice); extern "C" void k3_00A904E0(x32::Cpu& c) { k3a_00A904E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A90E00 = GAME_MEMBER(NativeInputBackendGroups_Destroy); extern "C" void k3_00A90E00(x32::Cpu& c) { k3a_00A90E00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A91570 = GAME_MEMBER(NativeInputBackendGroups_Construct); extern "C" void k3_00A91570(x32::Cpu& c) { k3a_00A91570(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A91620 = GAME_MEMBER(InputBackend_ActivateDeviceSlot_Provisional); extern "C" void k3_00A91620(x32::Cpu& c) { k3a_00A91620(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
