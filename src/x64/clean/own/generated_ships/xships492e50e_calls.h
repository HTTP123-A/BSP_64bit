// xships492e50e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships492e50e_types.h"

namespace game::xships492e50e {
inline float& g_F876A4 = global<float>(game::exe::var::gameTime);
namespace exe {
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BF67A7, game::exe::fn::other::memmove_s, 0, {a1, a2, a3, a4}); }
inline s32 STL_allocator_allocate(Word self) { return callVia<s32>(k3_0047E970, game::exe::fn::other::STL_allocator_allocate_0047e970, self); }
inline s32 function_489370(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00489370, game::exe::fn::other::fn_489370, self, {a1, a2, a3, a4, a5}); }
inline s32 TrafficRuntime_KillAllMembers(Word self) { return callVia<s32>(k3_0048A5A0, game::exe::fn::other::BSP_TrafficRuntime_KillAllMembers, self); }
inline s32 LandingLane_RebuildPathOntoIsland(Word self) { return callVia<s32>(k3_0048C230, game::exe::fn::planes::BSP_LandingLane_RebuildPathOntoIsland, self); }
inline s32 STL_xlen_throw() { return callVia<s32>(k3_00490240, game::exe::fn::other::STL_xlen_throw_00490240, 0); }
inline s32 function_490CE0() { return callVia<s32>(k3_00490CE0, game::exe::fn::scene::fn_490CE0, 0); }
inline s32 STL_Vector_Assign(Word self, Word a1) { return callVia<s32>(k3_00494930, game::exe::fn::other::STL_Vector_Assign_00494930, self, {a1}); }
inline s32 LandingLane_UpdateFormation(Word self, Word a1, Word a2) { return callVia<s32>(k3_00497BB0, game::exe::fn::planes::BSP_LandingLane_UpdateFormation, self, {a1, a2}); }
inline s32 LandingShip_FinishLanding(Word self) { return callVia<s32>(k3_0074AD90, game::exe::fn::ship::land, self); }
}
}
