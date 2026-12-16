// xmenu53ed60e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu53ed60e_types.h"

namespace game::xmenu53ed60e {
constexpr u32 kTable_EntityWarning = 0xCE3CD4;   // table of functions
constexpr u32 kTable_HudFreeCameraScreen = 0xCEDCA8;   // table of functions
constexpr u32 kTable_HudFreeCameraScreen_ = 0xCEDC90;   // table of functions
constexpr u32 kText_GUI_freecam = 0xCEDD10;   // "GUI_freecam"
constexpr u32 kText_v = 0xCEDD1C;   // "---- v ----"
constexpr u32 kText_weapon_Text = 0xCEDD04;   // "weapon_Text"
constexpr u32 kText_x = 0xCEDD28;   // "==========="
constexpr u32 kText_x_ = 0xCEDD34;   // "---- ^ ----"
namespace exe {
inline s32 GuiManager_RemoveAndDestroyPage(Word self, Word a1) { return call<s32>(0xAA31F0, self, {a1}); }
inline GuiWidget* GuiManager_LoadPage(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<GuiWidget*>(0xAA5840, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline Object_11* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return call<Object_11*>(0xAA7E00, self, {a1, a2}); }
inline s32 GuiText_SetLocalisedCString(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(0xABBE50, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 LegacySboString_AssignSubstring(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00408120, 0x408120, self, {a1, a2, a3}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return call<GuiManager*>(0x4C12B0, self); }
inline s32 FrontEndScreen_Construct(Word self) { return call<s32>(0x4F7180, self); }
inline s32 FrontEndScreen_Destruct(Word self) { return call<s32>(0x4F71A0, self); }
inline s32 FrontEndScreen_Register(Word self) { return call<s32>(0x4F71D0, self); }
inline s32 function_53D2E0(Word self) { return call<s32>(0x53D2E0, self); }
inline FreeCameraEffectRecord* function_53D5B0(Word self) { return callVia<FreeCameraEffectRecord*>(k3_0053D5B0, 0x53D5B0, self); }
inline s32 FreeCameraEffectRecord_Destroy(Word self) { return call<s32>(0x53DF40, self); }
inline s32 TMPL_Rec30_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_0053E300, 0x53E300, self, {a1}); }
inline FreeCameraEffectRecord* function_53E740(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<FreeCameraEffectRecord*>(0x53E740, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_53E7E0() { return callVia<s32>(k3_0053E7E0, 0x53E7E0, 0); }
inline s32 function_53E9D0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0053E9D0, 0x53E9D0, 0, {a1, a2, a3}); }
inline s32 function_53EA00(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x53EA00, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_53EC90(Word a1, Word a2, Word a3) { return call<s32>(0x53EC90, 0, {a1, a2, a3}); }
inline FreeCameraEffectRecord* function_53ED60(Word self, Word a1, Word a2, Word a3) { return callVia<FreeCameraEffectRecord*>(k3_0053ED60, 0x53ED60, self, {a1, a2, a3}); }
inline s32 function_53EDA0(Word a1, Word a2) { return callVia<s32>(k3_0053EDA0, 0x53EDA0, 0, {a1, a2}); }
inline FreeCameraEffectRecord* function_53F2A0(Word self, Word a1, Word a2, Word a3) { return call<FreeCameraEffectRecord*>(0x53F2A0, self, {a1, a2, a3}); }
inline s32 TMPL_Rec30Vector_InsertN(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_0053FF10, 0x53FF10, self, {a1, a2, a3, a4}); }
inline s32 HudFreeCameraScreen_ConstructEffectLists(Word self) { return callVia<s32>(k3_005401F0, 0x5401F0, self); }
inline s32 HudFreeCameraScreen_ReleaseEffects(Word self) { return callVia<s32>(k3_00540260, 0x540260, self); }
inline s32 HudFreeCameraScreen_BindSettings(Word self) { return callVia<s32>(k3_00540D50, 0x540D50, self); }
inline s32 CallbackOwner_Destroy(Word self) { return call<s32>(0x695870, self); }
}
}
