// xmenu53ed60e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu53ed60e_types.h"

namespace game::xmenu53ed60e {
constexpr u32 kTable_EntityWarning = game::exe::vtable::Observer;   // table of functions
constexpr u32 kTable_HudFreeCameraScreen = game::exe::var::rdata::rdata_CEDCA8;   // table of functions
constexpr u32 kTable_HudFreeCameraScreen_ = game::exe::var::rdata::rdata_CEDC90;   // table of functions
constexpr u32 kText_GUI_freecam = game::exe::var::text::GUI_freecam;   // "GUI_freecam"
constexpr u32 kText_v = game::exe::var::rdata::rdata_CEDD1C;   // "---- v ----"
constexpr u32 kText_weapon_Text = game::exe::var::text::weapon_Text;   // "weapon_Text"
constexpr u32 kText_x = game::exe::var::rdata::rdata_CEDD28;   // "==========="
constexpr u32 kText_x_ = game::exe::var::rdata::rdata_CEDD34;   // "---- ^ ----"
namespace exe {
inline s32 GuiManager_RemoveAndDestroyPage(Word self, Word a1) { return callVia<s32>(k3_00AA31F0, game::exe::fn::gui::removePage, self, {a1}); }
inline GuiWidget* GuiManager_LoadPage(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<GuiWidget*>(game::exe::fn::weaponGroups::loadPage, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline Object_11* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return callVia<Object_11*>(k3_00AA7E00, game::exe::fn::widget::findChild, self, {a1, a2}); }
inline s32 GuiText_SetLocalisedCString(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::widget::setText, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 LegacySboString_AssignSubstring(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00408120, game::exe::fn::other::BSP_LegacySboString_AssignSubstring, self, {a1, a2, a3}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return callVia<GuiManager*>(k3_004C12B0, game::exe::fn::gui::managerOf, self); }
inline s32 FrontEndScreen_Construct(Word self) { return callVia<s32>(k3_004F7180, game::exe::fn::other::BSP_FrontEndScreen_Construct, self); }
inline s32 FrontEndScreen_Destruct(Word self) { return callVia<s32>(k3_004F71A0, game::exe::fn::weaponGroups::endScreen, self); }
inline s32 FrontEndScreen_Register(Word self) { return callVia<s32>(k3_004F71D0, game::exe::fn::weaponGroups::beginScreen, self); }
inline s32 function_53D2E0(Word self) { return callVia<s32>(k3_0053D2E0, game::exe::fn::other::fn_53D2E0, self); }
inline FreeCameraEffectRecord* function_53D5B0(Word self) { return callVia<FreeCameraEffectRecord*>(k3_0053D5B0, game::exe::fn::menu::fn_53D5B0, self); }
inline s32 FreeCameraEffectRecord_Destroy(Word self) { return callVia<s32>(k3_0053DF40, game::exe::fn::camera::BSP_FreeCameraEffectRecord_Destroy, self); }
inline s32 TMPL_Rec30_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_0053E300, game::exe::fn::other::TMPL_Rec30_CopyConstruct_0053e300, self, {a1}); }
inline FreeCameraEffectRecord* function_53E740(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<FreeCameraEffectRecord*>(k3_0053E740, game::exe::fn::other::fn_53E740, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_53E7E0() { return callVia<s32>(k3_0053E7E0, game::exe::fn::menu::fn_53E7E0, 0); }
inline s32 function_53E9D0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0053E9D0, game::exe::fn::menu::fn_53E9D0, 0, {a1, a2, a3}); }
inline s32 function_53EA00(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_0053EA00, game::exe::fn::other::fn_53EA00, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_53EC90(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0053EC90, game::exe::fn::other::fn_53EC90, 0, {a1, a2, a3}); }
inline FreeCameraEffectRecord* function_53ED60(Word self, Word a1, Word a2, Word a3) { return callVia<FreeCameraEffectRecord*>(k3_0053ED60, game::exe::fn::menu::fn_53ED60, self, {a1, a2, a3}); }
inline s32 function_53EDA0(Word a1, Word a2) { return callVia<s32>(k3_0053EDA0, game::exe::fn::menu::fn_53EDA0, 0, {a1, a2}); }
inline FreeCameraEffectRecord* function_53F2A0(Word self, Word a1, Word a2, Word a3) { return callVia<FreeCameraEffectRecord*>(k3_0053F2A0, game::exe::fn::other::fn_53F2A0, self, {a1, a2, a3}); }
inline s32 TMPL_Rec30Vector_InsertN(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_0053FF10, game::exe::fn::other::TMPL_Rec30Vector_InsertN_0053ff10, self, {a1, a2, a3, a4}); }
inline s32 HudFreeCameraScreen_ConstructEffectLists(Word self) { return callVia<s32>(k3_005401F0, game::exe::fn::camera::BSP_HudFreeCameraScreen_ConstructEffectLists, self); }
inline s32 HudFreeCameraScreen_ReleaseEffects(Word self) { return callVia<s32>(k3_00540260, game::exe::fn::camera::BSP_HudFreeCameraScreen_ReleaseEffects, self); }
inline s32 HudFreeCameraScreen_BindSettings(Word self) { return callVia<s32>(k3_00540D50, game::exe::fn::camera::BSP_HudFreeCameraScreen_BindSettings, self); }
inline s32 CallbackOwner_Destroy(Word self) { return callVia<s32>(k3_00695870, game::exe::fn::observer::end, self); }
}
}
