// xmenu733bb0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenu733bb0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenu733bb0e {
namespace {
// 733BB0
float MissionNarrative_StartEntry(MissionNarrative* self, s32 arg1, String* string, LuaVariantVector* luaVariantVector) {
    auto* p = &self->field_24;
    auto* p2 = &self->field_20;
    auto* p3 = as<float>(&self->field_18.characters);
    self->field_14 = 1;
    exe::HudNarrativeScreen_ShowText(g_E198C4->hudNarrativeScreen_A4, arg1, p3, p2, p);
    auto* string2 = &self->field_2C;
    self->field_18.length = 0;
    self->field_28 = 0.0f;
    string2->assign(*string);
    const float x = *p2 + *p3;
    self->luaVariantVector_34.address = addressOf(luaVariantVector);
    return x + *p;
}

// 733C80
NarrativeEntry* NarrativeEntry_CopyConstruct(NarrativeEntry* self, NarrativeEntry* narrativeEntry) {
    auto* string = &self->field_4;
    auto* string2 = &narrativeEntry->field_4;
    self->field_0 = kTable_NarrativeList;
    string->length = 0;
    string->characters.address = 0;
    string->assign(*string2);
    auto* string3 = &self->field_C;
    auto* string4 = &narrativeEntry->field_C;
    string3->length = 0;
    string3->characters.address = 0;
    string3->assign(*string4);
    self->field_14 = narrativeEntry->field_14;
    return self;
}

// 733E70
void CountdownCallbackHolder_Destruct(CountdownCallbackHolder* self) {
    self->field_0 = kTable_CountdownCallbackHolder;
    auto* luaVariantVector_24 = self->luaVariantVector_24.get();
    if (luaVariantVector_24) {
        exe::LuaVariantVector_Resize(luaVariantVector_24, 0);
        exe::free(luaVariantVector_24->data);
        exe::free_BF65AC(luaVariantVector_24);
        self->luaVariantVector_24.address = 0;
    }
    self->field_1C.destroy();
}

// 733F00
void NarrativeCallbackHolder_Destruct(NarrativeCallbackHolder* self) {
    self->field_0 = kTable_NarrativeCallbackHolder;
    auto* luaVariantVector_1C = self->luaVariantVector_1C.get();
    if (luaVariantVector_1C) {
        exe::LuaVariantVector_Resize(luaVariantVector_1C, 0);
        exe::free(luaVariantVector_1C->data);
        exe::free_BF65AC(luaVariantVector_1C);
        self->luaVariantVector_1C.address = 0;
    }
    self->field_14.destroy();
}

// 734140
void MissionNarrative_EndEntry(MissionNarrative* self) {
    exe::HudNarrativeScreen_HideText(g_E198C4->hudNarrativeScreen_A4);
    auto* string = &self->field_2C;
    if (string->length != 0) {
        auto* luaVariantVector_34 = self->luaVariantVector_34.get();
        self->luaVariantVector_34.address = 0;
        exe::MissionLuaHost_CallNamedThreadSafe(g_E188A8->items_18CC[79], 0, string, luaVariantVector_34, 0, -1);
        if (luaVariantVector_34) {
            exe::LuaVariantVector_Resize(luaVariantVector_34, 0);
            exe::free(luaVariantVector_34->data);
            exe::free_BF65AC(luaVariantVector_34);
        }
    }
    self->field_14 = 0;
}

// 7342B0
Object_10* NarrativeList_BuyNode(Object_10* object, Object_10* object2, NarrativeEntry* narrativeEntry) {
    auto* allocate2 = as<Object_10>(allocate(32u));
    if (allocate2) allocate2->field_0.address = addressOf(object);
    auto* p = &allocate2->field_4;
    if (p) (*p).address = addressOf(object2);
    auto* narrativeEntry2 = &allocate2->field_8;
    if (narrativeEntry2) exe::NarrativeEntry_CopyConstruct(narrativeEntry2, narrativeEntry);
    return allocate2;
}

// 734870
void NarrativeList_Append(NarrativeList* self, String* entry, String* text2, s32 zero) {
    NarrativeEntry narrativeEntry{};
    narrativeEntry.field_0 = kTable_NarrativeList;
    narrativeEntry.field_4.length = 0;
    narrativeEntry.field_4.characters.address = 0;
    narrativeEntry.field_C.length = 0;
    narrativeEntry.field_C.characters.address = 0;
    narrativeEntry.field_14 = 0;
    auto* child_4 = self->field_4.field_4.get();
    auto* object = &self->field_4;
    auto* buyNode = exe::NarrativeList_BuyNode(child_4, child_4->field_4, &narrativeEntry);
    exe::STL_NarrativeList_Incsize(object, 1);
    child_4->field_4.address = addressOf(buyNode);
    buyNode->field_4->field_0.address = addressOf(buyNode);
    exe::NarrativeEntry_Destruct(&narrativeEntry);
    auto* child_42 = object->field_4.get();
    auto* child_43 = child_42->field_4.get();
    auto* string = &child_43->field_8.field_4;
    string->assign(*entry);
    auto* string2 = &child_43->field_8.field_C;
    string2->assign(*text2);
    child_43->field_8.field_14 = zero;
}

// 7349C0
void NarrativeList_PushFrontUnlessSame(NarrativeList* self, String* string, String* string2, s32 arg3) {
    if (self->field_C != 0) {
        auto* child_4 = self->field_4.field_4.get();
        auto* child_0 = child_4->field_0.get();
        if (exe::NativeString_EqualsInsensitive(&child_0->field_8.field_4, string)) {
            auto* child_42 = self->field_4.field_4.get();
            auto* child_02 = child_42->field_0.get();
            if (exe::NativeString_EqualsInsensitive(&child_02->field_8.field_C, string2)) return;
        }
    }
    NarrativeEntry narrativeEntry{};
    narrativeEntry.field_0 = kTable_NarrativeList;
    narrativeEntry.field_4.length = 0;
    narrativeEntry.field_4.characters.address = 0;
    narrativeEntry.field_C.length = 0;
    narrativeEntry.field_C.characters.address = 0;
    narrativeEntry.field_14 = 0;
    auto* child_03 = self->field_4.field_4->field_0.get();
    auto* object = &self->field_4;
    auto* buyNode = exe::NarrativeList_BuyNode(child_03, child_03->field_4, &narrativeEntry);
    exe::STL_NarrativeList_Incsize(object, 1);
    child_03->field_4.address = addressOf(buyNode);
    buyNode->field_4->field_0.address = addressOf(buyNode);
    exe::NarrativeEntry_Destruct(&narrativeEntry);
    auto* child_43 = object->field_4.get();
    auto* child_04 = child_43->field_0.get();
    auto* string3 = &child_04->field_8.field_4;
    string3->assign(*string);
    auto* string4 = &child_04->field_8.field_C;
    string4->assign(*string2);
    child_04->field_8.field_14 = arg3;
}

// 734BF0
void MissionNarrative_SendToPlayer(MissionNarrative* self, s32 arg1, String* string) {
    auto* child_18CC = g_E188A8->items_18CC[arg1].get();
    if (child_18CC->field_9 == 0 && child_18CC->field_50 != 0) {
        struct { SessionMessage part; u8 rest[28]; } sessionMessage_{};
        SessionMessage& sessionMessage = sessionMessage_.part;
        const s32 construct = exe::SessionMessage_MISSIONINFO_Construct(&sessionMessage, string);
        exe::Session_SendMessageToNonlocalPeer(&g_E188A8->field_1EF0, child_18CC->field_50, construct);
        exe::SessionMessage53_Destroy(&sessionMessage);
    }
    if (addressOf(g_E188A8->items_18CC[8].get()) == u32(arg1)) {
        String string2{};
        exe::NativeString_Assign(&string2, s32(game::exe::var::strings::empty));
        exe::NarrativeList_Append(self, string, &string2, 0);
        string2.destroy();
    }
}

// 734CE0
void NarrativeList_Clear(NarrativeList* self) {
    auto* child_0 = self->field_4.field_0.get();
    auto* child_02 = child_0->field_0.get();
    child_0->field_0.address = addressOf(child_0);
    auto* child_03 = self->field_4.field_0.get();
    child_03->field_4.address = addressOf(child_03);
    self->field_4.field_4.address = 0;
    if (child_02 != self->field_4.field_0.get()) {
        for (;;) {
            auto* child_04 = child_02->field_0.get();
            exe::NarrativeEntry_Destruct(&child_02->field_8);
            exe::free_BF65AC(child_02);
            if (child_04 == self->field_4.field_0.get()) break;
            child_02 = child_04;
        }
    }
}

// 734D20
Object_17* function_734D20(Object_16* self, Object_17* object, s32 arg2, Object_18* object2) {
    auto* child_0 = object2->field_0.get();
    if (object2 != self->field_4.get()) {
        (*object2->field_4.get()).address = addressOf(child_0);
        object2->field_0->field_4.address = object2->field_4.address;
        exe::NarrativeEntry_Destruct(&object2->field_8);
        exe::free_BF65AC(object2);
        --self->field_8;
    }
    object->field_4.address = addressOf(child_0);
    object->field_0 = arg2;
    return object;
}

// 734DB0
void MissionNarrative_ApplyMissionInfoMessage(MissionNarrative* self) {
    if (g_E188A8->narrativeList_21E8) {
        String string{};
        exe::NativeString_Assign(&string, s32(game::exe::var::strings::empty));
        exe::NarrativeList_Append(g_E188A8->narrativeList_21E8, &self->field_18, &string, 0);
        string.destroy();
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::startText), "auto_menu", "MissionNarrative_StartEntry", GAME_MEMBER(MissionNarrative_StartEntry)},
    {EXE_ROW(fn::other::BSP_NarrativeEntry_CopyConstruct), "auto_menu", "NarrativeEntry_CopyConstruct", GAME_MEMBER(NarrativeEntry_CopyConstruct)},
    {EXE_ROW(fn::other::BSP_CountdownCallbackHolder_Destruct), "auto_menu", "CountdownCallbackHolder_Destruct", GAME_MEMBER(CountdownCallbackHolder_Destruct)},
    {EXE_ROW(fn::other::BSP_NarrativeCallbackHolder_Destruct), "auto_menu", "NarrativeCallbackHolder_Destruct", GAME_MEMBER(NarrativeCallbackHolder_Destruct)},
    {EXE_ROW(fn::menu::endText), "auto_menu", "MissionNarrative_EndEntry", GAME_MEMBER(MissionNarrative_EndEntry)},
    {EXE_ROW(fn::other::BSP_NarrativeList_BuyNode), "auto_menu", "NarrativeList_BuyNode", GAME_STDCALL(NarrativeList_BuyNode)},
    {EXE_ROW(fn::mission::appendNarrative), "auto_menu", "NarrativeList_Append", GAME_MEMBER(NarrativeList_Append)},
    {EXE_ROW(fn::narrativeList::pushFrontUnlessSame), "auto_menu", "NarrativeList_PushFrontUnlessSame", GAME_MEMBER(NarrativeList_PushFrontUnlessSame)},
    {EXE_ROW(fn::missionNarrative::sendToPlayer), "auto_menu", "MissionNarrative_SendToPlayer", GAME_MEMBER(MissionNarrative_SendToPlayer)},
    {EXE_ROW(fn::other::BSP_NarrativeList_Clear), "auto_menu", "NarrativeList_Clear", GAME_MEMBER(NarrativeList_Clear)},
    {EXE_ROW(fn::menu::eraseText), "auto_menu", "function_734D20", GAME_MEMBER(function_734D20)},
    {EXE_ROW(fn::script::BSP_MissionNarrative_ApplyMissionInfoMessage), "auto_menu", "MissionNarrative_ApplyMissionInfoMessage", GAME_MEMBER(MissionNarrative_ApplyMissionInfoMessage)},
};
extern "C" const x32::Fn k3a_00733BB0 = GAME_MEMBER(MissionNarrative_StartEntry); extern "C" void k3_00733BB0(x32::Cpu& c) { k3a_00733BB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00733C80 = GAME_MEMBER(NarrativeEntry_CopyConstruct); extern "C" void k3_00733C80(x32::Cpu& c) { k3a_00733C80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00733E70 = GAME_MEMBER(CountdownCallbackHolder_Destruct); extern "C" void k3_00733E70(x32::Cpu& c) { k3a_00733E70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00733F00 = GAME_MEMBER(NarrativeCallbackHolder_Destruct); extern "C" void k3_00733F00(x32::Cpu& c) { k3a_00733F00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00734140 = GAME_MEMBER(MissionNarrative_EndEntry); extern "C" void k3_00734140(x32::Cpu& c) { k3a_00734140(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007342B0 = GAME_STDCALL(NarrativeList_BuyNode); extern "C" void k3_007342B0(x32::Cpu& c) { k3a_007342B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00734870 = GAME_MEMBER(NarrativeList_Append); extern "C" void k3_00734870(x32::Cpu& c) { k3a_00734870(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007349C0 = GAME_MEMBER(NarrativeList_PushFrontUnlessSame); extern "C" void k3_007349C0(x32::Cpu& c) { k3a_007349C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00734CE0 = GAME_MEMBER(NarrativeList_Clear); extern "C" void k3_00734CE0(x32::Cpu& c) { k3a_00734CE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00734D20 = GAME_MEMBER(function_734D20); extern "C" void k3_00734D20(x32::Cpu& c) { k3a_00734D20(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
