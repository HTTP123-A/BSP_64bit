// xmission8e6530e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmission8e6530e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmission8e6530e {
namespace {
// 8E6530
Object_2* function_8E6530(Object_1* self, Object_2* object, s32 arg2) {
    const s32 lowerBound = exe::STL_PowerupClassMap_LowerBound(self, arg2);
    Object_3 local{};
    local.field_4 = lowerBound;
    const s32 value_4 = self->field_4;
    local.field_0.address = addressOf(self);
    Object_3 local2{};
    Object_3* object2{};
    if (lowerBound != value_4 && !exe::NativeString_LessCaseInsensitive(arg2, lowerBound + 12)) {
        object2 = &local;
    }
    else {
        local2.field_4 = self->field_4;
        local2.field_0.address = addressOf(self);
        object2 = &local2;
    }
    const s32 value_42 = object2->field_4;
    object->field_0.address = object2->field_0.address;
    object->field_4 = value_42;
    return object;
}

// 8E6B10
// to polish: 14 places without a name
void PowerupModifier_InitFromMessage68(PowerupModifier* self, Object_6* msg68) {
    self->category = msg68->field_18;
    self->multiplier = msg68->field_20;
    self->unitId = msg68->field_24;
    self->centreId = msg68->field_26;
    self->slot = msg68->field_28;
    self->party = msg68->field_30;
    auto* string = &msg68->field_3C;
    self->endTime = msg68->field_34;
    auto* string2 = &self->field_20;
    string2->assign(*string);
    self->ownerSlot = msg68->field_2C;
    self->item.address = 0;
    const s32 value_1C = msg68->field_1C;
    Object_7* object{};
    if (value_1C >= g_F89A10) {
        object = pointer<Object_7>(at<s32>(g_F89AA8, (value_1C - g_F89A60) * 16 + 12));
    }
    else {
        object = pointer<Object_7>(at<s32>(g_F89A54, (value_1C - g_F89A0C) * 16 + 12));
    }
    if (object && callVirtual<bool>(object, 23, {28})) {
        auto* powerUpManager = g_F88C30.get();
        const s32 value = msg68->field_2C * 3;
        Object_13* child_0 = pointer<Object_13>(at<s32>(pointer<u8>(at<s32>(powerUpManager, value * 4 + 36)), 0));
        auto* object2 = as<Object_15>(advance(powerUpManager, value * 4 + 32));
        for (; child_0 != object2->field_4.get(); child_0 = child_0->field_0.get()) {
            auto* child_10 = child_0->field_10.get();
            auto* object3 = &child_0->field_8;
            if (child_10 && child_10->field_4 != 0 && !exe::NativeString_NotEqualCaseInsensitive(&self->field_20, object3->field_4) && child_10 == &object->field_758) {
                self->item.address = addressOf(object3);
                return;
            }
        }
    }
    else {
        auto* powerUpManager2 = g_F88C30.get();
        const s32 value2 = msg68->field_2C * 3;
        Object_13* child_02 = pointer<Object_13>(at<s32>(pointer<u8>(at<s32>(powerUpManager2, value2 * 4 + 36)), 0));
        auto* object4 = as<Object_15>(advance(powerUpManager2, value2 * 4 + 32));
        while (child_02 != object4->field_4.get()) {
            auto* child_4 = child_02->field_8.field_4.get();
            auto* object5 = &child_02->field_8;
            s32 stricmp{};
            if (string2->length == 0) {
                stricmp = child_4->field_0 != 0 ? -1 : 0;
            }
            else {
                if (child_4->field_0 == 0) {
                    child_02 = child_02->field_0.get();
                    continue;
                }
                stricmp = exe::stricmp(string2->characters, child_4->field_4);
            }
            if (stricmp == 0) {
                self->item.address = addressOf(object5);
                child_02 = child_02->field_0.get();
            }
            else {
                child_02 = child_02->field_0.get();
            }
        }
    }
}

// 8E6D30
// to polish: 4 places without a name
void PowerUpManager_OnPowerupBindingMessage(PowerUpManager* self, Object_17* object) {
    u32 value = 0u;
    for (;;) {
        auto* child_1C = object->field_1C.get();
        if (!child_1C || value >= u32(object->field_20 - s32(addressOf(child_1C)) >> 1)) return;
        const s32 value2 = object->field_1C.get()[s32(value)];
        Object_7* object2{};
        if (value2 >= g_F89A10) {
            object2 = pointer<Object_7>(at<s32>(g_F89AA8, (value2 - g_F89A60) * 16 + 12));
        }
        else {
            object2 = pointer<Object_7>(at<s32>(g_F89A54, (value2 - g_F89A0C) * 16 + 12));
        }
        const s32 classByName = exe::PowerUpManager_FindClassByName(self, object->field_2C + s32(value * 8));
        if (object2 && callVirtual<bool>(object2, 23, {28}) && classByName != 0) object2->field_760 = classByName;
        ++value;
    }
}

// 8E7DA0
void function_8E7DA0(Object_18* self) {
    auto* child_4 = self->field_4.get();
    auto* child_0 = child_4->field_0.get();
    child_4->field_0.address = addressOf(child_4);
    auto* child_42 = self->field_4.get();
    child_42->field_4.address = addressOf(child_42);
    self->field_8 = 0;
    if (child_0 != self->field_4.get()) {
        Object_20* child_03{};
        for (;;) {
            auto* child_1C = child_0->field_1C.get();
            auto* child_02 = child_1C->field_0.get();
            auto* child_04 = child_0->field_0.get();
            child_1C->field_0.address = addressOf(child_1C);
            auto* child_1C2 = child_0->field_1C.get();
            child_1C2->field_4.address = addressOf(child_1C2);
            child_0->field_20 = 0;
            if (child_02 != child_0->field_1C.get()) {
                for (;;) {
                    child_03 = child_02->field_0.get();
                    exe::free(child_02);
                    if (child_03 == child_0->field_1C.get()) break;
                    child_02 = child_03;
                }
            }
            exe::free(child_0->field_1C);
            child_0->field_1C.address = 0;
            exe::free(child_0);
            if (child_04 == self->field_4.get()) break;
            child_0 = child_04;
        }
    }
}

// 8E8370
Object_22* function_8E8370(Object_21* self, Object_22* object, s32 arg2, Object_23* object2) {
    auto* child_0 = object2->field_0.get();
    if (object2 != self->field_4.get()) {
        (*object2->field_4.get()).address = addressOf(child_0);
        object2->field_0->field_4.address = object2->field_4.address;
        object2->field_8 = 0;
        object2->field_28.destroy();
        exe::free(object2);
        --self->field_8;
    }
    object->field_4.address = addressOf(child_0);
    object->field_0 = arg2;
    return object;
}

// 8E90A0
// to polish: block left with break, long
Object_26* function_8E90A0(Out_of_range_std* self, Object_26* object, s32 arg2, Object_27* object2) {
    Object_30& local = argumentObject<Object_30>(2);
    auto* child_4 = local.field_4.get();
    CharacterString characterString{};
    struct { Logic_error_std part; u8 rest[36]; } logic_error_std_{};
    Logic_error_std& logic_error_std = logic_error_std_.part;
    if (child_4->field_F9 != 0) {
        characterString.field_18 = 15;
        characterString.field_14 = 0;
        characterString.field_4 = 0;
        exe::CharacterString_AssignCounted(&characterString, kText_invalid_map_set_T_iterator, 27);
        child_4 = exe::NativeLegacyLogicError_Construct(&logic_error_std, &characterString);
        logic_error_std.field_0 = kTable_out_of_range_std;
        exe::throwException(&logic_error_std, s32(game::exe::var::rdata::logicErrorThrowInfo));
    }
    Object_27* child_43{};
    Object_27* child_8{};
    do {
        exe::function_8E4110(&local);
        auto* child_0 = child_4->field_0.get();
        if (child_0->field_F9 == 0) {
            if (child_4->field_8->field_F9 == 0) {
                auto* child_42 = local.field_4.get();
                child_8 = child_42->field_8.get();
                if (child_42 != child_4) {
                    child_0->field_4.address = addressOf(child_42);
                    child_42->field_0.address = child_4->field_0.address;
                    if (child_42 == child_4->field_8.get()) {
                        child_43 = child_42;
                    }
                    else {
                        child_43 = child_42->field_4.get();
                        if (child_8->field_F9 == 0) child_8->field_4.address = addressOf(child_43);
                        child_43->field_0.address = addressOf(child_8);
                        child_42->field_8.address = child_4->field_8.address;
                        child_4->field_8->field_4.address = addressOf(child_42);
                    }
                    auto* child_44 = self->field_4.get();
                    if (child_44->field_4.get() == child_4) {
                        child_44->field_4.address = addressOf(child_42);
                    }
                    else {
                        auto* child_45 = child_4->field_4.get();
                        if (child_45->field_0.get() == child_4) {
                            child_45->field_0.address = addressOf(child_42);
                        }
                        else {
                            child_45->field_8.address = addressOf(child_42);
                        }
                    }
                    child_42->field_4.address = child_4->field_4.address;
                    const s32 value_F8 = child_42->field_F8;
                    child_42->field_F8 = child_4->field_F8;
                    child_4->field_F8 = u8(value_F8);
                    break;
                }
            }
            else {
                child_8 = child_0;
            }
        }
        else {
            child_8 = child_4->field_8.get();
        }
        child_43 = child_4->field_4.get();
        if (child_8->field_F9 == 0) child_8->field_4.address = addressOf(child_43);
        auto* child_46 = self->field_4.get();
        if (child_46->field_4.get() == child_4) {
            child_46->field_4.address = addressOf(child_8);
        }
        else if (child_43->field_0.get() == child_4) {
            child_43->field_0.address = addressOf(child_8);
        }
        else {
            child_43->field_8.address = addressOf(child_8);
        }
        auto* child_47 = self->field_4.get();
        if (child_47->field_0.get() == child_4) {
            Object_27* result{};
            if (child_8->field_F9 == 0) {
                result = exe::function_8E3ED0(child_8);
            }
            else {
                result = child_43;
            }
            child_47->field_0.address = addressOf(result);
        }
        auto* child_48 = self->field_4.get();
        if (child_48->field_8.get() == child_4) {
            if (child_8->field_F9 == 0) {
                child_48->field_8.address = addressOf(exe::function_8E3EB0(child_8));
            }
            else {
                child_48->field_8.address = addressOf(child_43);
            }
        }
    } while (false);
    if (child_4->field_F8 == 1) {
        if (child_8 == self->field_4->field_4.get()) {
            child_8->field_F8 = 1;
        }
        else {
            bool leave = false;
            Object_27* child_82{};
            Object_27* child_02{};
            Object_27* child_03{};
            while (child_8->field_F8 == 1) {
                do {
                    child_02 = child_43->field_0.get();
                    if (child_8 == child_02) {
                        child_02 = child_43->field_8.get();
                        if (child_02->field_F8 == 0) {
                            child_02->field_F8 = 1;
                            child_43->field_F8 = 0;
                            exe::function_8E5360(self, child_43);
                            child_02 = child_43->field_8.get();
                        }
                        if (child_02->field_F9 != 0) break;
                        child_03 = child_02->field_0.get();
                        if (child_03->field_F8 != 1 || child_02->field_8->field_F8 != 1) {
                            if (child_02->field_8->field_F8 == 1) {
                                child_03->field_F8 = 1;
                                child_02->field_F8 = 0;
                                exe::function_8E3D50(self, child_02);
                                child_02 = child_43->field_8.get();
                            }
                            child_02->field_F8 = child_43->field_F8;
                            child_43->field_F8 = 1;
                            child_02->field_8->field_F8 = 1;
                            exe::function_8E5360(self, child_43);
                            child_8->field_F8 = 1;
                            leave = true;
                            break;
                        }
                    }
                    else {
                        if (child_02->field_F8 == 0) {
                            child_02->field_F8 = 1;
                            child_43->field_F8 = 0;
                            exe::function_8E3D50(self, child_43);
                            child_02 = child_43->field_0.get();
                        }
                        if (child_02->field_F9 != 0) break;
                        child_82 = child_02->field_8.get();
                        if (child_82->field_F8 != 1 || child_02->field_0->field_F8 != 1) {
                            if (child_02->field_0->field_F8 == 1) {
                                child_82->field_F8 = 1;
                                child_02->field_F8 = 0;
                                exe::function_8E5360(self, child_02);
                                child_02 = child_43->field_0.get();
                            }
                            child_02->field_F8 = child_43->field_F8;
                            child_43->field_F8 = 1;
                            child_02->field_0->field_F8 = 1;
                            exe::function_8E3D50(self, child_43);
                            child_8->field_F8 = 1;
                            leave = true;
                            break;
                        }
                    }
                    child_02->field_F8 = 0;
                } while (false);
                if (leave) break;
                auto* child_49 = child_43->field_4.get();
                if (child_43 == self->field_4->field_4.get()) {
                    child_8 = child_43;
                    child_8->field_F8 = 1;
                    leave = true;
                    break;
                }
                child_8 = child_43;
                child_43 = child_49;
            }
            if (!leave) child_8->field_F8 = 1;
        }
    }
    exe::STL_PowerupClassPair_Destroy(&child_4->field_C);
    exe::free(child_4);
    const s32 value_8 = self->field_8;
    if (value_8 != 0) self->field_8 = value_8 - 1;
    auto* child_410 = local.field_4.get();
    object->field_0 = local.field_0;
    object->field_4.address = addressOf(child_410);
    return object;
}

// 8E99F0
Object_32* function_8E99F0(Object_32* self, Object_33* object) {
    auto* buyHeadNode = exe::STL_List_BuyHeadNode();
    self->field_4.address = addressOf(buyHeadNode);
    self->field_8 = 0;
    auto* child_4 = object->field_4.get();
    exe::function_8E86A0(self, self, *buyHeadNode, object, *child_4, object, child_4, object);
    return self;
}

// 8EBBE0
Object_34* function_8EBBE0(s32 arg1, s32 arg2, s32 arg3) {
    auto* allocate2 = as<Object_34>(allocate(36u));
    if (allocate2) allocate2->field_0 = arg1;
    auto* p = &allocate2->field_4;
    if (p) *p = arg2;
    exe::STL_Construct_PowerupItem(&allocate2->field_8, arg3);
    return allocate2;
}

// 8EC050
void function_8EC050(s32 value, Object_35* object) {
    if (object->field_25 == 0) {
        for (;;) {
            exe::function_8EC050(value, object->field_8);
            auto* child_0 = object->field_0.get();
            exe::STL_PowerupRandomNameMapValue_Destroy(&object->field_C);
            exe::free(object);
            if (child_0->field_25 != 0) break;
            object = child_0;
        }
    }
}

// 8EDAD0
void PowerupConfig_Destruct(PowerupConfig* self) {
    self->field_0 = kTable_PowerupConfig;
    auto* object = &self->field_1B8;
    g_F88C30.address = 0;
    auto* child_4 = object->field_4.get();
    u32 local[2]{};
    exe::function_8EC550(object, local, object, *child_4, object, child_4);
    exe::free(object->field_4);
    object->field_4.address = 0;
    object->field_8 = 0;
    auto* child_42 = self->field_1AC.field_4.get();
    auto* object2 = &self->field_1AC;
    exe::function_8EC550(object2, local, object2, *child_42, object2, child_42);
    exe::free(object2->field_4);
    object2->field_4.address = 0;
    object2->field_8 = 0;
    exe::destroyArray(&self->field_14C, 12, 8, kFunction_8E9AB0);
    auto* p = &self->field_140;
    exe::TMPL_Array12_Resize(p, 0);
    exe::free_BF6989(*p);
    exe::destroyArray(&self->field_80, 12, 16, kFunction_8E8E00);
    exe::destroyArray(&self->field_20, 12, 8, kFunction_8E8DE0);
    auto* child_43 = self->field_14.field_4.get();
    auto* object3 = &self->field_14;
    exe::function_8EA990(object3, local, object3, *child_43, object3, child_43);
    exe::free(object3->field_4);
    object3->field_4.address = 0;
    object3->field_8 = 0;
    exe::CallbackOwner_Destroy(self);
}

// 8EE020
// to polish: 41 places without a name, long
void PowerUpManager_OnPowerupMessage(PowerUpManager* self, String* string) {
    Ref<String> local2{};
    local2.address = addressOf(string);
    auto* local22 = local2.get();
    String* string5 = pointer<String>(at<s32>(local22, 24));
    local2.address = addressOf(string5);
    auto* object = as<Object_12>(advance(self, s32(addressOf(string5)) * 12));
    const s32 value_1FE4 = g_E188A8->field_1FE4;
    auto* string6 = &object->field_20;
    if (value_1FE4 != 2) {
        if (value_1FE4 != 1 || at<s32>(local22, 40) != value_1FE4) return;
        char* p = pointer<char>(at<s32>(string6->characters.get(), 0));
        for (;;) {
            if (p == string6->characters.get()) return;
            if (at<s32>(p, 20) == at<s32>(local22, 36) && exe::NativeString_EqualsInsensitive(at<s32>(p, 12), advance(local22, 28))) break;
            p = pointer<char>(at<s32>(p, 0));
        }
        const s32 value = at<u16>(local22, 44);
        Object_7* object2{};
        if (value >= g_F89A10) {
            object2 = pointer<Object_7>(at<s32>(g_F89AA8, (value - g_F89A60) * 16 + 12));
        }
        else {
            object2 = pointer<Object_7>(at<s32>(g_F89A54, (value - g_F89A0C) * 16 + 12));
        }
        exe::PowerUpManager_UseItem(self, p + 8, local2, object2);
        return;
    }
    const s32 value2 = at<s32>(local22, 40);
    Object_39 local{};
    PowerupSlotRecord powerupSlotRecord{};
    Object_43* object_43{};
    HudPowerupManagerScreen* hudPowerupManagerScreen_C0{};
    switch (value2) {
    case 0:
        break;
    case 1: case 2: case 4: {
        char* p2 = pointer<char>(at<s32>(string6->characters.get(), 0));
        local.field_4.address = addressOf(p2);
        local.field_0.address = addressOf(string6);
        for (;;) {
            if (p2 == string6->characters.get()) {
                local.field_4.address = addressOf(p2);
                return;
            }
            if (at<s32>(p2, 20) == at<s32>(local22, 36) && exe::NativeString_EqualsInsensitive(at<s32>(p2, 12), advance(local22, 28))) break;
            p2 = pointer<char>(at<s32>(p2, 0));
        }
        const s32 value3 = at<s32>(local22, 40);
        local.field_4.address = addressOf(p2);
        if (value3 != 1) {
            if (value3 == 2) {
                exe::PowerUpManager_RemoveItem(self, exe::function_8E57C0(&local));
                object_43 = g_E198C4.get();
                if (object_43) {
                    hudPowerupManagerScreen_C0 = object_43->hudPowerupManagerScreen_C0.get();
                    if (hudPowerupManagerScreen_C0->field_5 == 0) return;
                    exe::HudPowerupManagerScreen_RebuildLists(hudPowerupManagerScreen_C0);
                }
                return;
            }
            if (value3 != 4) {
                object_43 = g_E198C4.get();
                if (object_43) {
                    hudPowerupManagerScreen_C0 = object_43->hudPowerupManagerScreen_C0.get();
                    if (hudPowerupManagerScreen_C0->field_5 == 0) return;
                    exe::HudPowerupManagerScreen_RebuildLists(hudPowerupManagerScreen_C0);
                }
                return;
            }
            auto* result = exe::function_8E57F0(&local);
            String* string7 = pointer<String>(at<s32>(local22, 24));
            auto* child_4 = result->field_4.get();
            local.field_8 = at<u16>(local22, 44);
            local.field_0.address = addressOf(string7);
            local.field_4.address = addressOf(child_4);
            exe::TMPL_Array12_PushBack(&self->field_140, &local);
            object_43 = g_E198C4.get();
            if (object_43) {
                hudPowerupManagerScreen_C0 = object_43->hudPowerupManagerScreen_C0.get();
                if (hudPowerupManagerScreen_C0->field_5 == 0) return;
                exe::HudPowerupManagerScreen_RebuildLists(hudPowerupManagerScreen_C0);
            }
            return;
        }
        String* string8 = pointer<String>(at<s32>(p2, 12));
        local2.address = addressOf(string8);
        exe::PowerupSlotRecord_StartCooldown(&powerupSlotRecord, string8);
        auto* subscript = exe::STL_Map_Subscript(&object->field_14C, &local2);
        const s32 value_4 = powerupSlotRecord.field_4;
        subscript->field_0 = powerupSlotRecord.pending0;
        const s32 readyTime0c = powerupSlotRecord.readyTime0c;
        subscript->field_4 = value_4;
        const s32 endTime10 = powerupSlotRecord.endTime10;
        subscript->field_8 = readyTime0c;
        const s32 value_10 = powerupSlotRecord.field_10;
        subscript->field_C = endTime10;
        const s32 value_14 = powerupSlotRecord.field_14;
        subscript->field_10 = value_10;
        subscript->field_14 = value_14;
        if (at<s32>(p2, 20) <= 0) {
            object_43 = g_E198C4.get();
            if (object_43) {
                hudPowerupManagerScreen_C0 = object_43->hudPowerupManagerScreen_C0.get();
                if (hudPowerupManagerScreen_C0->field_5 == 0) return;
                exe::HudPowerupManagerScreen_RebuildLists(hudPowerupManagerScreen_C0);
            }
            return;
        }
        auto* p3 = &exe::function_8E57F0(&local)->field_C;
        --*p3;
        object_43 = g_E198C4.get();
        if (object_43) {
            hudPowerupManagerScreen_C0 = object_43->hudPowerupManagerScreen_C0.get();
            if (hudPowerupManagerScreen_C0->field_5 == 0) return;
            exe::HudPowerupManagerScreen_RebuildLists(hudPowerupManagerScreen_C0);
        }
        return;
    }
    case 3: {
        exe::PowerUpManager_FindClassByName(g_F88C30, advance(local22, 28));
        break;
    }
    default: {
        return;
    }
    }
    struct { PowerupItem part; u8 rest[8]; } powerupItem_{};
    PowerupItem& powerupItem = powerupItem_.part;
    exe::function_8EC420(string6, exe::PowerupItem_Construct(&powerupItem));
    exe::STL_List_Clear(&powerupItem.modifiers);
    auto* characters = string6->characters.get();
    const s32 value4 = at<s32>(characters, 4);
    exe::PowerupItem_InitFromMessage67(value4 + 8, local22);
    String string2{};
    exe::NativeString_Assign(&string2, kText_pup_gain);
    auto* characters2 = string6->characters.get();
    const s32 value5 = at<s32>(characters2, 4);
    exe::WarningManager_ReportPowerup(g_F8A0C4, local2, value5 + 8, &string2);
    string2.destroy();
    String string3{};
    exe::NativeString_Assign(&string3, kText_PUM1STGET);
    const bool hasHintBeenShown = exe::AwardTracker_HasHintBeenShown(exe::AwardTracker_GetSingleton(0), &string3);
    auto* characters3 = string3.characters.get();
    const bool yes = !hasHintBeenShown;
    if (characters3) {
        SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(string3.length + 1);
        auto* singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters3, sizedStoragePool, 1);
    }
    if (!yes) {
        object_43 = g_E198C4.get();
        if (object_43) {
            hudPowerupManagerScreen_C0 = object_43->hudPowerupManagerScreen_C0.get();
            if (hudPowerupManagerScreen_C0->field_5 == 0) return;
            exe::HudPowerupManagerScreen_RebuildLists(hudPowerupManagerScreen_C0);
        }
        return;
    }
    String string4{};
    exe::NativeString_Assign(&string4, kText_PUM1STGET);
    exe::AwardTracker_TriggerHint(exe::AwardTracker_GetSingleton(0), &string4, 0);
    exe::NativeString_DestroyStorage(&string4);
    object_43 = g_E198C4.get();
    if (object_43) {
        hudPowerupManagerScreen_C0 = object_43->hudPowerupManagerScreen_C0.get();
        if (hudPowerupManagerScreen_C0->field_5 == 0) return;
        exe::HudPowerupManagerScreen_RebuildLists(hudPowerupManagerScreen_C0);
    }
}

// 8EF7C0
SpawnSpec* SpawnSpec_SetField0C_Provisional(SpawnSpec* self, s32 value) {
    self->field_C = value;
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::mission::function_8E6530), "auto_mission", "function_8E6530", GAME_MEMBER(function_8E6530)},
    {EXE_ROW(fn::app::BSP_PowerupModifier_InitFromMessage68), "auto_mission", "PowerupModifier_InitFromMessage68", GAME_MEMBER(PowerupModifier_InitFromMessage68)},
    {EXE_ROW(fn::camera::BSP_PowerUpManager_OnPowerupBindingMessage), "auto_mission", "PowerUpManager_OnPowerupBindingMessage", GAME_MEMBER(PowerUpManager_OnPowerupBindingMessage)},
    {EXE_ROW(fn::mission::fn_8E7DA0), "auto_mission", "function_8E7DA0", GAME_MEMBER(function_8E7DA0)},
    {EXE_ROW(fn::mission::function_8E8370), "auto_mission", "function_8E8370", GAME_MEMBER(function_8E8370)},
    {EXE_ROW(fn::mission::function_8E90A0), "auto_mission", "function_8E90A0", GAME_MEMBER(function_8E90A0)},
    {EXE_ROW(fn::mission::fn_8E99F0), "auto_mission", "function_8E99F0", GAME_MEMBER(function_8E99F0)},
    {EXE_ROW(fn::mission::fn_8EBBE0), "auto_mission", "function_8EBBE0", GAME_STDCALL(function_8EBBE0)},
    {EXE_ROW(fn::mission::fn_8EC050), "auto_mission", "function_8EC050", GAME_MEMBER(function_8EC050)},
    {EXE_ROW(fn::mission::PowerupConfig_Destruct), "auto_mission", "PowerupConfig_Destruct", GAME_MEMBER(PowerupConfig_Destruct)},
    {EXE_ROW(fn::other::BSP_PowerUpManager_OnPowerupMessage), "auto_mission", "PowerUpManager_OnPowerupMessage", GAME_MEMBER(PowerUpManager_OnPowerupMessage)},
    {EXE_ROW(fn::other::BSP_SpawnSpec_SetField0C_Provisional), "auto_mission", "SpawnSpec_SetField0C_Provisional", GAME_MEMBER(SpawnSpec_SetField0C_Provisional)},
};
extern "C" const x32::Fn k3a_008E6B10 = GAME_MEMBER(PowerupModifier_InitFromMessage68); extern "C" void k3_008E6B10(x32::Cpu& c) { k3a_008E6B10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008E6D30 = GAME_MEMBER(PowerUpManager_OnPowerupBindingMessage); extern "C" void k3_008E6D30(x32::Cpu& c) { k3a_008E6D30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008E7DA0 = GAME_MEMBER(function_8E7DA0); extern "C" void k3_008E7DA0(x32::Cpu& c) { k3a_008E7DA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008E99F0 = GAME_MEMBER(function_8E99F0); extern "C" void k3_008E99F0(x32::Cpu& c) { k3a_008E99F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008EBBE0 = GAME_STDCALL(function_8EBBE0); extern "C" void k3_008EBBE0(x32::Cpu& c) { k3a_008EBBE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008EC050 = GAME_MEMBER(function_8EC050); extern "C" void k3_008EC050(x32::Cpu& c) { k3a_008EC050(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008EE020 = GAME_MEMBER(PowerUpManager_OnPowerupMessage); extern "C" void k3_008EE020(x32::Cpu& c) { k3a_008EE020(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008EF7C0 = GAME_MEMBER(SpawnSpec_SetField0C_Provisional); extern "C" void k3_008EF7C0(x32::Cpu& c) { k3a_008EF7C0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
