// xmenu690cd0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenu690cd0e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenu690cd0e {
namespace {
// 690CD0
// to polish: block left with break
void AwardTracker_RebuildHintHistory(AwardTracker* self) {
    auto* object = &self->field_94;
    auto* object2 = as<Object_7>(advance(g_E188A8.get(), 1624));
    exe::function_4DCDB0(object, self->field_94.field_4->field_4);
    auto* child_4 = object->field_4.get();
    child_4->field_4.address = addressOf(child_4);
    auto* child_42 = object->field_4.get();
    object->field_8 = 0;
    child_42->field_0.address = addressOf(child_42);
    auto* child_43 = object->field_4.get();
    child_43->field_8.address = addressOf(child_43);
    auto* child_0 = object2->field_4->field_0.get();
    struct { String part; u8 rest[8]; } string_{};
    String& string = string_.part;
    at<s32>(&string, 12) = addressOf(child_0);
    Object_4 local{};
    Object_4 local2{};
    struct { Length_error_std part; u8 rest[4]; } length_error_std_{};
    Length_error_std& length_error_std = length_error_std_.part;
    s32 stricmp{};
    Object_4* object3{};
    Object_8* result{};
    Object_8* child_44{};
    for (;;) {
        if (child_0 == object2->field_4.get()) return;
        void* p = &child_0->field_8;
        void* p2 = &self->field_30;
        auto* result2 = exe::function_5FFB20(p2, p);
        if (result2->field_116 == 0) {
            checked::checkIterator(addressOf(child_0) != at<u32>(object2, 4));
            auto* result3 = exe::function_5FFB20(p2, p);
            string.length = 0;
            string.characters.address = 0;
            auto* string2 = &result3->field_8;
            string.assign(*string2);
            do {
                local2.field_C.address = object->field_4.address;
                result = exe::function_5FD120(object, &string);
                local.field_4.address = addressOf(result);
                checked::checkIterator(object != nullptr);
                child_44 = object->field_4.get();
                local.field_0.address = addressOf(object);
                if (result != child_44) {
                    if (string.length == 0) {
                        stricmp = result->field_C != 0 ? -1 : 0;
                    }
                    else {
                        if (result->field_C == 0) {
                            object3 = &local;
                            break;
                        }
                        stricmp = exe::stricmp(string.characters, result->field_10);
                    }
                    if (stricmp >= 0) {
                        object3 = &local;
                        break;
                    }
                }
                local2.field_4.address = object->field_4.address;
                local2.field_0.address = addressOf(object);
                object3 = &local2;
            } while (false);
            auto* child_45 = object3->field_4.get();
            checked::checkIteratorOwner(object3->field_0.address, addressOf(object));
            if (child_45 == local2.field_C.get()) {
                length_error_std.field_4.address = addressOf(exe::PooledStringList_AllocateSentinel());
                length_error_std.field_8 = 0;
                checked::checkIterator(addressOf(child_0) != at<u32>(object2, 4));
                auto* object4 = (*length_error_std.field_4.get()).get();
                auto* allocateCopy = exe::NativeRenderResourceAliasNode_AllocateCopy(object4, object4->field_4, p);
                exe::NativeAliasList_GrowCount(&length_error_std, 1);
                object4->field_4.address = addressOf(allocateCopy);
                (*allocateCopy->field_4.get()).address = addressOf(allocateCopy);
                auto* subscript = exe::STL_StringMapCI_Subscript(object, &string);
                if (subscript != &length_error_std) {
                    auto* child_46 = length_error_std.field_4.get();
                    local2.field_14.address = (*child_46).address;
                    exe::PooledStringList_ClearStorage(subscript);
                    exe::RenderAliasList_InsertRange(subscript, subscript, *subscript->field_4.get(), &length_error_std, local2.field_14, &length_error_std, child_46, self);
                }
                exe::PooledStringList_ClearStorage(&length_error_std);
                exe::free(length_error_std.field_4);
                length_error_std.field_4.address = 0;
            }
            else {
                checked::checkIterator(addressOf(child_0) != at<u32>(object2, 4));
                auto* subscript2 = exe::STL_StringMapCI_Subscript(object, &string);
                auto* object5 = (*subscript2->field_4.get()).get();
                auto* allocateCopy2 = exe::NativeRenderResourceAliasNode_AllocateCopy(object5, object5->field_4, p);
                exe::NativeAliasList_GrowCount(subscript2, 1);
                object5->field_4.address = addressOf(allocateCopy2);
                (*allocateCopy2->field_4.get()).address = addressOf(allocateCopy2);
            }
            string.destroy();
            child_0 = pointer<Object_9>(at<s32>(&string, 12));
        }
        checked::checkIterator(addressOf(child_0) != at<u32>(object2, 4));
        child_0 = child_0->field_0.get();
        at<s32>(&string, 12) = addressOf(child_0);
    }
}

// 690FB0
void HudPauseScreen_HintMapPair(HudPauseScreen* self, s32 arg1, s32 arg2) {
    exe::function_5FE8B0(exe::STL_StringMapCI_Subscript(&self->scrollButton, arg1), arg2);
}

// 692FD0
// to polish: block left with break, long
void AwardTracker_UpdateZoneFirstGetHints(AwardTracker* self) {
    auto* entityPose = g_E188D8.get();
    if (entityPose && callVirtual<bool>(entityPose, 23, {6})) {
        String string2{};
        String string3{};
        u32 value{};
        u32 value2{};
        do {
            exe::NativeString_Assign(&string2, kText_LANDING1STGET);
            if (!exe::AwardTracker_HasHintBeenShown(exe::AwardTracker_GetSingleton(0), &string2)) {
                value2 = 1u;
            }
            else {
                exe::NativeString_Assign(&string3, kText_CAPTURE1STGET);
                if (exe::AwardTracker_HasHintBeenShown(exe::AwardTracker_GetSingleton(0), &string3)) {
                    value2 = 3u;
                    value = 65536u;
                    break;
                }
                value2 = 3u;
            }
            value = 0u;
        } while (false);
        if (value2 & 2) {
            auto* characters = string3.characters.get();
            value2 &= 0xFDu;
            if (characters) {
                const s32 value3 = string3.length + 1;
                auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
                exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value3, 1);
            }
        }
        if (value2 & 1) {
            auto* characters2 = string2.characters.get();
            value2 &= 0xFEu;
            if (characters2) {
                const s32 value4 = string2.length + 1;
                auto* singleton2 = exe::SizedStoragePool_GetSingleton(characters2);
                exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters2, value4, 1);
            }
        }
        if (u8(value >> 16) == 0) {
            auto* object_6 = g_E188A8.get();
            auto* child_16C = object_6->field_19CC->field_16C.get();
            u32 value5 = u16(value);
            String string{};
            if (child_16C) {
                auto* entityPose2 = g_E188D8.get();
                do {
                    auto* entityPose_8 = child_16C->entityPose_8.get();
                    if (entityPose_8->worldValid == 0) {
                        object_6 = exe::EntityPose_RefreshWorld(entityPose_8, object_6);
                        entityPose2 = g_E188D8.get();
                    }
                    EntityPose* entityPose3{};
                    if (entityPose2->worldValid == 0) {
                        object_6 = exe::EntityPose_RefreshWorld(entityPose2, object_6);
                        entityPose3 = g_E188D8.get();
                    }
                    else {
                        entityPose3 = entityPose2;
                    }
                    string.length = bitsOf(entityPose2->field_FC - entityPose_8->field_FC);
                    const float x = entityPose2->field_100 - entityPose_8->field_100;
                    string2.length = bitsOf(entityPose2->field_104 - entityPose_8->field_104);
                    string3.length = bitsOf(float(entityPose_8->field_7C4));
                    const float length2 = floatOf(string.length);
                    const float length3 = floatOf(string2.length);
                    const float length4 = floatOf(string3.length);
                    string3.length = bitsOf(x * x + length2 * length2 + length3 * length3);
                    const float length5 = floatOf(string3.length);
                    string3.length = bitsOf(length4 * length4);
                    if (!(length5 > floatOf(string3.length)) && entityPose_8->field_54 == 2) {
                        value5 = (value5 & 0xFFFFFFu) | 0x1000000u;
                        if (entityPose_8->worldValid == 0) {
                            object_6 = exe::EntityPose_RefreshWorld(entityPose_8, object_6);
                            entityPose3 = g_E188D8.get();
                        }
                        if (entityPose3->worldValid == 0) {
                            object_6 = exe::EntityPose_RefreshWorld(entityPose3, object_6);
                            entityPose2 = g_E188D8.get();
                        }
                        else {
                            entityPose2 = entityPose3;
                        }
                        string2.length = bitsOf(entityPose3->field_FC - entityPose_8->field_FC);
                        string3.length = bitsOf(entityPose3->field_100 - entityPose_8->field_100);
                        string.length = bitsOf(entityPose3->field_104 - entityPose_8->field_104);
                        const float length6 = floatOf(string3.length);
                        const float length7 = floatOf(string2.length);
                        const float length8 = floatOf(string.length);
                        const float x2 = float(entityPose_8->field_7A0);
                        string3.length = bitsOf(length6 * length6 + length7 * length7 + length8 * length8);
                        const float length9 = floatOf(string3.length);
                        string3.length = bitsOf(x2 * x2);
                        if (length9 > floatOf(string3.length)) break;
                        value5 = (value5 & 0xFF00FFFFu) | 0x10000u;
                    }
                    else {
                        entityPose2 = entityPose3;
                    }
                    child_16C = child_16C->field_4.get();
                } while (child_16C);
                if (u8(value5 >> 16) == 0) {
                    if (value5 >> 24 != 0u && callVirtual<bool>(entityPose2, 23, {11})) {
                        u32 value6{};
                        do {
                            exe::NativeString_Assign(&string2, kText_LANDING1STGET);
                            value6 = u8(value2 | 0x10u);
                            if (!exe::AwardTracker_HasHintBeenShown(exe::AwardTracker_GetSingleton(0), &string2)) {
                                exe::NativeString_Assign(&string3, kText_LANDING1STGET);
                                value6 = u8(value6 | 0x20u);
                                const bool notEqualCaseInsensitive = exe::NativeString_NotEqualCaseInsensitive(&self->activeHint, &string3);
                                value5 = (value5 & 0xFFFFFFu) | 0x1000000u;
                                if (notEqualCaseInsensitive) break;
                            }
                            value5 &= 0xFFFFFFu;
                        } while (false);
                        if (value6 & 0x20u) {
                            value6 &= 0xDFu;
                            exe::NativeString_DestroyStorage(&string3);
                        }
                        if (value6 & 0x10u) exe::NativeString_DestroyStorage(&string2);
                        if (value5 >> 24 != 0u) {
                            exe::NativeString_Assign(&string, kText_LANDING1STGET);
                            exe::AwardTracker_TriggerHint(exe::AwardTracker_GetSingleton(0), &string, 0);
                            exe::NativeString_DestroyStorage(&string);
                        }
                    }
                }
                else {
                    u32 value7{};
                    do {
                        exe::NativeString_Assign(&string2, kText_CAPTURE1STGET);
                        value7 = u8(value2 | 4);
                        if (!exe::AwardTracker_HasHintBeenShown(exe::AwardTracker_GetSingleton(0), &string2)) {
                            exe::NativeString_Assign(&string3, kText_CAPTURE1STGET);
                            value7 = u8(value7 | 8);
                            const bool notEqualCaseInsensitive2 = exe::NativeString_NotEqualCaseInsensitive(&self->activeHint, &string3);
                            value5 = (value5 & 0xFF00FFFFu) | 0x10000u;
                            if (notEqualCaseInsensitive2) break;
                        }
                        value5 &= 0xFF00FFFFu;
                    } while (false);
                    if (value7 & 8) {
                        auto* characters3 = string3.characters.get();
                        value7 &= 0xF7u;
                        if (characters3) {
                            const s32 value8 = string3.length + 1;
                            auto* singleton3 = exe::SizedStoragePool_GetSingleton(characters3);
                            exe::SizedStoragePool_ReturnBlock(singleton3, singleton3, characters3, value8, 1);
                        }
                    }
                    if (value7 & 4) string2.destroy();
                    if (u8(value5 >> 16) != 0) {
                        exe::NativeString_Assign(&string3, kText_CAPTURE1STGET);
                        exe::AwardTracker_TriggerHint(exe::AwardTracker_GetSingleton(&string3), &string3, 0);
                        string3.destroy();
                    }
                }
            }
        }
    }
}

// 6A9850
// to polish: block left with break
String* InputSettings_BindingSlotText(InputSettings* self, String* string, s32 arg2, s32 arg3, s32 arg4) {
    if (self->field_50 != 0) {
        exe::NativeString_Assign(string, kText_DEVINPUTS);
        return string;
    }
    const s32 n9C = exe::STL_InputDeviceMap_Index_N9C(&self->field_8, arg2);
    auto* n28 = exe::STL_DescriptorVectorMap_Index_N28(n9C + 12, arg3);
    checked::checkIndex<20>(n28, arg4);
    auto* child_42 = n28->field_4.get();
    const s32 value = s32(u32(arg4) * 20);
    auto* object = as<Object_19>(advance(child_42, value));
    if (object->field_0 == -1) {
        exe::NativeString_Assign(string, kText_FE_pc_cs_na);
        return string;
    }
    bool leave = false;
    String string2{};
    u32 value_C{};
    s32 value_0{};
    do {
        string2.length = 0;
        string2.characters.address = 0;
        exe::InputSettings_AppendBindingDisplayText(self, &string2, object);
        value_0 = object->field_0;
        if (value_0 == 1) {
            value_C = object->field_C;
            if (value_C >= 8u) break;
        }
        if (value_0 != 2) {
            leave = true;
            break;
        }
        value_C = object->field_C;
        if (value_C < 60u) {
            leave = true;
            break;
        }
    } while (false);
    if (!leave) {
        const s32 value2 = value_0 == 1 && value_C == 10u ? u8(value_0) : 0;
        u32 local[3]{};
        s32 value3{};
        if (!exe::function_48F230(exe::function_48F930(exe::STL_BitVectorMap_Index_N2C(n9C + 108, arg3), local, arg4))) {
            value3 = u8(value2) != 0 ? kText_globals_down : kText_x;
        }
        else {
            value3 = u8(value2) == 0 ? kText_x_ : kText_globals_up;
        }
        String string3{};
        exe::NativeString_Assign(&string3, value3);
        exe::NativeString_Append(&string2, &string3);
        string3.destroy();
    }
    if (string2.length == 0) exe::NativeString_AssignCString(&string2, kText_FE_pc_cs_unknown);
    exe::NativeString_CopyConstruct(string, &string2);
    string2.destroy();
    return string;
}

// 6B8B10
s32 function_6B8B10(Object_20* self) {
    return self->field_1C;
}

// 6B8CE0
Object_22* function_6B8CE0(Object_21* self, Object_22* object, s32 arg2) {
    auto* result = exe::function_4FBAD0(self, arg2);
    Object_23 local{};
    local.field_4.address = addressOf(result);
    checked::checkIterator(self != nullptr);
    auto* child_4 = self->field_4.get();
    local.field_0.address = addressOf(self);
    Object_23 local2{};
    Object_23* object2{};
    if (result != child_4 && !exe::NativeString_LessCaseInsensitive(arg2, advance(result, 12))) {
        object2 = &local;
    }
    else {
        local2.field_4.address = self->field_4.address;
        local2.field_0.address = addressOf(self);
        object2 = &local2;
    }
    auto* child_42 = object2->field_4.get();
    object->field_0.address = object2->field_0.address;
    object->field_4.address = addressOf(child_42);
    return object;
}

// 6B8DA0
s32 AwardRegistry_GetAchievementId(AwardRegistry* self, s32 arg1) {
    auto* object = &self->field_10;
    Object_22 local{};
    auto* result = exe::function_6B8CE0(object, &local, arg1);
    auto* child_4 = result->field_4.get();
    auto* child_42 = object->field_4.get();
    checked::checkIteratorOwner(at<u32>(result, 0), addressOf(object));
    if (child_4 == child_42) return 0;
    checked::checkIteratorNode(at<u32>(result, 0), addressOf(child_4));
    return child_4->field_54;
}

// 6B9120
void AwardRegistry_EraseActualSubtree(AwardRegistry* self, Object_26* node) {
    if (node->field_69 == 0) {
        for (;;) {
            exe::AwardRegistry_EraseActualSubtree(self, node->field_8);
            auto* child_0 = node->field_0.get();
            auto* string = &node->field_C;
            exe::AwardRecord_DestroyActualStorage(advance(string, 8));
            string->destroy();
            exe::free(node);
            if (child_0->field_69 != 0) break;
            node = child_0;
        }
    }
}

// 6B9380
void AwardRegistry_DestroyActualStorage(AwardRegistry* self) {
    auto* child_4 = self->field_10.field_4.get();
    auto* object = &self->field_10;
    u32 local[2]{};
    exe::STL_AwardRegistry_EraseRange(object, local, object, child_4->field_0, object, child_4);
    exe::free(object->field_4);
    object->field_4.address = 0;
    object->field_8 = 0;
    const s32 value_4 = self->field_4;
    if (value_4 != 0) {
        exe::STL_NativeStringRange_Destroy(value_4, self->field_8, self, self);
        exe::free(self->field_4);
    }
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
}

// 6B9F70
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list); moved to tools/_retired/laneF_gen
void enter_6B9F70(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    u32 &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    word4 = ecx;
    eax = arg2;
    word8 = esi;
    wordC = edi;
    word10 = eax;
    ecx += 0x10u;
    word4 = 0;
    enter(c, entry - 0x10, game::exe::fn::mission::findAward, game::exe::fn::other::BSP_AwardTable_CopyRecordBuffer14 + 0x18);  // AwardTable_FindRecord
    edi = arg1;
    esi = eax;
    esi += 0x14u;
    { const u32 left = edi, right = esi, result = u32(left - right); zero = result == 0; }
    memory<u32>(edi) = 0;
    memory<u32>(edi + 4) = 0;
    if (zero) goto at6B9FC6;
    ecx = memory<u32>(esi);
    word10 = 1;
    word14 = ecx;
    ecx = edi;
    enter(c, entry - 0x14, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::other::BSP_AwardTable_CopyRecordBuffer14 + 0x3E);  // NativeString_Resize
    if (memory<u32>(esi) == 0) goto at6B9FC6;
    edx = memory<u32>(edi);
    eax = memory<u32>(esi + 4);
    ecx = memory<u32>(edi + 4);
    word10 = edx;
    word14 = eax;
    word18 = ecx;
    enter(c, entry - 0x18, game::exe::fn::other::memcpy, game::exe::fn::other::BSP_AwardTable_CopyRecordBuffer14 + 0x53);  // _memcpy
at6B9FC6:
    eax = edi;
    edi = wordC;
    esi = word8;
    ecx = word4;
    c.esp = entry + 0xC; return;
}

// 6BA4B0
void function_6BA4B0(Object_28* self, s32 value) {
    self->field_10 = value;
}

// 6C1960
SupportManagerItem* SupportManagerItem_Construct(SupportManagerItem* self, s32 arg) {
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_10 = 0;
    self->field_0 = kTable_AirOps;
    self->field_C = 3;
    self->field_18 = 0;
    self->field_1C = 0;
    self->field_20 = 0;
    self->field_28 = 0;
    self->field_14 = kTable_AirOps_;
    self->field_24 = 1;
    self->field_34 = 0;
    self->field_2C = 1;
    self->field_30 = 0.0f;
    self->field_3C = 0;
    self->field_40 = 0;
    self->field_44 = 0;
    self->field_4C = 0;
    self->field_48 = 1;
    self->field_38 = kTable_AirOps__;
    self->field_50 = 9;
    self->field_54 = arg;
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_AwardTracker_RebuildHintHistory), "auto_menu", "AwardTracker_RebuildHintHistory", GAME_MEMBER(AwardTracker_RebuildHintHistory)},
    {EXE_ROW(fn::hud::BSP_HudPauseScreen_HintMapPair_00690fb0), "auto_menu", "HudPauseScreen_HintMapPair", GAME_MEMBER(HudPauseScreen_HintMapPair)},
    {EXE_ROW(fn::menu::AwardTracker_UpdateZoneFirstGetHints), "auto_menu", "AwardTracker_UpdateZoneFirstGetHints", GAME_MEMBER(AwardTracker_UpdateZoneFirstGetHints)},
    {EXE_ROW(fn::camera::BSP_InputSettings_BindingSlotText), "auto_menu", "InputSettings_BindingSlotText", GAME_MEMBER(InputSettings_BindingSlotText)},
    {EXE_ROW(fn::menu::fn_6B8B10), "auto_menu", "function_6B8B10", GAME_MEMBER(function_6B8B10)},
    {EXE_ROW(fn::menu::fn_6B8CE0), "auto_menu", "function_6B8CE0", GAME_MEMBER(function_6B8CE0)},
    {EXE_ROW(fn::other::BSP_AwardRegistry_GetAchievementId), "auto_menu", "AwardRegistry_GetAchievementId", GAME_MEMBER(AwardRegistry_GetAchievementId)},
    {EXE_ROW(fn::other::BSP_AwardRegistry_EraseActualSubtree), "auto_menu", "AwardRegistry_EraseActualSubtree", GAME_MEMBER(AwardRegistry_EraseActualSubtree)},
    {EXE_ROW(fn::other::BSP_AwardRegistry_DestroyActualStorage), "auto_menu", "AwardRegistry_DestroyActualStorage", GAME_MEMBER(AwardRegistry_DestroyActualStorage)},
    {EXE_ROW(fn::other::BSP_AwardTable_CopyRecordBuffer14), "auto_menu", "AwardTable_CopyRecordBuffer14", enter_6B9F70},
    {EXE_ROW(fn::menu::fn_6BA4B0), "auto_menu", "function_6BA4B0", GAME_MEMBER(function_6BA4B0)},
    {EXE_ROW(fn::other::BSP_SupportManagerItem_Construct_006c1960), "auto_menu", "SupportManagerItem_Construct", GAME_MEMBER(SupportManagerItem_Construct)},
};
extern "C" const x32::Fn k3a_00690CD0 = GAME_MEMBER(AwardTracker_RebuildHintHistory); extern "C" void k3_00690CD0(x32::Cpu& c) { k3a_00690CD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00690FB0 = GAME_MEMBER(HudPauseScreen_HintMapPair); extern "C" void k3_00690FB0(x32::Cpu& c) { k3a_00690FB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006A9850 = GAME_MEMBER(InputSettings_BindingSlotText); extern "C" void k3_006A9850(x32::Cpu& c) { k3a_006A9850(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006B8CE0 = GAME_MEMBER(function_6B8CE0); extern "C" void k3_006B8CE0(x32::Cpu& c) { k3a_006B8CE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006B8DA0 = GAME_MEMBER(AwardRegistry_GetAchievementId); extern "C" void k3_006B8DA0(x32::Cpu& c) { k3a_006B8DA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006B9120 = GAME_MEMBER(AwardRegistry_EraseActualSubtree); extern "C" void k3_006B9120(x32::Cpu& c) { k3a_006B9120(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006B9380 = GAME_MEMBER(AwardRegistry_DestroyActualStorage); extern "C" void k3_006B9380(x32::Cpu& c) { k3a_006B9380(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006B9F70 = enter_6B9F70; extern "C" void k3_006B9F70(x32::Cpu& c) { k3a_006B9F70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006B8B10 = GAME_MEMBER(function_6B8B10); extern "C" void k3_006B8B10(x32::Cpu& c) { k3a_006B8B10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006BA4B0 = GAME_MEMBER(function_6BA4B0); extern "C" void k3_006BA4B0(x32::Cpu& c) { k3a_006BA4B0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
