// xshared4b4eb0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared4b4eb0e_types.h"

namespace game::xshared4b4eb0e {
constexpr u32 kTable_GameSingleton = 0xCE754C;   // table of functions
constexpr u32 kTable_ObserverHandle = 0xCE74FC;   // table of functions
constexpr u32 kText_A = 0xCE3818;   // "@$A"
inline Ref<ControlledListener>& g_E188DC = global<Ref<ControlledListener>>(0xE188DC);
inline s32& g_E18AD8 = global<s32>(0xE18AD8);
inline s32& g_E18ADC = global<s32>(0xE18ADC);
inline s32& g_E19A64 = global<s32>(0xE19A64);
inline s32& g_F871B4 = global<s32>(0xF871B4);
inline s32& g_F8998C = global<s32>(0xF8998C);
inline Ref<RenderResources>& g_F8D39C = global<Ref<RenderResources>>(0xF8D39C);
inline s32& g_109CF08 = global<s32>(0x109CF08);
namespace exe {
inline s32 RenderResources_SetListenerHandle(Word self, Word a1) { return callVia<s32>(k3_00B0D7B0, 0xB0D7B0, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 ObserverLink_DestroyBase(Word self) { return callVia<s32>(k3_004B7EF0, 0x4B7EF0, self); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegisters<s32>(0x6952A0, self, edx_); }
inline s32 CallbackOwner_Destroy(Word self) { return call<s32>(0x695870, self); }
inline s32 LuaMW_RunInitScriptOnce(Word self) { return call<s32>(0x6F7670, self); }
}
}
