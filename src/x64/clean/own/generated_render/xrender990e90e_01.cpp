// xrender990e90e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrender990e90e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xrender990e90e {
namespace {
// 990E90
s32 function_990E90(StdCtypeChar* self, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    return callVirtual<s32>(self, 10, {arg1, arg2, arg3, arg4, arg2 - arg1});
}

// 990EC0
s32 function_990EC0(s32 arg1, s32 arg2, u32, s32 arg4, s32 arg5) {
    const s32 value = arg2 - arg1;
    exe::function_BF672C(arg4, arg5, arg1, value);
    return arg2;
}

// 990F40
StdCtypeChar* function_990F40(StdCtypeChar* self, u32 arg1) {
    const s32 value_14 = self->field_14;
    self->table = kTable_StdCtypeChar;
    if (value_14 <= 0) {
        if (value_14 < 0) exe::free(self->field_10);
    }
    else {
        release(pointer<void>(self->field_10));
    }
    self->table = kTable_facet_locale_std;
    if (arg1 & 1) exe::free_BF65AC(self);
    return self;
}

// 990F90
s32 std_ctype_char_Getcat(s32* to) {
    if (to && *to == 0) {
        auto* allocate2 = as<StdCtypeChar>(allocate(24u));
        s32 ctor{};
        if (!allocate2) {
            ctor = 0;
        }
        else {
            ctor = exe::std_ctype_char_ctor(allocate2, 0, 0, 0);
        }
        *to = ctor;
    }
    return 2;
}

// 991A90
// to polish: 34 places without a name, block left with break
bool std_basic_istream_Ipfx(Object_2* self, s32 arg1) {
    u8 local[4]{};
    at<s32>(&local[0], 0) = arg1;
    Vtable_D1D474* vtable_D1D474{};
    do {
        const s32 value = at<s32>(pointer<u8>(at<s32>(self, 0)), 4);
        vtable_D1D474 = as<Vtable_D1D474>(&self->items_0[value]);
        if (at<s32>(self, value + 8) == 0) {
            const s32 value_2C = vtable_D1D474->field_2C;
            if (value_2C != 0) exe::std_basic_ostream_flush(value_2C);
            if (*local == 0) {
                const s32 value2 = at<s32>(pointer<u8>(at<s32>(self, 0)), 4);
                if (!(at<s32>(self, value2 + 16) & 1)) {
                    vtable_D1D474 = as<Vtable_D1D474>(&self->items_0[at<s32>(pointer<u8>(at<s32>(self, 0)), 4)]);
                    if (vtable_D1D474->field_8 != 0u) break;
                }
                else {
                    auto* facet = exe::std_use_facet(exe::function_98DD80(&self->items_0[value2], local));
                    exe::function_98DAF0(local);
                    Object_5* object = pointer<Object_5>(at<s32>(self, at<s32>(pointer<u8>(at<s32>(self, 0)), 4) + 40));
                    auto* child_20 = object->field_20.get();
                    s32 result{};
                    if (*child_20 && *object->field_30.get() > 0) {
                        result = *(*child_20).get();
                    }
                    else {
                        result = callVirtual<s32>(object, 4);
                    }
                    bool leave{};
                    for (;;) {
                        leave = false;
                        if (result == -1) break;
                        if (!(at<u8>(facet->field_10, u8(result) * 2) & 0x48u)) {
                            leave = true;
                            break;
                        }
                        result = exe::function_98F3B0(at<s32>(self, at<s32>(pointer<u8>(at<s32>(self, 0)), 4) + 40));
                    }
                    if (!leave) {
                        const s32 value3 = at<s32>(pointer<u8>(at<s32>(self, 0)), 4);
                        auto* vtable_D1D4742 = as<Vtable_D1D474>(&self->items_0[value3]);
                        u32 value4 = at<s32>(self, value3 + 8) | 1;
                        if (vtable_D1D4742->field_28 == 0) value4 |= 4;
                        exe::std_ios_base_clear(vtable_D1D4742, value4, 0);
                        vtable_D1D474 = as<Vtable_D1D474>(&self->items_0[at<s32>(pointer<u8>(at<s32>(self, 0)), 4)]);
                        if (vtable_D1D474->field_8 != 0u) break;
                    }
                    else {
                        vtable_D1D474 = as<Vtable_D1D474>(&self->items_0[at<s32>(pointer<u8>(at<s32>(self, 0)), 4)]);
                        if (vtable_D1D474->field_8 != 0u) break;
                    }
                }
            }
            else {
                vtable_D1D474 = as<Vtable_D1D474>(&self->items_0[at<s32>(pointer<u8>(at<s32>(self, 0)), 4)]);
                if (vtable_D1D474->field_8 != 0u) break;
            }
            return true;
        }
    } while (false);
    u32 value5 = vtable_D1D474->field_8 | 2;
    if (vtable_D1D474->field_28 == 0) value5 |= 4;
    exe::std_ios_base_clear(vtable_D1D474, value5, 0);
    return false;
}

// A8A980
ShadowTargetExtents* ShadowTargetExtents_Construct(ShadowTargetExtents* self, s32 arg1, s32 arg2) {
    exe::ShadowTargetSingleton_Construct(self);
    self->field_4 = arg1;
    self->field_0 = kTable_ShadowTargetExtents;
    self->field_8 = arg2;
    self->field_E = 0;
    return self;
}

// A8A9D0
void ShadowTargetExtents_Destroy(ShadowTargetExtents* self) {
    self->field_0 = kTable_ShadowTargetExtents;
    exe::ShadowTargetSingleton_Destroy(self);
}

// A8A9E0
ShadowTargetExtents* function_A8A9E0(ShadowTargetExtents* self, u32 arg1) {
    self->field_0 = kTable_ShadowTargetExtents;
    exe::ShadowTargetSingleton_Destroy(self);
    if (arg1 & 1) exe::free_BF65AC(self);
    return self;
}

// A8AAA0
Object_9* ShadowOwner_BuildViewportMatrix(ShadowOwner* self, Object_9* object, Viewport* viewport) {
    auto* size = exe::Viewport_GetSize(viewport);
    const float x = float(size->field_0);
    float x2 = float(self->field_388);
    if (self->field_388 < 0) x2 += 4.2949673e+09f;
    const float x3 = x / x2;
    auto* size2 = exe::Viewport_GetSize(viewport);
    const float x4 = float(size2->field_4);
    float x5 = float(self->field_38C);
    if (self->field_38C < 0) x5 += 4.2949673e+09f;
    const float x6 = x4 / x5;
    auto* origin = exe::Viewport_GetOrigin(viewport);
    float x7 = float(self->field_388);
    if (self->field_388 < 0) x7 += 4.2949673e+09f;
    const float x8 = x3 * 0.5f;
    const float x9 = 0.5f / x7 + x8 + float(origin->field_0) / x7;
    float x10 = float(self->field_38C);
    if (self->field_38C < 0) x10 += 4.2949673e+09f;
    auto* origin2 = exe::Viewport_GetOrigin(viewport);
    const float x11 = float(origin2->field_4) / x10;
    object->field_30 = x9;
    object->field_4 = 0.0f;
    object->field_8 = 0.0f;
    object->field_C = 0.0f;
    object->field_10 = 0.0f;
    object->field_18 = 0.0f;
    object->field_1C = 0.0f;
    object->field_20 = 0.0f;
    object->field_24 = 0.0f;
    object->field_28 = 1.0f;
    object->field_2C = 0.0f;
    object->field_38 = 0.0f;
    object->field_3C = 1.0f;
    object->field_0 = x8;
    object->field_34 = 0.5f / x10 + x6 * 0.5f + x11;
    object->field_14 = 0.5f * -x6;
    return object;
}

// A8AE50
void ShadowFrameJob_Execute(ShadowCommand* shadowCommand) {
    const s32 context = exe::ShadowCommand_GetContext(shadowCommand);
    exe::Scene_TraverseVisibleNodes(exe::ShadowCommand_GetScene(shadowCommand), context);
    exe::InstanceGroups_UploadAndQueue(shadowCommand);
}

// A8AEB0
// to polish: block left with break, long
void DirectionalShadow_FitSingleView_Provisional(DirectionalShadow* self, u32, Vec3* to, Vec3* to2) {
    self->field_390 = 1e+02f;
    self->field_394 = 2e+02f;
    self->field_398 = 3e+02f;
    self->field_39C = 4e+02f;
    auto* matrix = &self->field_44;
    Vector3f vector3f3{};
    vector3f3.field_0 = 1.0f;
    vector3f3.field_4 = 0.0f;
    vector3f3.field_8 = 0.0f;
    vector3f3.field_C = 0.0f;
    vector3f3.field_10.field_0 = 0.0f;
    vector3f3.field_10.field_4 = 1.0f;
    vector3f3.field_10.field_8 = 0.0f;
    vector3f3.field_10.field_C = 0.0f;
    vector3f3.field_20 = 0.0f;
    vector3f3.field_24 = 0.0f;
    vector3f3.field_28 = 1.0f;
    vector3f3.field_2C = 0.0f;
    vector3f3.field_30 = 0.0f;
    vector3f3.field_34 = 0.0f;
    vector3f3.field_38 = 0.0f;
    vector3f3.field_3C = 1.0f;
    exe::Matrix_Copy4x4X87(matrix, &vector3f3);
    auto* matrix2 = &self->field_144;
    vector3f3.field_0 = 1.0f;
    vector3f3.field_4 = 0.0f;
    vector3f3.field_8 = 0.0f;
    vector3f3.field_C = 0.0f;
    vector3f3.field_10.field_0 = 0.0f;
    vector3f3.field_10.field_4 = 1.0f;
    vector3f3.field_10.field_8 = 0.0f;
    vector3f3.field_10.field_C = 0.0f;
    vector3f3.field_20 = 0.0f;
    vector3f3.field_24 = 0.0f;
    vector3f3.field_28 = 1.0f;
    vector3f3.field_2C = 0.0f;
    vector3f3.field_30 = 0.0f;
    vector3f3.field_34 = 0.0f;
    vector3f3.field_38 = 0.0f;
    vector3f3.field_3C = 1.0f;
    exe::Matrix_Copy4x4X87(matrix2, &vector3f3);
    auto* child_C = self->field_C.get();
    Vector3f vector3f{};
    Vector3f vector3f2{};
    if (!callVirtual<bool>(child_C, 3, {exe::Render_GetOverrideContextWord()})) {
        self->field_38 = 0.0f;
        self->field_3C = 1.0f;
        self->field_40 = 0.0f;
    }
    else {
        float tangentX87Float{};
        do {
            auto* normalize = exe::Vector3f_Normalize(&vector3f, &self->field_C->field_1E0);
            self->field_38 = normalize->x;
            self->field_3C = normalize->y;
            self->field_40 = normalize->z;
            if (self->field_3C >= 0.0f) {
                tangentX87Float = exe::Math_TangentX87Float(0x3edf66f4);
                vector3f.field_C = self->field_3C;
                if (!(vector3f.field_C > tangentX87Float)) break;
            }
            else {
                vector3f.field_C = -exe::Math_TangentX87Float(0x3edf66f4);
                tangentX87Float = self->field_3C;
                if (vector3f.field_C > tangentX87Float) break;
            }
            tangentX87Float = vector3f.field_C;
        } while (false);
        const float x_38 = self->field_38;
        vector3f.field_4 = tangentX87Float;
        const float x_40 = self->field_40;
        vector3f.field_0 = x_38;
        vector3f.field_8 = x_40;
        auto* normalize2 = exe::Vector3f_Normalize(&vector3f2, &vector3f);
        self->field_38 = normalize2->x;
        self->field_3C = normalize2->y;
        self->field_40 = normalize2->z;
    }
    auto* transform_30 = self->transform_30.get();
    if (!(transform_30->flags & 2)) exe::Transform_RefreshWorldMatrix(transform_30);
    Vec3 place{};
    place.x = transform_30->field_120;
    const float x_382 = self->field_38;
    place.y = transform_30->field_124;
    place.z = transform_30->field_128;
    vector3f.field_0 = x_382 * 1e+04f;
    vector3f.field_4 = self->field_3C * 1e+04f;
    vector3f.field_8 = 1e+04f * self->field_40;
    Vector3f vector3f4{};
    vector3f4.field_60 = vector3f.field_0 + place.x;
    vector3f4.field_64 = vector3f.field_4 + place.y;
    vector3f4.field_68 = vector3f.field_8 + place.z;
    exe::Matrix_BuildLookAt(&vector3f4.field_6C, &vector3f4.field_60, &place, 0, 1.0f, 0);
    exe::Camera_SetViewMatrix(self->camera_20, &vector3f4.field_6C);
    const float y = to->y;
    const float x = to->x;
    const float z = to->z;
    const float z2 = to2->z;
    const float x2 = to2->x;
    vector3f4.field_4 = y;
    vector3f4.field_10.field_0 = y;
    vector3f4.field_10.field_C = y;
    vector3f4.field_28 = y;
    const float y2 = to2->y;
    vector3f4.field_0 = x;
    vector3f4.field_8 = z;
    vector3f4.field_C = x;
    vector3f4.field_10.field_4 = z2;
    vector3f4.field_10.field_8 = x2;
    vector3f4.field_20 = z2;
    vector3f4.field_24 = x2;
    vector3f4.field_2C = z;
    vector3f4.field_30 = x;
    vector3f4.field_34 = y2;
    vector3f4.field_38 = z;
    vector3f4.field_3C = x;
    vector3f4.field_40 = y2;
    vector3f4.field_44 = z2;
    vector3f4.field_48 = x2;
    vector3f4.field_4C = y2;
    vector3f4.field_50 = z2;
    vector3f4.field_54 = x2;
    vector3f4.field_58 = y2;
    vector3f4.field_5C = z;
    auto* vector3f5 = &vector3f4;
    s32 value = 8;
    for (;;) {
        auto* transformAffinePoint = exe::Vector3f_TransformAffinePoint(vector3f5, &vector3f, &vector3f4.field_6C);
        vector3f5->field_0 = transformAffinePoint->x;
        vector3f5 = advance(vector3f5, 12);
        const s32 value2 = value - 1;
        at<float>(vector3f5, -8) = transformAffinePoint->y;
        at<float>(vector3f5, -4) = transformAffinePoint->z;
        if (value == 1) break;
        value = value2;
    }
    const float x_0 = vector3f4.field_0;
    const float x_4 = vector3f4.field_4;
    const float x_8 = vector3f4.field_8;
    vector3f.field_0 = x_0;
    vector3f.field_4 = x_4;
    vector3f.field_8 = x_8;
    vector3f2.field_0 = x_0;
    vector3f2.field_4 = x_4;
    vector3f2.field_8 = x_8;
    auto* object = &vector3f4.field_10;
    s32 value3 = 7;
    for (;;) {
        const float x3 = at<float>(object, -4);
        if (vector3f.field_0 > x3) vector3f.field_0 = x3;
        const float x_02 = object->field_0;
        if (vector3f.field_4 > x_02) vector3f.field_4 = x_02;
        const float x_42 = object->field_4;
        if (vector3f.field_8 > x_42) vector3f.field_8 = x_42;
        if (x3 > vector3f2.field_0) vector3f2.field_0 = x3;
        if (x_02 > vector3f2.field_4) vector3f2.field_4 = x_02;
        if (x_42 > vector3f2.field_8) vector3f2.field_8 = x_42;
        object = advance(object, 12);
        const s32 value4 = value3 - 1;
        if (value3 == 1) break;
        value3 = value4;
    }
    vector3f3.field_0 = -1.0f;
    vector3f3.field_4 = 0.0f;
    vector3f3.field_8 = 0.0f;
    vector3f3.field_C = 0.0f;
    vector3f3.field_10.field_0 = 0.0f;
    vector3f3.field_10.field_4 = 1.0f;
    vector3f3.field_10.field_8 = 0.0f;
    vector3f3.field_10.field_C = 0.0f;
    vector3f3.field_20 = 0.0f;
    vector3f3.field_24 = 0.0f;
    vector3f3.field_28 = 1.0f;
    vector3f3.field_2C = 0.0f;
    vector3f3.field_30 = 0.0f;
    vector3f3.field_34 = 0.0f;
    vector3f3.field_38 = 0.0f;
    vector3f3.field_3C = 1.0f;
    exe::Matrix_OrthoOffCenterLH(&vector3f4.field_AC, vector3f.field_0, vector3f2.field_0, vector3f.field_4, vector3f2.field_4, vector3f.field_8, vector3f2.field_8);
    auto* multiply4x4 = exe::Matrix_Multiply4x4(&vector3f4.field_AC, &vector3f4, &vector3f3);
    exe::Camera_SetProjectionMatrix(self->camera_20, multiply4x4);
    const float x_82 = vector3f2.field_8;
    const float x_83 = vector3f.field_8;
    vector3f3.field_0 = 1.0f;
    vector3f3.field_4 = 0.0f;
    vector3f3.field_8 = 0.0f;
    vector3f3.field_C = 0.0f;
    vector3f3.field_10.field_0 = 0.0f;
    vector3f3.field_10.field_4 = 1.0f;
    vector3f3.field_10.field_8 = 0.0f;
    vector3f3.field_10.field_C = 0.0f;
    vector3f3.field_20 = 0.0f;
    vector3f3.field_24 = 0.0f;
    vector3f3.field_2C = 0.0f;
    vector3f3.field_30 = 0.0f;
    vector3f3.field_34 = 0.0f;
    vector3f3.field_3C = 1.0f;
    vector3f3.field_28 = 1.0f / (x_82 - x_83);
    vector3f3.field_38 = x_83 / (x_83 - x_82);
    exe::Matrix_Multiply4x4(&vector3f4.field_6C, &vector3f4, &vector3f3);
    auto* viewProjectionMatrix = exe::Camera_GetViewProjectionMatrix(self->camera_20);
    matrix->row = viewProjectionMatrix->field_0;
    matrix->field_4 = viewProjectionMatrix->field_4;
    matrix->field_8 = viewProjectionMatrix->field_8;
    matrix->w0 = viewProjectionMatrix->field_C;
    matrix->up = viewProjectionMatrix->field_10;
    matrix->field_14 = viewProjectionMatrix->field_14;
    matrix->field_18 = viewProjectionMatrix->field_18;
    matrix->w1 = viewProjectionMatrix->field_1C;
    matrix->forward = viewProjectionMatrix->field_20;
    matrix->field_24 = viewProjectionMatrix->field_24;
    matrix->field_28 = viewProjectionMatrix->field_28;
    matrix->w2 = viewProjectionMatrix->field_2C;
    matrix->place = viewProjectionMatrix->field_30;
    matrix->field_34 = viewProjectionMatrix->field_34;
    matrix->field_38 = viewProjectionMatrix->field_38;
    matrix->one = viewProjectionMatrix->field_3C;
    auto* multiply4x42 = exe::Matrix_Multiply4x4(matrix, &vector3f3, &self->field_244);
    matrix2->row = multiply4x42->field_0;
    const float x_03 = vector3f4.field_0;
    const float x_C = vector3f4.field_C;
    matrix2->field_4 = multiply4x42->field_4;
    matrix2->field_8 = multiply4x42->field_8;
    matrix2->w0 = multiply4x42->field_C;
    matrix2->up = multiply4x42->field_10;
    matrix2->field_14 = multiply4x42->field_14;
    matrix2->field_18 = multiply4x42->field_18;
    matrix2->w1 = multiply4x42->field_1C;
    matrix2->forward = multiply4x42->field_20;
    matrix2->field_24 = multiply4x42->field_24;
    matrix2->field_28 = multiply4x42->field_28;
    matrix2->w2 = multiply4x42->field_2C;
    matrix2->place = multiply4x42->field_30;
    matrix2->field_34 = multiply4x42->field_34;
    matrix2->field_38 = multiply4x42->field_38;
    matrix2->one = multiply4x42->field_3C;
    self->field_3AC = x_03;
    const float x_43 = vector3f4.field_4;
    self->field_3B8 = x_C;
    const float x_04 = vector3f4.field_10.field_0;
    self->field_3B0 = x_43;
    const float x_84 = vector3f4.field_8;
    self->field_3BC = x_04;
    const float x_44 = vector3f4.field_10.field_4;
    self->field_3B4 = x_84;
    self->field_3C0 = x_44;
    const float x_2C = vector3f4.field_2C;
    const float x_85 = vector3f4.field_10.field_8;
    const float x_3C = vector3f4.field_3C;
    self->field_3C8 = vector3f4.field_10.field_C;
    const float x_20 = vector3f4.field_20;
    self->field_3D8 = x_2C;
    const float x_30 = vector3f4.field_30;
    self->field_3CC = x_20;
    const float x_24 = vector3f4.field_24;
    self->field_3DC = x_30;
    const float x_34 = vector3f4.field_34;
    self->field_3D0 = x_24;
    const float x_28 = vector3f4.field_28;
    self->field_3E0 = x_34;
    const float x_383 = vector3f4.field_38;
    self->field_3C4 = x_85;
    self->field_3D4 = x_28;
    self->field_3E4 = x_383;
    self->field_3E8 = x_3C;
    self->field_4AC = x_84;
    self->field_4B0 = x_85;
    self->field_4B4 = x_28;
    self->field_4B8 = x_383;
    self->field_144.field_8 = self->field_4AC;
    self->field_144.field_18 = self->field_4B0;
    self->field_144.field_28 = self->field_4B4;
    self->field_144.field_38 = self->field_4B8;
    exe::Camera_SetContextDepthScalePointer(self->camera_20, &self->field_4AC);
}

// A8DDB0
s32 ShadowJob_Secondary_DeletingDestructor(ShadowJob* self, s32 arg1) {
    return exe::ShadowJob_DeletingDestructor(advance(self, -4), arg1);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::function_990E90), "auto_render", "function_990E90", GAME_MEMBER(function_990E90)},
    {EXE_ROW(fn::render::function_990EC0), "auto_render", "function_990EC0", GAME_STDCALL(function_990EC0)},
    {EXE_ROW(fn::render::function_990F40), "auto_render", "function_990F40", GAME_MEMBER(function_990F40)},
    {EXE_ROW(fn::other::std_ctype_char_Getcat_00990f90), "auto_render", "std_ctype_char_Getcat", GAME_CDECL(std_ctype_char_Getcat)},
    {EXE_ROW(fn::render::std_basic_istream_Ipfx_00991a90), "auto_render", "std_basic_istream_Ipfx", GAME_MEMBER(std_basic_istream_Ipfx)},
    {EXE_ROW(fn::render::BSP_ShadowTargetExtents_Construct), "auto_render", "ShadowTargetExtents_Construct", GAME_MEMBER(ShadowTargetExtents_Construct)},
    {EXE_ROW(fn::render::BSP_ShadowTargetExtents_Destroy), "auto_render", "ShadowTargetExtents_Destroy", GAME_MEMBER(ShadowTargetExtents_Destroy)},
    {EXE_ROW(fn::render::function_A8A9E0), "auto_render", "function_A8A9E0", GAME_MEMBER(function_A8A9E0)},
    {EXE_ROW(fn::render::BSP_ShadowOwner_BuildViewportMatrix), "auto_render", "ShadowOwner_BuildViewportMatrix", GAME_MEMBER(ShadowOwner_BuildViewportMatrix)},
    {EXE_ROW(fn::render::ShadowFrameJob_Execute), "auto_render", "ShadowFrameJob_Execute", GAME_STDCALL(ShadowFrameJob_Execute)},
    {EXE_ROW(fn::render::BSP_DirectionalShadow_FitSingleView_Provisional), "auto_render", "DirectionalShadow_FitSingleView_Provisional", GAME_MEMBER(DirectionalShadow_FitSingleView_Provisional)},
    {EXE_ROW(fn::render::ShadowJob_Secondary_DeletingDestructor), "auto_render", "ShadowJob_Secondary_DeletingDestructor", GAME_MEMBER(ShadowJob_Secondary_DeletingDestructor)},
};
extern "C" const x32::Fn k3a_00991A90 = GAME_MEMBER(std_basic_istream_Ipfx); extern "C" void k3_00991A90(x32::Cpu& c) { k3a_00991A90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A8AEB0 = GAME_MEMBER(DirectionalShadow_FitSingleView_Provisional); extern "C" void k3_00A8AEB0(x32::Cpu& c) { k3a_00A8AEB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00990F90 = GAME_CDECL(std_ctype_char_Getcat); extern "C" void k3_00990F90(x32::Cpu& c) { k3a_00990F90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A8A980 = GAME_MEMBER(ShadowTargetExtents_Construct); extern "C" void k3_00A8A980(x32::Cpu& c) { k3a_00A8A980(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A8A9D0 = GAME_MEMBER(ShadowTargetExtents_Destroy); extern "C" void k3_00A8A9D0(x32::Cpu& c) { k3a_00A8A9D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A8AAA0 = GAME_MEMBER(ShadowOwner_BuildViewportMatrix); extern "C" void k3_00A8AAA0(x32::Cpu& c) { k3a_00A8AAA0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
