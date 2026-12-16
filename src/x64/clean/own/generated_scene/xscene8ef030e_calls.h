// xscene8ef030e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene8ef030e_types.h"

namespace game::xscene8ef030e {
constexpr u32 kTable_SceneTokenizer = game::exe::var::rdata::rdata_D162CC;   // table of functions
constexpr u32 kTable_Win32FileWriter = game::exe::var::rdata::rdata_CE4DFC;   // table of functions
constexpr u32 kText__0gN = game::exe::var::text::n0gN;   // "0gN"
namespace exe {
inline s32 operator_new(Word a1) { return call<s32>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 NativeString_Duplicate(Word self) { return callVia<s32>(k3_00438E40, game::exe::fn::other::BSP_NativeString_Duplicate, self); }
inline s32 SceneTextChunkList_Clear(Word self) { return callVia<s32>(k3_00950320, game::exe::fn::models::BSP_SceneTextChunkList_Clear, self); }
}
}
