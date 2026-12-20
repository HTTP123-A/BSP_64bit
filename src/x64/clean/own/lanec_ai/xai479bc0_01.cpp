// xai479bc0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xai479bc0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xai479bc0 {
namespace {
// 479BC0
s32 function_479BC0(Object_43* self) {
    return self->field_28;
}

// 6BEFF0
Vec3* AirOpsHolder_TakeoffLocalPoint(AirOpsHolder* self, Vec3* to, Vector3f* vector3f) {
    Object_6 local{};
    exe::Vector3f_TransformAffinePoint(vector3f, &local, &self->field_48);
    local.field_14 = self->field_B4 * 0.5f;
    to->x = 0.0f - local.field_0;
    to->y = 0.0f - local.field_4;
    to->z = local.field_14 - local.field_8;
    return to;
}

// 6E7DE0
void Bullet_Destruct(Bullet* self) {
    auto* unitTickElement = !self ? nullptr : &self->field_244;
    exe::UnitTickElement_Destruct(unitTickElement);
    auto* projectileShot = !self ? nullptr : &self->field_170;
    exe::ProjectileShot_Destruct(projectileShot);
    exe::Entity_DestructBase(self);
}

// 724840
void STL_FillWords(u16* to, u16* to2, u16* to3) {
    for (; to != to2; ++to) *to = *to3;
}

// 724860
s32 STL_MoveWordsBackward(s32 arg1, s32 arg2, s32 arg3) {
    const s32 value = arg2 - arg1 >> 1;
    const s32 value2 = value * 2;
    const s32 value3 = arg3 - value2;
    if (value > 0) exe::memmove_s(value3, value2, arg1, value2);
    return value3;
}

// 725230
s32 STL_MoveWords(s32 arg1, s32 arg2, s32 arg3) {
    const s32 value = arg2 - arg1 >> 1;
    const s32 value2 = value * 2;
    const s32 value3 = value2 + arg3;
    if (value != 0) exe::memmove_s(arg3, value2, arg1, value2);
    return value3;
}

// 7259B0
void* STL_FillNWords(Object_11* object, s32 arg2, u16* to) {
    auto* object2 = object;
    for (s32 i = arg2; i != 0; --i) {
        part<u16>(object2->items_0, 0) = *to;
        object2 = advance(object2, 2);
    }
    return as<void>(advance(object, arg2 * 2));
}

// 725D30
void STL_CheckedWordVector_InsertFill(Object_12* self, u32, s32 arg2, u32 arg3, Object_13* object) {
    Ref<Object_13> local{};
    local.address = addressOf(object);
    local.address = local->field_0;
    const s32 value_4 = self->field_4;
    const u32 value = value_4 != 0 ? u32(self->field_C - value_4 >> 1) : 0u;
    if (arg3 == 0u) return;
    const s32 value2 = value_4 != 0 ? self->field_8 - value_4 >> 1 : 0;
    if (u32(s32(maxItems(2)) - value2) < arg3) exe::function_589620();
    const s32 value3 = value_4 != 0 ? self->field_8 - value_4 >> 1 : 0;
    if (value >= u32(value3 + s32(arg3))) {
        const s32 value_8 = self->field_8;
        const s32 value4 = arg3 * 2;
        if (u32(value_8 - arg2 >> 1) >= arg3) {
            const s32 value5 = value_8 - value4;
            self->field_8 = exe::STL_MoveWords(value5, value_8, value_8);
            exe::STL_MoveWordsBackward(arg2, value5, value_8);
            exe::STL_FillWords(arg2, value4 + arg2, &local);
            return;
        }
        exe::STL_MoveWords(arg2, value_8, value4 + arg2);
        const s32 value_82 = self->field_8;
        exe::STL_FillNWords(value_82, s32(arg3) - (value_82 - arg2 >> 1), &local);
        self->field_8 += value4;
        exe::STL_FillWords(arg2, self->field_8 - value4, &local);
        return;
    }
    const s32 value6 = value >> 1;
    auto* bad_alloc_std = u32(s32(maxItems(2)) - value6) >= value ? pointer<Bad_alloc_std>(s32(value) + value6) : nullptr;
    const s32 value7 = value_4 != 0 ? self->field_8 - value_4 >> 1 : 0;
    if (addressOf(bad_alloc_std) < u32(value7 + s32(arg3))) {
        const s32 value8 = value_4 != 0 ? self->field_8 - value_4 >> 1 : 0;
        bad_alloc_std = pointer<Bad_alloc_std>(value8 + s32(arg3));
    }
    const s32 result = exe::function_5804B0(bad_alloc_std);
    const s32 value_42 = self->field_4;
    const s32 value9 = arg2 - value_42 >> 1;
    const s32 value10 = value9 * 2;
    const s32 value11 = value10 + result;
    if (value9 != 0) exe::memmove_s(result, value10, value_42, value10);
    const s32 fillNWords = exe::STL_FillNWords(value11, arg3, &local);
    const s32 value12 = self->field_8 - arg2 >> 1;
    if (value12 != 0) {
        const s32 value13 = value12 * 2;
        exe::memmove_s(fillNWords, value13, arg2, value13);
    }
    const s32 value_43 = self->field_4;
    const s32 value14 = value_43 != 0 ? self->field_8 - value_43 >> 1 : 0;
    const s32 value15 = s32(arg3) + value14;
    if (value_43 != 0) exe::free(value_43);
    self->field_4 = result;
    self->field_C = result + s32(addressOf(bad_alloc_std)) * 2;
    self->field_8 = result + value15 * 2;
}

// 7290D0
SessionMessage* SessionMessage_S_T_GUN_FIRE_Construct(SessionMessage* self, Object_26* object, s32 arg2, s32 arg3, float x4, float x5, s32 arg6, float x7) {
    exe::SessionMessage_ConstructBase(self, 176);
    self->name = 0;
    self->field_1A = 0;
    self->direction = 0;
    self->field_4 = 1;
    self->vtable = kTable_SessionMessage;
    self->entries.field_0 = object->field_488;
    const float x_48C = object->field_48C;
    self->field_28 = arg2;
    self->field_24.field_0 = x_48C;
    self->field_30 = x4;
    self->field_34 = x5;
    self->position = u8(arg3);
    self->field_38 = object->field_3B4->field_4;
    self->field_3A = u8(arg6);
    self->field_3C = x7;
    exe::Math_WrapAngleInPlace_Provisional(&self->entries);
    exe::Math_WrapAngleInPlace_Provisional(&self->field_24);
    return self;
}

// 81DE10
// to polish: long
u8 ship_in_shipyard_hangar(EntityPose* self) {
    const s32 value_1130 = self->field_1130;
    struct { Object_34 part; u8 rest[60]; } local_{};
    Object_34& local = local_.part;
    local.entityPose_28.address = addressOf(self);
    if (value_1130 > 0) return 1;
    auto* child_364 = g_E188A8->field_19CC->field_364.get();
    s32 value{};
    if (!child_364) {
        value = 0;
        return u8(value);
    }
    local.field_18 = 0.0f;
    local.field_14.field_0 = 0.0f;
    EntityPose* entityPose_3C{};
    float x_24{};
    Matrix* multiply4x4{};
    Object_37* child_42{};
    s32 value_10C{};
    Object_7* child_538{};
    Matrix* multiply4x42{};
    float x_14{};
    Ref<Object_37>* child_4{};
    Matrix* matrix{};
    float x_8{};
    Object_7* transformAffinePoint{};
    EntityPose* entityPose_3C2{};
    float x{};
    EntityPose* entityPose_3C3{};
    bool leave{};
    EntityPose* entityPose_3C4{};
    float x_0{};
    float x_20{};
    do {
        auto* shipyard_8 = child_364->shipyard_8.get();
        if (self->worldValid == 0) exe::EntityPose_RefreshWorld(self, child_364);
        const s32 worldValid = self->worldValid;
        auto* child_5382 = self->field_538.get();
        local.field_1C = child_5382->field_A0 * 0.5f;
        if (worldValid == 0) exe::EntityPose_RefreshWorld(self, child_5382);
        auto* matrix2 = &self->world;
        exe::Vector3f_TransformAffinePoint(&local.field_14, &local.field_38, matrix2);
        const s32 worldValid2 = self->worldValid;
        auto* child_5383 = self->field_538.get();
        const float x2 = -child_5383->field_A0;
        local.field_50.field_0 = local.field_38.field_0;
        local.field_54 = local.field_38.field_4;
        local.field_1C = x2 * 0.5f;
        local.field_58 = local.field_38.field_8;
        if (worldValid2 == 0) exe::EntityPose_RefreshWorld(self, child_5383);
        exe::Vector3f_TransformAffinePoint(&local.field_14, advance(&local.field_38, 12), matrix2);
        local.field_2C.field_0 = at<float>(&local.field_38, 12);
        local.field_30 = at<float>(&local.field_38, 16);
        local.field_34 = local.field_38.field_14;
        local.field_4.address = 0;
        local.field_8 = 0;
        local.field_C = 0;
        exe::Shipyard_CollectLiveHangarObjects(shipyard_8, &local);
        child_4 = local.field_4.get();
        u32 value2 = 0u;
        leave = false;
        for (;;) {
            if (!child_4 || value2 >= u32(local.field_8 - s32(addressOf(child_4)) >> 2)) {
                if (child_4) exe::free(child_4);
                child_364 = child_364->field_4.get();
                local.field_4.address = 0;
                local.field_8 = 0;
                local.field_C = 0;
                if (child_364) break;
                value = 0;
                return u8(value);
            }
            child_42 = child_4[s32(value2)].get();
            value_10C = child_42->field_10C;
            child_538 = child_42->field_538.get();
            local.field_20 = child_538->field_A0 * 0.6f;
            local.field_24 = child_538->field_A4 * 0.75f;
            if (value_10C == 0) {
                if (child_42->field_C8 == 0) {
                    entityPose_3C2 = child_42->entityPose_3C.get();
                    if (entityPose_3C2) exe::EntityPose_RefreshWorld(entityPose_3C2, child_538);
                    entityPose_3C3 = child_42->entityPose_3C.get();
                    if (!entityPose_3C3) {
                        multiply4x4 = &child_42->field_74;
                    }
                    else {
                        multiply4x4 = exe::Matrix_Multiply4x4(&child_42->field_74, &local.field_74, &entityPose_3C3->world);
                    }
                    child_42->field_CC = multiply4x4->row;
                    child_42->field_D0 = multiply4x4->field_4;
                    child_42->field_D4 = multiply4x4->field_8;
                    child_42->field_D8 = multiply4x4->w0;
                    child_42->field_DC = multiply4x4->up;
                    child_42->field_E0 = multiply4x4->field_14;
                    child_42->field_E4 = multiply4x4->field_18;
                    child_42->field_E8 = multiply4x4->w1;
                    child_42->field_EC = multiply4x4->forward;
                    child_42->field_F0 = multiply4x4->field_24;
                    child_42->field_F4 = multiply4x4->field_28;
                    child_42->field_F8 = multiply4x4->w2;
                    child_42->field_FC = multiply4x4->place;
                    child_42->field_100 = multiply4x4->field_34;
                    child_42->field_104 = multiply4x4->field_38;
                    child_42->field_108 = multiply4x4->one;
                    child_42->field_C8 = 1;
                    child_42->field_10C = 0;
                }
                child_42->field_10C = 1;
                exe::Matrix_BuildOrthogonalScaledAffineInverse(&child_42->field_110, &child_42->field_CC);
                child_4 = local.field_4.get();
            }
            matrix = &child_42->field_110;
            transformAffinePoint = exe::Vector3f_TransformAffinePoint(&local.field_50, advance(&local.field_5C, 12), matrix);
            if (child_42->field_10C == 0) {
                if (child_42->field_C8 == 0) {
                    entityPose_3C4 = child_42->entityPose_3C.get();
                    if (entityPose_3C4) exe::EntityPose_RefreshWorld(entityPose_3C4, transformAffinePoint);
                    entityPose_3C = child_42->entityPose_3C.get();
                    if (!entityPose_3C) {
                        multiply4x42 = &child_42->field_74;
                    }
                    else {
                        multiply4x42 = exe::Matrix_Multiply4x4(&child_42->field_74, &local.field_B4, &entityPose_3C->world);
                    }
                    child_42->field_CC = multiply4x42->row;
                    child_42->field_D0 = multiply4x42->field_4;
                    child_42->field_D4 = multiply4x42->field_8;
                    child_42->field_D8 = multiply4x42->w0;
                    child_42->field_DC = multiply4x42->up;
                    child_42->field_E0 = multiply4x42->field_14;
                    child_42->field_E4 = multiply4x42->field_18;
                    child_42->field_E8 = multiply4x42->w1;
                    child_42->field_EC = multiply4x42->forward;
                    child_42->field_F0 = multiply4x42->field_24;
                    child_42->field_F4 = multiply4x42->field_28;
                    child_42->field_F8 = multiply4x42->w2;
                    child_42->field_FC = multiply4x42->place;
                    child_42->field_100 = multiply4x42->field_34;
                    child_42->field_104 = multiply4x42->field_38;
                    child_42->field_108 = multiply4x42->one;
                    child_42->field_C8 = 1;
                    child_42->field_10C = 0;
                }
                child_42->field_10C = 1;
                exe::Matrix_BuildOrthogonalScaledAffineInverse(matrix, &child_42->field_CC);
                child_4 = local.field_4.get();
            }
            exe::Vector3f_TransformAffinePoint(&local.field_2C, &local.field_5C, matrix);
            x = at<float>(&local.field_5C, 12);
            if (x > 0.0f) {
                local.field_10 = x;
            }
            else {
                local.field_10 = -0.0f - x;
            }
            x_20 = local.field_20;
            x_24 = local.field_24;
            if (x_20 > local.field_10) {
                x_14 = local.field_5C.field_14;
                if (!(x_14 > 0.0f)) x_14 = -0.0f - x_14;
                if (x_24 > x_14) {
                    leave = true;
                    break;
                }
            }
            x_0 = local.field_5C.field_0;
            if (!(x_0 > 0.0f)) x_0 = -0.0f - x_0;
            if (x_20 > x_0) {
                x_8 = local.field_5C.field_8;
                if (!(x_8 > 0.0f)) x_8 = -0.0f - x_8;
                if (x_24 > x_8) {
                    leave = true;
                    break;
                }
            }
            ++value2;
            self = local.entityPose_28.get();
        }
    } while (!leave);
    if (child_4) exe::free(child_4);
    value = 1;
    return u8(value);
}

// 829880
// to polish: 10 places without a name
void STL_Fill24(Object_15* object, Object_15* object2, Object_16* object3) {
    auto* object4 = as<Object_17>(advance(object, 32));
    while (object != object2) {
        object += 9;
        at<float>(object, -36) = object3->field_0;
        object4 += 9;
        at<float>(object4, -64) = object3->field_4;
        at<float>(object4, -60) = object3->field_8;
        at<float>(object4, -56) = object3->field_C;
        at<float>(object4, -52) = object3->field_10;
        at<float>(object4, -48) = object3->field_14;
        at<float>(object4, -44) = object3->field_18;
        at<float>(object4, -40) = object3->field_1C;
        at<float>(object4, -36) = object3->field_20;
    }
}

// 829C30
// to polish: 15 places without a name
Object_18* STL_UninitializedCopy24(float* self, float* to, Object_18* object, u32, u32, u32) {
    auto* object2 = as<Object_19>(advance(object, 32));
    auto* object3 = as<Object_20>(self + 8);
    for (; self != to; self += 9) {
        if (object) {
            object->field_0 = *self;
            at<float>(object2, -28) = at<float>(object3, -28);
            at<float>(object2, -24) = at<float>(object3, -24);
            at<float>(object2, -20) = at<float>(object3, -20);
            at<float>(object2, -16) = at<float>(object3, -16);
            at<float>(object2, -12) = at<float>(object3, -12);
            at<float>(object2, -8) = at<float>(object3, -8);
            at<float>(object2, -4) = at<float>(object3, -4);
            object2->field_0 = object3->field_0;
        }
        object = advance(object, 36);
        object2 = advance(object2, 36);
        object3 = advance(object3, 36);
    }
    return object;
}

// 82BD00
void STL_Vector_InsertN(Object_21* self, u32, s32 arg2, u32 arg3, Object_22* object) {
    Object_23 local{};
    local.field_0 = object->field_0;
    local.field_4 = object->field_4;
    local.field_8 = object->field_8;
    local.field_C = object->field_C;
    local.field_10 = object->field_10;
    local.field_14 = object->field_14;
    const s32 value_4 = self->field_4;
    local.field_18 = object->field_18;
    local.field_1C = object->field_1C;
    local.field_20 = object->field_20;
    u32 value{};
    if (value_4 == 0) {
        value = 0u;
    }
    else {
        const u32 value2 = (self->field_C - value_4) / 36;
        value = value2;
    }
    if (arg3 == 0u) return;
    s32 value3{};
    if (value_4 == 0) {
        value3 = 0;
    }
    else {
        const s32 value4 = (self->field_8 - value_4) / 36;
        value3 = value4;
    }
    if (u32(s32(maxItems(36)) - value3) < arg3) exe::function_82B7B0();
    s32 value5{};
    if (value_4 == 0) {
        value5 = 0;
    }
    else {
        const s32 value6 = (self->field_8 - value_4) / 36;
        value5 = value6;
    }
    if (value >= u32(value5 + s32(arg3))) {
        const s32 value_8 = self->field_8;
        const u32 value7 = (value_8 - arg2) / 36;
        if (value7 >= arg3) {
            const s32 value8 = arg3 * 36;
            const s32 value9 = value_8 - value8;
            self->field_8 = exe::function_82B320(self, value9, value_8, value_8);
            exe::function_82AAF0(arg2, value9, value_8);
            exe::STL_Fill24(arg2, value8 + arg2, &local);
            return;
        }
        const s32 value10 = arg3 * 36;
        exe::function_82B320(self, arg2, value_8, value10 + arg2);
        const s32 value_82 = self->field_8;
        const s32 value11 = (value_82 - arg2) / 36;
        exe::function_82AED0(self, value_82, s32(arg3) - value11, &local);
        self->field_8 += value10;
        exe::STL_Fill24(arg2, self->field_8 - value10, &local);
        return;
    }
    const s32 value12 = value >> 1;
    auto* bad_alloc_std = u32(s32(maxItems(36)) - value12) >= value ? pointer<Bad_alloc_std>(s32(value) + value12) : nullptr;
    s32 value13{};
    if (value_4 == 0) {
        value13 = 0;
    }
    else {
        const s32 value14 = (self->field_8 - value_4) / 36;
        value13 = value14;
    }
    if (addressOf(bad_alloc_std) < u32(value13 + s32(arg3))) {
        bad_alloc_std = pointer<Bad_alloc_std>(exe::function_827FF0(self) + s32(arg3));
    }
    const s32 result = exe::function_8286F0(bad_alloc_std);
    const u32 value15 = arg3 & 0xFFFFFF00u;
    const s32 result2 = exe::function_82AED0(self, exe::STL_UninitializedCopy24(self->field_4, arg2, result, self, result, value15), arg3, &local);
    exe::STL_UninitializedCopy24(arg2, self->field_8, result2, self, result, value15 & 0xFFFFFF00u);
    const s32 value_42 = self->field_4;
    s32 value16{};
    if (value_42 == 0) {
        value16 = 0;
    }
    else {
        const s32 value17 = (self->field_8 - value_42) / 36;
        value16 = value17;
    }
    const s32 value18 = s32(arg3) + value16;
    if (value_42 != 0) exe::free(value_42);
    self->field_C = result + s32(addressOf(bad_alloc_std)) * 36;
    self->field_8 = result + value18 * 36;
    self->field_4 = result;
}

// 87B750
void* STL_DamageableCrewTree_Subscript(Object_39* self, s32* key) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    if (child_42->field_55 == 0) {
        const s32 key2 = *key;
        do {
            if (child_42->field_C >= key2) {
                auto* child_0 = child_42->field_0.get();
                child_4 = child_42;
                child_42 = child_0;
            }
            else {
                child_42 = child_42->field_8.get();
            }
        } while (child_42->field_55 == 0);
    }
    u32 local[2]{};
    struct { Object_40 part; u8 rest[64]; } local2_{};
    Object_40& local2 = local2_.part;
    if (child_4 == self->field_4.get() || *key < child_4->field_C) {
        local2.field_0 = *key;
        std::memcpy(&local2.field_4, &local2.field_48, 68u);
        auto* insertHint = exe::STL_DamageableCrewTree_InsertHint(self, local, self, child_4, &local2);
        self = insertHint->field_0.get();
        child_4 = insertHint->field_4.get();
    }
    checked::checkIteratorNode(addressOf(self), addressOf(child_4));
    return &child_4->field_10;
}

// 8E9960
// to polish: 2 places without a name
String* STL_PowerupRandomNameMapValue_CopyConstruct(String* self, String* string) {
    self->length = 0;
    self->characters.address = 0;
    self->assign(*string);
    exe::STL_CheckedNativeStringVector_CopyConstruct(advance(self, 8), advance(string, 8));
    return self;
}

// 9316F0
void function_9316F0(Object_10* self, Object_10* object, u32, u32) {
    for (; self != object; ++self) {
        const s32 value_4 = self->field_4;
        if (value_4 != 0) exe::free(value_4);
        self->field_4 = 0;
        self->field_8 = 0;
        self->field_C = 0;
    }
}

// 9CC5B0
void BotTaskStrafe_SetState(BotTaskStrafe* self, Object_55* object) {
    auto* child_310 = self->field_310.get();
    if (object != child_310) {
        if (child_310) callVirtual(child_310, 2);
        self->field_310.address = addressOf(object);
        callVirtual(object, 1);
    }
}

// 9F5830
Object_50* function_9F5830(Object_49* self, Object_49* object, Object_50* object2, u32, u32, u32) {
    for (; self != object; ++self) {
        if (object2) {
            object2->field_0 = self->field_0;
            object2->field_4 = self->field_4;
        }
        object2 = advance(object2, 8);
    }
    return object2;
}

// 9F5940
void function_9F5940(Object_1* self, s32 i, Object_2* object, u32, u32, u32) {
    for (; i != 0; --i) {
        if (self) {
            self->field_0 = object->field_0;
            self->field_4 = object->field_4;
        }
        self = advance(self, 8);
    }
}

// 9F5B00
// to polish: 4 places without a name
void function_9F5B00(Object_51* object, Object_51* object2, s32 arg3) {
    if (object != object2) {
        Object_52* object3 = pointer<Object_52>(arg3 - s32(addressOf(object2)));
        for (;;) {
            auto* object4 = advance(object2, -8);
            at<s32>(object3, s32(addressOf(object4))) = at<s32>(object2, -8);
            at<s32>(object3, s32(addressOf(object4)) + 4) = object4->field_4;
            if (object4 == object) break;
            object2 = object4;
        }
    }
}

// 9F7A60
void function_9F7A60(Object_56* self, s32 i, s32* to, u32, u32, u32) {
    for (; i != 0; --i) {
        if (self) self->field_0 = *to;
        self = advance(self, 4);
    }
}

// B41DD0
MaterialSamplerRows* MaterialSamplerRows_Copy(MaterialSamplerRows* self, Object_45* object) {
    if (self->field_8 < 0) exe::MaterialSamplerStates_Reserve(self, 0);
    while (self->field_4 > 0) --self->field_4;
    self->field_4 = 0;
    exe::MaterialSamplerStates_Reserve(self, object->field_4);
    const s32 value = 0;
    for (s32 i = 0; i < object->field_4; ++i) {
        const s32 value_8 = self->field_8;
        Object_46* object2 = pointer<Object_46>(object->field_0 + i * 12);
        if (self->field_4 == value_8) {
            s32 value2 = value_8 * 2;
            if (value2 <= 1) value2 = 1;
            exe::MaterialSamplerStates_Reserve(self, value2);
        }
        Object_47* object3 = pointer<Object_47>(self->field_0 + self->field_4 * 12);
        if (object3) {
            object3->field_0 = object2->field_0;
            object3->field_4 = object2->field_4;
            object3->field_8 = object2->field_8;
        }
        ++self->field_4;
    }
    return self;
}

// B9A4B0
s32 TaggedLeaf_ReadDword0014(TaggedLeaf* self) {
    return self->field_14;
}

// BAC5E0
void TracerParameterCurve_ResizeRecords(TracerParameterCurve* self, s32 arg1) {
    if (arg1 > self->slope) exe::TracerParameterCurve_ReserveRecords(self, arg1);
    const s32 value = self->value;
    if (value < arg1) {
        s32 value2 = value * 12;
        s32 value3 = arg1 - value;
        for (;;) {
            Object_9* object = pointer<Object_9>(self->vtable + value2);
            if (object) {
                object->field_0 = 0;
                object->field_4 = 0;
                object->field_8 = 0;
            }
            value2 += 12;
            const s32 value4 = value3 - 1;
            if (value3 == 1) break;
            value3 = value4;
        }
    }
    while (arg1 < self->value) --self->value;
    self->value = arg1;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::fn_479BC0), "lanec_ai", "function_479BC0", GAME_MEMBER(function_479BC0)},
    {EXE_ROW(fn::airOpsHolder::takeoffLocalPoint), "lanec_ai", "AirOpsHolder_TakeoffLocalPoint", GAME_MEMBER(AirOpsHolder_TakeoffLocalPoint)},
    {EXE_ROW(fn::weapons::BSP_Bullet_Destruct), "lanec_ai", "Bullet_Destruct", GAME_MEMBER(Bullet_Destruct)},
    {EXE_ROW(fn::other::STL_FillWords_00724840), "lanec_ai", "STL_FillWords", GAME_CDECL(STL_FillWords)},
    {EXE_ROW(fn::other::STL_MoveWordsBackward_00724860), "lanec_ai", "STL_MoveWordsBackward", GAME_CDECL(STL_MoveWordsBackward)},
    {EXE_ROW(fn::other::STL_MoveWords_00725230), "lanec_ai", "STL_MoveWords", GAME_STDCALL(STL_MoveWords)},
    {EXE_ROW(fn::other::STL_FillNWords_007259b0), "lanec_ai", "STL_FillNWords", GAME_STDCALL(STL_FillNWords)},
    {EXE_ROW(fn::ai::STL_CheckedWordVector_InsertFill), "lanec_ai", "STL_CheckedWordVector_InsertFill", GAME_MEMBER(STL_CheckedWordVector_InsertFill)},
    {EXE_ROW(fn::message::shotMessage), "lanec_ai", "SessionMessage_S_T_GUN_FIRE_Construct", GAME_MEMBER(SessionMessage_S_T_GUN_FIRE_Construct)},
    {EXE_ROW(fn::ai::ship_in_shipyard_hangar), "lanec_ai", "ship_in_shipyard_hangar", GAME_MEMBER(ship_in_shipyard_hangar)},
    {EXE_ROW(fn::other::STL_Fill24_00829880), "lanec_ai", "STL_Fill24", GAME_CDECL(STL_Fill24)},
    {EXE_ROW(fn::app::STL_UninitializedCopy24_00829C30), "lanec_ai", "STL_UninitializedCopy24", GAME_REGISTERS(STL_UninitializedCopy24)},
    {EXE_ROW(fn::ai::STL_Vector_InsertN), "lanec_ai", "STL_Vector_InsertN", GAME_MEMBER(STL_Vector_InsertN)},
    {EXE_ROW(fn::script::STL_DamageableCrewTree_Subscript_0087B750), "lanec_ai", "STL_DamageableCrewTree_Subscript", GAME_MEMBER(STL_DamageableCrewTree_Subscript)},
    {EXE_ROW(fn::ai::STL_PowerupRandomNameMapValue_CopyConstruct), "lanec_ai", "STL_PowerupRandomNameMapValue_CopyConstruct", GAME_MEMBER(STL_PowerupRandomNameMapValue_CopyConstruct)},
    {EXE_ROW(fn::ships::fn_9316F0), "lanec_ai", "function_9316F0", GAME_REGISTERS(function_9316F0)},
    {EXE_ROW(fn::ai::BotTaskStrafe_SetState), "lanec_ai", "BotTaskStrafe_SetState", GAME_MEMBER(BotTaskStrafe_SetState)},
    {EXE_ROW(fn::ai::function_9F5830), "lanec_ai", "function_9F5830", GAME_REGISTERS(function_9F5830)},
    {EXE_ROW(fn::ai::function_9F5940), "lanec_ai", "function_9F5940", GAME_REGISTERS(function_9F5940)},
    {EXE_ROW(fn::ai::function_9F5B00), "lanec_ai", "function_9F5B00", GAME_CDECL(function_9F5B00)},
    {EXE_ROW(fn::ai::function_9F7A60), "lanec_ai", "function_9F7A60", GAME_REGISTERS(function_9F7A60)},
    {EXE_ROW(fn::render::BSP_MaterialSamplerRows_Copy), "lanec_ai", "MaterialSamplerRows_Copy", GAME_MEMBER(MaterialSamplerRows_Copy)},
    {EXE_ROW(fn::other::BSP_TaggedLeaf_ReadDword0014_00b9a4b0), "lanec_ai", "TaggedLeaf_ReadDword0014", GAME_MEMBER(TaggedLeaf_ReadDword0014)},
    {EXE_ROW(fn::effects::BSP_TracerParameterCurve_ResizeRecords), "lanec_ai", "TracerParameterCurve_ResizeRecords", GAME_MEMBER(TracerParameterCurve_ResizeRecords)},
};
extern "C" const x32::Fn k3a_00479BC0 = GAME_MEMBER(function_479BC0); extern "C" void k3_00479BC0(x32::Cpu& c) { k3a_00479BC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00724840 = GAME_CDECL(STL_FillWords); extern "C" void k3_00724840(x32::Cpu& c) { k3a_00724840(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00724860 = GAME_CDECL(STL_MoveWordsBackward); extern "C" void k3_00724860(x32::Cpu& c) { k3a_00724860(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00725230 = GAME_STDCALL(STL_MoveWords); extern "C" void k3_00725230(x32::Cpu& c) { k3a_00725230(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007259B0 = GAME_STDCALL(STL_FillNWords); extern "C" void k3_007259B0(x32::Cpu& c) { k3a_007259B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00829880 = GAME_CDECL(STL_Fill24); extern "C" void k3_00829880(x32::Cpu& c) { k3a_00829880(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00829C30 = GAME_REGISTERS(STL_UninitializedCopy24); extern "C" void k3_00829C30(x32::Cpu& c) { k3a_00829C30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0087B750 = GAME_MEMBER(STL_DamageableCrewTree_Subscript); extern "C" void k3_0087B750(x32::Cpu& c) { k3a_0087B750(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009316F0 = GAME_REGISTERS(function_9316F0); extern "C" void k3_009316F0(x32::Cpu& c) { k3a_009316F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B41DD0 = GAME_MEMBER(MaterialSamplerRows_Copy); extern "C" void k3_00B41DD0(x32::Cpu& c) { k3a_00B41DD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B9A4B0 = GAME_MEMBER(TaggedLeaf_ReadDword0014); extern "C" void k3_00B9A4B0(x32::Cpu& c) { k3a_00B9A4B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BAC5E0 = GAME_MEMBER(TracerParameterCurve_ResizeRecords); extern "C" void k3_00BAC5E0(x32::Cpu& c) { k3a_00BAC5E0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
