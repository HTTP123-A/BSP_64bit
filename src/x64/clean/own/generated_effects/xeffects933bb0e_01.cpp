// xeffects933bb0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xeffects933bb0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xeffects933bb0e {
namespace {
// 933BB0
void ShipSystems_SinkSprayEffect(ShipSystems* self) {
    if (exe::RandomThreads_NextU32(1) % 5u == 0u) {
        auto* singleton = exe::GameSettings_GetSingleton(5);
        Vec3 place{};
        Vec3 place2{};
        exe::function_C31F90(self->object_2C, &place2, &place);
        Object_2 local{};
        local.field_C = bitsOf(place.x);
        local.field_8 = bitsOf(place2.x);
        PointEffect pointEffect{};
        pointEffect.field_4 = exe::Random_UniformFloatRange(1, local.field_8, local.field_C);
        local.field_C = bitsOf(place.z);
        local.field_8 = bitsOf(place2.z);
        const float uniformFloatRange = exe::Random_UniformFloatRange(1, local.field_8, local.field_C);
        auto* object_2C = self->object_2C.get();
        pointEffect.field_C = uniformFloatRange;
        auto* fieldAt8Accessor = exe::Object_FieldAt8Accessor(object_2C);
        const float x_4 = pointEffect.field_4;
        const float x_C = pointEffect.field_C;
        const float x_24 = fieldAt8Accessor->field_24;
        const float x = fieldAt8Accessor->field_18 * x_C + fieldAt8Accessor->field_C * 0.0f + fieldAt8Accessor->field_0 * x_4 + x_24;
        const float x_28 = fieldAt8Accessor->field_28;
        const float x2 = fieldAt8Accessor->field_4 * x_4 + fieldAt8Accessor->field_10 * 0.0f + fieldAt8Accessor->field_1C * x_C + x_28;
        pointEffect.field_0 = bitsOf(x2);
        const float x_2C = fieldAt8Accessor->field_2C;
        const float x3 = 0.0f * fieldAt8Accessor->field_14 + x_4 * fieldAt8Accessor->field_8 + x_C * fieldAt8Accessor->field_20 + x_2C;
        pointEffect.field_C = x3;
        if (0.0f > floatOf(pointEffect.field_0)) {
            local.field_C = 0;
            local.field_8 = 0;
            Object_4 local2{};
            local2.field_4 = bitsOf(0.0f);
            local2.field_8 = 0.0f;
            local2.field_C = 0.0f;
            local2.field_10 = 0.0f;
            local2.field_18 = 0.0f;
            local2.field_1C = 0.0f;
            local2.field_20 = 0.0f;
            local2.field_24 = 0.0f;
            local2.field_2C = 0.0f;
            local2.field_34 = 0.0f;
            local.field_4.address = addressOf(&local2);
            local.table = addressOf(&local2);
            local2.field_0 = 1.0f;
            local2.field_14 = 1.0f;
            local2.field_28 = 1.0f;
            local2.field_30 = x;
            local2.field_38 = pointEffect.field_C;
            local2.field_3C = 1.0f;
            const s32 value_19EC = g_E188A8->field_19EC;
            pointEffect.field_0 = addressOf(&local);
            local.table = 0u;
            auto* child_72C = singleton->field_72C.get();
            if (child_72C) {
                local.table = addressOf(child_72C);
                hold(child_72C);
            }
            auto* fromMatrix = exe::PointEffect_CreateFromMatrix(&pointEffect, value_19EC, local.table, local.field_4, local.field_8, local.field_C);
            auto* fromMatrix2 = (*fromMatrix).get();
            const s32 value_0 = pointEffect.field_0;
            if (value_0 != 0 && call<s32>(imported(kImport_InterlockedDecrement), 0, {value_0 + 4}) == 0) {
                callVirtual(pointer<void>(value_0), 0);
            }
            if (fromMatrix2) fromMatrix2->field_9 = 1;
        }
    }
}

// 93AA90
// to polish: 4 places without a name
void RepairTask_SetSectionFailureEffect(RepairTask* self, s32 arg1, s32 arg2, s32 arg3) {
    PointEffect pointEffect{};
    pointEffect.field_0 = arg3;
    if (part<u8>(pointEffect.field_0, 0) == 0) {
        checked::checkIndex<4>(&self->fireTick30, arg1);
        auto* child_4 = self->fireTick30.field_4.get();
        const s32 value = s32(u32(arg1) * 4);
        if (at<s32>(child_4, value) != 0) {
            checked::checkIndex<4>(&self->fireTick30, arg1);
            PointEffect* pointEffect2 = pointer<PointEffect>(at<s32>(self->fireTick30.field_4, value));
            exe::PointEffect_StopChildren(pointEffect2);
            pointEffect2->field_9 = 1;
            checked::checkIndex<4>(&self->fireTick30, arg1);
            exe::EffectReference_AdoptWithoutRetain(advance(self->fireTick30.field_4, value), 0);
        }
    }
    else {
        auto* object = &self->fireTick30;
        checked::checkIndex<4>(&self->fireTick30, arg1);
        const u32 value2 = at<s32>(object->field_4, s32(u32(arg1) * 4)) != 0 ? game::exe::var::data::data_E186EC : 0u;
        if (value2 == 0u) {
            auto* damageSection = exe::UnitTickableEntity_FindDamageSection(self->waterTick2c, arg1, arg2);
            if (damageSection) {
                auto* damageSection2 = (*damageSection).get();
                if (damageSection2) {
                    const s32 value3 = addressOf(&damageSection2->field_18.field_C);
                    Object_4* object2 = pointer<Object_4>(bitsOf(damageSection2->field_18.field_C) != 0u ? -1 : 0);
                    if (addressOf(object2) & 0xE17BF8u) {
                        auto* waterTick2c = self->waterTick2c.get();
                        if (waterTick2c->field_4A4 != 0) {
                            const s32 value_4A4 = waterTick2c->field_4A4;
                            Object_2 local{};
                            local.field_10 = 0;
                            local.field_C = 0;
                            local.field_8 = 1;
                            local.field_4.address = addressOf(&damageSection2->field_18);
                            local.table = addressOf(object2);
                            pointEffect.field_0 = addressOf(&local);
                            exe::function_440490(&local, value3);
                            auto* create = exe::PointEffect_Create(&pointEffect, value_4A4, local.table, local.field_4, local.field_8, local.field_C, local.field_10);
                            exe::RetainedReference_Assign(exe::function_80E620(object, arg1), create);
                            exe::RefPtrSlot_Release(&pointEffect);
                        }
                    }
                }
            }
        }
    }
}

// 94F9E0
void SingleEffectEntity_Update(SingleEffectEntity* self, u32) {
    const u32 value = self->field_1E4 ? -1 : 0;
    if (value & 0xE17BF8u) {
        auto* retainedReference = &self->field_1E8;
        const u32 value2 = self->field_1E8.pointEffect_0 ? -1 : 0;
        if (!(value2 & 0xE186ECu)) {
            if (self->field_C8 == 0) exe::EntityPose_RefreshWorld(self, value);
            const s32 value_19EC = g_E188A8->field_19EC;
            auto* object = &self->field_CC;
            Ref<Object_4> local{};
            local.address = 0;
            auto* child_1E4 = self->field_1E4.get();
            if (child_1E4) {
                local.address = addressOf(child_1E4);
                hold(child_1E4);
            }
            PointEffect pointEffect{};
            exe::RetainedReference_Assign(retainedReference, exe::PointEffect_CreateFromMatrix(&pointEffect, value_19EC, local, object, 0, 0));
            const s32 value_0 = pointEffect.field_0;
            if (value_0 != 0) {
                letGo(pointer<void>(value_0));
                pointEffect.field_0 = 0;
            }
        }
    }
    auto* retainedReference2 = &self->field_1E8;
    const u32 value3 = self->field_1E8.pointEffect_0 ? -1 : 0;
    if (!(value3 & 0xE186ECu)) {
        exe::MissionEntity_Kill(self, 2);
        return;
    }
    if (self->field_C8 == 0) exe::EntityPose_RefreshWorld(self, value3);
    exe::PointEffect_SetWorldMatrix(retainedReference2->pointEffect_0, &self->field_CC);
    if (exe::PointEffect_IsFinished(retainedReference2->pointEffect_0)) {
        retainedReference2->pointEffect_0->field_9 = 1;
        exe::EffectReference_AdoptWithoutRetain(retainedReference2, 0);
    }
}

// 952B60
s32 function_952B60(Bad_alloc_std* self) {
    if (!self) {
        self = nullptr;
    }
    else if (0xFFFFFFFFu / addressOf(self) < 68u) {
        s32 local{};
        local = 0;
        struct { Exception_std part; u8 rest[8]; } exception_std_{};
        Exception_std& exception_std = exception_std_.part;
        exe::exception(&exception_std, &local);
        exception_std.field_0 = kTable_bad_alloc_std;
        exe::throwException(&exception_std, s32(game::exe::var::rdata::rdata_E03CC0));
        return {};
    }
    return addressOf(allocate(u32(s32(addressOf(self)) * 68)));
}

// 952DF0
// to polish: 33 places without a name
void copy_44(Object_20* first, Object_20* last, Object_21* dest) {
    auto* object = as<Object_22>(advance(dest, 12));
    auto* object2 = as<Object_23>(advance(first, 12));
    while (first != last) {
        const s32 value_0 = first->field_0;
        at<float>(object, -8) = at<float>(object2, -8);
        part<s32>(dest->items_0, 0) = value_0;
        first = advance(first, 68);
        at<float>(object, -4) = at<float>(object2, -4);
        dest = advance(dest, 68);
        object = advance(object, 68);
        at<float>(object, -68) = object2->field_0;
        object2 = advance(object2, 68);
        at<float>(object, -64) = at<float>(object2, -64);
        at<float>(object, -60) = at<float>(object2, -60);
        at<float>(object, -56) = at<float>(object2, -56);
        at<float>(object, -52) = at<float>(object2, -52);
        at<float>(object, -48) = at<float>(object2, -48);
        at<float>(object, -44) = at<float>(object2, -44);
        at<float>(object, -40) = at<float>(object2, -40);
        at<float>(object, -36) = at<float>(object2, -36);
        at<float>(object, -32) = at<float>(object2, -32);
        at<float>(object, -28) = at<float>(object2, -28);
        at<float>(object, -24) = at<float>(object2, -24);
        at<float>(object, -20) = at<float>(object2, -20);
        at<float>(object, -16) = at<float>(object2, -16);
    }
}

// 952F30
// to polish: 8 places without a name
void copy_backward_44(Object_24* first, Object_24* last, s32* destEnd) {
    if (first != last) {
        auto* object = as<Object_25>(destEnd + 3);
        auto* object2 = as<Object_26>(advance(last, 12));
        for (;;) {
            auto* object3 = advance(object2, -68);
            at<float>(object, -76) = at<float>(object2, -76);
            object = advance(object, -68);
            const s32 value = at<s32>(last, -68);
            at<float>(object, -4) = at<float>(object3, -4);
            last += -17;
            destEnd += -17;
            object->field_0 = object3->field_0;
            const float x_4 = object3->field_4;
            *destEnd = value;
            object->field_4 = x_4;
            object->field_8 = object3->field_8;
            object->field_C = object3->field_C;
            object->field_10 = object3->field_10;
            object->field_14 = object3->field_14;
            object->field_18 = object3->field_18;
            object->field_1C = object3->field_1C;
            object->field_20 = object3->field_20;
            object->field_24 = object3->field_24;
            object->field_28 = object3->field_28;
            object->field_2C = object3->field_2C;
            object->field_30 = object3->field_30;
            object->field_34 = object3->field_34;
            if (last == first) break;
            object2 = object3;
        }
    }
}

// 955030
void* function_955030(Object_20* object, Object_20* object2, Object_21* object3) {
    exe::copy_44(object, object2, object3);
    const s32 value = s32(addressOf(object2) - addressOf(object)) / 68;
    return as<void>(advance(object3, value * 68));
}

// 955090
// to polish: 17 places without a name
void fill_44(Object_27* first, Object_27* last, Object_28* value) {
    auto* object = as<Object_29>(advance(first, 12));
    while (first != last) {
        const s32 value_0 = value->field_0;
        at<float>(object, -8) = value->field_4;
        first->field_0 = value_0;
        first = advance(first, 68);
        at<float>(object, -4) = value->field_8;
        object = advance(object, 68);
        at<float>(object, -68) = value->field_C;
        at<float>(object, -64) = value->field_10;
        at<float>(object, -60) = value->field_14;
        at<float>(object, -56) = value->field_18;
        at<float>(object, -52) = value->field_1C;
        at<float>(object, -48) = value->field_20;
        at<float>(object, -44) = value->field_24;
        at<float>(object, -40) = value->field_28;
        at<float>(object, -36) = value->field_2C;
        at<float>(object, -32) = value->field_30;
        at<float>(object, -28) = value->field_34;
        at<float>(object, -24) = value->field_38;
        at<float>(object, -20) = value->field_3C;
        at<float>(object, -16) = value->field_40;
    }
}

// 9551F0
s32 function_9551F0(Object_24* object, Object_24* object2, s32* to) {
    exe::copy_backward_44(object, object2, to);
    const s32 value = s32(addressOf(object2) - addressOf(object)) / 68;
    return s32(addressOf(to)) - value * 68;
}

// 9552B0
Object_30* function_9552B0(s32 value, s32 extra, Object_30* object, u32, u32, u32) {
    for (; value != extra; value += 68) {
        if (object) std::memcpy(object, pointer<void>(value), 68u);
        object = advance(object, 68);
    }
    return object;
}

// 958670
s32 function_958670(u32 value, s32 arg1, s32 arg2, s32 arg3) {
    exe::function_955FA0(arg1, arg2, arg3, value, arg3, value & 0xFFFFFF00u);
    return arg1 + arg2 * 68;
}

// 95A680
void function_95A680() {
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
    {EXE_ROW(fn::shipSystems::sinkSprayEffect), "auto_effects", "ShipSystems_SinkSprayEffect", GAME_MEMBER(ShipSystems_SinkSprayEffect)},
    {EXE_ROW(fn::effects::RepairTask_SetSectionFailureEffect), "auto_effects", "RepairTask_SetSectionFailureEffect", GAME_MEMBER(RepairTask_SetSectionFailureEffect)},
    {EXE_ROW(fn::effects::SingleEffectEntity_Update), "auto_effects", "SingleEffectEntity_Update", GAME_MEMBER(SingleEffectEntity_Update)},
    {EXE_ROW(fn::effects::fn_952B60), "auto_effects", "function_952B60", GAME_MEMBER(function_952B60)},
    {EXE_ROW(fn::other::copy_44_00952df0), "auto_effects", "copy_44", GAME_CDECL(copy_44)},
    {EXE_ROW(fn::other::copy_backward_44_00952f30), "auto_effects", "copy_backward_44", GAME_CDECL(copy_backward_44)},
    {EXE_ROW(fn::effects::fn_955030), "auto_effects", "function_955030", GAME_CDECL(function_955030)},
    {EXE_ROW(fn::other::fill_44_00955090), "auto_effects", "fill_44", GAME_CDECL(fill_44)},
    {EXE_ROW(fn::effects::function_9551F0), "auto_effects", "function_9551F0", GAME_CDECL(function_9551F0)},
    {EXE_ROW(fn::effects::fn_9552B0), "auto_effects", "function_9552B0", GAME_REGISTERS(function_9552B0)},
    {EXE_ROW(fn::effects::fn_958670), "auto_effects", "function_958670", GAME_MEMBER(function_958670)},
    {EXE_ROW(fn::effects::fn_95A680), "auto_effects", "function_95A680", GAME_STDCALL(function_95A680)},
};
extern "C" const x32::Fn k3a_00933BB0 = GAME_MEMBER(ShipSystems_SinkSprayEffect); extern "C" void k3_00933BB0(x32::Cpu& c) { k3a_00933BB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00952B60 = GAME_MEMBER(function_952B60); extern "C" void k3_00952B60(x32::Cpu& c) { k3a_00952B60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00955030 = GAME_CDECL(function_955030); extern "C" void k3_00955030(x32::Cpu& c) { k3a_00955030(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00958670 = GAME_MEMBER(function_958670); extern "C" void k3_00958670(x32::Cpu& c) { k3a_00958670(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0095A680 = GAME_STDCALL(function_95A680); extern "C" void k3_0095A680(x32::Cpu& c) { k3a_0095A680(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00952DF0 = GAME_CDECL(copy_44); extern "C" void k3_00952DF0(x32::Cpu& c) { k3a_00952DF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00952F30 = GAME_CDECL(copy_backward_44); extern "C" void k3_00952F30(x32::Cpu& c) { k3a_00952F30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00955090 = GAME_CDECL(fill_44); extern "C" void k3_00955090(x32::Cpu& c) { k3a_00955090(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009552B0 = GAME_REGISTERS(function_9552B0); extern "C" void k3_009552B0(x32::Cpu& c) { k3a_009552B0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
