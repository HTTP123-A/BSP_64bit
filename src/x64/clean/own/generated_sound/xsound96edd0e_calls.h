// xsound96edd0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsound96edd0e_types.h"

namespace game::xsound96edd0e {
inline Ref<Object_10>& g_E188A8 = global<Ref<Object_10>>(0xE188A8);
namespace exe {
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline s32 strcspn(Word a1, Word a2) { return call<s32>(0xBF9A50, 0, {a1, a2}); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return call<String*>(0x4261A0, self, {a1, a2}); }
inline u32 NativeStringVector_Size(Word self) { return callVia<u32>(k3_00427AC0, 0x427AC0, self); }
inline String* NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return call<String*>(0x469840, self, {a1, a2, a3}); }
inline Object_2* STL_TrafficStringTree_LowerBound(Word self, Word a1) { return call<Object_2*>(0x485790, self, {a1}); }
inline String* TrafficPairMap_LookupOrInsert(Word self, Word a1) { return call<String*>(0x49C9C0, self, {a1}); }
inline Object_6* MessageRecordMap_LowerBound(Word self, Word a1) { return call<Object_6*>(0x702300, self, {a1}); }
inline s32 function_96EDD0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0096EDD0, 0x96EDD0, 0, {a1, a2, a3}); }
inline s32 function_979EC0(Word self, Word a1) { return call<s32>(0x979EC0, self, {a1}); }
inline s32 function_97A190(Word self) { return callVia<s32>(k3_0097A190, 0x97A190, self); }
}
}
