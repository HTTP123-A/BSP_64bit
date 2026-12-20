// xmenu51aa70e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenu51aa70e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenu51aa70e {
namespace {
// 51AA70
// to polish: block left with break
void BriefingScreen_OnWidgetActivated(BriefingScreen* self, s32 arg1) {
    Object_3 local{};
    u32 value{};
    do {
        exe::FrontEnd_ReadAction55(as<FrontEnd>(local.items_3));
        if (s32(local.items_3[0]) == 0) {
            value = 0u;
        }
        else {
            if (arg1 == self->field_FC) {
                --self->historyPage;
            }
            else {
                if (arg1 != self->field_100) {
                    value = 0u;
                    break;
                }
                ++self->historyPage;
            }
            exe::BriefingScreen_CountPages(advance(self, -12));
            value = 0u;
        }
    } while (false);
    for (;;) {
        auto* child_AC = self->field_AC.get();
        if (!child_AC || value >= u32(self->field_B0 - s32(addressOf(child_AC)) >> 2)) return;
        checked::checkIndex<4>(advance(self, 0xA8), value);
        if (arg1 == self->field_AC.get()[s32(value)]) exe::GuiListbox_SelectIndex(self->guiListbox_60, value);
        ++value;
    }
}

// 51B1B0
s32 BriefingScreen_Exit(BriefingScreen* self) {
    const s32 value_34 = self->field_34;
    auto* object = &self->field_2C;
    checked::checkIteratorRange(at<u32>(object, 4), value_34);
    const s32 value_4 = object->field_4;
    checked::checkIteratorRange(value_4, at<u32>(object, 8));
    u32 local[2]{};
    exe::function_51AEB0(object, local, object, value_4, object, value_34);
    const s32 value_44 = self->field_44;
    auto* object2 = &self->field_3C;
    checked::checkIteratorRange(at<u32>(object2, 4), value_44);
    const s32 value_42 = object2->field_4;
    checked::checkIteratorRange(value_42, at<u32>(object2, 8));
    exe::function_51AEB0(object2, local, object2, value_42, object2, value_44);
    callVirtual(self->field_28.get(), 13, {0});
    callVirtual(self->objectivesA.get(), 13 /* SetVisible */, {0});
    callVirtual(self->field_20.get(), 13, {0});
    return callVirtual<s32>(self->objectivesB.get(), 13, {0});
}

// 51B250
// to polish: 7 places without a name
void BriefingScreen_OnListboxActivate(BriefingScreen* self, u32, u32) {
    const s32 selectedIndex = exe::GuiListbox_GetSelectedIndex(self->guiListbox_10);
    if (selectedIndex == self->field_48 + self->field_44) return;
    const s32 value_4C = self->field_4C;
    checked::checkIndex<4>(advance(self, 0x24), value_4C);
    exe::SceneNode_SetVisibilityFactor(self->field_28->guiWidget_0[value_4C]->sceneNode, 0.5f, 1);
    String string{};
    exe::NativeString_Assign(&string, kText_Text);
    const s32 value_4C2 = self->field_4C;
    checked::checkIndex<4>(advance(self, 0x24), value_4C2);
    callVirtual(exe::GuiWidget_FindChildByNameSuffix(self->field_28->guiWidget_0[value_4C2], &string), 13, {0});
    string.destroy();
    const s32 value_4C3 = self->field_4C;
    checked::checkIndex<4>(advance(self, 0x34), value_4C3);
    exe::SceneNode_SetVisibilityFactor(self->field_38->items_0[value_4C3]->sceneNode_4C, 0.5f, 1);
    const s32 value = selectedIndex * 4;
    checked::checkIndex<4>(advance(self, 0x24), selectedIndex);
    exe::SceneNode_SetVisibilityFactor(at<s32>(pointer<u8>(at<s32>(self->field_28, value)), 76), 1.0f, 1);
    String string2{};
    exe::NativeString_Assign(&string2, kText_Text);
    checked::checkIndex<4>(advance(self, 0x24), selectedIndex);
    callVirtual(exe::GuiWidget_FindChildByNameSuffix(at<s32>(self->field_28, value), &string2), 13, {1});
    string2.destroy();
    checked::checkIndex<4>(advance(self, 0x34), selectedIndex);
    exe::SceneNode_SetVisibilityFactor(at<s32>(pointer<u8>(at<s32>(self->field_38, value)), 76), 1.0f, 1);
    self->field_4C = selectedIndex;
}

// 51BA70
void function_51BA70() {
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

// 51BAE0
void function_51BAE0() {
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

// 51BC10
bool TMPL_DwordVector_ConstructN(Object_13* self, Bad_alloc_std* bad_alloc_std) {
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    if (!bad_alloc_std) return false;
    if (bad_alloc_std > pointer<Bad_alloc_std>(0x3FFFFFFF)) exe::function_51BA70();
    const s32 result = exe::function_51A520(bad_alloc_std);
    self->field_4 = result;
    self->field_8 = result;
    self->field_C = result + s32(addressOf(bad_alloc_std)) * 4;
    return true;
}

// 51CBB0
void BriefingMissionData_Destroy(BriefingMissionData* self) {
    const s32 value_4 = self->field_2C.field_4;
    auto* object = &self->field_2C;
    if (value_4 != 0) {
        exe::STL_NativeStringRange_Destroy(value_4, object->field_8, object, self);
        exe::free(object->field_4);
    }
    object->field_4 = 0;
    object->field_8 = 0;
    object->field_C = 0;
    const s32 value_42 = self->field_1C.field_4;
    auto* object2 = &self->field_1C;
    if (value_42 != 0) {
        exe::STL_NativeStringRange_Destroy(value_42, object2->field_8, object2, self);
        exe::free(object2->field_4);
    }
    object2->field_4 = 0;
    object2->field_8 = 0;
    object2->field_C = 0;
    self->field_14.destroy();
    as<String>(self)->destroy();
}

// 51E280
void BriefingScreen_Register(BriefingScreen* self, s32 extra) {
    exe::FrontEndScreen_Register(self);
    String string{};
    string.construct(pointer<char>(kText_FE_briefing_listbox));
    self->guiListbox_10.address = addressOf(exe::GuiManager_LoadPage(exe::GuiManager_GetOrCreate(0), extra, &string, 1, 0));
    string.destroy();
    exe::BriefingScreen_LoadObjectivePages(self);
    string.construct(pointer<char>(kText_FE_briefing_grid));
    self->objectivesA.address = addressOf(exe::GuiManager_LoadPage(exe::GuiManager_GetOrCreate(0), -1, &string, 1, 0));
    string.destroy();
    callVirtual(self->objectivesA.get(), 13 /* SetVisible */, {0});
    string.construct(pointer<char>(kText_Main_Listbox));
    self->guiListbox_18.address = addressOf(exe::GuiWidget_FindChildByName(self->guiListbox_10, &string, 1));
    string.destroy();
    exe::GuiListbox_SetListener(self->guiListbox_18, &self->field_8);
    String string2{};
    string2.construct(pointer<char>(kText_MainListbox_Text));
    self->guiListbox_1C.address = addressOf(exe::GuiWidget_FindChildByName(self->guiListbox_18, &string2, 1));
    string2.destroy();
}

// 51EA20
void HudBinocularsScreen_Destruct(HudBinocularsScreen* self) {
    auto* callbackOwner = &self->field_8;
    self->field_0 = kTable_HudBinocularsScreen;
    callbackOwner->field_0 = kTable_HudBinocularsScreen_;
    auto* orCreate = exe::GuiManager_GetOrCreate(self);
    exe::GuiManager_RemoveAndDestroyPage(orCreate, self->guiListbox_1C);
    exe::CallbackOwner_Destroy(callbackOwner);
    exe::FrontEndScreen_Destruct(self);
}

// 51ED60
void HudBinocularsScreen_Register(HudBinocularsScreen* self) {
    exe::FrontEndScreen_Register(self);
    self->field_2C = 0;
    self->field_2D = 0;
    self->field_2E = 0;
    self->field_28 = 1.0f;
    String string{};
    string.construct(pointer<char>(kText_GUI_binoculars));
    self->guiListbox_1C.address = addressOf(exe::GuiManager_LoadPage(exe::GuiManager_GetOrCreate(0), 0, &string, 1, 0));
    string.destroy();
    self->field_38 = 1.0f;
    self->field_30 = 0;
    self->field_40 = 0;
    self->field_34 = 0;
    self->field_35 = 0;
    self->field_24 = 0;
    self->field_3C = 4.0f;
}

// 51EE50
void HudBinocularsScreen_Enter(HudBinocularsScreen* self) {
    String string{};
    string.construct(pointer<char>(kText_Tavcso_Model));
    auto* childByName = exe::GuiWidget_FindChildByName(self->guiListbox_1C, &string, 1);
    auto* characters = string.characters.get();
    self->guiListbox_20.address = addressOf(childByName);
    if (characters) {
        const s32 value = string.length + 1;
        auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value, 1);
    }
    exe::HudBinoculars_ApplyFov(self);
}

// 51F5E0
s32 Singleton00E19AAC_GetOrCreate() {
    const s32 global_E19AAC = g_E19AAC;
    if (global_E19AAC != 0) return global_E19AAC;
    auto* manager = exe::SingletonLifetime_GetManager();
    auto* child_10 = manager->field_10.get();
    if (child_10) {
        call(imported(kImport_EnterCriticalSection), 0, {child_10});
        ++child_10->field_18;
    }
    if (g_E19AAC == 0) {
        auto* allocate2 = as<UnitDebugInspector>(allocate(36u));
        s32 construct{};
        if (!allocate2) {
            construct = 0;
        }
        else {
            construct = exe::UnitDebugInspector_Construct(allocate2);
        }
        g_E19AAC = construct;
        const s32 global_E19AAC2 = g_E19AAC;
        const s32 value = global_E19AAC2 == 0 ? 0 : global_E19AAC2 + 20;
        exe::SingletonLifetime_Register(exe::SingletonLifetime_GetManager(), value);
    }
    if (child_10) {
        --child_10->field_18;
        call(imported(kImport_LeaveCriticalSection), 0, {child_10});
    }
    const s32 global_E19AAC3 = g_E19AAC;
    return global_E19AAC3;
}

// ---- functions whose arguments come in registers
void enter_51E280(Cpu& c) { enterPrivate(c, 0, [&] { return BriefingScreen_Register(incoming<BriefingScreen*>(c.ecx), incoming<s32>(c.ebx)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::BriefingScreen_OnWidgetActivated), "auto_menu", "BriefingScreen_OnWidgetActivated", GAME_MEMBER(BriefingScreen_OnWidgetActivated)},
    {EXE_ROW(fn::menu::BriefingScreen_Exit), "auto_menu", "BriefingScreen_Exit", GAME_MEMBER(BriefingScreen_Exit)},
    {EXE_ROW(fn::menu::BriefingScreen_OnListboxActivate), "auto_menu", "BriefingScreen_OnListboxActivate", GAME_MEMBER(BriefingScreen_OnListboxActivate)},
    {EXE_ROW(fn::menu::fn_51BA70), "auto_menu", "function_51BA70", GAME_STDCALL(function_51BA70)},
    {EXE_ROW(fn::menu::function_51BAE0), "auto_menu", "function_51BAE0", GAME_STDCALL(function_51BAE0)},
    {EXE_ROW(fn::other::TMPL_DwordVector_ConstructN_0051bc10), "auto_menu", "TMPL_DwordVector_ConstructN", GAME_MEMBER(TMPL_DwordVector_ConstructN)},
    {EXE_ROW(fn::menu::BriefingMissionData_Destroy), "auto_menu", "BriefingMissionData_Destroy", GAME_MEMBER(BriefingMissionData_Destroy)},
    {s32(game::exe::fn::other::BSP_BriefingScreen_Register), "auto_menu", "BriefingScreen_Register", enter_51E280},
    {EXE_ROW(fn::hud::BSP_HudBinocularsScreen_Destruct), "auto_menu", "HudBinocularsScreen_Destruct", GAME_MEMBER(HudBinocularsScreen_Destruct)},
    {EXE_ROW(fn::menu::HudBinocularsScreen_Register), "auto_menu", "HudBinocularsScreen_Register", GAME_MEMBER(HudBinocularsScreen_Register)},
    {EXE_ROW(fn::menu::HudBinocularsScreen_Enter), "auto_menu", "HudBinocularsScreen_Enter", GAME_MEMBER(HudBinocularsScreen_Enter)},
    {EXE_ROW(fn::app::BSP_Singleton00E19AAC_GetOrCreate), "auto_menu", "Singleton00E19AAC_GetOrCreate", GAME_STDCALL(Singleton00E19AAC_GetOrCreate)},
};
extern "C" const x32::Fn k3a_0051F5E0 = GAME_STDCALL(Singleton00E19AAC_GetOrCreate); extern "C" void k3_0051F5E0(x32::Cpu& c) { k3a_0051F5E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0051BA70 = GAME_STDCALL(function_51BA70); extern "C" void k3_0051BA70(x32::Cpu& c) { k3a_0051BA70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0051BC10 = GAME_MEMBER(TMPL_DwordVector_ConstructN); extern "C" void k3_0051BC10(x32::Cpu& c) { k3a_0051BC10(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
