// xmenu54b2e0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu54b2e0e_types.h"

namespace game::xmenu54b2e0e {
constexpr u32 kFunction_RefCountedPointerSlot_Destroy = 0x524180;
constexpr u32 kFunction_RefCountedPointerSlot_Destroy_ = 0x4C3810;
constexpr u32 kTable_HudHintsScreen = 0xCEE290;   // table of functions
constexpr u32 kTable_MainMenuCommandBar = 0xCEDFF4;   // table of functions
constexpr u32 kText_BASICPLANE = 0xCEE3C0;   // "BASICPLANE"
constexpr u32 kText_BASICPLANE2 = 0xCEE3B4;   // "BASICPLANE2"
constexpr u32 kText_BASICPLANE3 = 0xCEE3A8;   // "BASICPLANE3"
constexpr u32 kText_BASICSHIP = 0xCEE39C;   // "BASICSHIP"
constexpr u32 kText_BASICSHIP2 = 0xCEE390;   // "BASICSHIP2"
constexpr u32 kText_BASICSUB = 0xCEE384;   // "BASICSUB"
constexpr u32 kText_BASICSUB2 = 0xCEE378;   // "BASICSUB2"
constexpr u32 kText_button_FrameBox = 0xCEE06C;   // "button_FrameBox"
constexpr u32 kText_globals_change = 0xCEB410;   // "globals.change"
constexpr u32 kText_globals_navigate = 0xCEB394;   // "globals.navigate"
constexpr u32 kText_globals_scroll_menu = 0xCEB3FC;   // "globals.scroll_menu"
constexpr u32 kText_hints_1_Icon = 0xCEE2F8;   // "hints_1_Icon"
constexpr u32 kText_hints_2_Icon = 0xCEE2E8;   // "hints_2_Icon"
constexpr u32 kText_hints_FrameBox = 0xCEE2D8;   // "hints_FrameBox"
constexpr u32 kText_hints_button_Text = 0xCEE308;   // "hints_button_Text"
constexpr u32 kText_hints_description_Text = 0xCEE31C;   // "hints_description_Text"
constexpr u32 kText_hints_normal_Group = 0xCEE2C4;   // "hints_normal_Group"
constexpr u32 kText_hints_pause_Group = 0xCEE348;   // "hints_pause_Group"
constexpr u32 kText_hints_title_Text = 0xCEE334;   // "hints_title_Text"
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
inline Ref<Object_43>& g_E198C4 = global<Ref<Object_43>>(0xE198C4);
inline u8& g_F88A30 = global<u8>(0xF88A30);
namespace exe {
inline s32 InputAction_Reset(Word self) { return callVia<s32>(k3_00A91E20, 0xA91E20, self); }
inline s32 InputManager_SetContextLevel(Word self, Word a1, Word a2) { return call<s32>(0xA933F0, self, {a1, a2}); }
inline s32 GuiManager_RemoveAndDestroyPage(Word self, Word a1) { return call<s32>(0xAA31F0, self, {a1}); }
inline Object_12* GuiWidget_GetSize(Word self) { return call<Object_12*>(0xAA6740, self); }
inline GuiWidget* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return call<GuiWidget*>(0xAA7E00, self, {a1, a2}); }
inline s32 GuiText_ConfigureShadow(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xAB6C30, self, {a1, a2, a3, a4}); }
inline s32 TextContext_ClearGlyphChildren(Word self) { return callVia<s32>(k3_00AB80C0, 0xAB80C0, self); }
inline s32 GuiText_SetLocalisedSource(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(0xABAED0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 GuiText_SetEllipsizedSource(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<s32>(0xABB000, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline s32 GuiText_SetLocalisedCString(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(0xABBE50, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 Matrix_InvertOrthogonalScaledAffine(Word self, Word edx_) { return callRegisters<s32>(0xB63B30, self, edx_); }
inline s32 Matrix_BuildLookAt(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0xB63F10, self, edx_, {a1, a2, a3, a4}); }
inline s32 Transform_RefreshWorldMatrix(Word self) { return call<s32>(0xB6DB70, self); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline CameraMover* operator_new(Word a1) { return call<CameraMover*>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 destroyArray(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF7C6E, 0, {a1, a2, a3, a4}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return call<s32>(0x4134F0, self, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_AssignCString(Word self, Word a1) { return callVia<s32>(k3_0041E350, 0x41E350, self, {a1}); }
inline bool NativeString_EqualsCStringInsensitive(Word self, Word a1) { return callVia<bool>(k3_00425850, 0x425850, self, {a1}); }
inline s32 SceneNode_InvalidateSubtreePose(Word self) { return call<s32>(0x42ED50, self); }
inline s32 STL_NativeStringRange_Destroy(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x432050, self, edx_, {a1, a2}); }
inline BSP* CameraMover_ConstructBase(Word self) { return call<BSP*>(0x432750, self); }
inline s32 STL_CheckedNativeStringVector_Append(Word self, Word a1) { return call<s32>(0x450540, self, {a1}); }
inline s32 Game_SetCameraMover(Word self, Word a1) { return call<s32>(0x4BC410, self, {a1}); }
inline Object_26* Game_GetEffectiveGameMode(Word self) { return callVia<Object_26*>(k3_004BCA50, 0x4BCA50, self); }
inline InputManager* InputManager_GetSingleton(Word self) { return call<InputManager*>(0x4BEC00, self); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return call<GuiManager*>(0x4C12B0, self); }
inline bool InputAction_WasPressedThisFrame(Word a1) { return call<bool>(0x4C43C0, 0, {a1}); }
inline s32 Game_SetCinematicMode(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_004CD0F0, 0x4CD0F0, self, {a1, a2, a3}); }
inline s32 PooledStringList_ClearStorage(Word self) { return callVia<s32>(k3_004D05E0, 0x4D05E0, self); }
inline s32 Game_SetHintPause(Word self, Word a1) { return call<s32>(0x4D94F0, self, {a1}); }
inline s32 Game_SetGuiLayersVisible(Word self, Word a1) { return call<s32>(0x4D9830, self, {a1}); }
inline AwardTracker* AwardTracker_GetSingleton(Word self) { return call<AwardTracker*>(0x4E1CA0, self); }
inline s32 FrontEndScreen_Destruct(Word self) { return call<s32>(0x4F71A0, self); }
inline s32 FrontEndScreen_CommitVisibility(Word self) { return call<s32>(0x4F83B0, self); }
inline String* NativeString_ConstructByte(Word self, Word a1) { return callVia<String*>(k3_00531030, 0x531030, self, {a1}); }
inline s32 MainMenuCommandBar_HideGlyphWidgets(Word self) { return call<s32>(0x5495A0, self); }
inline s32 MainMenuCommandBar_HideAlternateWidgets(Word self) { return call<s32>(0x5495E0, self); }
inline String* NativeString_ConcatChar(Word self, Word a1, Word a2) { return callVia<String*>(k3_0054AC10, 0x54AC10, self, {a1, a2}); }
inline s32 TMPL_ByteVector_InsertN(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x54AED0, self, {a1, a2, a3, a4}); }
inline Object_1* TMPL_ByteVector_Insert(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_1*>(k3_0054B2E0, 0x54B2E0, self, {a1, a2, a3, a4}); }
inline s32 function_54B470(Word self, Word a1) { return call<s32>(0x54B470, self, {a1}); }
inline Object_24* function_54ED40(Word self, Word a1) { return callVia<Object_24*>(k3_0054ED40, 0x54ED40, self, {a1}); }
inline bool function_6529E0(Word self) { return callVia<bool>(k3_006529E0, 0x6529E0, self); }
inline s32 AwardTracker_FinishActiveHint(Word self) { return call<s32>(0x68E420, self); }
inline s32 AwardTracker_CopyActiveHintName(Word self, Word a1) { return call<s32>(0x68E5B0, self, {a1}); }
inline s32 AwardTracker_TriggerHint(Word self, Word a1, Word a2) { return call<s32>(0x690FD0, self, {a1, a2}); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegisters<s32>(0x694A60, self, edx_); }
inline bool Observer_IsPairRegistered(Word self, Word edx_) { return callRegisters<bool>(0x694AF0, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegisters<s32>(0x6952A0, self, edx_); }
inline s32 EntityPlaceAndCommit(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x923870, self, {a1, a2, a3}); }
inline s32 EntityRegistry_FindEntityByName(Word self, Word a1) { return callVia<s32>(k3_00925A90, 0x925A90, self, {a1}); }
}
}
