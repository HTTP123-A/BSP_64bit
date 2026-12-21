// xscene488630_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/camera_input/lens.h"
#include "xscene488630_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscene488630 {
namespace {
// 488630
Object_2* STL_Tree_Find(Object_1* self, Object_2* object, u32* to) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    if (child_42->field_15 == 0) {
        const u32 to2 = *to;
        do {
            if (child_42->field_C >= to2) {
                auto* child_0 = child_42->field_0.get();
                child_4 = child_42;
                child_42 = child_0;
            }
            else {
                child_42 = child_42->field_8.get();
            }
        } while (child_42->field_15 == 0);
    }
    auto* child_43 = self->field_4.get();
    Object_3 local{};
    local.field_4.address = addressOf(child_4);
    local.field_0.address = addressOf(self);
    Object_3 local2{};
    Object_3* object2{};
    if (child_4 != child_43 && *to >= child_4->field_C) {
        object2 = &local;
    }
    else {
        local2.field_0.address = addressOf(self);
        local2.field_4.address = addressOf(child_43);
        object2 = &local2;
    }
    auto* child_44 = object2->field_4.get();
    object->field_0.address = object2->field_0.address;
    object->field_4.address = addressOf(child_44);
    return object;
}

// 48BF80
Object_12* LandingTroop_OnMemberEntityReleased(Unknown* self, Object_11* object) {
    if (object) {
        self->field_18 = g_F876A4;
        callVirtual(object, 69, {0});
    }
    auto* object2 = &self->field_B8;
    s32 value = 3;
    Object_12* child_0{};
    Object_12* child_02{};
    for (;;) {
        child_02 = object2->field_0.get();
        auto* child_03 = child_02->field_0.get();
        bool leave = false;
        for (;;) {
            child_0 = object2->field_0.get();
            if (addressOf(object2) - 4u != addressOf(object2) - 4u) call(::game::exe::fn::crt::invalidParameter, 0);
            if (child_03 == child_0) {
                leave = true;
                break;
            }
            if (child_03 == object2->field_0.get()) call(::game::exe::fn::crt::invalidParameter, 0);
            if (child_03->field_C.get() == object) break;
            if (child_03 == object2->field_0.get()) call(::game::exe::fn::crt::invalidParameter, 0);
            child_03 = child_03->field_0.get();
        }
        s32 value2{};
        if (!leave) {
            if (child_03 == object2->field_0.get()) call(::game::exe::fn::crt::invalidParameter, 0);
            if (child_03->field_8->field_38 != 0) {
                child_02 = (*self->field_D8.get()).get();
                auto* object3 = !child_02 ? nullptr : &child_02->field_1E4;
                if (child_03 == object2->field_0.get()) call(::game::exe::fn::crt::invalidParameter, 0);
                if (child_03->field_18.get() != object3) {
                    if (child_03 == object2->field_0.get()) call(::game::exe::fn::crt::invalidParameter, 0);
                    auto* child_18 = child_03->field_18.get();
                    if (child_18) child_02 = callVirtual<Object_12*>(child_18, 0, {1});
                }
            }
            if (child_03 == object2->field_0.get()) call(::game::exe::fn::crt::invalidParameter, 0);
            if (child_03 == object2->field_0.get()) {
                object2 = advance(object2, 12);
                value2 = value - 1;
                if (value == 1) break;
            }
            else {
                (*child_03->field_4.get()).address = child_03->field_0.address;
                child_03->field_0->field_4.address = child_03->field_4.address;
                child_02 = exe::free(child_03);
                --object2->field_4;
                object2 = advance(object2, 12);
                value2 = value - 1;
                if (value == 1) break;
            }
        }
        else {
            object2 = advance(object2, 12);
            value2 = value - 1;
            if (value == 1) break;
        }
        value = value2;
    }
    return child_02;
}

// 48C6A0
Object_18* LayeredEntity_GetLayerMember(LayeredEntity* self, s32 arg1, s32 arg2) {
    const s32 value = s32(u32(arg1) << 4);
    auto* object = as<Object_16>(advance(&self->items_18C[0], value));
    if (!object->field_4.address || u32(arg2) >= u32(s32(at<u32>(object, 8) - object->field_4.address) >> 2)) call(::game::exe::fn::crt::invalidParameter, 0);
    auto* object2 = (*advance(object->field_4, s32(u32(arg2) << 2))).get();
    if (object2) return object2;
    auto* p = as<Vec3>(advance(self, (u32(arg1) * 3 + 63) * 4));
    const float x = at<float>(self, s32(u32(arg1) * 4 + 364)) * float(arg2);
    Object_17 local{};
    local.field_0 = p->x * x;
    local.field_4 = p->y * x;
    auto* p2 = as<Vec3>(advance(self, (u32(arg1) * 3 + 51) * 4));
    local.field_8 = x * p->z;
    const float x2 = p2->x + local.field_0;
    const float x3 = p2->y + local.field_4;
    auto* p3 = as<Vec3>(advance(self, (u32(arg1) * 3 + 75) * 4));
    const float x4 = p2->z + local.field_8;
    local.field_0 = p3->x + x2;
    local.field_4 = p3->y + x3;
    local.field_8 = p3->z + x4;
    auto* result = exe::function_489C40(g_E188A8, &local);
    const s32 relativeToLocalPlayer = exe::Party_RelativeToLocalPlayer(result->party_4);
    auto* result2 = callVirtual<Object_18*>(advance(&self->items_20[0], s32(u32(relativeToLocalPlayer) << 2))->get(), 2);
    local.field_C = 1.0f;
    local.field_10 = 0.0f;
    local.field_14 = 0.0f;
    local.field_18 = 0.0f;
    local.field_1C = 0.0f;
    local.field_20 = 1.0f;
    local.field_24 = 0.0f;
    local.field_28 = 0.0f;
    local.field_2C = 0.0f;
    local.field_30 = 0.0f;
    local.field_34 = 1.0f;
    local.field_38 = 0.0f;
    local.field_3C = 0.0f;
    local.field_40 = 0.0f;
    local.field_44 = 0.0f;
    local.field_48 = 1.0f;
    callVirtual(result2, 38, {0, g_E188A8->world, &local.field_C});
    callVirtual(result2, 69, {self});
    callVirtual(result2, 40);
    local.field_C = 1.0f;
    local.field_10 = 0.0f;
    local.field_14 = 0.0f;
    local.field_18 = 0.0f;
    local.field_1C = 0.0f;
    local.field_20 = 1.0f;
    local.field_24 = 0.0f;
    local.field_28 = 0.0f;
    local.field_2C = 0.0f;
    local.field_30 = 0.0f;
    local.field_34 = 1.0f;
    local.field_38 = 0.0f;
    local.field_3C = 0.0f;
    local.field_40 = 0.0f;
    local.field_44 = 0.0f;
    local.field_48 = 1.0f;
    exe::Matrix_Copy4x4X87(&result2->field_74, &local.field_C);
    result2->field_A4 = x2;
    result2->field_A8 = x3;
    result2->field_AC = x4;
    if (!object->field_4.address || u32(arg2) >= u32(s32(at<u32>(object, 8) - object->field_4.address) >> 2)) call(::game::exe::fn::crt::invalidParameter, 0);
    (*advance(object->field_4, s32(u32(arg2) << 2))).address = addressOf(result2);
    return result2;
}

// 48D010
void function_48D010(Object_22* self) {
    const s32 value_8 = self->field_8;
    if (at<u32>(self, 4) > u32(value_8)) call(::game::exe::fn::crt::invalidParameter, 0);
    const s32 value_4 = self->field_4;
    if (u32(value_4) > at<u32>(self, 8)) call(::game::exe::fn::crt::invalidParameter, 0);
    u32 local[2]{};
    exe::STL_inst(self, local, self, value_4, self, value_8);
}

// 48D2F0
s32 STL_inst_48D2F0(u32 value, s32 arg1, s32 arg2, s32 arg3) {
    exe::STL_Pod18Range_UninitializedFillN(arg1, arg2, arg3, value, arg3, value & 0xFFFFFF00u);
    return arg1 + arg2 * 24;
}

// 48E400
Object_24* STL_inst_48E400(Object_23* self, Object_24* object, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    if (!arg2 || arg2 != arg4) call(::game::exe::fn::crt::invalidParameter, 0);
    if (arg3 != arg5) self->field_8 = exe::STL_TagDispatch(arg5, self->field_8, arg3);
    object->field_4 = arg3;
    object->field_0 = arg2;
    return object;
}

// 48F390
// to polish: 3 places without a name
Object_25* STL_Tree_ConstructNode(Object_25* self, s32 arg1, s32 arg2, s32 arg3, String* string, s32 arg5) {
    auto* string2 = as<String>(advance(self, 12));
    self->field_0 = arg1;
    self->field_4 = arg2;
    self->field_8 = arg3;
    string2->length = 0;
    string2->characters.address = 0;
    string2->assign(*string);
    at<s32>(string2, 8) = at<s32>(string, 8);
    self->field_18 = u8(arg5);
    self->field_19 = 0;
    return self;
}

// 48F890
void Unknown_VtCE67AC_Destruct(Unknown* self) {
    self->vtable = kTable_Unknown;
    exe::SceneEntityLayers_ResetAll(self);
    exe::destroyArray(&self->field_210, 20, 4, kFunction_NamedBuffer_Clear);
    exe::destroyArray(&self->field_1CC, 16, 4, kFunction_48F1D0);
    exe::destroyArray(&self->field_18C, 16, 4, kFunction_48CEC0);
    exe::ListNode_Destruct(self);
}

// 490240
void STL_xlen_throw() {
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

// 4914A0
void function_4914A0(Object_29* self, Object_29* object, u32, u32) {
    for (; self != object; ++self) {
        const s32 value_4 = self->field_4;
        if (value_4 != 0) exe::free(value_4);
        self->field_4 = 0;
        self->field_8 = 0;
        self->field_C = 0;
    }
}

// 491950
void ShipIdleActor_Instantiate(ShipIdleActor* self, s32 arg1) {
    if (!self->field_74 || u32(arg1) >= u32(s32(at<u32>(self, 120) - self->field_74) >> 2)) call(::game::exe::fn::crt::invalidParameter, 0);
    const s32 value = s32(u32(arg1) << 2);
    Ref<Soldier>* p = pointer<Ref<Soldier>>(u32(self->field_74) + value);
    u32 local[3]{};
    const bool result = exe::function_48F230(exe::function_48F930(&self->field_28, local, arg1));
    const s32 value2 = result;
    if (!*p) {
        if (result) {
            if (!self->field_54.address || u32(arg1) >= u32(s32(at<u32>(self, 88) - self->field_54.address) >> 2)) call(::game::exe::fn::crt::invalidParameter, 0);
        }
        else {
            if (!self->field_44.address || u32(arg1) >= u32(s32(at<u32>(self, 72) - self->field_44.address) >> 2)) call(::game::exe::fn::crt::invalidParameter, 0);
        }
        auto* object = !result ? self->field_44.get() : self->field_54.get();
        (*p).address = addressOf(callVirtual<Soldier*>(pointer<void>(at<s32>(object, value)), 2));
        const s32 value_538 = self->field_20->field_538;
        Object_34* object2 = pointer<Object_34>(value_538 + 1772);
        if (!object2->field_4 || u32(arg1) >= u32(s32(at<u32>(object2, 8) - object2->field_4) >> 6)) call(::game::exe::fn::crt::invalidParameter, 0);
        auto* child_20 = self->field_20.get();
        callVirtual((*p).get(), 38, {child_20, child_20->field_30, (u32(arg1) << 6) + object2->field_4});
        callVirtual((*p).get(), 69, {self});
        callVirtual((*p).get(), 40);
        if (u8(value2) != 0) {
            if (!self->field_64 || u32(arg1) >= u32(s32(at<u32>(self, 104) - self->field_64) >> 3)) call(::game::exe::fn::crt::invalidParameter, 0);
            exe::Soldier_StartAnimation(*p, u32(self->field_64) + (u32(arg1) << 3), 1, 0);
        }
        callVirtual((*p).get(), 71);
    }
    callVirtual((*p).get(), 54);
}

// 491AC0
void LayeredWaterEntity_Update(Unknown* self, u32) {
    auto* object = &self->field_17C;
    auto* object2 = &self->field_210;
    auto* object3 = &self->field_1CC;
    auto* object4 = &self->field_6C;
    s32 value = 0;
    Object_35 local{};
    Object_36 local2{};
    Object_37 local3{};
    s32 i{};
    s32 value_0{};
    u32 value_8{};
    s32 value_38{};
    u32* child_8{};
    u32* child_4{};
    u32 value_82{};
    u32* child_82{};
    s32 value2{};
    u32* child_42{};
    s32 j{};
    u32* child_83{};
    s32 value3{};
    Object_18* layerMember{};
    s32 value_02{};
    s32 k{};
    s32 m{};
    s32 value_382{};
    for (;;) {
        if (!exe::Game_IsAabbInView(g_E188A8, object4)) {
            if (self->items_20C[value] != 0) {
                for (m = 0; m < object->field_0; ++m) exe::SceneEntityLayer_ResetChild(self, value, m);
                self->items_20C[value] = 0;
            }
        }
        else {
            const s32 value4 = 0;
            for (i = 0; i < self->field_38; ++i) {
                if (!object3->field_4 || u32(i) >= u32(s32(at<u32>(object3, 8) - object3->field_4) / 24)) call(::game::exe::fn::crt::invalidParameter, 0);
                if (!exe::Game_IsAabbInView(g_E188A8, u32(object3->field_4) + u32(i) * 24u)) {
                    child_82 = object2->field_8.get();
                    if (addressOf(child_82) > at<u32>(object2, 12)) call(::game::exe::fn::crt::invalidParameter, 0);
                    if (!addressOf(object2)) call(::game::exe::fn::crt::invalidParameter, 0);
                    local.field_4.address = addressOf(child_82);
                    local.field_8 = 0u;
                    if (!addressOf(object2)) call(::game::exe::fn::crt::invalidParameter, 0);
                    local.field_0.address = addressOf(object2);
                    exe::STL_BitIterator_Advance(&local, i);
                    const u32 owner = local.field_0.address;
                    if (!owner) {
                        call(::game::exe::fn::crt::invalidParameter, 0);
                        call(::game::exe::fn::crt::invalidParameter, 0);
                    }
                    if (!owner || !local.field_4.address) call(::game::exe::fn::crt::invalidParameter, 0);
                    const u32 firstWord = at<u32>(owner, 8);
                    if (firstWord > at<u32>(owner, 12)) call(::game::exe::fn::crt::invalidParameter, 0);
                    if ((u32(s32(local.field_4.address - firstWord) >> 2) << 5) + local.field_8 >= at<u32>(owner, 0)) call(::game::exe::fn::crt::invalidParameter, 0);
                    value_82 = local.field_8;
                    if (*local.field_4.get() & (1u << s32(value_82 & 0x1Fu))) {
                        value_0 = object->field_0;
                        value_38 = self->field_38;
                        value3 = (i + 1) * value_0 / value_38 - 1;
                        for (k = value_0 * i / value_38; k <= value3; ++k) exe::SceneEntityLayer_ResetChild(self, value, k);
                        child_8 = object2->field_8.get();
                        if (addressOf(child_8) > at<u32>(object2, 12)) call(::game::exe::fn::crt::invalidParameter, 0);
                        if (!addressOf(object2)) call(::game::exe::fn::crt::invalidParameter, 0);
                        local3.field_4.address = addressOf(child_8);
                        local3.field_8 = 0u;
                        if (!addressOf(object2)) call(::game::exe::fn::crt::invalidParameter, 0);
                        local3.field_0.address = addressOf(object2);
                        exe::STL_BitIterator_Advance(&local3, i);
                        const u32 owner = local3.field_0.address;
                        if (!owner) {
                            call(::game::exe::fn::crt::invalidParameter, 0);
                            call(::game::exe::fn::crt::invalidParameter, 0);
                        }
                        if (!owner || !local3.field_4.address) call(::game::exe::fn::crt::invalidParameter, 0);
                        const u32 firstWord = at<u32>(owner, 8);
                        if (firstWord > at<u32>(owner, 12)) call(::game::exe::fn::crt::invalidParameter, 0);
                        if ((u32(s32(local3.field_4.address - firstWord) >> 2) << 5) + local3.field_8 >= at<u32>(owner, 0)) call(::game::exe::fn::crt::invalidParameter, 0);
                        child_42 = local3.field_4.get();
                        value_8 = local3.field_8;
                        *child_42 = *child_42 & ~s32(1u << s32(value_8 & 0x1Fu));
                    }
                }
                else {
                    value_02 = object->field_0;
                    value_382 = self->field_38;
                    value2 = (i + 1) * value_02 / value_382 - 1;
                    for (j = value_02 * i / value_382; j <= value2; ++j) {
                        layerMember = exe::LayeredEntity_GetLayerMember(self, value, j);
                        layerMember->field_A8 = exe::GameWorld_SampleWaterHeight(g_E188A8->sea, layerMember->field_A4, layerMember->field_AC);
                        callVirtual(layerMember, 54);
                    }
                    child_83 = object2->field_8.get();
                    if (addressOf(child_83) > at<u32>(object2, 12)) call(::game::exe::fn::crt::invalidParameter, 0);
                    if (!addressOf(object2)) call(::game::exe::fn::crt::invalidParameter, 0);
                    local2.field_4.address = addressOf(child_83);
                    local2.field_8 = 0u;
                    if (!addressOf(object2)) call(::game::exe::fn::crt::invalidParameter, 0);
                    local2.field_0.address = addressOf(object2);
                    exe::STL_BitIterator_Advance(&local2, i);
                    const u32 owner = local2.field_0.address;
                    if (!owner) {
                        call(::game::exe::fn::crt::invalidParameter, 0);
                        call(::game::exe::fn::crt::invalidParameter, 0);
                    }
                    if (!owner || !local2.field_4.address) call(::game::exe::fn::crt::invalidParameter, 0);
                    const u32 firstWord = at<u32>(owner, 8);
                    if (firstWord > at<u32>(owner, 12)) call(::game::exe::fn::crt::invalidParameter, 0);
                    if ((u32(s32(local2.field_4.address - firstWord) >> 2) << 5) + local2.field_8 >= at<u32>(owner, 0)) call(::game::exe::fn::crt::invalidParameter, 0);
                    child_4 = local2.field_4.get();
                    *child_4 = *child_4 | (1u << s32(local2.field_8 & 0x1Fu));
                }
            }
            self->items_20C[value] = 1;
        }
        object4 = advance(object4, 24);
        object2 = advance(object2, 20);
        object = advance(object, 4);
        ++value;
        object3 = advance(object3, 16);
        if (value >= 4) return;
    }
}

// 4924C0
bool STL_DwordVector_Buy(Object_38* self, u32 arg1) {
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    if (arg1 == 0u) return false;
    if (arg1 > 0x3FFFFFFFu) exe::STL_xlen_throw();
    const s32 allocate2 = exe::STL_allocator_allocate(arg1);
    self->field_4 = allocate2;
    self->field_8 = allocate2;
    self->field_C = allocate2 + s32(arg1 * 4);
    return true;
}

// 4926A0
Object_40* STL_Tree_InsertEqual(Length_error_std* self, Object_40* object, u32* to) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    const s32 value_15 = child_42->field_15;
    struct { Object_41 part; u8 rest[7]; } local_{};
    Object_41& local = local_.part;
    local.field_0 = 1;
    if (value_15 == 0) {
        const u32 to2 = *to;
        for (;;) {
            const bool yes = to2 < child_42->field_C;
            local.field_0 = yes;
            auto* object2 = !yes ? child_42->field_8.get() : child_42->field_0.get();
            if (object2->field_15 != 0) break;
            child_42 = object2;
        }
    }
    else {
        child_42 = child_4;
    }
    auto* result = exe::function_4907A0(self, &local, at<s32>(&local, 0), child_42, to);
    const s32 value_4 = result->field_4;
    object->field_0 = result->field_0;
    object->field_4 = value_4;
    object->field_8 = 1;
    return object;
}

// 493A00
s32 STL_Vector_InsertN_Record4C(Object_48* self, u32, s32 arg2, u32 arg3, s32 arg4) {
    struct { Record4C part; u8 rest[69]; } record4C_{};
    Record4C& record4C = record4C_.part;
    s32 copy = exe::Record4C_Copy(&record4C, arg4);
    const s32 value_4 = self->field_4;
    u32 value{};
    if (value_4 == 0) {
        value = 0u;
    }
    else {
        const s32 value2 = self->field_C - value_4;
        copy = value2 * 0x6bca1af3;
        const u32 value3 = value2 / 76;
        value = value3;
    }
    if (arg3 == 0u) return copy;
    s32 value4{};
    if (value_4 == 0) {
        value4 = 0;
    }
    else {
        const s32 value5 = (self->field_8 - value_4) / 76;
        value4 = value5;
    }
    if (u32(s32(maxItems(76)) - value4) < arg3) exe::function_490470();
    s32 value6{};
    if (value_4 == 0) {
        value6 = 0;
    }
    else {
        const s32 value7 = (self->field_8 - value_4) / 76;
        value6 = value7;
    }
    if (value >= u32(value6 + s32(arg3))) {
        const s32 value_8 = self->field_8;
        const u32 value8 = (value_8 - arg2) / 76;
        if (value8 >= arg3) {
            const s32 value9 = arg3 * 76;
            const s32 value10 = value_8 - value9;
            self->field_8 = exe::function_48E6D0(self, value10, value_8, value_8);
            exe::function_4894C0(arg2, value10, value_8);
            const s32 result = exe::function_486980(arg2, value9 + arg2, &record4C);
            return result;
        }
        const s32 value11 = arg3 * 76;
        exe::function_48E6D0(self, arg2, value_8, value11 + arg2);
        const s32 value_82 = self->field_8;
        const s32 value12 = (value_82 - arg2) / 76;
        exe::function_48D370(self, value_82, s32(arg3) - value12, &record4C);
        self->field_8 += value11;
        return exe::function_486980(arg2, self->field_8 - value11, &record4C);
    }
    const s32 value13 = value >> 1;
    auto* bad_alloc_std = u32(s32(maxItems(76)) - value13) >= value ? pointer<Bad_alloc_std>(s32(value) + value13) : nullptr;
    s32 value14{};
    if (value_4 == 0) {
        value14 = 0;
    }
    else {
        const s32 value15 = (self->field_8 - value_4) / 76;
        value14 = value15;
    }
    if (addressOf(bad_alloc_std) < u32(value14 + s32(arg3))) {
        bad_alloc_std = pointer<Bad_alloc_std>(exe::function_47BF40(self) + s32(arg3));
    }
    const s32 result2 = exe::function_47EB80(bad_alloc_std);
    const u32 value16 = arg3 & 0xFFFFFF00u;
    const s32 result3 = exe::function_48D370(self, exe::function_484230(self->field_4, arg2, result2, self, result2, value16), arg3, &record4C);
    exe::function_484230(arg2, self->field_8, result3, self, result2, value16 & 0xFFFFFF00u);
    const s32 value_42 = self->field_4;
    s32 value17{};
    if (value_42 == 0) {
        value17 = 0;
    }
    else {
        const s32 value18 = (self->field_8 - value_42) / 76;
        value17 = value18;
    }
    const s32 value19 = s32(arg3) + value17;
    if (value_42 != 0) exe::free(value_42);
    self->field_C = s32(addressOf(bad_alloc_std)) * 76 + result2;
    self->field_8 = value19 * 76 + result2;
    self->field_4 = result2;
    return result2;
}

// 494930
Object_50* STL_Vector_Assign_494930(Object_50* self, Object_50* object) {
    if (self != object) {
        const s32 value_4 = object->field_4;
        if (value_4 != 0) {
            const s32 value_8 = object->field_8;
            const u32 value = value_8 - value_4 >> 2;
            if (value != 0u) {
                const s32 value_42 = self->field_4;
                const u32 value2 = value_42 != 0 ? u32(self->field_8 - value_42 >> 2) : 0u;
                if (value <= value2) {
                    exe::function_4867C0(value_4, value_8, value_42);
                    const s32 value_43 = object->field_4;
                    if (value_43 == 0) {
                        self->field_8 = self->field_4;
                        return self;
                    }
                    const s32 value3 = self->field_4 + (object->field_8 - value_43 >> 2) * 4;
                    self->field_8 = value3;
                    return self;
                }
                const u32 value4 = value_42 != 0 ? u32(self->field_C - value_42 >> 2) : 0u;
                if (value <= value4) {
                    const s32 value5 = value_42 != 0 ? self->field_8 - value_42 >> 2 : 0;
                    const s32 value6 = value_4 + value5 * 4;
                    exe::function_4867C0(value_4, value6, value_42);
                    self->field_8 = exe::PointerVector_CopyRange(value6, object->field_8, self->field_8);
                    return self;
                }
                if (value_42 != 0) exe::free(value_42);
                const s32 value_44 = object->field_4;
                const s32 value7 = value_44 != 0 ? object->field_8 - value_44 >> 2 : 0;
                if (exe::STL_DwordVector_Buy(self, value7)) {
                    self->field_8 = exe::PointerVector_CopyRange(object->field_4, object->field_8, self->field_4);
                }
                return self;
            }
        }
        exe::function_489AF0(self);
    }
    return self;
}

// 494F30
Object_56* ShipIdleActors_Update(ShipIdleActors* self) {
    self->field_94 = 1;
    auto* entityPose_1ED4 = g_E188A8->entityPose_1ED4.get();
    Object_56* object = pointer<Object_56>(self->field_20->field_538 + 1772);
    Object_56* refreshWorld{};
    if (entityPose_1ED4->worldValid == 0) {
        refreshWorld = exe::EntityPose_RefreshWorld(entityPose_1ED4, object);
    }
    else {
        refreshWorld = object;
    }
    if (self->field_24 <= 0) return refreshWorld;
    s32 value = 0;
    s32 value2 = 0;
    Object_52 local{};
    Vector4f vector4f{};
    u32 local2[4]{};
    for (;;) {
        Object_57* result = pointer<Object_57>(exe::function_48F930(&self->field_80, &local, value));
        if (!at<u32>(result, 0) || !result->field_4.address) call(::game::exe::fn::crt::invalidParameter, 0);
        const u32 owner = at<u32>(result, 0);
        const u32 firstWord = at<u32>(owner, 8);
        if (firstWord > at<u32>(owner, 12)) call(::game::exe::fn::crt::invalidParameter, 0);
        if ((u32(s32(result->field_4.address - firstWord) >> 2) << 5) + result->field_8 >= at<u32>(owner, 0)) call(::game::exe::fn::crt::invalidParameter, 0);
        Object_56* camera = pointer<Object_56>(1u << s32(result->field_8 & 0x1Fu));
        if (!(*result->field_4.get() & addressOf(camera))) {
            void* p = &self->field_20->field_74;
            auto* child_4 = object->field_4.get();
            if (!child_4 || u32(value) >= u32(s32(at<u32>(object, 8) - addressOf(child_4)) >> 6)) call(::game::exe::fn::crt::invalidParameter, 0);
            auto* p2 = as<Vec3>(advance(child_4, value2 + 48));
            vector4f.field_0 = at<float>(child_4, value2 + 48);
            vector4f.field_4 = p2->y;
            vector4f.field_8 = p2->z;
            vector4f.field_C = 1.0f;
            auto* transform = exe::Vector4f_Transform(&vector4f, local2, p);
            local.field_C = transform->field_0;
            local.field_10 = transform->field_4;
            local.field_14 = transform->field_8;
            local.field_18 = transform->field_C;
            const float x = 1.0f / local.field_18;
            camera = g_E188A8->camera.get();
            const float x2 = local.field_10 * x - entityPose_1ED4->field_100;
            const float x3 = local.field_C * x - entityPose_1ED4->field_FC;
            const float x4 = x * local.field_14 - entityPose_1ED4->field_104;
            const float x5 = 3e+02f / optics::camera(camera).angle;
            if (x5 * x5 > x2 * x2 + x3 * x3 + x4 * x4) {
                camera = exe::ShipIdleActor_Instantiate(self, value);
            }
            else {
                const s32 value_74 = self->field_74;
                if (value_74 != 0) camera = pointer<Object_56>(self->field_78 - value_74 >> 2);
                if (!value_74 || u32(value) >= u32(s32(u32(self->field_78) - value_74) >> 2)) call(::game::exe::fn::crt::invalidParameter, 0);
                Ref<MissionEntity>* p3 = pointer<Ref<MissionEntity>>(u32(self->field_74) + u32(value) * 4u);
                auto* p32 = (*p3).get();
                if (p32) {
                    callVirtual(p32, 69, {0});
                    camera = exe::MissionEntity_Kill(*p3, 2);
                    (*p3).address = 0;
                }
            }
        }
        value2 += 64;
        ++value;
        if (value >= self->field_24) return camera;
    }
}

// 4951A0
Object_22* STL_Vector_Assign_4951A0(Object_22* self, Object_22* object) {
    if (self != object) {
        const s32 value_4 = object->field_4;
        if (value_4 != 0) {
            const s32 value_8 = object->field_8;
            const u32 value = value_8 - value_4 >> 2;
            if (value != 0u) {
                const s32 value_42 = self->field_4;
                const u32 value2 = value_42 != 0 ? u32(self->field_8 - value_42 >> 2) : 0u;
                if (value <= value2) {
                    exe::function_486500(value_4, value_8, value_42);
                    const s32 value_43 = object->field_4;
                    if (value_43 == 0) {
                        self->field_8 = self->field_4;
                        return self;
                    }
                    const s32 value3 = self->field_4 + (object->field_8 - value_43 >> 2) * 4;
                    self->field_8 = value3;
                    return self;
                }
                const u32 value4 = value_42 != 0 ? u32(self->field_C - value_42 >> 2) : 0u;
                if (value <= value4) {
                    const s32 value5 = value_42 != 0 ? self->field_8 - value_42 >> 2 : 0;
                    const s32 value6 = value_4 + value5 * 4;
                    exe::function_486500(value_4, value6, value_42);
                    self->field_8 = exe::function_486540(value6, object->field_8, self->field_8);
                    return self;
                }
                if (value_42 != 0) exe::free(value_42);
                const s32 value_44 = object->field_4;
                const s32 value7 = value_44 != 0 ? object->field_8 - value_44 >> 2 : 0;
                if (exe::function_420750(self, value7)) self->field_8 = exe::function_486540(object->field_4, object->field_8, self->field_4);
                return self;
            }
        }
        exe::function_48D010(self);
    }
    return self;
}

// 497B80
Object_56* ShipIdleActors_Tick(ShipIdleActors* self, u32) {
    if (!callVirtual<bool>(self, 3)) return exe::TrafficGroup_FlushPendingVisibility(self);
    return exe::ShipIdleActors_Update(self);
}

// 499D10
void STL_List_Splice(Length_error_std* self, u32, Object_61* object, Length_error_std* length_error_std, u32, Object_61* object2, u32, Object_61* object3, s32 arg8, u32) {
    if (self != length_error_std) {
        exe::function_490130(self, arg8);
        length_error_std->field_8 -= arg8;
    }
    (*object2->field_4.get()).address = addressOf(object3);
    (*object3->field_4.get()).address = addressOf(object);
    (*object->field_4.get()).address = addressOf(object2);
    auto* child_4 = object->field_4.get();
    object->field_4.address = object3->field_4.address;
    object3->field_4.address = object2->field_4.address;
    object2->field_4.address = addressOf(child_4);
}

// 499E70
void STL_List_Sort(Length_error_std* self, Length_error_std* length_error_std, s32 arg2) {
    if (length_error_std != self) {
        auto* child_4 = self->field_4.get();
        auto* child_0 = child_4->field_0.get();
        auto* child_42 = length_error_std->field_4.get();
        auto* child_02 = child_42->field_0.get();
        // pred(*first2, *first1): both 64-byte values (node +8..+47) by value on the stack, cdecl (exe 499ECF..499FB1); ecx = first word of *first2, as the exe leaves it
        const auto v = [](auto* node, int k) -> u32 { return at<u32>(node, 8 + 4 * k); };
        while (child_0 != child_4) {
            if (!addressOf(length_error_std) || addressOf(length_error_std) != addressOf(length_error_std)) call(::game::exe::fn::crt::invalidParameter, 0);
            if (child_02 == child_42) break;
            if (child_0 == self->field_4.get()) call(::game::exe::fn::crt::invalidParameter, 0);
            u32 firstValue[16];
            for (int k = 0; k < 16; ++k) firstValue[k] = v(child_0, k);
            if (!addressOf(length_error_std)) call(::game::exe::fn::crt::invalidParameter, 0);
            if (addressOf(child_02) == at<u32>(u32(addressOf(length_error_std)), 4)) call(::game::exe::fn::crt::invalidParameter, 0);
            if (!call<bool>(u32(arg2), v(child_02, 0), {v(child_02, 0), v(child_02, 1), v(child_02, 2), v(child_02, 3), v(child_02, 4), v(child_02, 5), v(child_02, 6), v(child_02, 7), v(child_02, 8), v(child_02, 9), v(child_02, 10), v(child_02, 11), v(child_02, 12), v(child_02, 13), v(child_02, 14), v(child_02, 15),
                                 firstValue[0], firstValue[1], firstValue[2], firstValue[3], firstValue[4], firstValue[5], firstValue[6], firstValue[7], firstValue[8], firstValue[9], firstValue[10], firstValue[11], firstValue[12], firstValue[13], firstValue[14], firstValue[15]})) {
                if (child_0 == self->field_4.get()) call(::game::exe::fn::crt::invalidParameter, 0);
                child_0 = child_0->field_0.get();
            }
            else {
                if (child_02 == length_error_std->field_4.get()) call(::game::exe::fn::crt::invalidParameter, 0);
                auto* child_03 = child_02->field_0.get();
                exe::function_490130(self, 1);
                --length_error_std->field_8;
                child_02->field_4->field_0.address = addressOf(child_03);
                child_03->field_4->field_0.address = addressOf(child_0);
                child_0->field_4->field_0.address = addressOf(child_02);
                auto* child_43 = child_0->field_4.get();
                child_0->field_4.address = child_03->field_4.address;
                child_03->field_4.address = child_02->field_4.address;
                child_02->field_4.address = addressOf(child_43);
                child_02 = child_03;
            }
        }
        if (!addressOf(length_error_std) || addressOf(length_error_std) != addressOf(length_error_std)) call(::game::exe::fn::crt::invalidParameter, 0);
        if (child_02 != child_42) {
            exe::STL_List_Splice(self, self, child_4, length_error_std, length_error_std, child_02, length_error_std, child_42, length_error_std->field_8, 0);
        }
    }
}

// 49A100
Object_64* STL_UninitializedCopy_Vectors(Object_63* self, Object_63* object, Object_64* object2, u32, u32, u32) {
    Object_66 local{};
    local.field_1C.address = addressOf(object);
    local.field_18.address = addressOf(object2);
    local.field_4 = 0;
    local.field_8 = 0;
    local.field_C = 0;
    for (; self != local.field_1C.get(); ++self) {
        local.field_14.address = addressOf(object2);
        local.field_10.address = addressOf(object2);
        if (object2) exe::function_4942E0(object2, &local);
        const s32 value_4 = object2->field_4;
        object2->field_4 = self->field_4;
        self->field_4 = value_4;
        const s32 value_8 = object2->field_8;
        object2->field_8 = self->field_8;
        self->field_8 = value_8;
        const s32 value_C = object2->field_C;
        object2->field_C = self->field_C;
        object2 = advance(object2, 16);
        self->field_C = value_C;
    }
    const s32 value_42 = local.field_4;
    if (value_42 != 0) exe::free(value_42);
    return object2;
}

// 49E450
void STL_UninitializedCopy(s32 arg1, s32 arg2, s32 arg3) {
    exe::function_49A1E0(arg1, arg2, arg3);
}

// 49F360
void STL_Vector_InsertN_VectorElements(Object_67* self, u32, s32 arg2, u32 arg3, Object_66* object) {
    Object_64 local{};
    local.field_14.address = addressOf(self);
    exe::function_4942E0(&local, object);
    auto* child_4 = self->field_4.get();
    const u32 value = child_4 ? u32(self->field_C - s32(addressOf(child_4)) >> 4) : 0u;
    if (arg3 != 0u) {
        const s32 value2 = !child_4 ? 0 : s32(self->field_8.address - addressOf(child_4)) >> 4;
        if (u32(s32(maxItems(16)) - value2) < arg3) exe::function_490390();
        const s32 value3 = child_4 ? s32(self->field_8.address - addressOf(child_4)) >> 4 : 0;
        if (value >= u32(value3 + s32(arg3))) {
            auto* child_8 = self->field_8.get();
            local.field_10.field_0.address = addressOf(child_8);
            if (u32(s32(addressOf(child_8)) - arg2 >> 4) >= arg3) {
                const s32 value4 = arg3 * 16;
                const s32 value5 = s32(addressOf(child_8)) - value4;
                self->field_8.address = addressOf(exe::function_49E420(self, value5, child_8, child_8));
                exe::STL_UninitializedCopy(arg2, value5, local.field_10.field_0);
                exe::function_499CE0(arg2, value4 + arg2, &local);
            }
            else {
                const s32 value6 = arg3 * 16;
                exe::function_49E420(self, arg2, child_8, value6 + arg2);
                auto* child_82 = self->field_8.get();
                exe::function_49E3E0(self, child_82, s32(arg3) - (s32(addressOf(child_82)) - arg2 >> 4), &local);
                self->field_8.address = addressOf(advance(self->field_8.get(), value6));
                exe::function_499CE0(arg2, s32(self->field_8.address) - value6, &local);
            }
        }
        else {
            const s32 value7 = value >> 1;
            auto* bad_alloc_std = u32(s32(maxItems(16)) - value7) >= value ? pointer<Bad_alloc_std>(s32(value) + value7) : nullptr;
            const s32 value8 = child_4 ? s32(self->field_8.address - addressOf(child_4)) >> 4 : 0;
            if (addressOf(bad_alloc_std) < u32(value8 + s32(arg3))) {
                const s32 value9 = child_4 ? s32(self->field_8.address - addressOf(child_4)) >> 4 : 0;
                bad_alloc_std = pointer<Bad_alloc_std>(value9 + s32(arg3));
            }
            auto* result = exe::function_47EAC0(bad_alloc_std);
            auto* child_42 = self->field_4.get();
            part<u8>(local.field_10.field_0, 0) = 0;
            const s32 result2 = exe::function_49E3E0(self, exe::STL_UninitializedCopy_Vectors(child_42, arg2, result, self, result, local.field_10.field_0), arg3, &local);
            auto* child_83 = self->field_8.get();
            part<u8>(local.field_10.field_0, 0) = 0;
            exe::STL_UninitializedCopy_Vectors(arg2, child_83, result2, self, result2, local.field_10.field_0);
            auto* child_43 = self->field_4.get();
            const s32 value10 = child_43 ? s32(self->field_8.address - addressOf(child_43)) >> 4 : 0;
            const s32 value11 = s32(arg3) + value10;
            if (child_43) {
                exe::function_4914A0(child_43, self->field_8, self, result2);
                exe::free(self->field_4);
            }
            self->field_C = addressOf(result + s32(addressOf(bad_alloc_std)));
            self->field_8.address = addressOf(result + value11);
            self->field_4.address = addressOf(result);
        }
    }
    const s32 value_4 = local.field_4;
    if (value_4 != 0) exe::free(value_4);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::STL_Tree_Find_00488630), "lanec_scene", "STL_Tree_Find", GAME_MEMBER(STL_Tree_Find)},
    {EXE_ROW(fn::scene::LandingTroop_OnMemberEntityReleased), "lanec_scene", "LandingTroop_OnMemberEntityReleased", GAME_MEMBER(LandingTroop_OnMemberEntityReleased)},
    {EXE_ROW(fn::other::BSP_LayeredEntity_GetLayerMember), "lanec_scene", "LayeredEntity_GetLayerMember", GAME_MEMBER(LayeredEntity_GetLayerMember)},
    {EXE_ROW(fn::ships::fn_48D010), "lanec_scene", "function_48D010", GAME_MEMBER(function_48D010)},
    {EXE_ROW(fn::other::STL_inst_0048d2f0), "lanec_scene", "STL_inst_48D2F0", GAME_MEMBER(STL_inst_48D2F0)},
    {EXE_ROW(fn::other::STL_inst_0048e400), "lanec_scene", "STL_inst_48E400", GAME_MEMBER(STL_inst_48E400)},
    {EXE_ROW(fn::other::STL_Tree_ConstructNode_0048F390), "lanec_scene", "STL_Tree_ConstructNode", GAME_MEMBER(STL_Tree_ConstructNode)},
    {EXE_ROW(fn::scene::Unknown_VtCE67AC_Destruct), "lanec_scene", "Unknown_VtCE67AC_Destruct", GAME_MEMBER(Unknown_VtCE67AC_Destruct)},
    {EXE_ROW(fn::other::STL_xlen_throw_00490240), "lanec_scene", "STL_xlen_throw", GAME_STDCALL(STL_xlen_throw)},
    {EXE_ROW(fn::scene::fn_4914A0), "lanec_scene", "function_4914A0", GAME_REGISTERS(function_4914A0)},
    {EXE_ROW(fn::ships::BSP_ShipIdleActor_Instantiate), "lanec_scene", "ShipIdleActor_Instantiate", GAME_MEMBER(ShipIdleActor_Instantiate)},
    {EXE_ROW(fn::scene::LayeredWaterEntity_Update), "lanec_scene", "LayeredWaterEntity_Update", GAME_MEMBER(LayeredWaterEntity_Update)},
    {EXE_ROW(fn::other::STL_DwordVector_Buy_004924C0), "lanec_scene", "STL_DwordVector_Buy", GAME_MEMBER(STL_DwordVector_Buy)},
    {EXE_ROW(fn::other::STL_Tree_InsertEqual_004926A0), "lanec_scene", "STL_Tree_InsertEqual", GAME_MEMBER(STL_Tree_InsertEqual)},
    {EXE_ROW(fn::other::STL_Vector_InsertN_Record4C_00493A00), "lanec_scene", "STL_Vector_InsertN_Record4C", GAME_MEMBER(STL_Vector_InsertN_Record4C)},
    {EXE_ROW(fn::other::STL_Vector_Assign_00494930), "lanec_scene", "STL_Vector_Assign_494930", GAME_MEMBER(STL_Vector_Assign_494930)},
    {EXE_ROW(fn::ships::BSP_ShipIdleActors_Update), "lanec_scene", "ShipIdleActors_Update", GAME_MEMBER(ShipIdleActors_Update)},
    {EXE_ROW(fn::other::STL_Vector_Assign_004951A0), "lanec_scene", "STL_Vector_Assign_4951A0", GAME_MEMBER(STL_Vector_Assign_4951A0)},
    {EXE_ROW(fn::scene::ShipIdleActors_Tick), "lanec_scene", "ShipIdleActors_Tick", GAME_MEMBER(ShipIdleActors_Tick)},
    {EXE_ROW(fn::other::STL_List_Splice_00499D10), "lanec_scene", "STL_List_Splice", GAME_MEMBER(STL_List_Splice)},
    {EXE_ROW(fn::other::STL_List_Sort_00499E70), "lanec_scene", "STL_List_Sort", GAME_MEMBER(STL_List_Sort)},
    {EXE_ROW(fn::app::STL_UninitializedCopy_Vectors_0049A100), "lanec_scene", "STL_UninitializedCopy_Vectors", GAME_REGISTERS(STL_UninitializedCopy_Vectors)},
    {EXE_ROW(fn::app::STL_UninitializedCopy_0049E450), "lanec_scene", "STL_UninitializedCopy", GAME_CDECL(STL_UninitializedCopy)},
    {EXE_ROW(fn::other::STL_Vector_InsertN_VectorElements_0049F360), "lanec_scene", "STL_Vector_InsertN_VectorElements", GAME_MEMBER(STL_Vector_InsertN_VectorElements)},
};
extern "C" const x32::Fn k3a_0048F390 = GAME_MEMBER(STL_Tree_ConstructNode); extern "C" void k3_0048F390(x32::Cpu& c) { k3a_0048F390(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00488630 = GAME_MEMBER(STL_Tree_Find); extern "C" void k3_00488630(x32::Cpu& c) { k3a_00488630(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0048C6A0 = GAME_MEMBER(LayeredEntity_GetLayerMember); extern "C" void k3_0048C6A0(x32::Cpu& c) { k3a_0048C6A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0048D010 = GAME_MEMBER(function_48D010); extern "C" void k3_0048D010(x32::Cpu& c) { k3a_0048D010(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0048D2F0 = GAME_MEMBER(STL_inst_48D2F0); extern "C" void k3_0048D2F0(x32::Cpu& c) { k3a_0048D2F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0048E400 = GAME_MEMBER(STL_inst_48E400); extern "C" void k3_0048E400(x32::Cpu& c) { k3a_0048E400(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00490240 = GAME_STDCALL(STL_xlen_throw); extern "C" void k3_00490240(x32::Cpu& c) { k3a_00490240(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004914A0 = GAME_REGISTERS(function_4914A0); extern "C" void k3_004914A0(x32::Cpu& c) { k3a_004914A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004924C0 = GAME_MEMBER(STL_DwordVector_Buy); extern "C" void k3_004924C0(x32::Cpu& c) { k3a_004924C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00493A00 = GAME_MEMBER(STL_Vector_InsertN_Record4C); extern "C" void k3_00493A00(x32::Cpu& c) { k3a_00493A00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00494930 = GAME_MEMBER(STL_Vector_Assign_494930); extern "C" void k3_00494930(x32::Cpu& c) { k3a_00494930(c); }   // K3 direct target
// k3_004951A0 moved to auto_lanef/lanec_fix.cpp (17/12 lane F: the plain form is the row that runs; this typed text is pinned off)
extern "C" const x32::Fn k3a_00499D10 = GAME_MEMBER(STL_List_Splice); extern "C" void k3_00499D10(x32::Cpu& c) { k3a_00499D10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00499E70 = GAME_MEMBER(STL_List_Sort); extern "C" void k3_00499E70(x32::Cpu& c) { k3a_00499E70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0049A100 = GAME_REGISTERS(STL_UninitializedCopy_Vectors); extern "C" void k3_0049A100(x32::Cpu& c) { k3a_0049A100(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0049E450 = GAME_CDECL(STL_UninitializedCopy); extern "C" void k3_0049E450(x32::Cpu& c) { k3a_0049E450(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0049F360 = GAME_MEMBER(STL_Vector_InsertN_VectorElements); extern "C" void k3_0049F360(x32::Cpu& c) { k3a_0049F360(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
