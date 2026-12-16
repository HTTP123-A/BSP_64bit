// xmenu55c5a0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu55c5a0e_types.h"

namespace game::xmenu55c5a0e {
constexpr u32 kFunction_ControlBindingScreen_OnRevertPromptResult = 0x55FA10;
constexpr u32 kText_Continue_Text = 0xCEEBE0;   // "Continue_Text"
constexpr u32 kText_ControlPresets = 0xCEE820;   // "ControlPresets"
constexpr u32 kText_FE_opt_acceptchanges = 0xCEE898;   // "FE.opt_acceptchanges"
constexpr u32 kText_FE_opt_cancel = 0xCEE874;   // "FE.opt_cancel"
constexpr u32 kText_FE_opt_discard = 0xCEE8B0;   // "FE.opt_discard"
constexpr u32 kText_FE_opt_inverted = 0xCEE678;   // "FE.opt_inverted"
constexpr u32 kText_FE_opt_normal = 0xCEE688;   // "FE.opt_normal"
constexpr u32 kText_GUI_limbo = 0xCEEBD4;   // "GUI_limbo"
constexpr u32 kText_Ingame_Main_Listbox = 0xCEE830;   // "Ingame_Main_Listbox"
constexpr u32 kText_Left_Text = 0xCEE65C;   // "Left_Text"
constexpr u32 kText_MainListbox_Text = 0xCEC040;   // "MainListbox_Text"
constexpr u32 kText_Main_Listbox = 0xCEB334;   // "Main_Listbox"
constexpr u32 kText_Message_Text = 0xCED36C;   // "Message_Text"
constexpr u32 kText_Preset = 0xCEE818;   // "Preset"
constexpr u32 kText_arrow_left_Icon = 0xCEB278;   // "arrow_left_Icon"
constexpr u32 kText_arrow_right_Icon = 0xCEB264;   // "arrow_right_Icon"
constexpr u32 kText_globals_accept = 0xCED4D4;   // "globals.accept"
constexpr u32 kText_var_Text = 0xCEE66C;   // "var_Text"
inline s32& g_E086A0 = global<s32>(0xE086A0);
inline s32& g_E086A4 = global<s32>(0xE086A4);
inline s32& g_E086A8 = global<s32>(0xE086A8);
inline s32& g_E086AC = global<s32>(0xE086AC);
inline s32& g_E086B0 = global<s32>(0xE086B0);
inline Ref<Object_16>& g_E188A8 = global<Ref<Object_16>>(0xE188A8);
inline float& g_E19498 = global<float>(0xE19498);
inline float& g_E1949C = global<float>(0xE1949C);
inline float& g_E194A0 = global<float>(0xE194A0);
inline float& g_E194A4 = global<float>(0xE194A4);
inline u8& g_E194A8 = global<u8>(0xE194A8);
inline Ref<Object_24>& g_E194B4 = global<Ref<Object_24>>(0xE194B4);
inline s32& g_E19650 = global<s32>(0xE19650);
inline Ref<FrontEndManager>& g_E198B8 = global<Ref<FrontEndManager>>(0xE198B8);
inline Ref<Object_22>& g_E198C4 = global<Ref<Object_22>>(0xE198C4);
inline u8& g_F88A30 = global<u8>(0xF88A30);
namespace exe {
inline s32 LuaReader_Construct_placed(Word self, const void* arguments) { return callPlaced<s32>(0x4425C0, {{&Cpu::ecx, self}}, {}, arguments); }
inline s32 GamepadForce_ClearAllChannels() { return callVia<s32>(k3_00A95CB0, 0xA95CB0, 0); }
inline s32 GuiListbox_SetListener(Word self, Word a1) { return callVia<s32>(k3_00A9AC40, 0xA9AC40, self, {a1}); }
inline s32 GuiListbox_SelectIndex(Word self, Word a1) { return call<s32>(0xA9C7C0, self, {a1}); }
inline GuiWidget* GuiManager_LoadPage(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<GuiWidget*>(0xAA5840, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline s32 GuiWidget_SetLocalX(Word self, Word a1) { return call<s32>(0xAA78D0, self, {a1}); }
inline GuiWidget* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return call<GuiWidget*>(0xAA7E00, self, {a1, a2}); }
inline s32 GuiText_SetLocalisedSource(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(0xABAED0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 GuiText_SetLocalisedCString(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(0xABBE50, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline u8 LuaObject_IsNil(Word self) { return call<u8>(0xB65FB0, self); }
inline s32 LuaStateOwner_Close(Word self) { return call<s32>(0xB669A0, self); }
inline s32 LuaStateOwner_Construct(Word self) { return call<s32>(0xB66BD0, self); }
inline s32 LuaObject_CopyConstruct(Word self, Word a1) { return call<s32>(0xB66FA0, self, {a1}); }
inline LuaObject* LuaObject_Destruct(Word self, Word eax_) { return callWith<LuaObject*>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB67800, self, {a1, a2}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return call<LuaObject*>(0xB67980, self, {a1}); }
inline LuaObject* LuaObject_GetByNativeString(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB68100, self, {a1, a2}); }
inline s32 LuaStateOwner_RunScriptWithOverrides(Word self, Word a1, Word a2) { return call<s32>(0xB69D40, self, {a1, a2}); }
inline s32 LuaStateOwner_Open(Word self, Word a1) { return call<s32>(0xB6A020, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline s32 memmove(Word a1, Word a2, Word a3) { return call<s32>(0xBF87E0, 0, {a1, a2, a3}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline MenuPromptScreen* MenuPromptScreen_GetSingleton(Word self) { return call<MenuPromptScreen*>(0x425D10, self); }
inline s32 STL_inst(Word self) { return call<s32>(0x425E50, self); }
inline LuaObject* LuaReader_DestroyStackInstance(Word self) { return callVia<LuaObject*>(k3_00441A20, 0x441A20, self); }
inline float* WeatherFloatMap_LookupOrInsert(Word self, Word a1) { return callVia<float*>(k3_00444BE0, 0x444BE0, self, {a1}); }
inline s32 STL_CheckedNativeStringVector_Append(Word self, Word a1) { return call<s32>(0x450540, self, {a1}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return call<GuiManager*>(0x4C12B0, self); }
inline bool InputAction_WasPressedThisFrame(Word a1) { return call<bool>(0x4C43C0, 0, {a1}); }
inline s32 FrontEndManager_PushInterfaceRequest(Word self, Word a1, Word a2) { return callVia<s32>(k3_004CC460, 0x4CC460, self, {a1, a2}); }
inline s32 FrontEndScreen_Register(Word self) { return call<s32>(0x4F71D0, self); }
inline s32 MenuPromptScreen_Raise(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11) { return callVia<s32>(k3_00531B00, 0x531B00, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11}); }
inline s32 ControlBindingScreen_PositionMarker(Word self, Word a1) { return callVia<s32>(k3_00553B00, 0x553B00, self, {a1}); }
inline bool NativeString_HasPrefixAt(Word self, Word a1, Word a2) { return callVia<bool>(k3_00553C80, 0x553C80, self, {a1, a2}); }
inline InputSettings* InputSettings_GetSingleton(Word self) { return call<InputSettings*>(0x5547D0, self); }
inline Object_10* STL_WordVectorMap_LowerBound(Word self, Word a1) { return call<Object_10*>(0x5548C0, self, {a1}); }
inline s32* STL_Tree_MapIndex_StringSensitivity_N2C(Word self, Word a1) { return call<s32*>(0x55A9A0, self, {a1}); }
inline Object_8* STL_InputDeviceMap_Index_N9C(Word self, Word a1) { return call<Object_8*>(0x55C110, self, {a1}); }
inline s32 ControlBindingScreen_ShowConflictText(Word self) { return callVia<s32>(k3_0055C200, 0x55C200, self); }
inline s32 ControlBindingScreen_RefreshSelectedBinding(Word self) { return callVia<s32>(k3_0055C3B0, 0x55C3B0, self); }
inline s32 ControlBindingScreen_AdjustSetting(Word self, Word a1) { return callVia<s32>(k3_0055CCC0, 0x55CCC0, self, {a1}); }
inline s32 ControlBindingScreen_RefreshPage(Word self, Word a1) { return call<s32>(0x55E3A0, self, {a1}); }
inline s32 ControlBindingScreen_ConfirmOrNextDevice(Word self, Word ebx_) { return callWith<s32>(0x560210, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 HudLimboScreen_SetState(Word self, Word a1) { return call<s32>(0x565FB0, self, {a1}); }
inline s32 ControlBindingScreen_SetSliderRow(Word self, Word edx_) { return callRegistersVia<s32>(k3_005F3750, 0x5F3750, self, edx_); }
inline s32 InGameHudRoot_ForceSelectUnit(Word self, Word edi_) { return callWith<s32>(0x6485A0, {{&Cpu::ecx, self}, {&Cpu::edi, edi_}}, {}); }
inline s32 GuiScroller_SetAutoScroll(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00683300, 0x683300, self, {a1, a2, a3}); }
inline s32 GuiScroller_BeginThumbDrag(Word self) { return callVia<s32>(k3_00683A40, 0x683A40, self); }
inline s32 InputConfiguration_Load(Word self, Word ebx_) { return callWith<s32>(0x698A10, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 InputSettings_BindingSlotText(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_006A9850, 0x6A9850, self, {a1, a2, a3, a4}); }
inline s32 InputConfiguration_SetDeviceAxisValue(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_006A9E70, 0x6A9E70, self, {a1, a2, a3}); }
inline s32 InputSettings_CopyShadowToPrimary(Word self) { return callVia<s32>(k3_006AA2D0, 0x6AA2D0, self); }
inline u8 InputSettings_FindBindingConflict(Word self, Word a1, Word a2, Word a3, Word a4) { return call<u8>(0x6AAC50, self, {a1, a2, a3, a4}); }
inline s32 InputSettings_ReadKeyboardArchive(Word self, Word a1) { return call<s32>(0x6ABA50, self, {a1}); }
}
}
