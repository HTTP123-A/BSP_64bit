// xshared78e6c0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "../auto/checked_iterators.h"
#include "xshared78e6c0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xshared78e6c0 {
namespace {
// 78E6C0
void function_78E6C0(u32, u32) {

}

// 78E6D0
void function_78E6D0(u32, u32, u32) {

}

// 78E6E0
void function_78E6E0(u32) {

}

// 78E6F0
void function_78E6F0(u32) {

}

// 78E700
void function_78E700(u32, u32) {

}

// 78E710
void function_78E710(u32) {

}

// 78E720
s32 function_78E720() {
    return 0;
}

// 78E750
void function_78E750() {

}

// 78E800
s32 OrbitInputModifier_GetTypeId() {
    return 1;
}

// 78E810
void function_78E810(u32, u32) {

}

// 78E820
void function_78E820(u32, u32) {

}

// 78E8A0
void function_78E8A0(u32) {

}

// 78EAA0
BSP* descriptor_identity(BSP* self) {
    return self;
}

// 78F540
s32 function_78F540(Bad_alloc_std* self) {
    if (!self) {
        self = nullptr;
    }
    else if (0xFFFFFFFFu / addressOf(self) < 24u) {
        s32 local{};
        local = 0;
        struct { Exception_std part; u8 rest[8]; } exception_std_{};
        Exception_std& exception_std = exception_std_.part;
        exe::exception(&exception_std, &local);
        exception_std.field_0 = kTable_bad_alloc_std;
        exe::throwException(&exception_std, s32(game::exe::var::rdata::rdata_E03CC0));
        return {};
    }
    return addressOf(allocate(u32(s32(addressOf(self)) * 24)));
}

// 78FA50
s32 function_78FA50(ShipyardCamera* self, s32 arg1) {
    return exe::ShipyardCamera_ScalarDeletingDtor(advance(self, -36), arg1);
}

// 78FA60
s32 function_78FA60(ShipyardCamera* self, s32 arg1) {
    return exe::ShipyardCamera_ScalarDeletingDtor(advance(self, -16), arg1);
}

// 78FA70
s32 function_78FA70(ShipyardCamera* self, s32 arg1) {
    return exe::ShipyardCamera_ScalarDeletingDtor(advance(self, -368), arg1);
}

// 7905B0
Camera* Camera_OrbitPointFromAngles(Camera* self, Vector3f* vector3f, float x1, float x2, float x3, Camera* camera) {
    float local2{};
    local2 = -0.0f - x1;
    struct { Matrix part; u8 rest[60]; } matrix_{};
    Matrix& matrix = matrix_.part;
    struct { Matrix part; u8 rest[60]; } matrix3_{};
    Matrix& matrix3 = matrix3_.part;
    exe::Matrix_Copy4x4X87(&matrix, exe::Matrix_BuildRotationY(&matrix3, &local2));
    float local{};
    local = -0.0f - x2;
    struct { Matrix part; u8 rest[60]; } matrix2_{};
    Matrix& matrix2 = matrix2_.part;
    struct { Matrix part; u8 rest[60]; } matrix4_{};
    Matrix& matrix4 = matrix4_.part;
    exe::Matrix_Copy4x4X87(&matrix2, exe::Matrix_BuildRotationX(&matrix4, &local));
    Vector3f vector3f2{};
    vector3f2.field_0 = g_F87598 * x3;
    vector3f2.field_4 = g_F8759C * x3;
    vector3f2.field_8 = x3 * g_F875A0;
    Camera camera2{};
    u32 local3[16]{};
    exe::Vector3f_TransformAffinePoint(&vector3f2, &camera2, exe::Matrix_Multiply4x4(&matrix2, local3, &matrix));
    vector3f2.field_0 = vector3f->field_0 + camera2.vtable;
    vector3f2.field_4 = vector3f->field_4 + camera2.references;
    vector3f2.field_8 = vector3f->field_8 + camera2.bounds;
    exe::Vector3f_TransformAffinePoint(&vector3f2, &camera2, camera);
    self->vtable = camera2.vtable;
    self->references = camera2.references;
    self->bounds = camera2.bounds;
    return self;
}

// 7906E0
// to polish: long
void Camera_DebugDrawOrbitSector(Camera* self, Vector3f* vector3f, float x1, float x2, float x3, float x4, s32 arg5, Object_8* object) {
    DebugDraw debugDraw{};
    auto* orbitPointFromAngles = exe::Camera_OrbitPointFromAngles(&debugDraw.field_20, vector3f, x1, x3, 4.0f, self);
    debugDraw.field_0 = orbitPointFromAngles->vtable;
    debugDraw.field_4 = orbitPointFromAngles->references;
    debugDraw.field_8 = orbitPointFromAngles->bounds;
    auto* orbitPointFromAngles2 = exe::Camera_OrbitPointFromAngles(&debugDraw.field_20, vector3f, x1, x4, 4.0f, self);
    debugDraw.field_C = orbitPointFromAngles2->vtable;
    debugDraw.field_10 = orbitPointFromAngles2->references;
    debugDraw.field_14 = orbitPointFromAngles2->bounds;
    auto* orbitPointFromAngles3 = exe::Camera_OrbitPointFromAngles(&debugDraw.field_20, vector3f, x2, x3, 4.0f, self);
    debugDraw.field_4C = orbitPointFromAngles3->vtable;
    debugDraw.field_50 = orbitPointFromAngles3->references;
    debugDraw.field_54 = orbitPointFromAngles3->bounds;
    auto* orbitPointFromAngles4 = exe::Camera_OrbitPointFromAngles(&debugDraw.field_20, vector3f, x2, x4, 4.0f, self);
    debugDraw.field_58 = orbitPointFromAngles4->vtable;
    debugDraw.field_5C = orbitPointFromAngles4->references;
    debugDraw.field_60 = orbitPointFromAngles4->bounds;
    exe::Vector3f_TransformAffinePoint(vector3f, &debugDraw.field_20, self);
    debugDraw.field_34 = debugDraw.field_20.vtable;
    debugDraw.field_38 = debugDraw.field_20.references;
    debugDraw.field_3C = debugDraw.field_20.bounds;
    exe::DebugDraw_TextAtWorldPoint(&debugDraw.field_34, arg5);
    const s32 value_8 = object->field_8;
    const s32 value_C = object->field_C;
    const s32 value_4 = object->field_4;
    const s32 value_82 = object->field_8;
    const s32 value_C2 = object->field_C;
    exe::DebugDraw_LineRgbaFloats(&debugDraw.field_34, &debugDraw, object->field_0, value_4, value_82, value_C2, object->field_0, object->field_4, value_8, value_C);
    const s32 value_83 = object->field_8;
    const s32 value_C3 = object->field_C;
    const s32 value_42 = object->field_4;
    const s32 value_84 = object->field_8;
    const s32 value_C4 = object->field_C;
    exe::DebugDraw_LineRgbaFloats(&debugDraw.field_34, &debugDraw.field_C, object->field_0, value_42, value_84, value_C4, object->field_0, object->field_4, value_83, value_C3);
    const s32 value_85 = object->field_8;
    const s32 value_C5 = object->field_C;
    const s32 value_43 = object->field_4;
    const s32 value_86 = object->field_8;
    const s32 value_C6 = object->field_C;
    exe::DebugDraw_LineRgbaFloats(&debugDraw.field_34, &debugDraw.field_4C, object->field_0, value_43, value_86, value_C6, object->field_0, object->field_4, value_85, value_C5);
    const s32 value_87 = object->field_8;
    const s32 value_C7 = object->field_C;
    const s32 value_44 = object->field_4;
    const s32 value_88 = object->field_8;
    const s32 value_C8 = object->field_C;
    exe::DebugDraw_LineRgbaFloats(&debugDraw.field_34, &debugDraw.field_58, object->field_0, value_44, value_88, value_C8, object->field_0, object->field_4, value_87, value_C7);
    debugDraw.field_1C = (x2 - x1) * 0.125f;
    if (x1 > x2) debugDraw.field_1C += 0.7853982f;
    debugDraw.field_18 = 0.125f * (x4 - x3);
    s32 value{};
    if (x3 > x4) {
        debugDraw.field_18 = 0.7853982f + debugDraw.field_18;
        value = 0;
    }
    else {
        value = 0;
    }
    do {
        const float x = float(value);
        debugDraw.field_2C = bitsOf(x3 + x * debugDraw.field_18);
        auto* orbitPointFromAngles5 = exe::Camera_OrbitPointFromAngles(&debugDraw.field_20, vector3f, x1, debugDraw.field_2C, 4.0f, self);
        ++value;
        debugDraw.field_0 = orbitPointFromAngles5->vtable;
        const float x5 = float(value);
        debugDraw.field_4 = orbitPointFromAngles5->references;
        debugDraw.field_8 = orbitPointFromAngles5->bounds;
        debugDraw.field_30 = bitsOf(x5 * debugDraw.field_18 + x3);
        auto* orbitPointFromAngles6 = exe::Camera_OrbitPointFromAngles(&debugDraw.field_64, vector3f, x1, debugDraw.field_30, 4.0f, self);
        const s32 value_0 = object->field_0;
        const s32 value_45 = object->field_4;
        debugDraw.field_C = orbitPointFromAngles6->vtable;
        debugDraw.field_10 = orbitPointFromAngles6->references;
        const s32 value_89 = object->field_8;
        const s32 value_C9 = object->field_C;
        const s32 value_02 = object->field_0;
        const s32 value_46 = object->field_4;
        const s32 value_810 = object->field_8;
        const s32 value_C10 = object->field_C;
        debugDraw.field_14 = orbitPointFromAngles6->bounds;
        exe::DebugDraw_LineRgbaFloats(&debugDraw, &debugDraw.field_C, value_02, value_46, value_810, value_C10, value_0, value_45, value_89, value_C9);
        auto* orbitPointFromAngles7 = exe::Camera_OrbitPointFromAngles(&debugDraw.field_A0, vector3f, x2, debugDraw.field_2C, 4.0f, self);
        debugDraw.field_0 = orbitPointFromAngles7->vtable;
        debugDraw.field_4 = orbitPointFromAngles7->references;
        debugDraw.field_8 = orbitPointFromAngles7->bounds;
        auto* orbitPointFromAngles8 = exe::Camera_OrbitPointFromAngles(&debugDraw.field_7C, vector3f, x2, debugDraw.field_30, 4.0f, self);
        const s32 value_03 = object->field_0;
        const s32 value_47 = object->field_4;
        debugDraw.field_C = orbitPointFromAngles8->vtable;
        debugDraw.field_10 = orbitPointFromAngles8->references;
        const s32 value_811 = object->field_8;
        const s32 value_C11 = object->field_C;
        const s32 value_04 = object->field_0;
        const s32 value_48 = object->field_4;
        const s32 value_812 = object->field_8;
        const s32 value_C12 = object->field_C;
        debugDraw.field_14 = orbitPointFromAngles8->bounds;
        exe::DebugDraw_LineRgbaFloats(&debugDraw, &debugDraw.field_C, value_04, value_48, value_812, value_C12, value_03, value_47, value_811, value_C11);
        const float x6 = x * debugDraw.field_1C + x1;
        auto* orbitPointFromAngles9 = exe::Camera_OrbitPointFromAngles(&debugDraw.field_94, vector3f, x6, x3, 4.0f, self);
        debugDraw.field_0 = orbitPointFromAngles9->vtable;
        debugDraw.field_4 = orbitPointFromAngles9->references;
        const float x7 = x5 * debugDraw.field_1C + x1;
        debugDraw.field_8 = orbitPointFromAngles9->bounds;
        auto* orbitPointFromAngles10 = exe::Camera_OrbitPointFromAngles(&debugDraw.field_70, vector3f, x7, x3, 4.0f, self);
        const s32 value_05 = object->field_0;
        const s32 value_49 = object->field_4;
        debugDraw.field_C = orbitPointFromAngles10->vtable;
        debugDraw.field_10 = orbitPointFromAngles10->references;
        const s32 value_813 = object->field_8;
        const s32 value_C13 = object->field_C;
        const s32 value_06 = object->field_0;
        const s32 value_410 = object->field_4;
        const s32 value_814 = object->field_8;
        const s32 value_C14 = object->field_C;
        debugDraw.field_14 = orbitPointFromAngles10->bounds;
        exe::DebugDraw_LineRgbaFloats(&debugDraw, &debugDraw.field_C, value_06, value_410, value_814, value_C14, value_05, value_49, value_813, value_C13);
        auto* orbitPointFromAngles11 = exe::Camera_OrbitPointFromAngles(&debugDraw.field_88, vector3f, x6, x4, 4.0f, self);
        debugDraw.field_0 = orbitPointFromAngles11->vtable;
        debugDraw.field_4 = orbitPointFromAngles11->references;
        debugDraw.field_8 = orbitPointFromAngles11->bounds;
        auto* orbitPointFromAngles12 = exe::Camera_OrbitPointFromAngles(&debugDraw.field_40, vector3f, x7, x4, 4.0f, self);
        const s32 value_07 = object->field_0;
        const s32 value_411 = object->field_4;
        debugDraw.field_C = orbitPointFromAngles12->vtable;
        debugDraw.field_10 = orbitPointFromAngles12->references;
        const s32 value_815 = object->field_8;
        const s32 value_C15 = object->field_C;
        const s32 value_08 = object->field_0;
        const s32 value_412 = object->field_4;
        const s32 value_816 = object->field_8;
        debugDraw.field_14 = orbitPointFromAngles12->bounds;
        exe::DebugDraw_LineRgbaFloats(&debugDraw, &debugDraw.field_C, value_08, value_412, value_816, object->field_C, value_07, value_411, value_815, value_C15);
    } while (value < 8);
    const float x8 = debugDraw.field_18 * 4.0f + x3;
    auto* orbitPointFromAngles13 = exe::Camera_OrbitPointFromAngles(&debugDraw.field_40, vector3f, debugDraw.field_1C * 3.0f + x1, x8, 4.0f, self);
    debugDraw.field_0 = orbitPointFromAngles13->vtable;
    debugDraw.field_4 = orbitPointFromAngles13->references;
    debugDraw.field_8 = orbitPointFromAngles13->bounds;
    auto* orbitPointFromAngles14 = exe::Camera_OrbitPointFromAngles(&debugDraw.field_40, vector3f, debugDraw.field_1C * 5.0f + x1, x8, 4.0f, self);
    const s32 value_09 = object->field_0;
    const s32 value_413 = object->field_4;
    debugDraw.field_C = orbitPointFromAngles14->vtable;
    debugDraw.field_10 = orbitPointFromAngles14->references;
    const s32 value_817 = object->field_8;
    const s32 value_C16 = object->field_C;
    const s32 value_010 = object->field_0;
    const s32 value_414 = object->field_4;
    const s32 value_818 = object->field_8;
    const s32 value_C17 = object->field_C;
    debugDraw.field_14 = orbitPointFromAngles14->bounds;
    exe::DebugDraw_LineRgbaFloats(&debugDraw, &debugDraw.field_C, value_010, value_414, value_818, value_C17, value_09, value_413, value_817, value_C16);
    const float x9 = debugDraw.field_1C * 4.0f + x1;
    auto* orbitPointFromAngles15 = exe::Camera_OrbitPointFromAngles(&debugDraw.field_40, vector3f, x9, debugDraw.field_18 * 3.0f + x3, 4.0f, self);
    debugDraw.field_0 = orbitPointFromAngles15->vtable;
    debugDraw.field_4 = orbitPointFromAngles15->references;
    debugDraw.field_8 = orbitPointFromAngles15->bounds;
    auto* orbitPointFromAngles16 = exe::Camera_OrbitPointFromAngles(&debugDraw.field_40, vector3f, x9, debugDraw.field_18 * 5.0f + x3, 4.0f, self);
    const s32 value_011 = object->field_0;
    const s32 value_415 = object->field_4;
    debugDraw.field_C = orbitPointFromAngles16->vtable;
    debugDraw.field_10 = orbitPointFromAngles16->references;
    const s32 value_819 = object->field_8;
    const s32 value_C18 = object->field_C;
    const s32 value_012 = object->field_0;
    const s32 value_416 = object->field_4;
    const s32 value_820 = object->field_8;
    const s32 value_C19 = object->field_C;
    debugDraw.field_14 = orbitPointFromAngles16->bounds;
    exe::DebugDraw_LineRgbaFloats(&debugDraw, &debugDraw.field_C, value_012, value_416, value_820, value_C19, value_011, value_415, value_819, value_C18);
}

// 791620
CameraModifier* function_791620(CameraModifier* self, u32 arg1) {
    self->field_0 = kTable_CameraModifier;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 7918B0
// to polish: 10 places without a name
void GoAroundModifier_WriteBits(GoAroundModifier* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteNumericFloat(bitCursor, self->thetaLinearC, 0, 0, 1.0f, 8);
    exe::BitCursor_WriteNumericFloat(bitCursor, self->field_10, 0, 0, 1.0f, 8);
    exe::BitCursor_WriteNumericFloat(bitCursor, self->rhoLinear10, 0, 0, 1.0f, 8);
    auto* child_18 = self->field_18.get();
    const s32 value = child_18 ? s32(self->field_1C - addressOf(child_18)) >> 3 : 0;
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, value, 8);
    u32 value2 = 0u;
    for (;;) {
        auto* child_182 = self->field_18.get();
        if (!child_182 || value2 >= u32(s32(self->field_1C - addressOf(child_182)) >> 3)) break;
        checked::checkIndexShift<3>(advance(self, 0x14), value2);
        exe::BitCursor_WriteNumericFloat(bitCursor, at<s32>(self->field_18, s32(value2 * 8)), 0, 1, 256.0f, 18);
        checked::checkIndexShift<3>(advance(self, 0x14), value2);
        exe::BitCursor_WriteNumericFloat(bitCursor, at<s32>(self->field_18, s32(value2 * 8 + 4)), 0, 1, s32(floatBits(1e+04f)), 18);
        ++value2;
    }
    auto* child_28 = self->field_28.get();
    const s32 value3 = child_28 ? s32(self->field_2C - addressOf(child_28)) >> 3 : 0;
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, value3, 8);
    u32 value4 = 0u;
    for (;;) {
        auto* child_282 = self->field_28.get();
        if (!child_282 || value4 >= u32(s32(self->field_2C - addressOf(child_282)) >> 3)) break;
        checked::checkIndexShift<3>(advance(self, 0x24), value4);
        exe::BitCursor_WriteNumericFloat(bitCursor, at<s32>(self->field_28, s32(value4 * 8)), 0, 1, 256.0f, 18);
        checked::checkIndexShift<3>(advance(self, 0x24), value4);
        exe::BitCursor_WriteNumericFloat(bitCursor, at<s32>(self->field_28, s32(value4 * 8 + 4)), 0, 1, 1e+02f, 18);
        ++value4;
    }
    auto* child_38 = self->field_38.get();
    const s32 value5 = child_38 ? s32(self->field_3C - addressOf(child_38)) >> 3 : 0;
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, value5, 8);
    u32 value6 = 0u;
    for (;;) {
        auto* child_382 = self->field_38.get();
        if (!child_382 || value6 >= u32(s32(self->field_3C - addressOf(child_382)) >> 3)) break;
        checked::checkIndexShift<3>(advance(self, 0x34), value6);
        exe::BitCursor_WriteNumericFloat(bitCursor, at<s32>(self->field_38, s32(value6 * 8)), 0, 1, 256.0f, 18);
        checked::checkIndexShift<3>(advance(self, 0x34), value6);
        exe::BitCursor_WriteNumericFloat(bitCursor, at<s32>(self->field_38, s32(value6 * 8 + 4)), 0, 1, 1e+02f, 18);
        ++value6;
    }
    auto* child_48 = self->field_48.get();
    const s32 value7 = child_48 ? s32(self->field_4C - addressOf(child_48)) >> 3 : 0;
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, value7, 8);
    u32 value8 = 0u;
    for (;;) {
        auto* child_482 = self->field_48.get();
        if (!child_482 || value8 >= u32(s32(self->field_4C - addressOf(child_482)) >> 3)) break;
        checked::checkIndexShift<3>(advance(self, 0x44), value8);
        exe::BitCursor_WriteNumericFloat(bitCursor, at<s32>(self->field_48, s32(value8 * 8)), 0, 1, 256.0f, 18);
        checked::checkIndexShift<3>(advance(self, 0x44), value8);
        exe::BitCursor_WriteNumericFloat(bitCursor, at<s32>(self->field_48, s32(value8 * 8 + 4)), 0, 1, 1e+02f, 18);
        ++value8;
    }
    auto* child_58 = self->field_58.get();
    const s32 value9 = child_58 ? s32(self->field_5C - addressOf(child_58)) >> 3 : 0;
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, value9, 8);
    u32 value10 = 0u;
    for (;;) {
        auto* child_582 = self->field_58.get();
        if (!child_582 || value10 >= u32(s32(self->field_5C - addressOf(child_582)) >> 3)) return;
        checked::checkIndexShift<3>(advance(self, 0x54), value10);
        exe::BitCursor_WriteNumericFloat(bitCursor, at<s32>(self->field_58, s32(value10 * 8)), 0, 1, 256.0f, 18);
        checked::checkIndexShift<3>(advance(self, 0x54), value10);
        exe::BitCursor_WriteNumericFloat(bitCursor, at<s32>(self->field_58, s32(value10 * 8 + 4)), 0, 1, 1e+02f, 18);
        ++value10;
    }
}

// 793380
s32 ReconList_PayloadAt(ReconList* self, s32 index) {
    auto* head = self->head.get();
    Object_19* child_4{};
    if (index <= 0) {
        child_4 = head;
    }
    else {
        for (;;) {
            if (!head) return 0;
            child_4 = head->field_4.get();
            if (!child_4) {
                child_4 = head;
                return child_4->field_8;
            }
            --index;
            if (index <= 0) break;
            head = child_4;
        }
    }
    if (child_4) return child_4->field_8;
    return 0;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::shared::function_78E6C0), "lanec_shared", "function_78E6C0", GAME_STDCALL(function_78E6C0)},
    {EXE_ROW(fn::shared::function_78E6D0), "lanec_shared", "function_78E6D0", GAME_STDCALL(function_78E6D0)},
    {EXE_ROW(fn::shared::function_78E6E0), "lanec_shared", "function_78E6E0", GAME_STDCALL(function_78E6E0)},
    {EXE_ROW(fn::shared::function_78E6F0), "lanec_shared", "function_78E6F0", GAME_STDCALL(function_78E6F0)},
    {EXE_ROW(fn::shared::function_78E700), "lanec_shared", "function_78E700", GAME_STDCALL(function_78E700)},
    {EXE_ROW(fn::shared::function_78E710), "lanec_shared", "function_78E710", GAME_STDCALL(function_78E710)},
    {EXE_ROW(fn::shared::function_78E720), "lanec_shared", "function_78E720", GAME_STDCALL(function_78E720)},
    {EXE_ROW(fn::shared::function_78E750), "lanec_shared", "function_78E750", GAME_STDCALL(function_78E750)},
    {EXE_ROW(fn::shared::OrbitInputModifier_GetTypeId), "lanec_shared", "OrbitInputModifier_GetTypeId", GAME_STDCALL(OrbitInputModifier_GetTypeId)},
    {EXE_ROW(fn::shared::function_78E810), "lanec_shared", "function_78E810", GAME_STDCALL(function_78E810)},
    {EXE_ROW(fn::shared::function_78E820), "lanec_shared", "function_78E820", GAME_STDCALL(function_78E820)},
    {EXE_ROW(fn::shared::function_78E8A0), "lanec_shared", "function_78E8A0", GAME_STDCALL(function_78E8A0)},
    {EXE_ROW(fn::shared::descriptor_identity), "lanec_shared", "descriptor_identity", GAME_MEMBER(descriptor_identity)},
    {EXE_ROW(fn::script::fn_78F540), "lanec_shared", "function_78F540", GAME_MEMBER(function_78F540)},
    {EXE_ROW(fn::shared::function_78FA50), "lanec_shared", "function_78FA50", GAME_MEMBER(function_78FA50)},
    {EXE_ROW(fn::shared::function_78FA60), "lanec_shared", "function_78FA60", GAME_MEMBER(function_78FA60)},
    {EXE_ROW(fn::shared::function_78FA70), "lanec_shared", "function_78FA70", GAME_MEMBER(function_78FA70)},
    {EXE_ROW(fn::camera::BSP_Camera_OrbitPointFromAngles), "lanec_shared", "Camera_OrbitPointFromAngles", GAME_REGISTERS(Camera_OrbitPointFromAngles)},
    {EXE_ROW(fn::render::BSP_Camera_DebugDrawOrbitSector), "lanec_shared", "Camera_DebugDrawOrbitSector", GAME_REGISTERS(Camera_DebugDrawOrbitSector)},
    {EXE_ROW(fn::shared::function_791620), "lanec_shared", "function_791620", GAME_MEMBER(function_791620)},
    {EXE_ROW(fn::shared::GoAroundModifier_WriteBits), "lanec_shared", "GoAroundModifier_WriteBits", GAME_MEMBER(GoAroundModifier_WriteBits)},
    {EXE_ROW(fn::weapons::BSP_ReconList_PayloadAt), "lanec_shared", "ReconList_PayloadAt", GAME_MEMBER(ReconList_PayloadAt)},
};
extern "C" const x32::Fn k3a_007906E0 = GAME_REGISTERS(Camera_DebugDrawOrbitSector); extern "C" void k3_007906E0(x32::Cpu& c) { k3a_007906E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0078F540 = GAME_MEMBER(function_78F540); extern "C" void k3_0078F540(x32::Cpu& c) { k3a_0078F540(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007905B0 = GAME_REGISTERS(Camera_OrbitPointFromAngles); extern "C" void k3_007905B0(x32::Cpu& c) { k3a_007905B0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
