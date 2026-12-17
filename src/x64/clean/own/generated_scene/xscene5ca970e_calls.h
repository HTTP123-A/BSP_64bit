// xscene5ca970e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene5ca970e_types.h"

namespace game::xscene5ca970e {

namespace exe {
inline s32 Entity_InheritRaceAndActivate(Word self) { return callVia<s32>(k3_0042A910, game::exe::fn::other::BSP_Entity_InheritRaceAndActivate, self); }
inline s32 WideString_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_004C8DD0, game::exe::fn::menu::copyWide, self, {a1}); }
inline s32 PooledStringList_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_004D48A0, game::exe::fn::other::BSP_PooledStringList_CopyConstruct, self, {a1}); }
inline bool function_57E840(Word self, Word a1) { return callVia<bool>(k3_0057E840, game::exe::fn::other::fn_57E840, self, {a1}); }
inline s32 function_57F5F0(Word self) { return callVia<s32>(k3_0057F5F0, game::exe::fn::other::fn_57F5F0, self); }
inline s32 function_5CA5B0(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_005CA5B0, game::exe::fn::scene::fn_5CA5B0, self, {a1, a2, a3, a4}); }
inline s32 function_655280(Word self) { return callVia<s32>(k3_00655280, game::exe::fn::other::fn_655280, self); }
inline s32 function_65CE20(Word self, Word a1) { return callVia<s32>(k3_0065CE20, game::exe::fn::other::fn_65CE20, self, {a1}); }
inline Object_17* function_663630(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_17*>(k3_00663630, game::exe::fn::other::fn_663630, self, {a1, a2, a3, a4}); }
inline s32 function_6641B0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_006641B0, game::exe::fn::other::fn_6641B0, self, {a1, a2, a3, a4, a5}); }
inline Object_14* function_6646F0(Word self, Word a1, Word a2) { return callVia<Object_14*>(k3_006646F0, game::exe::fn::scene::fn_6646F0, self, {a1, a2}); }
}
}
