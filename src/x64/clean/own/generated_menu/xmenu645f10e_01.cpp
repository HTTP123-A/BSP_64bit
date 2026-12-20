// xmenu645f10e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenu645f10e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenu645f10e {
namespace {
// 645F10
s32 InGameHudRootScreen_Register(InGameHudRootScreen* self) {
    auto* string = &self->shownWeapon;
    self->selectionChanged = 0;
    self->wantedUnit = 0;
    self->forceSelection = 0;
    self->shownUnit = 0;
    exe::NativeString_Resize(string, 0, 0);
    auto* characters = string->characters.get();
    if (characters) std::memcpy(characters, pointer<void>(game::exe::var::strings::empty), u32(string->length));
    exe::FrontEndScreen_Register(self);
    auto* targetObserver = &self->observer;
    self->field_1C = 0;
    self->field_CC = 0;
    auto* target = targetObserver->target.get();
    if (target) {
        exe::Observer_UnregisterPair(target, targetObserver);
        targetObserver->target.address = 0;
    }
    self->awardTime = 0.0f;
    callVirtual(self, 5);
    self->shownReserve = 1.0f;
    return callVirtual<s32>(self->guiWidget_2C.get(), 13 /* SetVisible */, {0});
}

// 6463E0
s32 InGameHudRootScreen_LoadLayout(InGameHudRootScreen* self) {
    String string{};
    string.construct(pointer<char>(kText_GUI_powerups));
    self->guiWidget_F8.address = addressOf(exe::GuiManager_LoadPage(exe::GuiManager_GetOrCreate(0), 0, &string, 1, 0));
    string.destroy();
    string.construct(pointer<char>(kText_puptemplate_Icon));
    self->powerUpTemplate.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_F8, &string, 1));
    string.destroy();
    callVirtual(self->powerUpTemplate.get(), 13 /* SetVisible */, {0});
    string.construct(pointer<char>(kText_circletemplate_Section));
    self->clockTemplate.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_F8, &string, 1));
    string.destroy();
    callVirtual(self->clockTemplate.get(), 13 /* SetVisible */, {0});
    string.construct(pointer<char>(kText_GUI_unit));
    self->guiWidget_2C.address = addressOf(exe::GuiManager_LoadPage(exe::GuiManager_GetOrCreate(0), 0, &string, 1, 0));
    string.destroy();
    string.construct(pointer<char>(kText_unit_name_Text));
    self->nameText.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_2C, &string, 1));
    string.destroy();
    self->nameText->field_FC = 0;
    Vec3 place{};
    exe::GuiWidget_GetResolvedPosition(self->nameText, &place);
    auto* nameText = self->nameText.get();
    string.length = bitsOf(place.z + 0.0f);
    Vec3 place2{};
    place2.x = place.x + 0.006f;
    place2.y = place.y - 0.005f;
    place2.z = floatOf(string.length);
    exe::GuiWidget_SetResolvedPosition(nameText, &place2);
    string.construct(pointer<char>(kText_FlagJP_Icon));
    self->widgetSide1.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_2C, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_FlagUS_Icon));
    self->widgetSide0.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_2C, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_unit_payload_Icon));
    self->payloadIcon.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_2C, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_unit_HP_damage_Icon));
    self->healthBar.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_2C, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_unit_HP_healthy_Icon));
    self->secondBar.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_2C, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_unit_command_Icon));
    self->orderIcon.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_2C, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_GUI_selector));
    self->guiWidget_28.address = addressOf(exe::GuiManager_LoadPage(exe::GuiManager_GetOrCreate(0), 0, &string, 1, 0));
    string.destroy();
    callVirtual(self->guiWidget_28.get(), 13 /* SetVisible */, {0});
    string.construct(pointer<char>(kText_Units_Group));
    self->guiWidget_30.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_28, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_ClosedUnitHUD_Group));
    self->guiWidget_40.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_30, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_Medal_Icon));
    self->guiWidget_5C.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_40, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_Medal_Text));
    self->guiWidget_60.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_40, &string, 1));
    string.destroy();
    String string2{};
    string2.construct(pointer<char>(kText_WeaponInfo_Text));
    self->weaponText.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_28, &string2, 1));
    string2.destroy();
    return callVirtual<s32>(self->guiWidget_40.get(), 13 /* SetVisible */, {1});
}

// 646C50
char* InGameHudRootScreen_Exit(InGameHudRootScreen* self) {
    auto* string = &self->shownWeapon;
    self->shownUnit = 0;
    exe::NativeString_Resize(string, 0, 0);
    auto* characters = string->characters.get();
    if (characters) characters = as<char>(std::memcpy(characters, pointer<void>(game::exe::var::strings::empty), u32(string->length)));
    u32 value = 0u;
    for (;;) {
        auto* child_108 = self->field_108.get();
        if (!child_108) break;
        characters = pointer<char>(s32(self->field_10C.address - addressOf(child_108)) >> 2);
        if (value >= addressOf(characters)) break;
        checked::checkIndex<4>(advance(self, 0x104), value);
        auto* child_1082 = self->field_108.get();
        auto* p = pointer<s32>(addressOf(child_1082) + value * 4);
        Object_10* child_0 = pointer<Object_10>(*p);
        if (child_0) {
            characters = callVirtual<char*>(child_0, 1, {1});
            *p = 0;
        }
        ++value;
    }
    auto* child_10C = self->field_10C.get();
    checked::checkIteratorRange(at<u32>(self, 0x108), addressOf(child_10C));
    auto* child_1083 = self->field_108.get();
    checked::checkIteratorRange(at<u32>(self, 0x108), at<u32>(self, 0x10C));
    if (child_1083 == child_10C) return characters;
    char* s = pointer<char>(s32(self->field_10C.address - addressOf(child_10C)) >> 2);
    const s32 value2 = s32(addressOf(s)) * 4;
    auto* object = advance(child_1083, value2);
    if (s32(addressOf(s)) > 0) s = exe::memmove_s(child_1083, value2, child_10C, value2);
    self->field_10C.address = addressOf(object);
    return s;
}

// 646E20
// to polish: 2 places without a name
String* NativeStringPair_CopyConstruct(String* self, String* string) {
    self->length = 0;
    self->characters.address = 0;
    self->assign(*string);
    auto* string2 = advance(string, 8);
    auto* string3 = advance(self, 8);
    string3->length = 0;
    string3->characters.address = 0;
    string3->assign(*string2);
    return self;
}

// 647080
void InGameHudRootScreen_ToggleClosedRows(InGameHudRootScreen* self) {
    const s32 value_1C = self->field_1C;
    if (value_1C == 0) {
        const s32 value_CC = self->field_CC;
        const s32 value = value_CC - 34;
        if (value_CC == 34) {
            auto* object_11 = g_E188D8.get();
            auto* observer_3D0 = object_11->observer_3D0.get();
            if (callVirtual<bool>(observer_3D0, 23, {16}) || callVirtual<bool>(observer_3D0, 23, {22})) {
                self->field_1C = 1;
                exe::FrontEndManager_PushInterfaceRequest(g_E198C4, 35, object_11->observer_3D0);
            }
        }
        else if (value == 1) {
            auto* object_112 = g_E188D8.get();
            if (object_112->field_379 == 0) {
                const s32 value_1A8 = object_112->field_1A8;
                if (value_1A8 == 9 || value_1A8 == g_E188A8->field_18EC) {
                    self->field_1C = 1;
                    exe::FrontEndManager_PushInterfaceRequest(g_E198C4, 34, object_112->observer_3D0);
                }
            }
        }
    }
    else if (value_1C == 1) {
        auto* target = self->observer.target.get();
        self->field_1C = 0;
        if (target) exe::FrontEndManager_PushInterfaceRequest(g_E198C4, self->field_CC, target);
    }
}

// 647300
void InGameHudRoot_SetSpectatedUnit(InGameHudRoot* self, Unit* unit2) {
    if (exe::Unit_IsSelectableForControl(unit2, g_E188A8->field_18EC, 1)) {
        exe::InGameHudRoot_SetControlledUnit(self, unit2);
        if (!g_E188D8) {
            auto* frontEndManager = g_E198C4.get();
            if (frontEndManager->currentInterface == frontEndManager->requestedInterface && frontEndManager->currentArgument == frontEndManager->requestedArgument) {
                exe::FrontEndManager_PushInterfaceRequest(frontEndManager, 52, 0);
            }
        }
        else {
            exe::InGameHudRoot_PushControlledUnitInterface();
        }
    }
}

// 6473E0
void function_6473E0() {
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

// 647450
void function_647450() {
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

// 647AA0
void function_647AA0(s32 i, s32 arg2) {
    for (; i != arg2; i += 16) exe::NativeStringPair_DestroyStorage(i);
}

// 647AD0
void function_647AD0(Object_4* self) {
    s32 i = self->field_4;
    if (i != 0) {
        const s32 value_8 = self->field_8;
        for (; i != value_8; i += 16) exe::NativeStringPair_DestroyStorage(i);
        exe::free(self->field_4);
    }
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
}

// 647B20
s32 function_647B20(u32 value, s32 arg1, s32 arg2, s32 arg3) {
    exe::function_647540(arg1, arg2, arg3, value, arg3, value & 0xFFFFFF00u);
    return arg2 * 16 + arg1;
}

// 647DB0
void InGameHudRootScreen_Destruct(InGameHudRootScreen* self) {
    auto* callbackOwner = &self->listener;
    self->table = kTable_InGameHudRootScreen;
    callbackOwner->field_0 = kTable_InGameHudRootScreen_;
    auto* orCreate = exe::GuiManager_GetOrCreate(self);
    exe::GuiManager_RemoveAndDestroyPage(orCreate, self->guiWidget_28);
    auto* orCreate2 = exe::GuiManager_GetOrCreate(0);
    exe::GuiManager_RemoveAndDestroyPage(orCreate2, self->guiWidget_2C);
    auto* orCreate3 = exe::GuiManager_GetOrCreate(0);
    exe::GuiManager_RemoveAndDestroyPage(orCreate3, self->guiWidget_F8);
    const s32 value_168 = self->field_168;
    if (value_168 != 0) exe::free(value_168);
    self->field_168 = 0;
    self->field_16C = 0;
    self->field_170 = 0;
    const s32 value_158 = self->field_158;
    if (value_158 != 0) exe::free(value_158);
    self->field_158 = 0;
    self->field_15C = 0;
    self->field_160 = 0;
    const s32 value_148 = self->field_148;
    if (value_148 != 0) exe::free(value_148);
    self->field_148 = 0;
    self->field_14C = 0;
    self->field_150 = 0;
    const s32 value_138 = self->field_138;
    if (value_138 != 0) exe::free(value_138);
    self->field_138 = 0;
    self->field_13C = 0;
    self->field_140 = 0;
    const s32 value_128 = self->field_128;
    if (value_128 != 0) exe::free(value_128);
    self->field_128 = 0;
    self->field_12C = 0;
    self->field_130 = 0;
    const s32 value_118 = self->field_118;
    if (value_118 != 0) exe::free(value_118);
    self->field_118 = 0;
    self->field_11C = 0;
    self->field_120 = 0;
    auto* child_108 = self->field_108.get();
    if (child_108) exe::free(child_108);
    self->field_108.address = 0;
    self->field_10C.address = 0;
    self->field_110 = 0;
    exe::TargetObserver_Destruct(&self->observer);
    exe::function_647AD0(&self->field_AC);
    const s32 value_A0 = self->field_A0;
    if (value_A0 != 0) exe::free(value_A0);
    self->field_A0 = 0;
    self->field_A4 = 0;
    self->field_A8 = 0;
    const s32 value_90 = self->field_90;
    if (value_90 != 0) exe::free(value_90);
    self->field_90 = 0;
    self->field_94 = 0;
    self->field_98 = 0;
    self->shownWeapon.destroy();
    exe::CallbackOwner_Destroy(callbackOwner);
    exe::FrontEndScreen_Destruct(self);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::InGameHudRootScreen_Register), "auto_menu", "InGameHudRootScreen_Register", GAME_MEMBER(InGameHudRootScreen_Register)},
    {EXE_ROW(fn::menu::InGameHudRootScreen_LoadLayout), "auto_menu", "InGameHudRootScreen_LoadLayout", GAME_MEMBER(InGameHudRootScreen_LoadLayout)},
    {EXE_ROW(fn::menu::InGameHudRootScreen_Exit), "auto_menu", "InGameHudRootScreen_Exit", GAME_MEMBER(InGameHudRootScreen_Exit)},
    {EXE_ROW(fn::other::BSP_NativeStringPair_CopyConstruct_00646E20), "auto_menu", "NativeStringPair_CopyConstruct", GAME_MEMBER(NativeStringPair_CopyConstruct)},
    {EXE_ROW(fn::menu::InGameHudRootScreen_ToggleClosedRows), "auto_menu", "InGameHudRootScreen_ToggleClosedRows", GAME_MEMBER(InGameHudRootScreen_ToggleClosedRows)},
    {EXE_ROW(fn::unit::show), "auto_menu", "InGameHudRoot_SetSpectatedUnit", GAME_MEMBER(InGameHudRoot_SetSpectatedUnit)},
    {EXE_ROW(fn::menu::fn_6473E0), "auto_menu", "function_6473E0", GAME_STDCALL(function_6473E0)},
    {EXE_ROW(fn::menu::function_647450), "auto_menu", "function_647450", GAME_STDCALL(function_647450)},
    {EXE_ROW(fn::menu::fn_647AA0), "auto_menu", "function_647AA0", GAME_STDCALL(function_647AA0)},
    {EXE_ROW(fn::menu::fn_647AD0), "auto_menu", "function_647AD0", GAME_MEMBER(function_647AD0)},
    {EXE_ROW(fn::menu::fn_647B20), "auto_menu", "function_647B20", GAME_MEMBER(function_647B20)},
    {EXE_ROW(fn::hud::BSP_InGameHudRootScreen_Destruct), "auto_menu", "InGameHudRootScreen_Destruct", GAME_MEMBER(InGameHudRootScreen_Destruct)},
};
extern "C" const x32::Fn k3a_00646E20 = GAME_MEMBER(NativeStringPair_CopyConstruct); extern "C" void k3_00646E20(x32::Cpu& c) { k3a_00646E20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00647300 = GAME_MEMBER(InGameHudRoot_SetSpectatedUnit); extern "C" void k3_00647300(x32::Cpu& c) { k3a_00647300(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006473E0 = GAME_STDCALL(function_6473E0); extern "C" void k3_006473E0(x32::Cpu& c) { k3a_006473E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00647AA0 = GAME_STDCALL(function_647AA0); extern "C" void k3_00647AA0(x32::Cpu& c) { k3a_00647AA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00647AD0 = GAME_MEMBER(function_647AD0); extern "C" void k3_00647AD0(x32::Cpu& c) { k3a_00647AD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00647B20 = GAME_MEMBER(function_647B20); extern "C" void k3_00647B20(x32::Cpu& c) { k3a_00647B20(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
