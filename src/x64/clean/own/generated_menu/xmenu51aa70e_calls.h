// xmenu51aa70e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu51aa70e_types.h"

namespace game::xmenu51aa70e {
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
constexpr u32 kTable_HudBinocularsScreen = 0xCEC9B0;   // table of functions
constexpr u32 kTable_HudBinocularsScreen_ = 0xCEC998;   // table of functions
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_FE_briefing_grid = 0xCEC970;   // "FE_briefing_grid"
constexpr u32 kText_FE_briefing_listbox = 0xCEC984;   // "FE_briefing_listbox"
constexpr u32 kText_GUI_binoculars = 0xCEC9E8;   // "GUI_binoculars"
constexpr u32 kText_MainListbox_Text = 0xCEC040;   // "MainListbox_Text"
constexpr u32 kText_Main_Listbox = 0xCEB334;   // "Main_Listbox"
constexpr u32 kText_Tavcso_Model = 0xCEC9F8;   // "Tavcso_Model"
constexpr u32 kText_Text = 0xCEC778;   // "Text"
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
inline s32& g_E19AAC = global<s32>(0xE19AAC);
namespace exe {
inline s32 GuiListbox_SetListener(Word self, Word a1) { return callVia<s32>(k3_00A9AC40, 0xA9AC40, self, {a1}); }
inline s32 GuiListbox_SelectIndex(Word self, Word a1) { return call<s32>(0xA9C7C0, self, {a1}); }
inline s32 GuiListbox_GetSelectedIndex(Word self) { return call<s32>(0xA9C920, self); }
inline s32 GuiManager_RemoveAndDestroyPage(Word self, Word a1) { return call<s32>(0xAA31F0, self, {a1}); }
inline GuiListbox* GuiManager_LoadPage(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<GuiListbox*>(0xAA5840, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline GuiListbox* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return call<GuiListbox*>(0xAA7E00, self, {a1, a2}); }
inline Object_8* GuiWidget_FindChildByNameSuffix(Word self, Word a1) { return callVia<Object_8*>(k3_00AAA2B0, 0xAAA2B0, self, {a1}); }
inline s32 SceneNode_SetVisibilityFactor(Word self, Word a1, Word a2) { return call<s32>(0xB6DA70, self, {a1, a2}); }
inline s32 SingletonLifetime_Register(Word self, Word a1) { return callVia<s32>(k3_00BD0C30, 0xBD0C30, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, 0x411700, self, {a1}); }
inline SingletonLifetime* SingletonLifetime_GetManager() { return call<SingletonLifetime*>(0x415350, 0); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 STL_NativeStringRange_Destroy(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x432050, self, edx_, {a1, a2}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return call<GuiManager*>(0x4C12B0, self); }
inline s32 FrontEndScreen_Destruct(Word self) { return call<s32>(0x4F71A0, self); }
inline s32 FrontEndScreen_Register(Word self) { return call<s32>(0x4F71D0, self); }
inline s32 function_51A520(Word self) { return call<s32>(0x51A520, self); }
inline s32 BriefingScreen_CountPages(Word self) { return call<s32>(0x51A590, self); }
inline s32 function_51AEB0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x51AEB0, self, {a1, a2, a3, a4, a5}); }
inline s32 function_51BA70() { return callVia<s32>(k3_0051BA70, 0x51BA70, 0); }
inline s32 BriefingScreen_LoadObjectivePages(Word self) { return call<s32>(0x51DDA0, self); }
inline s32 HudBinoculars_ApplyFov(Word self) { return call<s32>(0x51E6E0, self); }
inline s32 CallbackOwner_Destroy(Word self) { return call<s32>(0x695870, self); }
inline s32 FrontEnd_ReadAction55(Word self) { return call<s32>(0x696450, self); }
inline s32 UnitDebugInspector_Construct(Word self) { return callVia<s32>(k3_006FB920, 0x6FB920, self); }
}
}
