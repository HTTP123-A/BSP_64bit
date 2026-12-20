// xcamera_and_input79db90e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xcamera_and_input79db90e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xcamera_and_input79db90e {
namespace {
// 79DB90
void GoAroundModifier_Destruct(GoAroundModifier* self) {
    self->owner4 = kTable_GoAroundModifier;
    const s32 value_58 = self->field_58;
    if (value_58 != 0) exe::free(value_58);
    self->field_58 = 0;
    self->field_5C = 0;
    self->field_60 = 0;
    const s32 value_48 = self->field_48;
    if (value_48 != 0) exe::free(value_48);
    self->field_48 = 0;
    self->field_4C = 0;
    self->field_50 = 0;
    const s32 value_38 = self->field_38;
    if (value_38 != 0) exe::free(value_38);
    self->field_38 = 0;
    self->field_3C = 0;
    self->field_40 = 0;
    const s32 value_28 = self->field_28;
    if (value_28 != 0) exe::free(value_28);
    self->field_28 = 0;
    self->field_2C = 0;
    self->field_30 = 0;
    const s32 value_18 = self->field_18;
    if (value_18 != 0) exe::free(value_18);
    self->field_18 = 0;
    self->field_1C = 0;
    self->field_20 = 0;
    self->owner4 = kTable_CameraModifier;
}

// 79DC40
void GameCameraModifier_Destruct(GameCameraModifier* self) {
    self->owner4 = kTable_GameCameraModifier;
    auto* lastTimeC = self->lastTimeC.get();
    if (lastTimeC) {
        exe::MissionEntity_Kill(lastTimeC, 1);
        self->lastTimeC.address = 0;
    }
    exe::STL_EntityObserverVector_Tidy(&self->field_68);
    exe::STL_EntityObserverVector_Tidy(&self->field_58);
    exe::TargetObserver_Destruct(&self->target4c);
    const s32 value_2C = self->field_2C;
    if (value_2C != 0) exe::free(value_2C);
    self->field_2C = 0;
    self->field_30 = 0;
    self->field_34 = 0;
    const s32 value_1C = self->field_1C;
    if (value_1C != 0) exe::free(value_1C);
    self->field_1C = 0;
    self->field_20 = 0;
    self->field_24 = 0;
    self->owner4 = kTable_CameraModifier;
}

// 79DDD0
void function_79DDD0() {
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

// 79F400
s32 VehicleCameraArray_IndexOfName(VehicleCameraArray* self, s32 extra) {
    if (self && callVirtual<bool>(self, 23, {5})) {
        auto* child_BC = self->field_538->field_BC.get();
        if (child_BC && child_BC->field_4 > 0) {
            s32 value = 0;
            s32 value2 = 0;
            do {
                if (exe::NativeString_EqualsInsensitive(child_BC->field_0 + value, extra)) return value2;
                ++value2;
                value += 92;
            } while (value2 < child_BC->field_4);
        }
    }
    return -1;
}

// 79F6D0
void MovCam_AddInterpolator(MovCam* self, s32 arg1) {
    s32 local{};
    local = arg1;
    auto* child_4D8 = self->field_4D8.get();
    auto* result = exe::function_796930(child_4D8, child_4D8->field_4, &local);
    exe::function_79DE40(&self->field_4D4, 1);
    child_4D8->field_4.address = addressOf(result);
    (*result->field_4.get()).address = addressOf(result);
}

// 79F710
Object_15* MovCam_GetVehicleCameraPose(MovCam* self, Object_15* object, EntityPose* entityPose, VehicleCameraArray* vehicleCameraArray, Object_18* object2) {
    auto* entityPose_38C = self->entityPose_38C.get();
    if (entityPose_38C) {
        auto* child_538 = entityPose_38C->field_538.get();
        if (child_538->vehicleCameraArray_BC) {
            auto* child_4 = child_538->vehicleCameraArray_BC->field_4.get();
            if (s32(addressOf(child_4)) >= s32(addressOf(vehicleCameraArray))) {
                if (entityPose_38C->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_38C, child_4);
                auto* vehicleCameraArray_BC = self->entityPose_38C->field_538->vehicleCameraArray_BC.get();
                auto* object3 = &entityPose_38C->world;
                if (s32(addressOf(vehicleCameraArray)) >= s32(vehicleCameraArray_BC->field_4.address)) {
                    exe::VehicleCameraArray_Resize(vehicleCameraArray_BC, vehicleCameraArray, advance(vehicleCameraArray, 1));
                }
                const s32 value = s32(addressOf(vehicleCameraArray)) * 92;
                u32 local2[16]{};
                auto* multiply4x4 = exe::Matrix_Multiply4x4(s32(vehicleCameraArray_BC->table) + value + 8, local2, object3);
                auto* entityPose_38C2 = self->entityPose_38C.get();
                const s32 worldValid = entityPose_38C2->worldValid;
                Camera camera{};
                camera.vtable = multiply4x4->field_30;
                camera.references = multiply4x4->field_34;
                camera.bounds = multiply4x4->field_38;
                if (worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_38C2, multiply4x4);
                auto* object4 = &entityPose_38C2->world;
                Object_19 local{};
                local.field_0 = entityPose_38C2->world.field_20;
                local.field_4 = object4->field_24;
                local.field_8 = object4->field_28;
                if (entityPose->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose, &local);
                const float x = entityPose->field_104 - camera.bounds;
                const s32 value_8 = bitsOf(local.field_8);
                exe::Camera_DirectionAngleDelta(&camera, entityPose->field_FC - camera.vtable, entityPose->field_100 - camera.references, x, local.field_0, local.field_4, value_8);
                auto* vehicleCameraArray_BC2 = self->entityPose_38C->field_538->vehicleCameraArray_BC.get();
                if (s32(addressOf(vehicleCameraArray)) >= s32(vehicleCameraArray_BC2->field_4.address)) {
                    exe::VehicleCameraArray_Resize(vehicleCameraArray_BC2, vehicleCameraArray, advance(vehicleCameraArray, 1));
                }
                Object_22* table = pointer<Object_22>(vehicleCameraArray_BC2->table);
                const s32 value2 = at<s32>(table, value + 76);
                auto* object5 = as<Object_23>(&table->items_48[value]);
                const s32 value_82 = object5->field_8;
                camera.key = floatOf(at<s32>(table, value + 72));
                const float key = camera.key;
                const s32 value_C = object5->field_C;
                camera.x = floatOf(value2);
                const float x2 = camera.x;
                camera.constructor = floatOf(value_82);
                camera.fov1c4 = floatOf(value_C);
                const float x3 = !(x2 > key) ? 3.1415927f : 0.0f;
                const float x4 = (key + x2) * 0.5f + x3;
                const float constructor = camera.constructor;
                const float fov1c4 = camera.fov1c4;
                const float x5 = !(fov1c4 > constructor) ? 3.1415927f : 0.0f;
                const float x6 = 0.5f * (constructor + fov1c4) + x5;
                if (object2) {
                    const s32 vtable = bitsOf(camera.vtable);
                    const s32 references = bitsOf(camera.references);
                    object2->field_0 = exe::MovCam_AngleWindowContains(exe::VehicleCameraArray_At(self->entityPose_38C->field_538->vehicleCameraArray_BC, vehicleCameraArray, vehicleCameraArray) + 72, references, vtable);
                }
                const float subtractWrappedAngle = exe::Math_SubtractWrappedAngle(camera.references, x4);
                object->field_0 = floatOf(bitsOf(exe::Math_SubtractWrappedAngle(camera.vtable, x6)) & 0x7FFFFFFFu);
                object->field_4 = std::fabs(subtractWrappedAngle);
                return object;
            }
        }
    }
    object->field_0 = 0.0f;
    object->field_4 = 0.0f;
    return object;
}

// 79F9E0
// to polish: block left with break
void MovCam_EditVehicleCameraWindow(MovCam* self) {
    const float x_504 = self->field_504;
    s32 value = !(-0.5f > x_504) ? (!(x_504 > 0.5f) ? -1 : 0) : 1;
    const float x_508 = self->field_508;
    const s32 value2 = !(-0.5f > x_508) ? (!(x_508 > 0.5f) ? -1 : 1) : 0;
    String string{};
    String string2{};
    String string3{};
    String string4{};
    String string5{};
    String string6{};
    String string7{};
    String string8{};
    String string9{};
    String string10{};
    String string11{};
    if (value == -1 || value2 == -1) {
        string3.length = 0;
        string3.characters.address = 0;
        exe::NativeString_Assign(&string5, kText_x);
        exe::NativeString_Assign(&string4, kText_mov_cam_pos);
        exe::NativeString_Assign(&string2, self->entityPose_38C->field_538->field_54);
        auto* concat = exe::NativeString_Concat(exe::NativeString_Concat(&string3, &string9, &string2), &string8, &string4);
        auto* concat2 = exe::NativeString_Concat(exe::NativeString_ConcatInt(concat, &string7, self->field_388 + 1), &string6, &string5);
        string3.assign(*concat2);
        string6.destroy();
        string7.destroy();
        string8.destroy();
        string9.destroy();
        string2.destroy();
        string4.destroy();
        string5.destroy();
        VehicleCameraArray* vehicleCameraArray{};
        do {
            s32 length2{};
            char* characters{};
            if (value == -1) {
                if (value2 == -1) {
                    vehicleCameraArray = pointer<VehicleCameraArray>(0x6);
                    break;
                }
                exe::NativeString_Assign(&string2, s32(game::exe::var::rdata::rdata_CE4BFC));
                exe::NativeString_Assign(&string4, kText_x_);
                const s32 value3 = value2 != 0 ? kText_MaxVertAngle : kText_MinVertAngle;
                exe::NativeString_Assign(&string5, value3);
                exe::NativeString_Assign(&string6, kText_x__);
                auto* concat3 = exe::NativeString_Concat(exe::NativeString_Concat(exe::NativeString_Concat(&string3, &string7, &string6), &string8, &string5), &string9, &string4);
                auto* concat4 = exe::NativeString_Concat(exe::NativeString_ConcatFloat(concat3, &string10, self->field_3C4), &string11, &string2);
                string3.assign(*concat4);
                string11.destroy();
                string10.destroy();
                string9.destroy();
                string8.destroy();
                string7.destroy();
                string6.destroy();
                string5.destroy();
                string4.destroy();
                characters = string2.characters.get();
                if (!characters) {
                    vehicleCameraArray = pointer<VehicleCameraArray>(0x18);
                    break;
                }
                length2 = string2.length;
                vehicleCameraArray = pointer<VehicleCameraArray>(0x18);
            }
            else {
                exe::NativeString_Assign(&string6, s32(game::exe::var::rdata::rdata_CE4BFC));
                exe::NativeString_Assign(&string2, kText_x_);
                const s32 value4 = value != 0 ? kText_MaxHorzAngle : kText_MinHorzAngle;
                exe::NativeString_Assign(&string4, value4);
                exe::NativeString_Assign(&string5, kText_x__);
                auto* concat5 = exe::NativeString_Concat(exe::NativeString_Concat(exe::NativeString_Concat(&string3, &string11, &string5), &string10, &string4), &string7, &string2);
                auto* concat6 = exe::NativeString_Concat(exe::NativeString_ConcatFloat(concat5, &string8, self->field_3C8), &string9, &string6);
                string3.assign(*concat6);
                string9.destroy();
                string8.destroy();
                string7.destroy();
                string10.destroy();
                string11.destroy();
                string5.destroy();
                string4.destroy();
                string2.destroy();
                characters = string6.characters.get();
                if (!characters) {
                    vehicleCameraArray = pointer<VehicleCameraArray>(0xF);
                    break;
                }
                length2 = string6.length;
                vehicleCameraArray = pointer<VehicleCameraArray>(0xF);
            }
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, length2 + 1, 1);
        } while (false);
        string.length = 0;
        string.characters.address = 0;
        if (&string != &string3) {
            const s32 length3 = string3.length;
            exe::NativeString_Resize(&string, length3, 1);
            if (length3 != 0) std::memcpy(string.characters.get(), string3.characters.get(), u32(string.length));
        }
        exe::MovieCameraLog_Append(string.length, string.characters);
        const s32 value_388 = self->field_388;
        auto* vehicleCameraArray_BC = self->entityPose_38C->field_538->vehicleCameraArray_BC.get();
        if (value_388 >= s32(vehicleCameraArray_BC->field_4.address)) {
            exe::VehicleCameraArray_Resize(vehicleCameraArray_BC, vehicleCameraArray, value_388 + 1);
        }
        do {
            Object_25* object = pointer<Object_25>(value_388 * 92 + s32(vehicleCameraArray_BC->table) + 72);
            if (value == 1) {
                object->field_4 = self->field_3C8;
            }
            else if (value == 0) {
                object->field_0 = self->field_3C8;
                value = 3;
            }
            else if (value2 == 1) {
                object->field_C = self->field_3C4;
                value = 0;
            }
            else {
                if (value2 != 0) break;
                object->field_8 = self->field_3C4;
                value = 2;
            }
            exe::MovCam_ShowDumpMessage(self->movCam_4D0, value);
        } while (false);
        string3.destroy();
    }
}

// 7A0340
void OrbitInputModifier_Step(OrbitInputModifier* self, float x1, Object_28* object) {
    const float deckIndex24 = self->deckIndex24;
    const float x = !(deckIndex24 >= 0.0f) ? 0.0f : x1 - deckIndex24;
    if (!self->yaw8) return;
    const float x_8 = object->field_8;
    auto* math = &self->yawRateC;
    float x2{};
    if (object->field_8 >= 0.0f) {
        const float x3 = 1.0f - x_8;
        x2 = (1.0f - x3 * x3) * x * self->pitch10 + math->field_0;
    }
    else {
        const float x4 = x_8 + 1.0f;
        x2 = math->field_0 - (1.0f - x4 * x4) * x * self->pitch10;
    }
    auto* math2 = &self->pitchRate14;
    math->field_0 = x2;
    const float x_C = object->field_C;
    float x5{};
    if (object->field_C >= 0.0f) {
        const float x6 = 1.0f - x_C;
        x5 = (1.0f - x6 * x6) * x * self->distance18 + math2->field_0;
    }
    else {
        const float x7 = x_C + 1.0f;
        x5 = math2->field_0 - (1.0f - x7 * x7) * x * self->distance18;
    }
    math2->field_0 = x5;
    float x_0 = math2->field_0;
    if (0.01f > x_0) {
        x_0 = 0.01f;
    }
    else if (x_0 > 3.1315928f) x_0 = 3.1315928f;
    math2->field_0 = x_0;
    const float x_18 = object->field_18;
    float x8{};
    if (object->field_18 >= 0.0f) {
        const float x9 = 1.0f - x_18;
        x8 = self->distanceRate1c - x * (1.0f - x9 * x9) * self->lastTime20;
    }
    else {
        const float x10 = x_18 + 1.0f;
        x8 = x * (1.0f - x10 * x10) * self->lastTime20 + self->distanceRate1c;
    }
    const s32 value_28 = self->field_28;
    self->distanceRate1c = x8;
    if (value_28 > 0) {
        if (object->field_5 != 0 && object->field_4 != 0) ++self->deckCount28;
        if (object->field_7 != 0 && object->field_6 != 0) --self->deckCount28;
        const s32 deckCount28 = self->deckCount28;
        if (deckCount28 >= -1) {
            if (deckCount28 >= value_28) self->deckCount28 = -1;
        }
        else {
            self->deckCount28 = value_28 - 1;
        }
    }
    auto* yaw8 = self->yaw8.get();
    if (self->deckCount28 == -1) {
        auto* p = &yaw8->field_34;
        p->x = 0.0f;
        p->y = 0.0f;
        p->z = 0.0f;
        self->yaw8->field_2C = 1;
        exe::Math_WrapAngleInPlace_Provisional(math);
        exe::Math_WrapAngleInPlace_Provisional(math2);
        auto* yaw82 = self->yaw8.get();
        yaw82->field_40 = yaw82->field_34.x;
        yaw82->field_44 = yaw82->field_34.y;
        yaw82->field_48 = yaw82->field_34.z;
        const float x11 = float(std::sin(double(math2->field_0)));
        const float x12 = float(std::cos(double(math->field_0))) * x11 * self->distanceRate1c;
        auto* yaw83 = self->yaw8.get();
        const float x13 = float(std::cos(double(math2->field_0))) * self->distanceRate1c;
        const float x14 = yaw83->field_40 + float(std::sin(double(math->field_0))) * x11 * self->distanceRate1c;
        yaw83->field_40 = x14;
        auto* yaw84 = self->yaw8.get();
        yaw84->field_44 += x13;
        auto* yaw85 = self->yaw8.get();
        yaw85->field_48 = x12 + yaw85->field_48;
        self->deckIndex24 = x1;
        return;
    }
    yaw8->field_2C = 3;
    auto* vehicleCameraArray_BC = self->yaw8->field_1C->field_538->vehicleCameraArray_BC.get();
    const s32 deckCount282 = self->deckCount28;
    if (deckCount282 >= s32(vehicleCameraArray_BC->field_4.address)) {
        exe::VehicleCameraArray_Resize(vehicleCameraArray_BC, vehicleCameraArray_BC, deckCount282 + 1);
    }
    Object_22* table = pointer<Object_22>(vehicleCameraArray_BC->table);
    const s32 value = deckCount282 * 92;
    auto* yaw86 = self->yaw8.get();
    auto* p2 = as<Vec3>(advance(table, value + 56));
    yaw86->field_34.x = at<float>(table, value + 56);
    auto* p3 = &yaw86->field_34;
    p3->y = p2->y;
    p3->z = p2->z;
    const s32 deckCount283 = self->deckCount28;
    if (deckCount283 >= s32(vehicleCameraArray_BC->field_4.address)) {
        exe::VehicleCameraArray_Resize(vehicleCameraArray_BC, vehicleCameraArray_BC, deckCount283 + 1);
    }
    Object_22* table2 = pointer<Object_22>(vehicleCameraArray_BC->table);
    const s32 value2 = deckCount283 * 92;
    auto* yaw87 = self->yaw8.get();
    auto* p4 = as<Vec3>(advance(table2, value2 + 24));
    yaw87->field_58.x = at<float>(table2, value2 + 24);
    auto* p5 = &yaw87->field_58;
    p5->y = p4->y;
    p5->z = p4->z;
    self->deckIndex24 = x1;
}

// 7A06D0
GameCameraModifier* GameCameraModifier_Construct(GameCameraModifier* self, s32 fps) {
    self->camera8 = 0;
    self->owner4 = kTable_GameCameraModifier;
    self->field_1C = 0;
    self->field_20 = 0;
    self->field_24 = 0;
    self->field_2C = 0;
    self->field_30 = 0;
    self->field_34 = 0;
    self->field_3C = 0;
    self->field_40 = 0;
    self->field_44 = 0;
    self->field_4C = 0;
    self->field_48 = 1;
    self->target4c.vtable = kTable_FrontEndManager;
    self->field_5C = 0;
    self->field_60 = 0;
    self->field_64 = 0;
    self->field_6C = 0;
    self->field_70 = 0;
    self->field_74 = 0;
    self->lastTimeC.address = 0;
    self->field_54 = 0;
    self->field_50 = 0;
    self->thetaLinear10 = -1.0f;
    self->field_78 = u8(fps);
    self->rhoLinear14 = 0.8f;
    self->thetaEntities58 = 0.8f;
    return self;
}

// 7A0AC0
void* function_7A0AC0(Object_32* self, u32* key) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    if (child_42->field_15 == 0) {
        const u32 key2 = *key;
        do {
            if (child_42->field_C >= key2) {
                auto* child_0 = child_42->field_0.get();
                child_4 = child_42;
                child_42 = child_0;
            }
            else {
                child_42 = child_42->field_8.get();
            }
        } while (child_42->field_15 == 0);
    }
    struct { Object_33 part; u8 rest[4]; } local_{};
    Object_33& local = local_.part;
    if (child_4 == self->field_4.get() || *key < child_4->field_C) {
        local.field_0 = *key;
        local.field_4 = 0;
        auto* result = exe::function_79EC60(self, &local.field_8, self, child_4, &local);
        self = result->field_0.get();
        child_4 = result->field_4.get();
    }
    checked::checkIteratorNode(addressOf(self), addressOf(child_4));
    return &child_4->field_10;
}

// 7A0DD0
// to polish: 2 places without a name
u8 MovCam_HasVehicleCameraPose(MovCam* self, EntityPose* entityPose, VehicleCameraArray* vehicleCameraArray) {
    struct { Object_18 part; u8 rest[3]; } local2_{};
    Object_18& local2 = local2_.part;
    at<s32>(&local2, 0) = addressOf(vehicleCameraArray);
    Object_15 local{};
    exe::MovCam_GetVehicleCameraPose(self, &local, entityPose, at<s32>(&local2, 0), &local2);
    return local2.field_0;
}

// 7A2A80
void GameCameraModifier_ReadBits(GameCameraModifier* self, s32 arg1) {
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadNumericFloat(bitCursor, &self->thetaEntities58, 0, 0, 1.0f, 8);
    exe::BitCursor_ReadNumericFloat(bitCursor, &self->rhoLinear14, 0, 0, 1.0f, 8);
    Object_36 local{};
    local.field_4 = 0.0f;
    local.field_8 = 0.0f;
    exe::BitCursor_ReadUnsignedDword(bitCursor, &local, 8);
    for (u32 i = 0u; i < local.field_0; ++i) {
        exe::BitCursor_ReadNumericFloat(bitCursor, &local.field_4, 0, 1, 256.0f, 18);
        exe::BitCursor_ReadNumericFloat(bitCursor, &local.field_8, 0, 1, 1e+02f, 18);
        exe::ModifierCurve_PushBack(&self->field_18, &local.field_4);
    }
    exe::BitCursor_ReadUnsignedDword(bitCursor, &local, 8);
    auto* modifierCurve = &self->field_28;
    for (u32 j = 0u; j < local.field_0; ++j) {
        exe::BitCursor_ReadNumericFloat(bitCursor, &local.field_4, 0, 1, 256.0f, 18);
        exe::BitCursor_ReadNumericFloat(bitCursor, &local.field_8, 0, 1, 1e+02f, 18);
        exe::ModifierCurve_PushBack(modifierCurve, &local.field_4);
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::camera_and_input::GoAroundModifier_Destruct), "auto_camera_and_input", "GoAroundModifier_Destruct", GAME_MEMBER(GoAroundModifier_Destruct)},
    {EXE_ROW(fn::camera_and_input::GameCameraModifier_Destruct), "auto_camera_and_input", "GameCameraModifier_Destruct", GAME_MEMBER(GameCameraModifier_Destruct)},
    {EXE_ROW(fn::camera_and_input::function_79DDD0), "auto_camera_and_input", "function_79DDD0", GAME_STDCALL(function_79DDD0)},
    {EXE_ROW(fn::camera_and_input::VehicleCameraArray_IndexOfName), "auto_camera_and_input", "VehicleCameraArray_IndexOfName", GAME_REGISTERS(VehicleCameraArray_IndexOfName)},
    {EXE_ROW(fn::other::BSP_MovCam_AddInterpolator), "auto_camera_and_input", "MovCam_AddInterpolator", GAME_MEMBER(MovCam_AddInterpolator)},
    {EXE_ROW(fn::camera::BSP_MovCam_GetVehicleCameraPose), "auto_camera_and_input", "MovCam_GetVehicleCameraPose", GAME_MEMBER(MovCam_GetVehicleCameraPose)},
    {EXE_ROW(fn::camera::BSP_MovCam_EditVehicleCameraWindow), "auto_camera_and_input", "MovCam_EditVehicleCameraWindow", GAME_MEMBER(MovCam_EditVehicleCameraWindow)},
    {EXE_ROW(fn::camera_and_input::OrbitInputModifier_Step), "auto_camera_and_input", "OrbitInputModifier_Step", GAME_MEMBER(OrbitInputModifier_Step)},
    {EXE_ROW(fn::camera::BSP_GameCameraModifier_Construct), "auto_camera_and_input", "GameCameraModifier_Construct", GAME_MEMBER(GameCameraModifier_Construct)},
    {EXE_ROW(fn::camera_and_input::fn_7A0AC0), "auto_camera_and_input", "function_7A0AC0", GAME_MEMBER(function_7A0AC0)},
    {EXE_ROW(fn::camera::BSP_MovCam_HasVehicleCameraPose), "auto_camera_and_input", "MovCam_HasVehicleCameraPose", GAME_MEMBER(MovCam_HasVehicleCameraPose)},
    {EXE_ROW(fn::camera_and_input::GameCameraModifier_ReadBits), "auto_camera_and_input", "GameCameraModifier_ReadBits", GAME_MEMBER(GameCameraModifier_ReadBits)},
};
extern "C" const x32::Fn k3a_007A06D0 = GAME_MEMBER(GameCameraModifier_Construct); extern "C" void k3_007A06D0(x32::Cpu& c) { k3a_007A06D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0079F6D0 = GAME_MEMBER(MovCam_AddInterpolator); extern "C" void k3_0079F6D0(x32::Cpu& c) { k3a_0079F6D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0079F710 = GAME_MEMBER(MovCam_GetVehicleCameraPose); extern "C" void k3_0079F710(x32::Cpu& c) { k3a_0079F710(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007A0AC0 = GAME_MEMBER(function_7A0AC0); extern "C" void k3_007A0AC0(x32::Cpu& c) { k3a_007A0AC0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
