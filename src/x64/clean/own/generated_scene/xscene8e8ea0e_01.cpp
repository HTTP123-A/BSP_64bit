// xscene8e8ea0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xscene8e8ea0e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscene8e8ea0e {
namespace {
// 8E8EA0
// to polish: block left with break
Object_2* function_8E8EA0(Length_error_std* self, Object_2* object, u32 arg2, Object_3* object2, Object_4* object3) {
    if (self->field_8 >= game::exe::var::rsrc::rsrc_115B1E4) {
        CharacterString characterString{};
        characterString.field_18 = 15;
        characterString.field_14 = 0;
        characterString.field_4 = 0;
        exe::CharacterString_AssignCounted(&characterString, kText_map_set_T_too_long, 19);
        struct { Logic_error_std part; u8 rest[36]; } logic_error_std_{};
        Logic_error_std& logic_error_std = logic_error_std_.part;
        exe::NativeLegacyLogicError_Construct(&logic_error_std, &characterString);
        logic_error_std.field_0 = kTable_length_error_std;
        exe::throwException(&logic_error_std, s32(game::exe::var::rdata::rdata_D83F98));
    }
    auto* child_4 = self->field_4.get();
    auto* buyNode = exe::STL_PowerupClassMap_BuyNode(child_4, object2, child_4, object3, 0);
    auto* child_42 = self->field_4.get();
    ++self->field_8;
    if (object2 == child_42) {
        child_42->field_4.address = addressOf(buyNode);
        self->field_4->field_0.address = addressOf(buyNode);
        self->field_4->field_8.address = addressOf(buyNode);
    }
    else if (u8(arg2) == 0) {
        object2->field_8.address = addressOf(buyNode);
        auto* child_43 = self->field_4.get();
        if (object2 == child_43->field_8.get()) child_43->field_8.address = addressOf(buyNode);
    }
    else {
        object2->field_0.address = addressOf(buyNode);
        auto* child_44 = self->field_4.get();
        if (object2 == child_44->field_0.get()) child_44->field_0.address = addressOf(buyNode);
    }
    auto* p = &buyNode->field_4;
    auto* child_45 = buyNode;
    Object_3* child_47{};
    Object_3* child_48{};
    Object_3* p2{};
    Object_3* child_8{};
    Object_3* child_0{};
    Object_3* child_49{};
    Object_3* child_46{};
    Object_3* child_82{};
    while (child_45->field_4->field_F8 == 0) {
        do {
            p2 = (*p).get();
            child_48 = p2->field_4.get();
            if (p2 == child_48->field_0.get()) {
                child_8 = child_48->field_8.get();
                if (child_8->field_F8 != 0) {
                    if (child_45 == p2->field_8.get()) {
                        exe::function_8E5360(self, p2);
                    }
                    else {
                        p2 = child_45;
                    }
                    p2->field_4->field_F8 = 1;
                    p2->field_4->field_4->field_F8 = 0;
                    exe::function_8E3D50(self, p2->field_4->field_4);
                    child_45 = p2;
                    break;
                }
            }
            else {
                child_8 = child_48->field_0.get();
                if (child_8->field_F8 != 0) {
                    if (child_45 == p2->field_0.get()) {
                        exe::function_8E3D50(self, p2);
                    }
                    else {
                        p2 = child_45;
                    }
                    p2->field_4->field_F8 = 1;
                    p2->field_4->field_4->field_F8 = 0;
                    child_46 = p2->field_4->field_4.get();
                    child_82 = child_46->field_8.get();
                    child_46->field_8.address = child_82->field_0.address;
                    child_0 = child_82->field_0.get();
                    if (child_0->field_F9 == 0) child_0->field_4.address = addressOf(child_46);
                    child_82->field_4.address = child_46->field_4.address;
                    child_49 = self->field_4.get();
                    if (child_46 == child_49->field_4.get()) {
                        child_49->field_4.address = addressOf(child_82);
                    }
                    else {
                        child_47 = child_46->field_4.get();
                        if (child_46 == child_47->field_0.get()) {
                            child_47->field_0.address = addressOf(child_82);
                        }
                        else {
                            child_47->field_8.address = addressOf(child_82);
                        }
                    }
                    child_82->field_0.address = addressOf(child_46);
                    child_46->field_4.address = addressOf(child_82);
                    child_45 = p2;
                    break;
                }
            }
            p2->field_F8 = 1;
            child_8->field_F8 = 1;
            (*p)->field_4->field_F8 = 0;
            child_45 = (*p)->field_4.get();
        } while (false);
        p = &child_45->field_4;
    }
    self->field_4->field_4->field_F8 = 1;
    object->field_4.address = addressOf(buyNode);
    object->length_error_std_0.address = addressOf(self);
    return object;
}

// 8E9810
Object_7* function_8E9810(Length_error_std* self, Object_7* object, Object_4* object2) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    bool yes{};
    u32 value{};
    if (child_42->field_F9 == 0) {
        value = 1u;
        for (;;) {
            s32 stricmp{};
            if (object2->field_0 == 0) {
                stricmp = child_42->field_C.field_0 != 0 ? -1 : 0;
            }
            else if (child_42->field_C.field_0 == 0) {
                stricmp = 1;
            }
            else {
                stricmp = exe::stricmp(object2->field_4, child_42->field_C.field_4);
            }
            yes = stricmp < 0;
            value = (value & 0xFFFFFF00u) | yes;
            auto* object3 = !yes ? child_42->field_8.get() : child_42->field_0.get();
            if (object3->field_F9 != 0) break;
            child_42 = object3;
        }
    }
    else {
        yes = true;
        child_42 = child_4;
        value = 1u;
    }
    Object_2 local{};
    local.field_4.address = addressOf(child_42);
    local.length_error_std_0.address = addressOf(self);
    Object_3* child_43{};
    if (!yes) {
        child_43 = child_42;
    }
    else {
        if (child_42 == self->field_4->field_0.get()) {
            auto* result = exe::function_8E8EA0(self, &local, 1, child_42, object2);
            auto* length_error_std_0 = result->length_error_std_0.get();
            object->field_4.address = result->field_4.address;
            object->field_8 = 1;
            object->length_error_std_0.address = addressOf(length_error_std_0);
            return object;
        }
        exe::function_8E4070(&local);
        child_43 = local.field_4.get();
    }
    if (!exe::NativeString_LessCaseInsensitive(&child_43->field_C, object2)) {
        auto* length_error_std_02 = local.length_error_std_0.get();
        object->field_4.address = addressOf(child_43);
        object->field_8 = 0;
        object->length_error_std_0.address = addressOf(length_error_std_02);
        return object;
    }
    auto* result2 = exe::function_8E8EA0(self, &local, value, child_42, object2);
    auto* length_error_std_03 = result2->length_error_std_0.get();
    object->field_4.address = result2->field_4.address;
    object->field_8 = 1;
    object->length_error_std_0.address = addressOf(length_error_std_03);
    return object;
}

// 8E9A70
void CommandBuildingPowerupBinding_Destruct(CommandBuildingPowerupBinding* self) {
    self->field_0 = kTable_CommandBuildingPowerupBinding;
    if (self->field_8 && g_F88C30) {
        self->field_8.address = 0;
        exe::PowerUpManager_RemoveItemsBoundTo(g_F88C30, self);
        exe::Observer_UnregisterPairIfRegistered(self->observer_4, g_F88C30);
    }
}

// 8EA780
Object_2* function_8EA780(Length_error_std* self, Object_2* object, Length_error_std* length_error_std, Object_3* object2, Object_4* object3) {
    Object_2& local2 = argumentObject<Object_2>(2);
    if (self->field_8 == 0u) {
        exe::function_8E8EA0(self, object, 1, self->field_4, local2.field_8);
        return object;
    }
    auto* child_0 = self->field_4->field_0.get();
    auto* length_error_std_0 = local2.length_error_std_0.get();
    ::game::checked::checkIteratorOwner(addressOf(length_error_std_0), addressOf(self));
    auto* child_4 = local2.field_4.get();
    Object_7 local{};
    Object_4* child_8{};
    if (child_4 == child_0) {
        child_8 = local2.field_8.get();
        if (exe::NativeString_LessCaseInsensitive(child_8, &child_4->field_C)) {
            exe::function_8E8EA0(self, object, 1, child_4, child_8);
            return object;
        }
    }
    else {
        auto* child_42 = self->field_4.get();
        ::game::checked::checkIteratorOwner(addressOf(length_error_std_0), addressOf(self));
        child_8 = local2.field_8.get();
        if (child_4 == child_42) {
            if (exe::NativeString_LessCaseInsensitive(&self->field_4->field_8->field_C, child_8)) {
                exe::function_8E8EA0(self, object, 0, self->field_4->field_8, child_8);
                return object;
            }
        }
        else {
            if (exe::NativeString_LessCaseInsensitive(child_8, &child_4->field_C)) {
                local2.length_error_std_0.address = addressOf(length_error_std_0);
                local2.field_4.address = addressOf(child_4);
                exe::function_8E4070(&local2);
                if (exe::NativeString_LessCaseInsensitive(&local2.field_4->field_C, child_8)) {
                    auto* child_43 = local2.field_4.get();
                    if (child_43->field_8->field_F9 == 0) {
                        exe::function_8E8EA0(self, object, 1, child_4, child_8);
                        return object;
                    }
                    exe::function_8E8EA0(self, object, 0, child_43, child_8);
                    return object;
                }
            }
            if (exe::NativeString_LessCaseInsensitive(&child_4->field_C, child_8)) {
                auto* child_44 = self->field_4.get();
                local2.length_error_std_0.address = addressOf(length_error_std_0);
                local2.field_4.address = addressOf(child_4);
                local.field_4.address = addressOf(child_44);
                local.length_error_std_0.address = addressOf(self);
                exe::function_8E4110(&local2);
                const bool result = exe::function_8E39D0(&local2, &local);
                auto* child_45 = local2.field_4.get();
                if (result || exe::NativeString_LessCaseInsensitive(child_8, &child_45->field_C)) {
                    if (child_4->field_8->field_F9 == 0) {
                        exe::function_8E8EA0(self, object, 1, child_45, child_8);
                        return object;
                    }
                    exe::function_8E8EA0(self, object, 0, child_4, child_8);
                    return object;
                }
            }
        }
    }
    auto* result2 = exe::function_8E9810(self, &local, child_8);
    object->length_error_std_0.address = result2->length_error_std_0.address;
    object->field_4.address = result2->field_4.address;
    return object;
}

// 8EB4A0
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list); moved to tools/_retired/laneF_gen
void enter_8EB4A0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word1E8 = memory<u32>(entry - 0x1E8), &word1EC = memory<u32>(entry - 0x1EC), &word1F0 = memory<u32>(entry - 0x1F0), &word1F4 = memory<u32>(entry - 0x1F4);
    u32 &word1F8 = memory<u32>(entry - 0x1F8), &word1FC = memory<u32>(entry - 0x1FC), &word200 = memory<u32>(entry - 0x200);
    eax = memory<u32>(x32::g_fs);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::BSP_PowerupClassMap_LookupOrInsert;
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word1E8 = ebp;
    ebp = arg1;
    word1EC = esi;
    word1F0 = edi;
    word1F4 = ebp;
    esi = ecx;
    enter(c, entry - 0x1F4, game::exe::fn::other::STL_PowerupClassMap_LowerBound, game::exe::fn::other::BSP_PowerupClassMap_LookupOrInsert + 0x2D);  // STL_PowerupClassMap_LowerBound
    { const u32 result = u32(esi); zero = result == 0; }
    edi = eax;
    if (!zero) goto at8EB4D8;
    enter(c, entry - 0x1F0, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_PowerupClassMap_LookupOrInsert + 0x38);  // LIBCRT_unmatched_00bf6713
at8EB4D8:
    if (edi == memory<u32>(esi + 4)) goto at8EB4ED;
    eax = edi + 0xC;
    word1F4 = eax;
    word1F8 = ebp;
    ecx = esi;
    enter(c, entry - 0x1F8, game::exe::fn::other::BSP_NativeString_LessCaseInsensitive, game::exe::fn::other::BSP_PowerupClassMap_LookupOrInsert + 0x49);  // NativeString_LessCaseInsensitive
    if (u8(eax) == 0) goto at8EB553;
at8EB4ED:
    ecx = entry - 0x1DC;
    enter(c, entry - 0x1F0, game::exe::fn::other::BSP_PowerupClass_Construct, game::exe::fn::other::BSP_PowerupClassMap_LookupOrInsert + 0x56);  // PowerupClass_Construct
    word1F4 = eax;
    word1F8 = ebp;
    ecx = entry - 0xF8;
    word4 = 0;
    enter(c, entry - 0x1F8, game::exe::fn::other::STL_PowerupClassPair_Construct, game::exe::fn::other::BSP_PowerupClassMap_LookupOrInsert + 0x6F);  // STL_PowerupClassPair_Construct
    word1F4 = eax;
    word1F8 = edi;
    word1FC = esi;
    ecx = entry - 0x1E4;
    word200 = ecx;
    ecx = esi;
    part<u8>(word4, 0) = u8(1);
    enter(c, entry - 0x200, game::exe::fn::scene::fn_8EA780, game::exe::fn::other::BSP_PowerupClassMap_LookupOrInsert + 0x86);
    esi = memory<u32>(eax);
    edi = memory<u32>(eax + 4);
    ecx = entry - 0xF8;
    part<u8>(word4, 0) = u8(0);
    enter(c, entry - 0x1F0, game::exe::fn::other::STL_PowerupClassPair_Destroy, game::exe::fn::other::BSP_PowerupClassMap_LookupOrInsert + 0x9F);  // STL_PowerupClassPair_Destroy
    ecx = entry - 0x1DC;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0x1F0, game::exe::fn::other::BSP_PowerupClass_Destroy, game::exe::fn::other::BSP_PowerupClassMap_LookupOrInsert + 0xB3);  // PowerupClass_Destroy
at8EB553:
    if (esi != 0) goto at8EB55C;
    enter(c, entry - 0x1F0, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_PowerupClassMap_LookupOrInsert + 0xBC);  // LIBCRT_unmatched_00bf6713
at8EB55C:
    if (edi != memory<u32>(esi + 4)) goto at8EB566;
    enter(c, entry - 0x1F0, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_PowerupClassMap_LookupOrInsert + 0xC6);  // LIBCRT_unmatched_00bf6713
at8EB566:
    ecx = wordC;
    eax = edi + 0x14;
    edi = word1F0;
    esi = word1EC;
    ebp = word1E8;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 8; return;
}

// 8EB710
void PowerUpManager_BroadcastCommandBuildingBindings() {
    if (g_E188A8->field_1FE4 != 1) return;
    struct { Object_11 part; u8 rest[12]; } local_{};
    Object_11& local = local_.part;
    exe::SessionMessage69_Construct(&local.field_4);
    auto* child_16C = g_E188A8->field_19CC->field_16C.get();
    while (child_16C) {
        auto* child_8 = child_16C->field_8.get();
        if (child_8->field_760 != 0) {
            local.field_0 = child_8->field_174;
            exe::function_7265E0(&local.field_1C, &local);
            exe::STL_CheckedNativeStringVector_Append(&local.field_2C, child_8->field_760);
        }
        child_16C = child_16C->field_4.get();
    }
    exe::function_76A9F0(&g_E188A8->field_1EF0, &local.field_4, 0);
    exe::SessionMessage69_Destroy(&local.field_4);
}

// 8EC420
void function_8EC420(Length_error_std* self, s32 arg1) {
    auto* child_4 = self->field_4.get();
    auto* result = exe::function_8EBBE0(child_4, child_4->field_4, arg1);
    exe::function_8E7E10(self, 1);
    child_4->field_4.address = addressOf(result);
    result->field_4->field_0.address = addressOf(result);
}

// 8EC460
s32 PowerupRandomNameMap_LookupOrInsert(PowerupRandomNameMap* self, Object_4* key) {
    s32 lowerBound = exe::STL_NameVectorMap_LowerBound(self, key);
    u32 local[2]{};
    Object_18 local2{};
    u32 local3[6]{};
    ::game::checked::checkIterator(self != nullptr);
    if (lowerBound == self->field_4 || exe::NativeString_LessCaseInsensitive(key, lowerBound + 12)) {
        local2.field_4 = 0;
        local2.field_8 = 0;
        local2.field_C = 0;
        auto* result = exe::function_8EC0D0(self, local, self, lowerBound, exe::STL_PowerupRandomNameMapValue_Construct(local3, key, &local2));
        self = result->powerupRandomNameMap_0.get();
        lowerBound = result->field_4;
        exe::STL_PowerupRandomNameMapValue_Destroy(local3);
        const s32 value_4 = local2.field_4;
        if (value_4 != 0) {
            exe::STL_NativeStringRange_Destroy(value_4, local2.field_8, &local2, key);
            exe::free(value_4);
        }
    }
    ::game::checked::checkIteratorNode(addressOf(self), lowerBound);
    return lowerBound + 20;
}

// 8ED4B0
void CommandBuildingPowerupBinding_GrantToOwner(CommandBuildingPowerupBinding* self, CommandBuildingPowerupBinding* commandBuildingPowerupBinding) {
    if (g_E0C978 != 0 && g_E188A8->field_1FE4 != 2 && commandBuildingPowerupBinding->field_8) {
        auto* observer_4 = as<Unit>(commandBuildingPowerupBinding->observer_4.get());
        const u32 lossCountingSlot = exe::Unit_LossCountingSlot(observer_4);
        if (lossCountingSlot <= 7u) {
            struct { PowerupItem part; u8 rest[44]; } powerupItem_{};
            PowerupItem& powerupItem = powerupItem_.part;
            const s32 construct = exe::PowerupItem_Construct(&powerupItem);
            auto* length_error_std = &self->items_20[s32(lossCountingSlot)];
            exe::function_8EC420(length_error_std, construct);
            exe::STL_List_Clear(&powerupItem.modifiers);
            auto* result = exe::function_8E5ED0(length_error_std);
            result->field_4.address = commandBuildingPowerupBinding->field_8.address;
            result->commandBuildingPowerupBinding_8.address = addressOf(commandBuildingPowerupBinding);
            const s32 value = observer_4->side == 2 ? kText_pup_lost : kText_pup_gain;
            String string{};
            exe::NativeString_Assign(&string, value);
            exe::WarningManager_ReportPowerup(g_F8A0C4, lossCountingSlot, result, &string);
            exe::NativeString_DestroyStorage(&string);
            exe::PowerUpManager_RefreshHudIfShown();
            if (g_E188A8->field_1FE4 == 1) {
                const s32 constructFromClass = exe::SessionMessage67_ConstructFromClass(&powerupItem.field_1C, lossCountingSlot, result, 0, observer_4, 0);
                exe::function_76A9F0(&g_E188A8->field_1EF0, constructFromClass, 0);
                exe::SessionMessage67_Destroy(&powerupItem.field_1C);
            }
            if (commandBuildingPowerupBinding->field_8->field_8 == 3) exe::PowerUpManager_UseItem(self, result, lossCountingSlot, observer_4);
        }
    }
}

// 8ED720
// to polish: block left with break
void CommandBuildingPowerupBinding_InitFromProperties(CommandBuildingPowerupBinding* self, Object_27* object) {
    const s32 value_1FE4 = g_E188A8->field_1FE4;
    if (value_1FE4 != 0 && value_1FE4 != 1) {
        self->field_8.address = 0;
        return;
    }
    if (object->field_4 == 1) {
        String string{};
        String string2{};
        String string3{};
        String string4{};
        String string5{};
        char* characters{};
        char* characters2{};
        s32 length2{};
        do {
            exe::NativeString_Assign(&string2, exe::SceneProperty_GetStringValue(exe::ScenePropertyBag_Find(object->scenePropertyBag_8, kText_PowerupClassID)));
            string4.length = 0;
            string4.characters.address = 0;
            characters = string2.characters.get();
            length2 = string2.length;
            if (characters) {
                const s32 strstr = exe::strstr(characters, s32(game::exe::var::rdata::rdata_CF5980));
                if (strstr != 0 && strstr - s32(addressOf(characters)) > 0) {
                    if (length2 == 0) {
                        characters2 = nullptr;
                    }
                    else {
                        s32 value = 0;
                        s32 value2{};
                        s32 value3{};
                        do {
                            do {
                                if (length2 == 0) {
                                    value3 = -1;
                                }
                                else {
                                    if (value >= 0) {
                                        if (u32(value) > u32(length2)) {
                                            value3 = -1;
                                            break;
                                        }
                                        value2 = value;
                                    }
                                    else {
                                        value2 = 0;
                                    }
                                    value3 = exe::strcspn(string2.characters.get() + value2, s32(game::exe::var::rdata::rdata_D16288)) + value2;
                                    if (value3 == length2) value3 = -1;
                                }
                            } while (false);
                            if (value < value3 && value3 != -1) {
                                exe::NativeString_Substring(&string2, &string3, value, value3 - value);
                                exe::NativeString_TrimLeftSet(&string3, kText_x);
                                exe::NativeString_TrimRightSet(&string3, kText_x);
                                exe::NativeString_CopyConstruct(&string, &string3);
                                exe::NativeString_AssignHeader(&string4, exe::Powerup_PickFromBracketList_Provisional(g_F88C30, &string5, string.length, string.characters));
                                string5.destroy();
                                auto* classByName = exe::PowerUpManager_FindClassByName(g_F88C30, &string4);
                                self->field_8.address = addressOf(classByName);
                                if (classByName) {
                                    exe::CommandBuildingPowerupBinding_GrantToOwner(g_F88C30, self);
                                    exe::Observer_RegisterPair(self->observer_4, g_F88C30);
                                }
                                string3.destroy();
                            }
                            value = value3 + 1;
                        } while (u32(value) < u32(length2));
                        characters2 = string4.characters.get();
                    }
                    characters = string2.characters.get();
                    break;
                }
            }
            auto* classByName2 = exe::PowerUpManager_FindClassByName(g_F88C30, &string2);
            self->field_8.address = addressOf(classByName2);
            if (!classByName2) {
                characters2 = nullptr;
            }
            else {
                exe::CommandBuildingPowerupBinding_GrantToOwner(g_F88C30, self);
                exe::Observer_RegisterPair(self->observer_4, g_F88C30);
                characters2 = nullptr;
            }
        } while (false);
        if (characters2) {
            const s32 value4 = string4.length + 1;
            auto* singleton = exe::SizedStoragePool_GetSingleton(0);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters2, value4, 1);
        }
        if (characters) {
            auto* singleton2 = exe::SizedStoragePool_GetSingleton(0);
            exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters, length2 + 1, 1);
        }
    }
}

// 8EE670
s32 SceneTokenizer_DecodeQuotedStringFragment(SceneTokenizer* self) {
    if (!self) {
        g_F88C50 = addressOf(self);
        return s32(game::exe::var::data::data_F88C50);
    }
    s32 base = self->base;
    Object_31* object{};
    if (u8(base) == 0) {
        object = pointer<Object_31>(game::exe::var::data::data_F88C50);
    }
    else {
        object = pointer<Object_31>(game::exe::var::data::data_F88C50);
        do {
            if (u8(base) == 92) {
                const s32 value = s8(self->field_1);
                self = advance(self, 2);
                if (value == 92) {
                    object->field_0 = 92;
                    object = advance(object, 1);
                }
                else if (value == 110) {
                    object->field_0 = 10;
                    object = advance(object, 1);
                }
                else if (value == 113) {
                    object->field_0 = 34;
                    object = advance(object, 1);
                }
            }
            else {
                object->field_0 = u8(base);
                object = advance(object, 1);
                self = advance(self, 1);
            }
            base = self->base;
        } while (u8(base) != 0);
    }
    object->field_0 = 0;
    return s32(game::exe::var::data::data_F88C50);
}

// 8EEF30
void function_8EEF30(Object_32* self, s32 extra, Object_32* object, u32, u32) {
    const s32 value = extra - s32(addressOf(self)) >> 2;
    const s32 value2 = s32(addressOf(object) - addressOf(self)) >> 2;
    s32 value3{};
    if (value == 0) {
        value3 = value2;
    }
    else {
        s32 value4 = value2;
        value3 = value;
        for (;;) {
            const s32 value5 = value4 % value3;
            if (value5 == 0) break;
            value4 = value3;
            value3 = value5;
        }
    }
    if (value3 < value2 && value3 > 0) {
        auto* object2 = self + value3;
        Object_32* object3{};
        s32 value6{};
        do {
            const s32 value_0 = object2->field_0;
            auto* object4 = object2 + value;
            if (object4 == object) object4 = self;
            if (object4 == object2) {
                object4 = object2;
            }
            else {
                auto* object5 = object2;
                for (;;) {
                    object5->field_0 = object4->field_0;
                    value6 = s32(addressOf(object) - addressOf(object4)) >> 2;
                    object3 = value >= value6 ? self + value - value6 : object4 + value;
                    if (object3 == object2) break;
                    object5 = object4;
                    object4 = object3;
                }
            }
            --value3;
            --object2;
            object4->field_0 = value_0;
        } while (value3 > 0);
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::fn_8E8EA0), "auto_scene", "function_8E8EA0", GAME_MEMBER(function_8E8EA0)},
    {EXE_ROW(fn::scene::fn_8E9810), "auto_scene", "function_8E9810", GAME_MEMBER(function_8E9810)},
    {EXE_ROW(fn::camera::BSP_CommandBuildingPowerupBinding_Destruct), "auto_scene", "CommandBuildingPowerupBinding_Destruct", GAME_MEMBER(CommandBuildingPowerupBinding_Destruct)},
    {EXE_ROW(fn::scene::fn_8EA780), "auto_scene", "function_8EA780", GAME_MEMBER(function_8EA780)},
    {EXE_ROW(fn::other::BSP_PowerupClassMap_LookupOrInsert), "auto_scene", "PowerupClassMap_LookupOrInsert", enter_8EB4A0},
    {EXE_ROW(fn::camera::BSP_PowerUpManager_BroadcastCommandBuildingBindi), "auto_scene", "PowerUpManager_BroadcastCommandBuildingBindings", GAME_STDCALL(PowerUpManager_BroadcastCommandBuildingBindings)},
    {EXE_ROW(fn::scene::fn_8EC420), "auto_scene", "function_8EC420", GAME_MEMBER(function_8EC420)},
    {EXE_ROW(fn::mission::variantsOf), "auto_scene", "PowerupRandomNameMap_LookupOrInsert", GAME_MEMBER(PowerupRandomNameMap_LookupOrInsert)},
    {EXE_ROW(fn::units::grantPowerUp), "auto_scene", "CommandBuildingPowerupBinding_GrantToOwner", GAME_MEMBER(CommandBuildingPowerupBinding_GrantToOwner)},
    {EXE_ROW(fn::camera::BSP_CommandBuildingPowerupBinding_InitFromProper), "auto_scene", "CommandBuildingPowerupBinding_InitFromProperties", GAME_MEMBER(CommandBuildingPowerupBinding_InitFromProperties)},
    {EXE_ROW(fn::scene::SceneTokenizer_DecodeQuotedStringFragment), "auto_scene", "SceneTokenizer_DecodeQuotedStringFragment", GAME_MEMBER(SceneTokenizer_DecodeQuotedStringFragment)},
    {EXE_ROW(fn::scene::function_8EEF30), "auto_scene", "function_8EEF30", GAME_REGISTERS(function_8EEF30)},
};
extern "C" const x32::Fn k3a_008EB710 = GAME_STDCALL(PowerUpManager_BroadcastCommandBuildingBindings); extern "C" void k3_008EB710(x32::Cpu& c) { k3a_008EB710(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008ED4B0 = GAME_MEMBER(CommandBuildingPowerupBinding_GrantToOwner); extern "C" void k3_008ED4B0(x32::Cpu& c) { k3a_008ED4B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008E8EA0 = GAME_MEMBER(function_8E8EA0); extern "C" void k3_008E8EA0(x32::Cpu& c) { k3a_008E8EA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008E9810 = GAME_MEMBER(function_8E9810); extern "C" void k3_008E9810(x32::Cpu& c) { k3a_008E9810(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008E9A70 = GAME_MEMBER(CommandBuildingPowerupBinding_Destruct); extern "C" void k3_008E9A70(x32::Cpu& c) { k3a_008E9A70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008EA780 = GAME_MEMBER(function_8EA780); extern "C" void k3_008EA780(x32::Cpu& c) { k3a_008EA780(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008EB4A0 = enter_8EB4A0; extern "C" void k3_008EB4A0(x32::Cpu& c) { k3a_008EB4A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008EC420 = GAME_MEMBER(function_8EC420); extern "C" void k3_008EC420(x32::Cpu& c) { k3a_008EC420(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008EC460 = GAME_MEMBER(PowerupRandomNameMap_LookupOrInsert); extern "C" void k3_008EC460(x32::Cpu& c) { k3a_008EC460(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
