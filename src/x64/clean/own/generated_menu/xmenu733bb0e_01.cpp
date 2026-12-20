// xmenu733bb0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenu733bb0e_calls.h"
#include "../auto/plain_support.h"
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
    checked::checkIterator(addressOf(child_43) != addressOf(child_42));
    checked::checkIterator(addressOf(child_43) != at<u32>(object, 4));
    auto* string = &child_43->field_8.field_4;
    string->assign(*entry);
    auto* string2 = &child_43->field_8.field_C;
    string2->assign(*text2);
    child_43->field_8.field_14 = zero;
}

// 7349C0
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (B10.64 U3); moved to tools/_retired/laneF_gen
void enter_7349C0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4);
    u32 &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14);
    u32 &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24);
    u32 &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30), &word34 = memory<u32>(entry - 0x34);
    u32 &word38 = memory<u32>(entry - 0x38), &word3C = memory<u32>(entry - 0x3C), &word40 = memory<u32>(entry - 0x40);
    eax = memory<u32>(x32::g_fs);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::pushFrontUnlessSame;
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word28 = ebp;
    word2C = esi;
    esi = ecx;
    eax = memory<u32>(esi + 0xC);
    ebp = 0;
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    word30 = edi;
    if (zero) goto at734A28;
    eax = memory<u32>(esi + 8);
    edi = memory<u32>(eax);
    if (edi != eax) goto at7349F4;
    enter(c, entry - 0x30, game::exe::fn::crt::invalidParameter, game::exe::fn::narrativeList::pushFrontUnlessSame + 0x34);  // LIBCRT_unmatched_00bf6713
at7349F4:
    eax = arg1;
    word34 = eax;
    ecx = edi + 0xC;
    enter(c, entry - 0x34, game::exe::fn::menu::equalNames, game::exe::fn::narrativeList::pushFrontUnlessSame + 0x41);  // NativeString_EqualsInsensitive
    if (u8(eax) == 0) goto at734A28;
    eax = memory<u32>(esi + 8);
    edi = memory<u32>(eax);
    if (edi != eax) goto at734A13;
    enter(c, entry - 0x30, game::exe::fn::crt::invalidParameter, game::exe::fn::narrativeList::pushFrontUnlessSame + 0x53);  // LIBCRT_unmatched_00bf6713
at734A13:
    ecx = arg2;
    word34 = ecx;
    ecx = edi + 0x14;
    enter(c, entry - 0x34, game::exe::fn::menu::equalNames, game::exe::fn::narrativeList::pushFrontUnlessSame + 0x60);  // NativeString_EqualsInsensitive
    if (u8(eax) != 0) goto at734AF8;
at734A28:
    word34 = ebx;
    word24 = game::exe::var::rdata::rdata_CFE960;
    word20 = ebp;
    word1C = ebp;
    word18 = ebp;
    word14 = ebp;
    word10 = ebp;
    eax = memory<u32>(esi + 8);
    edi = memory<u32>(eax);
    eax = memory<u32>(edi + 4);
    esi += 4;
    edx = entry - 0x24;
    word38 = edx;
    word3C = eax;
    word40 = edi;
    ecx = esi;
    word4 = ebp;
    enter(c, entry - 0x40, game::exe::fn::other::BSP_NarrativeList_BuyNode, game::exe::fn::narrativeList::pushFrontUnlessSame + 0xA2);  // NarrativeList_BuyNode
    word38 = 1;
    ecx = esi;
    ebx = eax;
    enter(c, entry - 0x38, game::exe::fn::other::STL_NarrativeList_Incsize_007341b0, game::exe::fn::narrativeList::pushFrontUnlessSame + 0xAD);  // STL_NarrativeList_Incsize_007341b0
    memory<u32>(edi + 4) = ebx;
    eax = memory<u32>(ebx + 4);
    ecx = entry - 0x24;
    memory<u32>(eax) = ebx;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0x34, game::exe::fn::other::BSP_NarrativeEntry_Destruct, game::exe::fn::narrativeList::pushFrontUnlessSame + 0xC6);  // NarrativeEntry_Destruct
    ecx = memory<u32>(esi + 4);
    edi = memory<u32>(ecx);
    if (edi != ecx) goto at734A94;
    enter(c, entry - 0x34, game::exe::fn::crt::invalidParameter, game::exe::fn::narrativeList::pushFrontUnlessSame + 0xD4);  // LIBCRT_unmatched_00bf6713
at734A94:
    ebx = arg1;
    esi = edi + 0xC;
    if (esi == ebx) goto at734AC2;
    edx = memory<u32>(ebx);
    word38 = 1;
    word3C = edx;
    ecx = esi;
    enter(c, entry - 0x3C, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::narrativeList::pushFrontUnlessSame + 0xEB);  // NativeString_Resize
    if (memory<u32>(ebx) == ebp) goto at734AC2;
    eax = memory<u32>(esi);
    ecx = memory<u32>(ebx + 4);
    edx = memory<u32>(esi + 4);
    word38 = eax;
    word3C = ecx;
    word40 = edx;
    enter(c, entry - 0x40, game::exe::fn::other::memcpy, game::exe::fn::narrativeList::pushFrontUnlessSame + 0xFF);  // _memcpy
at734AC2:
    ebx = arg2;
    esi = edi + 0x14;
    if (esi == ebx) goto at734AF0;
    eax = memory<u32>(ebx);
    word38 = 1;
    word3C = eax;
    ecx = esi;
    enter(c, entry - 0x3C, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::narrativeList::pushFrontUnlessSame + 0x119);  // NativeString_Resize
    if (memory<u32>(ebx) == ebp) goto at734AF0;
    ecx = memory<u32>(esi);
    edx = memory<u32>(ebx + 4);
    eax = memory<u32>(esi + 4);
    word38 = ecx;
    word3C = edx;
    word40 = eax;
    enter(c, entry - 0x40, game::exe::fn::other::memcpy, game::exe::fn::narrativeList::pushFrontUnlessSame + 0x12D);  // _memcpy
at734AF0:
    ecx = arg3;
    memory<u32>(edi + 0x1C) = ecx;
    ebx = word34;
at734AF8:
    ecx = wordC;
    edi = word30;
    esi = word2C;
    ebp = word28;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 0x10; return;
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
    checked::checkIteratorNode(arg2, addressOf(object2));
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
    {EXE_ROW(fn::narrativeList::pushFrontUnlessSame), "auto_menu", "NarrativeList_PushFrontUnlessSame", enter_7349C0},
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
extern "C" const x32::Fn k3a_007349C0 = enter_7349C0; extern "C" void k3_007349C0(x32::Cpu& c) { k3a_007349C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00734CE0 = GAME_MEMBER(NarrativeList_Clear); extern "C" void k3_00734CE0(x32::Cpu& c) { k3a_00734CE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00734D20 = GAME_MEMBER(function_734D20); extern "C" void k3_00734D20(x32::Cpu& c) { k3a_00734D20(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
