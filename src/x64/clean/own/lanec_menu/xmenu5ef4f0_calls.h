// xmenu5ef4f0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu5ef4f0_types.h"

namespace game::xmenu5ef4f0 {
constexpr u32 kTable_SessionMessageRoot = 0xCE4974;   // table of functions
constexpr u32 kTable_bad_alloc_std = 0xD6923C;   // table of functions
inline Ref<Object_4>& g_E198B8 = global<Ref<Object_4>>(0xE198B8);
inline u8& g_E1AE75 = global<u8>(0xE1AE75);
namespace exe {
inline s32 exception(Word self, Word a1) { return call<s32>(0xBF6340, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 BitCursor_ReadBoolean(Word self, Word a1) { return callVia<s32>(k3_00428D70, 0x428D70, self, {a1}); }
inline s32 BitCursor_WriteBoolean(Word self, Word a1) { return call<s32>(0x4290B0, self, {a1}); }
inline s32 function_4D6790(Word self, Word a1) { return call<s32>(0x4D6790, self, {a1}); }
inline s32 OptionsScreen_ResetToDefaults(Word self) { return callVia<s32>(k3_005EFAB0, 0x5EFAB0, self); }
inline s32 PlaneChaseCamera_ScalarDeletingDtor(Word self, Word a1) { return call<s32>(0x605250, self, {a1}); }
inline s32 SessionMessage_WriteExtendedHeader(Word self, Word a1) { return callVia<s32>(k3_0075B480, 0x75B480, self, {a1}); }
inline s32 SessionMessage_ReadExtendedHeader(Word self, Word a1) { return callVia<s32>(k3_0075B4C0, 0x75B4C0, self, {a1}); }
}
}
