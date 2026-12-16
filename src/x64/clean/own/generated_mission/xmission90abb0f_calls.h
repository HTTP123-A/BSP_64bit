// xmission90abb0f_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmission90abb0f_types.h"

namespace game::xmission90abb0f {
constexpr u32 kTable_LuaBinding = 0xD035B8;   // table of functions
inline Ref<Object_9>& g_E188A8 = global<Ref<Object_9>>(0xE188A8);
namespace exe {
inline s32 STL_NativeStringIntTree_IncrementIterator(Word self) { return call<s32>(0x4FBD20, self); }
inline s32 function_57F350(Word self) { return call<s32>(0x57F350, self); }
inline s32 function_57F3C0(Word self) { return call<s32>(0x57F3C0, self); }
inline s32 function_57F430(Word self) { return call<s32>(0x57F430, self); }
inline s32 function_57F4A0(Word self) { return call<s32>(0x57F4A0, self); }
inline s32 function_57F510(Word self) { return call<s32>(0x57F510, self); }
inline s32 function_57F920(Word self) { return call<s32>(0x57F920, self); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, 0x75B430, self, {a1}); }
inline s32 function_76A9F0(Word self, Word a1, Word a2) { return callVia<s32>(k3_0076A9F0, 0x76A9F0, self, {a1, a2}); }
}
}
