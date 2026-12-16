// xscene5ca970e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene5ca970e_types.h"

namespace game::xscene5ca970e {

namespace exe {
inline s32 Entity_InheritRaceAndActivate(Word self) { return call<s32>(0x42A910, self); }
inline s32 WideString_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_004C8DD0, 0x4C8DD0, self, {a1}); }
inline s32 PooledStringList_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_004D48A0, 0x4D48A0, self, {a1}); }
inline bool function_57E840(Word self, Word a1) { return call<bool>(0x57E840, self, {a1}); }
inline s32 function_57F5F0(Word self) { return call<s32>(0x57F5F0, self); }
inline s32 function_5CA5B0(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_005CA5B0, 0x5CA5B0, self, {a1, a2, a3, a4}); }
inline s32 function_655280(Word self) { return call<s32>(0x655280, self); }
inline s32 function_65CE20(Word self, Word a1) { return call<s32>(0x65CE20, self, {a1}); }
inline Object_17* function_663630(Word self, Word a1, Word a2, Word a3, Word a4) { return call<Object_17*>(0x663630, self, {a1, a2, a3, a4}); }
inline s32 function_6641B0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x6641B0, self, {a1, a2, a3, a4, a5}); }
inline Object_14* function_6646F0(Word self, Word a1, Word a2) { return callVia<Object_14*>(k3_006646F0, 0x6646F0, self, {a1, a2}); }
}
}
