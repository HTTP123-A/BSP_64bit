// xmenu44ef30e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenu44ef30e_calls.h"
#include "own/auto/checked_iterators.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "own/menu/dialog_kills.h"

namespace game::xmenu44ef30e {
namespace {
// 44EF30
Object_1* function_44EF30(Object_1* self, Object_1* src) {
    const u32 value_4 = src->field_4;
    Bad_alloc_std* bad_alloc_std{};
    if (value_4 == 0u) {
        bad_alloc_std = nullptr;
    }
    else {
        Bad_alloc_std* bad_alloc_std2 = pointer<Bad_alloc_std>(s32(src->field_8 - value_4) / 20);
        bad_alloc_std = bad_alloc_std2;
    }
    self->field_4 = 0u;
    self->field_8 = 0u;
    self->field_C = 0;
    if (!bad_alloc_std) return self;
    if (bad_alloc_std > pointer<Bad_alloc_std>(0xCCCCCCC)) exe::function_44D250();
    const u32 result = exe::function_449390(bad_alloc_std);
    self->field_4 = result;
    self->field_8 = result;
    self->field_C = s32(result) + s32(addressOf(bad_alloc_std)) * 20;
    const u32 value_8 = src->field_8;
    checked::checkIteratorRange(src->field_4, value_8);
    const u32 value_42 = src->field_4;
    checked::checkIteratorRange(value_42, src->field_8);
    const s32 value = value_42 & 0xFFFFFF00u;
    self->field_8 = exe::function_44CFE0(value_42, value_8, self->field_4, self, value, value);
    return self;
}

// 44F020
Object_4* function_44F020(Object_3* self, Object_4* object, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    checked::checkIteratorOwner(arg2, arg4);
    if (arg3 != arg5) {
        auto* copy = exe::STL_PanelSequenceSlotRange_Copy(arg5, self->panelSequenceSlot_8, arg3);
        auto* panelSequenceSlot_8 = self->panelSequenceSlot_8.get();
        for (auto* panelSequenceSlot = copy; panelSequenceSlot != panelSequenceSlot_8; panelSequenceSlot += 5) {
            exe::PanelSequenceSlot_Destroy(panelSequenceSlot);
        }
        self->panelSequenceSlot_8.address = addressOf(copy);
    }
    object->field_0 = arg2;
    object->field_4 = arg3;
    return object;
}

// 44F380
Record40* Record40_CE4B40_CopyConstruct(Record40* self, Record40* record40) {
    self->field_0 = kTable_Record40;
    self->field_4 = record40->field_4;
    self->field_8 = record40->field_8;
    self->field_C = record40->field_C;
    self->field_10 = record40->field_10;
    exe::function_44DC40(&self->field_14, &record40->field_14);
    self->field_24 = record40->field_24;
    exe::function_44EF30(&self->field_28, &record40->field_28);
    self->field_38 = record40->field_38;
    self->field_3C = record40->field_3C;
    return self;
}

// 44FA30
// to polish: 86 places without a name
void Panel_LoadDialogConfiguration(Panel* self) {
    struct { String part; u8 rest[148]; } string_{};
    String& string = string_.part;
    at<s32>(&string, 8) = addressOf(self);
    struct { LuaStateOwner part; u8 rest[1224]; } luaStateOwner_{};
    LuaStateOwner& luaStateOwner = luaStateOwner_.part;
    exe::LuaStateOwner_Construct(&luaStateOwner);
    exe::LuaStateOwner_Open(&luaStateOwner, 1);
    string.construct(pointer<char>(kText_Scripts_datatables_DialogGlobals_lua));
    exe::LuaStateOwner_RunScriptWithOverrides(&luaStateOwner, &string, 0);
    string.destroy();
    exe::LuaObject_Destruct(advance(&string, 136), exe::LuaObject_GetByName(exe::LuaStateOwner_GetGlobals(&luaStateOwner, advance(&string, 136)), advance(&string, 116), kText_DialogCharacters));
    exe::LuaObject_Construct(advance(&string, 56));
    exe::LuaObject_Construct(advance(&string, 96));
    exe::LuaObject_IterateFirst(advance(&string, 116), advance(&string, 56), advance(&string, 96));
    if (!exe::LuaObject_IsUnbound(advance(&string, 56))) {
        do {
            exe::LuaObject_CopyConstruct(advance(&string, 12), advance(&string, 96));
            at<s32>(&string, 36) = kTable_LuaReader;
            at<s32>(&string, 44) = 0;
            at<s32>(&string, 48) = 0;
            at<s32>(&string, 52) = 0;
            exe::LuaObject_Destruct(advance(&string, 12), exe::LuaObjectVector_PushBack(advance(&string, 40), advance(&string, 12)));
            at<s32>(&string, 76) = kTable_LuaReader;
            auto* inst = exe::STL_inst(advance(&string, 80), advance(&string, 40));
            at<s32>(&string, 36) = kTable_LuaReader;
            LuaObject* luaObject = pointer<LuaObject>(at<s32>(&string, 44));
            if (luaObject) {
                LuaObject* luaObject2 = pointer<LuaObject>(at<s32>(&string, 48));
                if (luaObject != luaObject2) {
                    do {
                        inst = exe::LuaObject_Destruct(luaObject, inst);
                        luaObject = advance(luaObject, 20);
                    } while (luaObject != luaObject2);
                    luaObject = pointer<LuaObject>(at<s32>(&string, 44));
                }
                exe::free(luaObject);
            }
            at<s32>(&string, 44) = 0;
            at<s32>(&string, 48) = 0;
            at<s32>(&string, 52) = 0;
            at<s32>(&string, 36) = kTable_LuaReader_;
            const s32 string2 = exe::LuaObject_GetString(advance(&string, 56));
            string.length = 0;
            string.characters.address = 0;
            exe::NativeString_Resize(&string, s32(std::strlen(as<char>(pointer<void>(string2)))), 1);
            auto* characters = string.characters.get();
            const s32 length2 = string.length;
            if (characters) std::memcpy(characters, pointer<void>(string2), u32(length2 + 1));
            auto* result = callVirtual<LuaObject*>(advance(&string, 76), 4, {0, kText_picture, 1, exe::PanelCharacterMap_LookupOrInsert(at<s32>(&string, 8) + 4, &string)});
            if (characters) {
                auto* singleton = exe::SizedStoragePool_GetSingleton(0);
                result = exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, length2 + 1, 1);
            }
            at<s32>(&string, 76) = kTable_LuaReader;
            LuaObject* luaObject3 = pointer<LuaObject>(at<s32>(&string, 84));
            if (luaObject3) {
                LuaObject* luaObject4 = pointer<LuaObject>(at<s32>(&string, 88));
                if (luaObject3 != luaObject4) {
                    do {
                        result = exe::LuaObject_Destruct(luaObject3, result);
                        luaObject3 = advance(luaObject3, 20);
                    } while (luaObject3 != luaObject4);
                    luaObject3 = pointer<LuaObject>(at<s32>(&string, 84));
                }
                exe::free(luaObject3);
            }
            exe::LuaObject_IterateNext(advance(&string, 116), advance(&string, 56), advance(&string, 96));
        } while (!exe::LuaObject_IsUnbound(advance(&string, 56)));
        self = pointer<Panel>(at<s32>(&string, 8));
    }
    self->field_30 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(exe::LuaStateOwner_GetGlobals(&luaStateOwner, advance(&string, 76)), advance(&string, 12), kText_DialogDefaultPauseTime));
    exe::LuaObject_Destruct(advance(&string, 76), exe::LuaObject_Destruct(advance(&string, 12), 0));
    exe::LuaObject_Destruct(advance(&string, 76), exe::LuaObject_Destruct(advance(&string, 12), exe::LuaObject_Assign(advance(&string, 116), exe::LuaObject_GetByName(exe::LuaStateOwner_GetGlobals(&luaStateOwner, advance(&string, 76)), advance(&string, 12), kText_DialogColors))));
    exe::LuaObject_IterateFirst(advance(&string, 116), advance(&string, 56), advance(&string, 96));
    LuaObject* isUnbound = pointer<LuaObject>(exe::LuaObject_IsUnbound(advance(&string, 56)));
    if (u8(addressOf(isUnbound)) == 0) {
        auto* panelPalette = &self->field_10;
        do {
            string.length = exe::LuaObject_GetInteger(advance(&string, 56));
            auto* valueForKey = exe::PanelPalette_ValueForKey(panelPalette, &string);
            valueForKey->field_0 = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(advance(&string, 96), advance(&string, 12), 1)) / 255.0f;
            exe::LuaObject_Destruct(advance(&string, 12), 0);
            valueForKey->field_4 = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(advance(&string, 96), advance(&string, 12), 2)) / 255.0f;
            exe::LuaObject_Destruct(advance(&string, 12), 0);
            valueForKey->field_8 = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(advance(&string, 96), advance(&string, 12), 3)) / 255.0f;
            exe::LuaObject_Destruct(advance(&string, 12), 0);
            valueForKey->field_C = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(advance(&string, 96), advance(&string, 12), 4)) / 255.0f;
            exe::LuaObject_Destruct(advance(&string, 12), 0);
            exe::LuaObject_IterateNext(advance(&string, 116), advance(&string, 56), advance(&string, 96));
            isUnbound = pointer<LuaObject>(exe::LuaObject_IsUnbound(advance(&string, 56)));
        } while (u8(addressOf(isUnbound)) == 0);
        self = pointer<Panel>(at<s32>(&string, 8));
    }
    self->field_34 = 0;
    exe::LuaObject_Destruct(advance(&string, 116), exe::LuaObject_Destruct(advance(&string, 56), exe::LuaObject_Destruct(advance(&string, 96), isUnbound)));
    exe::LuaStateOwner_Close(&luaStateOwner);
}

// 450110
void PanelSequencePair_Destroy(PanelSequencePair* self) {
    exe::PanelSequenceEntry_Destroy(&self->field_8);
    as<String>(self)->destroy();
}

// 4503D0
String* function_4503D0(String* self, String* string, Record40* record40) {
    self->length = 0;
    self->characters.address = 0;
    self->assign(*string);
    exe::Record40_CE4B40_CopyConstruct(advance(self, 8), record40);
    return self;
}

// 450450
PanelSequencePair* PanelSequencePair_CopyConstruct(PanelSequencePair* self, String* string) {
    self->field_0 = 0;
    self->field_4 = 0;
    as<String>(self)->assign(*string);
    exe::Record40_CE4B40_CopyConstruct(&self->field_8, advance(string, 8));
    return self;
}

// 4507D0
void PanelSequence_ReadProperties(PanelSequence* self, DialogCommand* dialogCommand) {
    Ref<DialogCommand> local2{};
    local2.address = addressOf(dialogCommand);
    auto* local22 = local2.get();
    callVirtual(local22, 3 /* WriteBase */, {0, kText_priority, 2, &self->priority, 2, 0});
    callVirtual(local22, 3 /* WriteBase */, {0, kText_requestTime, 2, &self->requestTime, 2, g_F876A4});
    callVirtual(local22, 3 /* WriteBase */, {0, kText_suppressInterruptMsg, 3, &self->suppressInterruptMessage, 3, 0});
    callVirtual(local22, 3 /* WriteBase */, {0, kText_defaultPause, 2, &self->defaultPause, 2, g_E188A8->field_21E4->field_30});
    callVirtual(local22, 3 /* WriteBase */, {0, kText_nextUnit, 1, &self->nextUnit, 1, 0});
    callVirtual(local22, 1, {0, kText_sequence});
    auto* allocate2 = as<DialogCommand>(allocate(24u));
    if (!allocate2) {
        local2.address = 0;
    }
    else {
        allocate2->table = kTable_DialogCommand;
        allocate2->value = 0;
        allocate2->field_C = 0;
        allocate2->field_10.length = 0;
        allocate2->field_10.characters.address = 0;
        local2.address = addressOf(allocate2);
    }
    local2->field_4 = 0;
    auto* child_8 = g_E188A8->field_21E4->field_8.get();
    const s32 child_82 = *child_8;
    checked::checkIterator(u32(child_82) != addressOf(child_8));
    String* string = pointer<String>(child_82 + 12);
    auto* string2 = &local2->field_10;
    if (string2 != string) {
        exe::NativeString_Resize(string2, string->length, 1);
        if (string->length != 0) {
            auto* local23 = local2.get();
            std::memcpy(local23->field_10.characters.get(), string->characters.get(), u32(local23->field_10.length));
        }
    }
    auto* object = &self->panels;
    local2.address = local2.address;
    exe::function_44EB90(object, &local2);
    local2.address = addressOf(pointer<DialogCommand>(0x1));
    Object_21 local{};
    while (callVirtual<bool>(local22, 5, {1, local2})) {
        callVirtual(local22, 1, {1, local2});
        const u32 fromArchive = exe::DialogCommand_CreateFromArchive(local22);
        const u32 value_4 = object->field_4;
        local.field_0 = fromArchive;
        const u32 value = value_4 != 0u ? u32(s32(object->field_8.address) - s32(value_4) >> 2) : 0u;
        if (value_4 != 0u && value < u32(object->field_C - s32(value_4) >> 2)) {
            auto* child_83 = object->field_8.get();
            child_83->field_0 = local.field_0;
            object->field_8.address = addressOf(&child_83->field_4);
            callVirtual(local22, 2 /* ReadBase */);
            local2.address = addressOf(advance(local2.get(), 1));
        }
        else {
            auto* child_84 = object->field_8.get();
            local.field_4.address = addressOf(child_84);
            checked::checkIteratorRange(value_4, addressOf(child_84));
            exe::function_44E6E0(object, &local.field_8, object, child_84, &local);
            callVirtual(local22, 2 /* ReadBase */);
            local2.address = addressOf(advance(local2.get(), 1));
        }
    }
    callVirtual(local22, 2 /* ReadBase */);
    callVirtual(local22, 3 /* WriteBase */, {0, kText_breakRequested, 3, &self->breakRequested, 3, 0});
    callVirtual(local22, 3 /* WriteBase */, {0, kText_lastPanel, 1, &self->lastPanel, 1, 0});
    if (callVirtual<bool>(local22, 5, {0, kText_panelStates})) {
        callVirtual(local22, 1, {0, kText_panelStates});
        local2.address = 0;
        DialogCommand* local24 = nullptr;
        for (;;) {
            if (!callVirtual<bool>(local22, 5, {1, local24})) {
                callVirtual(local22, 2 /* ReadBase */);
                return;
            }
            callVirtual(local22, 1, {1, local24});
            local.field_14 = 0;
            local.field_18 = 0;
            local.field_1C = 0;
            local.field_20 = 0;
            local.items_10[0] = 0;
            auto* object2 = &self->states;
            exe::function_450600(object2, as<PanelSequenceSlot>(local.items_10));
            exe::PanelSequenceSlot_Destroy(as<PanelSequenceSlot>(local.items_10));
            u32 value_8 = object2->field_8;
            const u32 value_42 = object2->field_4;
            local.field_0 = value_8;
            checked::checkIteratorRange(value_42, value_8);
            const u32 value2 = value_8 - 20;
            local.field_8.address = addressOf(object2);
            local.field_C = value_8;
            checked::checkIteratorPoint(object2, value2);
            const s32 value3 = value_8 - 20;
            checked::checkIterator(u32(value3) < object2->field_8);
            callVirtual(local22, 4, {0, kText_active, 3, value3});
            callVirtual(local22, 4, {0, kText_name, 0, value3 + 4});
            callVirtual(local22, 4, {0, kText_characterID, 0, value3 + 12});
            callVirtual(local22, 2 /* ReadBase */);
            local2.address = addressOf(advance(local2.get(), 1));
            local24 = local2.get();
        }
    }
}

// 4512E0
void PanelSequenceMap_DestroySubtree(PanelSequenceMap* self, Object_26* object) {
    if (object->field_55 == 0) {
        for (;;) {
            exe::PanelSequenceMap_DestroySubtree(self, object->field_8);
            auto* child_0 = object->field_0.get();
            auto* string = &object->field_C;
            exe::PanelSequenceEntry_Destroy(advance(string, 8));
            string->destroy();
            exe::free(object);
            if (child_0->field_55 != 0) break;
            object = child_0;
        }
    }
}

// 4514A0
// to polish: 2 places without a name
void PanelOwner_KillDialog(PanelOwner* self, s32 arg1, char* to) {
    String& string = argumentObject<String>(1);
    const s32 head = self->sequences.head;
    auto* panelSequenceMap = &self->sequences;
    u32 local[2]{};
    auto* find = exe::PanelSequenceMap_Find(panelSequenceMap, local, &string);
    checked::checkIteratorOwner(find->field_0, addressOf(panelSequenceMap));
    if (find->field_4 != head) {
        auto* find2 = exe::PanelSequenceMap_Find(panelSequenceMap, local, &string);
        u32 local2[2]{};
        exe::PanelSequenceMap_EraseIterator(panelSequenceMap, local2, find2->field_0, find2->field_4);
        auto* string2 = as<String>(advance(&self->sequences, 12));
        if (exe::NativeString_EqualsInsensitive(&string, string2)) {
            exe::NativeString_AssignCString(string2, s32(game::exe::var::strings::empty));
            exe::PanelOwner_StopVoice(g_E198C4->panelOwner_A4);
            at<s32>(&self->sequences, 24) = 0;
            ++::menu::runningDialogsKilled;                                  // memreview: read by 452360 and 452740
        }
    }
    string.destroy();
}

// 451920
Object_31* PanelSequenceMap_LookupOrInsert(PanelSequenceMap* self, String* string) {
    s32 result = exe::function_44A790(self, string);
    Record40 record40{};
    u32 local[2]{};
    struct { String part; u8 rest[64]; } string2_{};
    String& string2 = string2_.part;
    checked::checkIterator(self != nullptr);
    if (result == self->head || exe::NativeString_LessCaseInsensitive(string, result + 12)) {
        record40.field_0 = kTable_Record40;
        record40.field_4 = 0.0f;
        record40.field_8 = 0.0f;
        record40.field_C = 0.0f;
        record40.field_10 = 0;
        record40.field_18 = 0;
        record40.field_1C = 0;
        record40.field_20 = 0;
        record40.field_24 = 0;
        record40.field_28.field_4 = 0u;
        record40.field_28.field_8 = 0u;
        record40.field_28.field_C = 0;
        record40.field_38 = 0;
        record40.field_3C = 0;
        auto* result2 = exe::function_4515E0(self, local, self, result, exe::function_4503D0(&string2, string, &record40));
        self = result2->panelSequenceMap_0.get();
        result = result2->field_4;
        exe::PanelSequencePair_Destroy(&string2);
        exe::PanelSequenceEntry_Destroy(&record40);
    }
    checked::checkIteratorNode(addressOf(self), result);
    return pointer<Object_31>(result + 20);
}

// 451B90
void PanelSequenceMap_BreakDialog(PanelSequenceMap* self, s32 name, char* host) {
    String& string = argumentObject<String>(1);
    const s32 value_20 = self->field_20;
    auto* panelSequenceMap = advance(self, 28);
    u32 local[2]{};
    auto* find = exe::PanelSequenceMap_Find(panelSequenceMap, local, &string);
    checked::checkIteratorOwner(find->field_0, addressOf(panelSequenceMap));
    if (find->field_4 != value_20) {
        if (!exe::NativeString_EqualsInsensitive(&string, &self->field_28)) {
            auto* find2 = exe::PanelSequenceMap_Find(panelSequenceMap, local, &string);
            u32 local2[2]{};
            exe::PanelSequenceMap_EraseIterator(panelSequenceMap, local2, find2->field_0, find2->field_4);
        }
        else {
            exe::PanelSequenceMap_LookupOrInsert(panelSequenceMap, &string)->field_38 = 1;
        }
    }
    string.destroy();
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::fn_44EF30), "auto_menu", "function_44EF30", GAME_MEMBER(function_44EF30)},
    {EXE_ROW(fn::menu::fn_44F020), "auto_menu", "function_44F020", GAME_MEMBER(function_44F020)},
    {EXE_ROW(fn::other::BSP_Record40_CE4B40_CopyConstruct), "auto_menu", "Record40_CE4B40_CopyConstruct", GAME_MEMBER(Record40_CE4B40_CopyConstruct)},
    {EXE_ROW(fn::menu::Panel_LoadDialogConfiguration), "auto_menu", "Panel_LoadDialogConfiguration", GAME_MEMBER(Panel_LoadDialogConfiguration)},
    {EXE_ROW(fn::other::BSP_PanelSequencePair_Destroy), "auto_menu", "PanelSequencePair_Destroy", GAME_MEMBER(PanelSequencePair_Destroy)},
    {EXE_ROW(fn::menu::fn_4503D0), "auto_menu", "function_4503D0", GAME_MEMBER(function_4503D0)},
    {EXE_ROW(fn::menu::PanelSequencePair_CopyConstruct), "auto_menu", "PanelSequencePair_CopyConstruct", GAME_MEMBER(PanelSequencePair_CopyConstruct)},
    {EXE_ROW(fn::other::BSP_PanelSequence_ReadProperties), "auto_menu", "PanelSequence_ReadProperties", GAME_MEMBER(PanelSequence_ReadProperties)},
    {EXE_ROW(fn::other::BSP_PanelSequenceMap_DestroySubtree), "auto_menu", "PanelSequenceMap_DestroySubtree", GAME_MEMBER(PanelSequenceMap_DestroySubtree)},
    {EXE_ROW(fn::panelOwner::killDialog), "auto_menu", "PanelOwner_KillDialog", GAME_MEMBER(PanelOwner_KillDialog)},
    {EXE_ROW(fn::other::BSP_PanelSequenceMap_LookupOrInsert), "auto_menu", "PanelSequenceMap_LookupOrInsert", GAME_MEMBER(PanelSequenceMap_LookupOrInsert)},
    {EXE_ROW(fn::panelSequenceMap::breakDialog), "auto_menu", "PanelSequenceMap_BreakDialog", GAME_MEMBER(PanelSequenceMap_BreakDialog)},
};
extern "C" const x32::Fn k3a_0044EF30 = GAME_MEMBER(function_44EF30); extern "C" void k3_0044EF30(x32::Cpu& c) { k3a_0044EF30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0044F020 = GAME_MEMBER(function_44F020); extern "C" void k3_0044F020(x32::Cpu& c) { k3a_0044F020(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0044F380 = GAME_MEMBER(Record40_CE4B40_CopyConstruct); extern "C" void k3_0044F380(x32::Cpu& c) { k3a_0044F380(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00450110 = GAME_MEMBER(PanelSequencePair_Destroy); extern "C" void k3_00450110(x32::Cpu& c) { k3a_00450110(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004503D0 = GAME_MEMBER(function_4503D0); extern "C" void k3_004503D0(x32::Cpu& c) { k3a_004503D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004512E0 = GAME_MEMBER(PanelSequenceMap_DestroySubtree); extern "C" void k3_004512E0(x32::Cpu& c) { k3a_004512E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00451920 = GAME_MEMBER(PanelSequenceMap_LookupOrInsert); extern "C" void k3_00451920(x32::Cpu& c) { k3a_00451920(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
