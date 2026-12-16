// xscene8f9c20e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene8f9c20e_types.h"

namespace game::xscene8f9c20e {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
inline s32& g_CE221C = global<s32>(0xCE221C);
namespace exe {
inline s32 Party_RelativeTo(Word self, Word edx_) { return callRegistersVia<s32>(k3_00803510, 0x803510, self, edx_); }
inline s32 function_8F9FD0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x8F9FD0, self, {a1, a2, a3, a4, a5}); }
inline s32 function_8FA1A0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x8FA1A0, self, {a1, a2, a3, a4, a5}); }
inline s32 function_8FA220(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x8FA220, self, {a1, a2, a3, a4, a5}); }
inline s32 STL_RefPtrVector_InsertN(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x8FA2A0, self, {a1, a2, a3, a4}); }
inline s32 STL_RefPtrVector_InsertN_8FA740(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x8FA740, self, {a1, a2, a3, a4}); }
inline s32 STL_RefPtrVector_InsertN_8FAA00(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x8FAA00, self, {a1, a2, a3, a4}); }
inline s32 SceneNode_DestroySubtree(Word self) { return callVia<s32>(k3_009035E0, 0x9035E0, self); }
inline bool World_GroundHeightAt(Word self, Word a1, Word a2) { return call<bool>(0x903860, self, {a1, a2}); }
}
}
