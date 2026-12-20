// xmenu4fc8c0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenu4fc8c0e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenu4fc8c0e {
namespace {
// 4FC8C0
void TacticalLibraryScreen_SelectInitialEntry() {
    auto* result = callVirtual<Object_1*>(exe::function_A9CA00(g_E198AC->field_70->field_B8), 10);
    s32 value_4 = result->field_4;
    if (value_4 == 0) value_4 = game::exe::var::data::emptyText;
    s32 value_734{};
    if (exe::function_BF8417(value_4) == 0) {
        value_734 = g_E188A8->field_734;
    }
    else {
        value_734 = g_E188A8->field_730;
    }
    s32 value = 0;
    s32 value2 = 0;
    for (;;) {
        auto* child_70 = g_E198AC->field_70.get();
        auto* child_448 = child_70->field_448.get();
        if (!child_448) break;
        const u32 value3 = (child_70->field_44C - s32(addressOf(child_448))) / 108;
        if (u32(value) >= value3) break;
        checked::checkIndex<108>(advance(child_70, 0x444), value);
        if (at<s32>(child_70->field_448, value2 + 72) == value_734) {
            g_E198AC->field_70->field_434 = value;
            g_E198AC->field_70->field_438 = float(value) + 0.004f;
            return;
        }
        ++value;
        value2 += 108;
    }
}

// 4FCB30
s32 TacticalLibraryScreen_FindRowById(TacticalLibraryScreen* self, s32 arg1) {
    s32 value = 0;
    for (;;) {
        auto* child_460 = self->field_460.get();
        if (!child_460) break;
        const u32 value2 = (self->field_464 - s32(addressOf(child_460))) / 44;
        if (u32(value) >= value2) break;
        auto* result = callVirtual<Object_9*>(exe::STL_inst(self->listbox, value), 10);
        s32 value_4 = result->field_4;
        if (value_4 == 0) value_4 = game::exe::var::data::emptyText;
        if (exe::function_BF8417(value_4) == arg1) return value;
        ++value;
    }
    return -1;
}

// 4FD080
void TacticalLibraryPreviewModel_Destruct(TacticalLibraryPreviewModel* self) {
    self->field_0 = kTable_TacticalLibraryPreviewModel;
    auto* child_10 = self->field_10.get();
    if (child_10) {
        letGo(child_10);
        self->field_10.address = 0;
    }
    auto* child_14 = self->field_14.get();
    if (child_14) {
        callVirtual(child_14, 1, {1});
        self->field_14.address = 0;
    }
    self->field_8.destroy();
    exe::RefCounted_DestroyBase(self);
}

// 4FD350
void TacticalLibraryEntry_TidyVectors(TacticalLibraryEntry* self) {
    const s32 value_1C = self->field_1C;
    if (value_1C != 0) exe::free(value_1C);
    self->field_1C = 0;
    self->field_20 = 0;
    self->field_24 = 0;
    self->field_10.destroy();
}

// 4FD3A0
// to polish: 4 places without a name
bool TacticalLibrary_CountAvailableMaps(TacticalLibrary* self, Ref<Object_17>* to, Object_18* object) {
    u32 value = 0u;
    s32 value2 = 0;
    for (;;) {
        auto* child_3F8 = self->field_3F8.get();
        if (!child_3F8) return false;
        const u32 value3 = (self->field_3FC - s32(addressOf(child_3F8))) / 108;
        if (value >= value3) return false;
        checked::checkIndex<108>(advance(self, 0x3F4), value);
        auto* child_3F83 = self->field_3F8.get();
        if (at<s32>(child_3F83, value2 + 72) == self->field_454) break;
        ++value;
        value2 += 108;
    }
    checked::checkIndex<108>(advance(self, 0x3F4), value);
    const s32 value4 = value * 108;
    Object_17* object2 = pointer<Object_17>(at<s32>(self->field_3F8, value4));
    auto* to2 = (*to).get();
    if (to2 != object2) {
        (*to).address = addressOf(object2);
        hold(object2);
        if (to2 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&to2->field_4}) == 0) callVirtual(to2, 0);
    }
    checked::checkIndex<108>(advance(self, 0x3F4), value);
    auto* child_3F85 = self->field_3F8.get();
    auto* object3 = as<Object_20>(&child_3F85->items_4[value4]);
    object->field_0 = at<s32>(child_3F85, value4 + 4);
    object->field_4 = object3->field_4;
    object->field_8 = object3->field_8;
    object->field_C = object3->field_C;
    return true;
}

// 4FD500
// to polish: 8 places without a name
bool TacticalLibrary_CountAvailableMapsForSide(TacticalLibrary* self, Ref<Object_21>* to, Object_22* object) {
    auto* object_5 = g_E188A8.get();
    const s32 value = at<s32>(pointer<u8>(at<s32>(object_5, object_5->field_18EC * 4 + 6348)), 40);
    const s32 value2 = value != 0 ? object_5->field_730 : object_5->field_734;
    u32 value3 = 0u;
    s32 value4 = 0;
    for (;;) {
        auto* child_418 = self->field_418.get();
        if (!child_418) return false;
        const u32 value5 = (self->field_41C - s32(addressOf(child_418))) / 108;
        if (value3 >= value5) return false;
        checked::checkIndex<108>(advance(self, 0x414), value3);
        auto* child_4183 = self->field_418.get();
        if (at<s32>(child_4183, value4 + 72) == value2) break;
        ++value3;
        value4 += 108;
    }
    checked::checkIndex<108>(advance(self, 0x414), value3);
    const s32 value6 = value3 * 108;
    Object_21* object2 = pointer<Object_21>(at<s32>(self->field_418, value6));
    auto* to2 = (*to).get();
    if (to2 != object2) {
        (*to).address = addressOf(object2);
        hold(object2);
        if (to2 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&to2->field_4}) == 0) callVirtual(to2, 0);
    }
    checked::checkIndex<108>(advance(self, 0x414), value3);
    auto* child_4185 = self->field_418.get();
    auto* object3 = as<Object_24>(&child_4185->items_4[value6]);
    object->field_0 = at<s32>(child_4185, value6 + 4);
    object->field_4 = object3->field_4;
    object->field_8 = object3->field_8;
    object->field_C = object3->field_C;
    return true;
}

// 4FE630
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (B10.64 U3), kept below: still called in this file
void enter_4FE630(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    word4 = esi;
    esi = ecx;
    ecx = esi + 8;
    enter(c, entry - 4, game::exe::fn::other::BSP_AwardIndexList_DestroyActualStorage, game::exe::fn::menu::AwardIndexRecord_Destruct + 0xB);  // AwardIndexList_DestroyActualStorage
    ecx = memory<u32>(esi + 4);
    if (ecx == 0) goto at4FE657;
    eax = memory<u32>(esi);
    word8 = 1;
    eax += 1;
    wordC = eax;
    word10 = ecx;
    enter(c, entry - 0x10, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::menu::AwardIndexRecord_Destruct + 0x20);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x10, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::menu::AwardIndexRecord_Destruct + 0x27);  // SizedStoragePool_ReturnBlock
at4FE657:
    esi = word4;
    c.esp = entry + 4; return;
}


// 4FE7A0
// to polish: 2 places without a name
void TacticalLibrary_StopMovie() {
    exe::MoviePlayer_Stop(g_E18D48);
    String string{};
    string.length = 0;
    string.characters.address = 0;
    auto* object = pointer<Object_27>(game::exe::var::data::emptyText);
    Object_27* object2{};
    for (;;) {
        object2 = advance(object, 1);
        if (object->field_0 == 0) break;
        object = object2;
    }
    exe::NativeString_Resize(&string, advance(object2, -0xE18D79), 1);
    auto* characters = string.characters.get();
    if (characters) std::memcpy(characters, pointer<void>(game::exe::var::data::emptyText), u32(string.length + 1));
    exe::SoundStream_Start(g_E198AC->soundStream_50, &string);
    string.destroy();
    exe::SoundStream_RequestFadeIn(g_E198AC->soundStream_50);
}

// 4FF6F0
// to polish: 25 places without a name
void FrontEnd_ShowDifficultySelect(FrontEnd* self) {
    self->field_94 = 7;
    self->field_98 = 99;
    callVirtual(self->field_508.get(), 13, {0});
    callVirtual(self->field_50C.get(), 13, {0});
    callVirtual(self->field_510.get(), 13, {0});
    callVirtual(self->field_12C.get(), 13, {0});
    callVirtual(self->field_130.get(), 13, {0});
    callVirtual(self->field_128.get(), 13, {0});
    callVirtual(self->guiWidget_574.get(), 13 /* SetVisible */, {0});
    exe::GuiWidget_SetListenerFields(self->guiWidget_574, 0, 0);
    callVirtual(self->guiWidget_578.get(), 13 /* SetVisible */, {0});
    exe::GuiWidget_SetListenerFields(self->guiWidget_578, 0, 0);
    callVirtual(self->field_56C.get(), 13, {0});
    callVirtual(self->field_570.get(), 13, {0});
    auto* object = &self->field_278;
    s32 value = 40;
    for (;;) {
        callVirtual(pointer<void>(at<s32>(object, -160)), 13, {0});
        callVirtual(object->field_0.get(), 13, {0});
        object = advance(object, 4);
        const s32 value2 = value - 1;
        if (value == 1) break;
        value = value2;
    }
    callVirtual(self->field_A8.get(), 13, {0});
    callVirtual(self->field_4FC.get(), 13, {0});
    callVirtual(self->field_518.get(), 13, {1});
    struct { String part; u8 rest[48]; } string_{};
    String& string = string_.part;
    string.construct(pointer<char>(kText_FE_main_difficulty_title));
    exe::FrontEndFrame_Select(0, 0, 0, &string);
    string.destroy();
    string.construct(pointer<char>(game::exe::var::strings::empty));
    exe::MainMenuCommandBar_SetHelpLine(g_E1930C, &string);
    string.destroy();
    advance(&string, 32)->construct(pointer<char>(game::exe::var::strings::empty));
    advance(&string, 24)->construct(pointer<char>(kText_globals_back));
    advance(&string, 16)->construct(pointer<char>(game::exe::var::strings::empty));
    advance(&string, 8)->construct(pointer<char>(kText_globals_navigate));
    string.construct(pointer<char>(kText_FE_play));
    auto* mainMenuCommandBar = g_E1930C.get();
    exe::MainMenuCommandBar_Rebuild(mainMenuCommandBar, -94, &string, 0, -77, advance(&string, 8), 1, 0, advance(&string, 16), 1, -93, advance(&string, 24), 2, 0, advance(&string, 32), 1);
    string.destroy();
    advance(&string, 8)->destroy();
    advance(&string, 16)->destroy();
    advance(&string, 24)->destroy();
    advance(&string, 32)->destroy();
    exe::GuiListbox_ClearRows(self->guiListbox_C4);
    callVirtual(self->field_B8.get(), 13, {0});
    self->field_B8->field_77 = 1;
    exe::GuiWidget_GetResolvedPosition(self->guiListbox_C4, advance(&string, 32));
    callVirtual(self->guiListbox_C4.get(), 24 /* SetActive */, {1});
    auto* cloneSubtree = exe::GuiWidget_CloneSubtree(self->guiWidget_B0, 0);
    void* p = &self->field_68;
    cloneSubtree->handlesInput = 1;
    exe::GuiWidget_SetListenerFields(cloneSubtree, p, 0);
    cloneSubtree->secondPair = 1;
    at<float>(&string, 32) = 0.5f;
    at<float>(&string, 36) = 0.5f;
    callVirtual(cloneSubtree, 12 /* SetPivot */, {advance(&string, 32)});
    exe::GuiText_SetLocalisedCString(cloneSubtree, 0, kText_FE_easy, 1);
    cloneSubtree->field_77 = 0;
    exe::GuiListbox_InsertRow(self->guiListbox_C4, cloneSubtree, 0, 0);
    auto* cloneSubtree2 = exe::GuiWidget_CloneSubtree(self->guiWidget_B0, 0);
    cloneSubtree2->handlesInput = 1;
    exe::GuiWidget_SetListenerFields(cloneSubtree2, p, 0);
    at<float>(&string, 32) = 0.5f;
    at<float>(&string, 36) = 0.5f;
    callVirtual(cloneSubtree2, 12 /* SetPivot */, {advance(&string, 32)});
    exe::GuiText_SetLocalisedCString(cloneSubtree2, 0, kText_FE_normal, 1);
    cloneSubtree2->field_77 = 0;
    exe::GuiListbox_InsertRow(self->guiListbox_C4, cloneSubtree2, 0, 0);
    cloneSubtree2->secondPair = 1;
    auto* cloneSubtree3 = exe::GuiWidget_CloneSubtree(self->guiWidget_B0, 0);
    cloneSubtree3->handlesInput = 1;
    exe::GuiWidget_SetListenerFields(cloneSubtree3, p, 0);
    at<float>(&string, 44) = 0.5f;
    at<float>(&string, 48) = 0.5f;
    callVirtual(cloneSubtree3, 12 /* SetPivot */, {advance(&string, 44)});
    exe::GuiText_SetLocalisedCString(cloneSubtree3, 0, kText_FE_hard, 1);
    cloneSubtree3->field_77 = 0;
    cloneSubtree3->secondPair = 1;
    exe::GuiListbox_InsertRow(self->guiListbox_C4, cloneSubtree3, 0, 0);
    callVirtual(self->guiListbox_C4.get(), 13 /* SetVisible */, {1});
    self->guiListbox_C4->field_77 = 0;
    exe::GuiListbox_SelectIndex(self->guiListbox_C4, 1);
    exe::GuiListbox_ScrollBy(self->guiListbox_C4, 1);
    exe::GuiListbox_ScrollBy(self->guiListbox_C4, 2);
    exe::GuiListbox_ResetHighlight(self->guiListbox_C4, 1, 1);
    exe::GuiListbox_SelectIndex(self->guiListbox_C4, g_E188A8->field_6AC);
}

// 4FFD00
// to polish: 15 places without a name
void TacticalLibraryScreen_ShowUnlocksPage(TacticalLibraryScreen* self) {
    if (self->view == 6) {
        auto* result = as<Object_34>(exe::function_A9CA00(self->listbox));
        if (result) {
            auto* result2 = callVirtual<Object_35*>(result, 10);
            s32 value_4 = result2->field_4;
            if (value_4 == 0) value_4 = game::exe::var::data::emptyText;
            exe::function_BF8417(value_4);
            struct { String part; u8 rest[32]; } string_{};
            String& string = string_.part;
            exe::NativeString_Assign(&string, kText_globals_3dview);
            if (self->viewMode == 1) exe::NativeString_AssignCString(&string, kText_globals_2dview);
            exe::NativeString_Assign(advance(&string, 32), kText_globals_back);
            exe::NativeString_Assign(advance(&string, 24), kText_globals_change);
            exe::NativeString_Assign(advance(&string, 16), kText_globals_scroll_menu);
            exe::NativeString_Assign(advance(&string, 8), kText_globals_select);
            auto* mainMenuCommandBar = g_E1930C.get();
            exe::MainMenuCommandBar_Rebuild(mainMenuCommandBar, -94, advance(&string, 8), 0, -89, &string, 1, -78, advance(&string, 16), 1, -81, advance(&string, 24), 1, -93, advance(&string, 32), 2);
            advance(&string, 8)->destroy();
            advance(&string, 16)->destroy();
            advance(&string, 24)->destroy();
            advance(&string, 32)->destroy();
            exe::NativeString_Assign(advance(&string, 32), kText_FE_taclib_unlocks_title);
            exe::FrontEndFrame_Select(-1, 0, 0, advance(&string, 32));
            advance(&string, 32)->destroy();
            string.destroy();
        }
    }
}

// 500640
// to polish: 7 places without a name
void TacticalLibraryScreen_BuildNoseArtList(TacticalLibraryScreen* self) {
    auto* listbox = self->listbox.get();
    struct { String part; u8 rest[4]; } string_{};
    String& string = string_.part;
    at<s32>(&string, 8) = addressOf(self);
    callVirtual(listbox, 13 /* SetVisible */, {1});
    s32 value = 0;
    String string2{};
    struct { String part; u8 rest[260]; } string3_{};
    String& string3 = string3_.part;
    for (;;) {
        const s32 returnState = self->returnState;
        if (returnState >= 90 || returnState == value) {
            exe::sprintf(advance(&string3, 8), kText_s, table_E084F0[value]);
            auto* cloneSubtree = exe::GuiWidget_CloneSubtree(self->rowTemplate, 0);
            string2.construct(pointer<char>(kText_MenuItem_Text));
            auto* childByName = exe::GuiWidget_FindChildByName(cloneSubtree, &string2, 1);
            string2.destroy();
            exe::NativeString_FromInt(&string3, value);
            callVirtual(cloneSubtree, 11 /* AssignNodeName */, {&string3});
            cloneSubtree->field_77 = 0;
            string.construct(as<char>(advance(&string3, 8)));
            exe::GuiText_SetEllipsizedSource(childByName, 0, &string, -1.0f, 1);
            string.destroy();
            callVirtual(childByName, 13 /* SetVisible */, {1});
            exe::GuiListbox_InsertRow(at<s32>(pointer<u8>(at<s32>(&string, 8)), 184), cloneSubtree, 0, 0);
            string3.destroy();
            self = pointer<TacticalLibraryScreen>(at<s32>(&string, 8));
        }
        ++value;
        if (value >= 2) {
            exe::GuiListbox_ResetHighlight(self->listbox, 1, 1);
            return;
        }
    }
}

// 500A90
// to polish: 16 places without a name
void TacticalLibraryScreen_FillOrderOfBattleRow(TacticalLibraryScreen* self, s32 arg1) {
    checked::checkIndex<44>(advance(self, 0x45C), arg1);
    TacticalLibraryScreen* tacticalLibraryScreen = pointer<TacticalLibraryScreen>(arg1 * 44);
    const s32 value = at<s32>(self->field_460, s32(addressOf(tacticalLibraryScreen)));
    struct { String part; u8 rest[4]; } string_{};
    String& string = string_.part;
    at<s32>(&string, 8) = addressOf(tacticalLibraryScreen);
    exe::TacticalLibrary_FindEntryById(self, value);
    String string3{};
    string3.length = 0;
    string3.characters.address = 0;
    checked::checkIndex<44>(advance(self, 0x45C), arg1);
    exe::VehicleClassLua_GetNameOrNoUnlock(at<s32>(self->field_460, s32(addressOf(tacticalLibraryScreen))), &string3);
    auto* cloneSubtree = exe::GuiWidget_CloneSubtree(self->rowTemplate, 0);
    string.construct(pointer<char>(kText_MenuItem_Text));
    auto* childByName = exe::GuiWidget_FindChildByName(cloneSubtree, &string, 1);
    string.destroy();
    struct { String part; u8 rest[24]; } string4_{};
    String& string4 = string4_.part;
    exe::NativeString_FromInt(&string4, arg1);
    callVirtual(cloneSubtree, 11 /* AssignNodeName */, {&string4});
    cloneSubtree->field_77 = 0;
    exe::GuiText_SetEllipsizedSource(childByName, arg1, &string3, -1.0f, 1);
    callVirtual(childByName, 13 /* SetVisible */, {1});
    String string2{};
    string2.construct(pointer<char>(kText_NumUnits_Text));
    auto* childByName2 = exe::GuiWidget_FindChildByName(cloneSubtree, &string2, 1);
    auto* characters = string2.characters.get();
    string.length = addressOf(childByName2);
    if (characters) {
        SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(string2.length + 1);
        auto* singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, sizedStoragePool, 1);
    }
    callVirtual(childByName2, 13 /* SetVisible */, {1});
    checked::checkIndex<44>(advance(self, 0x45C), arg1);
    auto* child_4604 = self->field_460.get();
    if (at<s32>(child_4604, at<s32>(&string, 8) + 8) <= 0) {
        exe::GuiText_SetLocalisedCString(childByName2, arg1, s32(game::exe::var::rdata::rdata_CE3A90), 1);
    }
    else {
        checked::checkIndex<44>(advance(self, 0x45C), arg1);
        const s32 fromInt = exe::NativeString_FromInt(advance(&string4, 24), at<s32>(self->field_460, at<s32>(&string, 8) + 8));
        const s32 concat = exe::NativeString_Concat(exe::NativeString_Assign(advance(&string4, 16), s32(game::exe::var::rdata::rdata_CEB488)), advance(&string4, 8), fromInt);
        exe::GuiText_SetLocalisedSource(string.length, (arg1 & 0xFFFFFF00u) | 5, concat, 1);
        advance(&string4, 8)->destroy();
        advance(&string4, 16)->destroy();
        advance(&string4, 24)->destroy();
        childByName2 = pointer<GuiText>(string.length);
    }
    exe::GuiListbox_InsertRow(self->listbox, cloneSubtree, 0, 0);
    checked::checkIndex<44>(advance(self, 0x45C), arg1);
    if (at<s32>(self->field_460, at<s32>(&string, 8) + 8) == -1) {
        cloneSubtree->field_77 = 1;
        exe::GuiText_SetLocalisedCString(childByName2, -1, s32(game::exe::var::strings::empty), 1);
        self->listbox->field_121 = 1;
    }
    string4.destroy();
    string3.destroy();
}

x32::Rep rows[] = {
    {EXE_ROW(fn::app::BSP_TacticalLibraryScreen_SelectInitialEntry), "auto_menu", "TacticalLibraryScreen_SelectInitialEntry", GAME_STDCALL(TacticalLibraryScreen_SelectInitialEntry)},
    {EXE_ROW(fn::other::BSP_TacticalLibraryScreen_FindRowById), "auto_menu", "TacticalLibraryScreen_FindRowById", GAME_MEMBER(TacticalLibraryScreen_FindRowById)},
    {EXE_ROW(fn::menu::TacticalLibraryPreviewModel_Destruct), "auto_menu", "TacticalLibraryPreviewModel_Destruct", GAME_MEMBER(TacticalLibraryPreviewModel_Destruct)},
    {EXE_ROW(fn::menu::TacticalLibraryEntry_TidyVectors), "auto_menu", "TacticalLibraryEntry_TidyVectors", GAME_MEMBER(TacticalLibraryEntry_TidyVectors)},
    {EXE_ROW(fn::other::BSP_TacticalLibrary_CountAvailableMaps), "auto_menu", "TacticalLibrary_CountAvailableMaps", GAME_MEMBER(TacticalLibrary_CountAvailableMaps)},
    {EXE_ROW(fn::other::BSP_TacticalLibrary_CountAvailableMapsForSide), "auto_menu", "TacticalLibrary_CountAvailableMapsForSide", GAME_MEMBER(TacticalLibrary_CountAvailableMapsForSide)},
    {EXE_ROW(fn::menu::AwardIndexRecord_Destruct), "auto_menu", "AwardIndexRecord_Destruct", enter_4FE630},
    {EXE_ROW(fn::menu::TacticalLibrary_StopMovie), "auto_menu", "TacticalLibrary_StopMovie", GAME_STDCALL(TacticalLibrary_StopMovie)},
    {EXE_ROW(fn::other::BSP_FrontEnd_ShowDifficultySelect), "auto_menu", "FrontEnd_ShowDifficultySelect", GAME_MEMBER(FrontEnd_ShowDifficultySelect)},
    {EXE_ROW(fn::other::BSP_TacticalLibraryScreen_ShowUnlocksPage), "auto_menu", "TacticalLibraryScreen_ShowUnlocksPage", GAME_MEMBER(TacticalLibraryScreen_ShowUnlocksPage)},
    {EXE_ROW(fn::other::BSP_TacticalLibraryScreen_BuildNoseArtList), "auto_menu", "TacticalLibraryScreen_BuildNoseArtList", GAME_MEMBER(TacticalLibraryScreen_BuildNoseArtList)},
    {EXE_ROW(fn::other::BSP_TacticalLibraryScreen_FillOrderOfBattleRow), "auto_menu", "TacticalLibraryScreen_FillOrderOfBattleRow", GAME_MEMBER(TacticalLibraryScreen_FillOrderOfBattleRow)},
};
extern "C" const x32::Fn k3a_004FC8C0 = GAME_STDCALL(TacticalLibraryScreen_SelectInitialEntry); extern "C" void k3_004FC8C0(x32::Cpu& c) { k3a_004FC8C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004FCB30 = GAME_MEMBER(TacticalLibraryScreen_FindRowById); extern "C" void k3_004FCB30(x32::Cpu& c) { k3a_004FCB30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004FD3A0 = GAME_MEMBER(TacticalLibrary_CountAvailableMaps); extern "C" void k3_004FD3A0(x32::Cpu& c) { k3a_004FD3A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004FD500 = GAME_MEMBER(TacticalLibrary_CountAvailableMapsForSide); extern "C" void k3_004FD500(x32::Cpu& c) { k3a_004FD500(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004FF6F0 = GAME_MEMBER(FrontEnd_ShowDifficultySelect); extern "C" void k3_004FF6F0(x32::Cpu& c) { k3a_004FF6F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00500640 = GAME_MEMBER(TacticalLibraryScreen_BuildNoseArtList); extern "C" void k3_00500640(x32::Cpu& c) { k3a_00500640(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00500A90 = GAME_MEMBER(TacticalLibraryScreen_FillOrderOfBattleRow); extern "C" void k3_00500A90(x32::Cpu& c) { k3a_00500A90(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
