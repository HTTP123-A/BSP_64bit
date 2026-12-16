// xshared5d5690e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared5d5690e_types.h"

namespace game::xshared5d5690e {
constexpr u32 kFunction_RefCountedPointerSlot_Destroy = 0x524180;
constexpr u32 kFunction_RefCountedPointerSlot_Destroy_ = 0x4C3810;
constexpr u32 kTable_LogoSequence = 0xCF76E4;   // table of functions
constexpr u32 kTable_ShipyardStockRecord = 0xCF69A8;   // table of functions
constexpr u32 kText__8e = 0xCF6494;   // " 8e"
constexpr u32 kText_h = 0xCF7184;   // "@!h"
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
inline Ref<Game>& g_E195CC = global<Ref<Game>>(0xE195CC);
inline s32& g_E195D0 = global<s32>(0xE195D0);
inline s32& g_E198A4 = global<s32>(0xE198A4);
inline Ref<Object_7>& g_E198C4 = global<Ref<Object_7>>(0xE198C4);
namespace exe {
inline s32 GuiManager_RemoveAndDestroyPage(Word self, Word a1) { return call<s32>(0xAA31F0, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 destroyArray(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF7C6E, 0, {a1, a2, a3, a4}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline s32 ProfileManager_GetSingleton(Word self) { return call<s32>(0x425C20, self); }
inline s32 STL_NativeStringRange_Destroy(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x432050, self, edx_, {a1, a2}); }
inline s32 ProfileManager_ClearCheckpointAndRewrite() { return callVia<s32>(k3_00437C70, 0x437C70, 0); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return call<GuiManager*>(0x4C12B0, self); }
inline s32 STL_StringRange_Destroy_1C(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x4CE520, self, edx_, {a1, a2}); }
inline s32 Game_RequestState(Word self, Word a1) { return callVia<s32>(k3_004D7920, 0x4D7920, self, {a1}); }
inline s32 Game_EndScene(Word self, Word a1) { return call<s32>(0x4D7970, self, {a1}); }
inline s32 FrontEndScreen_Destruct(Word self) { return call<s32>(0x4F71A0, self); }
inline s32 OptionRow_Destruct(Word self) { return call<s32>(0x5EFDC0, self); }
inline s32 HudPauseScreen_Resume(Word self) { return call<s32>(0x5FD440, self); }
inline Object_12* function_625420(Word self, Word a1, Word a2, Word a3, Word a4) { return call<Object_12*>(0x625420, self, {a1, a2, a3, a4}); }
inline u8 Unit_IsSelectableForControl(Word self, Word edx_, Word a1) { return callRegisters<u8>(0x645060, self, edx_, {a1}); }
inline s32 ObserverMember_Cleanup(Word self) { return callVia<s32>(k3_00653390, 0x653390, self); }
inline s32 FrontEndManager_DestroyBase(Word self) { return call<s32>(0x684FA0, self); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegisters<s32>(0x6952A0, self, edx_); }
inline s32 CallbackOwner_Destroy(Word self) { return call<s32>(0x695870, self); }
inline Game* Session_KickPlayerPeer(Word self, Word a1) { return callVia<Game*>(k3_0076C790, 0x76C790, self, {a1}); }
}
}
