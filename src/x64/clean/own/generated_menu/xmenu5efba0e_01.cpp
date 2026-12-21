// xmenu5efba0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/shared/containers.h"
#include "xmenu5efba0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xmenu5efba0e {
namespace {
// 5EFBA0
s32 NativeStringVector_FindCaseInsensitive(Object_1* self, Object_2* actualKey) {
    auto* child_0 = self->field_0.get();
    const u32 value = addressOf(elementAt(self->field_0, self->field_4));
    for (; addressOf(child_0) < value; ++child_0) {
        const s32 value_0 = child_0->field_0;
        const s32 value_02 = actualKey->field_0;
        if (value_0 == value_02) {
            s32 stricmp{};
            if (value_0 == 0) {
                stricmp = value_02 != 0 ? -1 : 0;
            }
            else if (value_02 == 0) {
                stricmp = 1;
            }
            else {
                stricmp = exe::stricmp(child_0->field_4, actualKey->field_4);
            }
            if (stricmp == 0) {
                const s32 value2 = s32(addressOf(child_0) - self->field_0.address) >> 3;
                return value2;
            }
        }
    }
    return -1;
}

// 5EFF10
// to be polished: plain form, because: plain form asked for
void enter_5EFF10(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4);
    u32 &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14);
    u32 &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C);
    word4 = edi;
    edi = arg2;
    if (arg1 == edi) goto at5EFF9A;
    word8 = ebx;
    wordC = ebp;
    ebp = arg3;
    word10 = esi;
    ebx = ebp + 8;
    esi = edi + 8;
    goto at5EFF30;
at5EFF30:
    edi -= 0x10u;
    ebp -= 0x10u;
    esi -= 0x10u;
    ebx -= 0x10u;
    if (ebp == edi) goto at5EFF65;
    eax = memory<u32>(edi);
    word14 = 1;
    word18 = eax;
    ecx = ebp;
    enter(c, entry - 0x18, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::menu::fn_5EFF10 + 0x3C);  // NativeString_Resize
    if (memory<u32>(edi) == 0) goto at5EFF65;
    ecx = memory<u32>(ebp);
    edx = memory<u32>(esi - 4);
    eax = memory<u32>(ebx - 4);
    word14 = ecx;
    word18 = edx;
    word1C = eax;
    enter(c, entry - 0x1C, game::exe::fn::other::memcpy, game::exe::fn::menu::fn_5EFF10 + 0x52);  // _memcpy
at5EFF65:
    if (ebx == esi) goto at5EFF8D;
    ecx = memory<u32>(esi);
    word14 = 1;
    word18 = ecx;
    ecx = ebx;
    enter(c, entry - 0x18, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::menu::fn_5EFF10 + 0x65);  // NativeString_Resize
    if (memory<u32>(esi) == 0) goto at5EFF8D;
    edx = memory<u32>(ebx);
    eax = memory<u32>(esi + 4);
    ecx = memory<u32>(ebx + 4);
    word14 = edx;
    word18 = eax;
    word1C = ecx;
    enter(c, entry - 0x1C, game::exe::fn::other::memcpy, game::exe::fn::menu::fn_5EFF10 + 0x7A);  // _memcpy
at5EFF8D:
    if (edi != arg1) goto at5EFF30;
    esi = word10;
    eax = ebp;
    ebp = wordC;
    ebx = word8;
    edi = word4;
    c.esp = entry + 4; return;
at5EFF9A:
    eax = arg3;
    edi = word4;
    c.esp = entry + 4; return;
}

// 5F0090
void OptionsScreen_ShowRestartNotice() {
    String string3{};
    string3.construct(pointer<char>(game::exe::var::strings::empty));
    String string2{};
    string2.construct(pointer<char>(kText_FE_opt_restart));
    String string{};
    exe::NativeString_Assign(&string, s32(game::exe::var::strings::empty));
    auto* singleton = exe::MenuPromptScreen_GetSingleton(0);
    exe::MenuPromptScreen_Raise(singleton, 0, &string2, 2, 0, 0, &string3, 0, 0, string.length, string.characters, 1);
    string2.destroy();
    string3.destroy();
}

// 5F0250
s32 OptionsScreen_Register(OptionsScreen* self) {
    exe::FrontEndScreen_Register(self);
    String string{};
    string.construct(pointer<char>(kText_Options));
    self->children = exe::GuiManager_LoadPage(exe::GuiManager_GetOrCreate(0), 0, &string, 1, 0);
    string.destroy();
    String string2{};
    string2.construct(pointer<char>(kText_FE_options));
    self->field_80 = exe::GuiManager_LoadPage(exe::GuiManager_GetOrCreate(0), 0, &string2, 1, 0);
    string2.destroy();
    self->field_A8 = 0;
    self->field_25C = 0;
    self->field_78 = 0;
    return callVirtual<s32>(self, 5 /* BindWidgets */);
}

// 5F0390
void OptionsScreen_FindAutoControlGroup(OptionsScreen* self, s32 extra) {
    String string{};
    string.construct(pointer<char>(kText_dodgeListboxAutoControl_Group));
    exe::GuiWidget_SetListenerFields(exe::GuiWidget_FindChildByName(self, &string, 1), extra, 0);
    string.destroy();
}

// 5F0800
void OptionsScreen_SetRowValueText(OptionsScreen* self, s32 arg1, s32 assign, s32 arg3, s32 arg4) {
    String string{};
    string.construct(pointer<char>(kText_var_Text));
    auto* childByName = exe::GuiWidget_FindChildByName(exe::STL_inst(self->list, arg1), &string, 1);
    string.destroy();
    if (u8(arg4) != 0) {
        exe::GuiText_SetLocalisedCString(childByName, 0, kText_FE_opt_damagedcontent, 1);
        return;
    }
    String string2{};
    u32 value{};
    if (u8(arg3) == 0) {
        value = 0u;
    }
    else {
        assign = exe::NativeString_Assign(&string2, kText_FE_opt_newcontent);
        value = 1u;
    }
    exe::GuiText_SetLocalisedSource(childByName, value, assign, 1);
    if (value & 1) string2.destroy();
}

// 5F0A80
void OptionsScreen_LeaveToMainMenu(OptionsScreen* self) {
    g_E19698->field_4 = 0;
    String string{};
    string.construct(pointer<char>(game::exe::var::strings::empty));
    exe::MainMenuCommandBar_SetHelpLine(g_E1930C, &string);
    string.destroy();
    auto* object_10 = g_E198C4.get();
    if (!object_10) {
        exe::Game_RequestState(g_E188A8, 22);
        exe::Game_RequestState(g_E188A8, 4);
    }
    else if (g_E188A8->sessionMode == 0) {
        callVirtual(object_10, 2);
        g_E198C4->field_D8->field_4 = 1;
    }
    else {
        callVirtual(g_E198B4.get(), 2);
    }
    self->field_A8 = 0;
    self->field_25C = 0;
}

// 5F0B90
void OptionsScreen_SaveInputModifiers(OptionsScreen* self, s32 extra) {
    String string{};
    String string2{};
    String string3{};
    if (g_F88A30 != 0) {
        self = g_F8ABE8.get();
        if (exe::XenonSystemManager_HasSelectedUser(self)) {
            exe::NativeString_Assign(&string3, s32(game::exe::var::strings::empty));
            exe::NativeString_Assign(&string2, kText_FE_xbox_xsm_saveconfirm);
            exe::NativeString_Assign(&string, s32(game::exe::var::strings::empty));
            auto* singleton = exe::MenuPromptScreen_GetSingleton(0);
            exe::MenuPromptScreen_Raise(singleton, 0, &string2, 1, kFunction_PromptResult_ApplyAndSaveSettings, 0, &string3, 0, 0, string.length, string.characters, 1);
            string2.destroy();
            string3.destroy();
            return;
        }
    }
    exe::function_4C1710(self);
    exe::function_A4C2D0(1);
    exe::Settings_ApplyAll(game::exe::var::settingsObject, extra);
    exe::Settings_SaveToProfile(kFunction_StorageOperation_EmptyContinuation);
}

// 5F0CD0
// to polish: 81 places without a name
void OptionsScreen_RefreshHelpLine() {
    struct { String part; u8 rest[160]; } string_{};
    String& string = string_.part;
    advance(&string, 36)->construct(pointer<char>(game::exe::var::rdata::rdata_CE3A90));
    advance(&string, 24)->construct(pointer<char>(game::exe::var::rdata::rdata_CE3A90));
    advance(&string, 16)->construct(pointer<char>(game::exe::var::rdata::rdata_CE3A90));
    advance(&string, 8)->construct(pointer<char>(game::exe::var::rdata::rdata_CE3A90));
    string.construct(pointer<char>(game::exe::var::rdata::rdata_CE3A90));
    auto* mainMenuCommandBar = g_E1930C.get();
    exe::MainMenuCommandBar_Rebuild(mainMenuCommandBar, 0, &string, 1, 0, advance(&string, 8), 1, 0, advance(&string, 16), 1, 0, advance(&string, 24), 1, 0, advance(&string, 36), 1);
    string.destroy();
    advance(&string, 8)->destroy();
    advance(&string, 16)->destroy();
    advance(&string, 24)->destroy();
    advance(&string, 36)->destroy();
    at<u8>(&string, 35) = g_F88A30;
    string.construct(pointer<char>(kText_globals_cancel));
    advance(&string, 8)->construct(pointer<char>(kText_globals_change));
    advance(&string, 16)->construct(pointer<char>(kText_globals_navigate));
    advance(&string, 24)->construct(pointer<char>(kText_globals_default));
    advance(&string, 36)->construct(pointer<char>(kText_globals_accept));
    auto* mainMenuCommandBar2 = g_E1930C.get();
    exe::MainMenuCommandBar_Rebuild(mainMenuCommandBar2, -94, advance(&string, 36), 0, -89, advance(&string, 24), 1, -77, advance(&string, 16), 1, -81, advance(&string, 8), 1, -93, &string, 2);
    advance(&string, 36)->destroy();
    advance(&string, 24)->destroy();
    advance(&string, 16)->destroy();
    advance(&string, 8)->destroy();
    string.destroy();
    const s32 global_E19650 = g_E19650;
    char* p{};
    s32 value{};
    if (global_E19650 == 0) {
        exe::NativeString_Assign(advance(&string, 156), kText_globals_back);
        exe::NativeString_Assign(advance(&string, 140), s32(game::exe::var::strings::empty));
        exe::NativeString_Assign(advance(&string, 124), s32(game::exe::var::strings::empty));
        exe::NativeString_Assign(advance(&string, 108), kText_globals_navigate);
        exe::NativeString_Assign(advance(&string, 92), kText_globals_select);
        auto* mainMenuCommandBar3 = g_E1930C.get();
        exe::MainMenuCommandBar_Rebuild(mainMenuCommandBar3, -94, advance(&string, 92), 0, -77, advance(&string, 108), 1, 0, advance(&string, 124), 1, 0, advance(&string, 140), 1, -93, advance(&string, 156), 2);
        advance(&string, 92)->destroy();
        advance(&string, 108)->destroy();
        advance(&string, 124)->destroy();
        advance(&string, 140)->destroy();
        p = pointer<char>(at<s32>(&string, 160));
        if (!p) return;
        value = at<s32>(&string, 156);
    }
    else if (global_E19650 == 4) {
        const s32 value2 = at<u8>(&string, 35);
        part<u8>(string.length, 0) = u8(u8(u8(value2) != 0 ? 246 : 0) + 175);
        const s32 value3 = u8(value2) != 0 ? kText_FE_layout : kText_globals_change;
        exe::NativeString_Assign(advance(&string, 76), value3);
        exe::NativeString_Assign(advance(&string, 60), kText_globals_cancel);
        exe::NativeString_Assign(advance(&string, 52), kText_globals_navigate);
        exe::NativeString_Assign(advance(&string, 100), kText_globals_default);
        exe::NativeString_Assign(advance(&string, 148), kText_globals_accept);
        const s32 length2 = string.length;
        auto* mainMenuCommandBar4 = g_E1930C.get();
        exe::MainMenuCommandBar_Rebuild(mainMenuCommandBar4, -94, advance(&string, 148), 0, -89, advance(&string, 100), 1, -77, advance(&string, 52), 1, length2, advance(&string, 76), 1, -93, advance(&string, 60), 2);
        advance(&string, 148)->destroy();
        advance(&string, 100)->destroy();
        advance(&string, 52)->destroy();
        advance(&string, 60)->destroy();
        p = pointer<char>(at<s32>(&string, 80));
        if (!p) return;
        value = at<s32>(&string, 76);
    }
    else {
        if (global_E19650 != 7) return;
        exe::NativeString_Assign(advance(&string, 44), kText_globals_cancel);
        exe::NativeString_Assign(advance(&string, 116), kText_globals_change);
        exe::NativeString_Assign(advance(&string, 68), kText_globals_navigate);
        exe::NativeString_Assign(advance(&string, 132), s32(game::exe::var::strings::empty));
        exe::NativeString_Assign(advance(&string, 84), kText_globals_accept);
        auto* mainMenuCommandBar5 = g_E1930C.get();
        exe::MainMenuCommandBar_Rebuild(mainMenuCommandBar5, -94, advance(&string, 84), 0, 0, advance(&string, 132), 1, -77, advance(&string, 68), 1, -81, advance(&string, 116), 1, -93, advance(&string, 44), 2);
        advance(&string, 84)->destroy();
        advance(&string, 132)->destroy();
        advance(&string, 68)->destroy();
        advance(&string, 116)->destroy();
        p = pointer<char>(at<s32>(&string, 48));
        if (!p) return;
        value = at<s32>(&string, 44);
    }
    auto* singleton = exe::SizedStoragePool_GetSingleton(p);
    exe::SizedStoragePool_ReturnBlock(singleton, singleton, p, value + 1, 1);
}

// 5F1620
void OptionsScreen_ShowValueArrows(GuiWidget* guiWidget) {
    guiWidget->field_77 = 1;
    String string{};
    string.construct(pointer<char>(kText_arrow_left_Icon));
    exe::GuiWidget_SetListenerFields(exe::GuiWidget_FindChildByName(guiWidget, &string, 1), 0, 0);
    string.destroy();
    String string2{};
    string2.construct(pointer<char>(kText_arrow_right_Icon));
    exe::GuiWidget_SetListenerFields(exe::GuiWidget_FindChildByName(guiWidget, &string2, 1), 0, 0);
    string2.destroy();
}

// 5F1750
String* NativeString_FromUnsigned(String* self, s32 value) {
    self->length = 0;
    self->characters.address = 0;
    u32 local[13]{};
    exe::sprintf(local, kText_u, value);
    String string{};
    string.length = 0;
    string.characters.address = 0;
    exe::NativeString_Resize(&string, s32(std::strlen(as<char>(local))), 1);
    auto* characters = string.characters.get();
    const s32 length2 = string.length;
    if (characters) std::memcpy(characters, local, u32(length2 + 1));
    if (self != &string) {
        exe::NativeString_Resize(self, length2, 1);
        if (length2 != 0) std::memcpy(self->characters.get(), characters, u32(self->length));
    }
    if (characters) {
        auto* singleton = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, length2 + 1, 1);
    }
    return self;
}

// 5F1840
String* NativeString_ConstructSignedDecimal(String* self, s32 value) {
    self->length = 0;
    self->characters.address = 0;
    u32 local[13]{};
    exe::sprintf(local, kText_d, value);
    String string{};
    string.length = 0;
    string.characters.address = 0;
    exe::NativeString_Resize(&string, s32(std::strlen(as<char>(local))), 1);
    auto* characters = string.characters.get();
    const s32 length2 = string.length;
    if (characters) std::memcpy(characters, local, u32(length2 + 1));
    if (self != &string) {
        exe::NativeString_Resize(self, length2, 1);
        if (length2 != 0) std::memcpy(self->characters.get(), characters, u32(self->length));
    }
    if (characters) {
        auto* singleton = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, length2 + 1, 1);
    }
    return self;
}

// ---- functions whose arguments come in registers
void enter_5F0B90(Cpu& c) { enterPrivate(c, 0, [&] { return OptionsScreen_SaveInputModifiers(incoming<OptionsScreen*>(c.ecx), incoming<s32>(c.ebx)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_NativeStringVector_FindCaseInsensitive), "auto_menu", "NativeStringVector_FindCaseInsensitive", GAME_MEMBER(NativeStringVector_FindCaseInsensitive)},
    {s32(game::exe::fn::menu::fn_5EFF10), "auto_menu", "sub_5EFF10", enter_5EFF10},
    {EXE_ROW(fn::other::BSP_OptionsScreen_ShowRestartNotice), "auto_menu", "OptionsScreen_ShowRestartNotice", GAME_STDCALL(OptionsScreen_ShowRestartNotice)},
    {EXE_ROW(fn::menu::OptionsScreen_Register), "auto_menu", "OptionsScreen_Register", GAME_MEMBER(OptionsScreen_Register)},
    {EXE_ROW(fn::other::BSP_OptionsScreen_FindAutoControlGroup), "auto_menu", "OptionsScreen_FindAutoControlGroup", GAME_REGISTERS(OptionsScreen_FindAutoControlGroup)},
    {EXE_ROW(fn::hud::BSP_OptionsScreen_SetRowValueText), "auto_menu", "OptionsScreen_SetRowValueText", GAME_MEMBER(OptionsScreen_SetRowValueText)},
    {EXE_ROW(fn::hud::BSP_OptionsScreen_LeaveToMainMenu), "auto_menu", "OptionsScreen_LeaveToMainMenu", GAME_MEMBER(OptionsScreen_LeaveToMainMenu)},
    {s32(game::exe::fn::optionsScreen::saveInputModifiers), "auto_menu", "OptionsScreen_SaveInputModifiers", enter_5F0B90},
    {EXE_ROW(fn::optionsScreen::refreshHelpLine), "auto_menu", "OptionsScreen_RefreshHelpLine", GAME_STDCALL(OptionsScreen_RefreshHelpLine)},
    {EXE_ROW(fn::other::BSP_OptionsScreen_ShowValueArrows), "auto_menu", "OptionsScreen_ShowValueArrows", GAME_STDCALL(OptionsScreen_ShowValueArrows)},
    {EXE_ROW(fn::other::BSP_NativeString_FromUnsigned_005f1750), "auto_menu", "NativeString_FromUnsigned", GAME_MEMBER(NativeString_FromUnsigned)},
    {EXE_ROW(fn::other::BSP_NativeString_ConstructSignedDecimal), "auto_menu", "NativeString_ConstructSignedDecimal", GAME_MEMBER(NativeString_ConstructSignedDecimal)},
};
extern "C" const x32::Fn k3a_005F0CD0 = GAME_STDCALL(OptionsScreen_RefreshHelpLine); extern "C" void k3_005F0CD0(x32::Cpu& c) { k3a_005F0CD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005EFBA0 = GAME_MEMBER(NativeStringVector_FindCaseInsensitive); extern "C" void k3_005EFBA0(x32::Cpu& c) { k3a_005EFBA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005F0390 = GAME_REGISTERS(OptionsScreen_FindAutoControlGroup); extern "C" void k3_005F0390(x32::Cpu& c) { k3a_005F0390(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005F0800 = GAME_MEMBER(OptionsScreen_SetRowValueText); extern "C" void k3_005F0800(x32::Cpu& c) { k3a_005F0800(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005F0A80 = GAME_MEMBER(OptionsScreen_LeaveToMainMenu); extern "C" void k3_005F0A80(x32::Cpu& c) { k3a_005F0A80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005F1620 = GAME_STDCALL(OptionsScreen_ShowValueArrows); extern "C" void k3_005F1620(x32::Cpu& c) { k3a_005F1620(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005F1750 = GAME_MEMBER(NativeString_FromUnsigned); extern "C" void k3_005F1750(x32::Cpu& c) { k3a_005F1750(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005F1840 = GAME_MEMBER(NativeString_ConstructSignedDecimal); extern "C" void k3_005F1840(x32::Cpu& c) { k3a_005F1840(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_005EFF10 = &::game::xmenu5efba0e::enter_5EFF10; extern "C" void k3_005EFF10(x32::Cpu& c) { k3a_005EFF10(c); }   // K3 direct target (batch 6: adapter of this module)
