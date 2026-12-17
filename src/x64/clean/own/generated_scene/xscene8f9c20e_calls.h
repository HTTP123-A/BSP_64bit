// xscene8f9c20e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene8f9c20e_types.h"

namespace game::xscene8f9c20e {
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
inline s32& g_CE221C = global<s32>(game::exe::var::imports::interlockedIncrement);
namespace exe {
inline s32 Party_RelativeTo(Word self, Word edx_) { return callRegistersVia<s32>(k3_00803510, game::exe::fn::entity::areHostile, self, edx_); }
inline s32 function_8F9FD0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_008F9FD0, game::exe::fn::scene::fn_8F9FD0, self, {a1, a2, a3, a4, a5}); }
inline s32 function_8FA1A0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_008FA1A0, game::exe::fn::scene::fn_8FA1A0, self, {a1, a2, a3, a4, a5}); }
inline s32 function_8FA220(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_008FA220, game::exe::fn::scene::fn_8FA220, self, {a1, a2, a3, a4, a5}); }
inline s32 STL_RefPtrVector_InsertN(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_008FA2A0, game::exe::fn::other::STL_RefPtrVector_InsertN_008FA2A0, self, {a1, a2, a3, a4}); }
inline s32 STL_RefPtrVector_InsertN_8FA740(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_008FA740, game::exe::fn::other::STL_RefPtrVector_InsertN_008FA740, self, {a1, a2, a3, a4}); }
inline s32 STL_RefPtrVector_InsertN_8FAA00(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_008FAA00, game::exe::fn::other::STL_RefPtrVector_InsertN_008FAA00, self, {a1, a2, a3, a4}); }
inline s32 SceneNode_DestroySubtree(Word self) { return callVia<s32>(k3_009035E0, game::exe::fn::other::BSP_SceneNode_DestroySubtree, self); }
inline bool World_GroundHeightAt(Word self, Word a1, Word a2) { return callVia<bool>(k3_00903860, game::exe::fn::planes::groundHeight, self, {a1, a2}); }
}
}
