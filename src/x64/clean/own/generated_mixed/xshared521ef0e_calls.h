// xshared521ef0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared521ef0e_types.h"

namespace game::xshared521ef0e {
constexpr u32 kTable_SessionMessage = game::exe::var::rdata::rdata_CED548;   // table of functions
constexpr u32 kTable_SessionMessageRoot = game::exe::vtable::Message;   // table of functions
constexpr u32 kText_attackmove = game::exe::var::strings::attackMove;   // "attackmove"
namespace exe {
inline u16* operator_new(Word a1) { return call<u16*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return callVia<s32>(k3_004134F0, game::exe::fn::other::BSP_Matrix_Copy4x4X87, self, {a1}); }
inline s32 FreeCameraEffectRecord_Destroy(Word self) { return callVia<s32>(k3_0053DF40, game::exe::fn::camera::BSP_FreeCameraEffectRecord_Destroy, self); }
inline s32 RefCountedPointerArray_Reserve(Word self, Word a1) { return callVia<s32>(k3_00546630, game::exe::fn::other::BSP_RefCountedPointerArray_Reserve, self, {a1}); }
}
}
