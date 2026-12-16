// xshared415450e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared415450e_types.h"

namespace game::xshared415450e {
constexpr u32 kImport_DeleteCriticalSection = game::exe::var::scene::endLock;   // import
constexpr u32 kText_A = game::exe::vtable::NoTable;   // "@$A"
inline s32& g_CE2210 = global<s32>(game::exe::var::imports::leaveCriticalSection);
inline s32& g_F8753C = global<s32>(game::exe::var::data::shipGlobals);
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 STL_allocate_8B(Word self) { return callVia<s32>(k3_00413030, game::exe::fn::other::STL_allocate_8B_00413030, self); }
inline s32 STL_Pod8Range_UninitializedCopy(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00419930, game::exe::fn::app::STL_Pod8Range_UninitializedCopy_00419930, self, edx_, {a1, a2, a3, a4}); }
inline s32 STL_Pod8Range_Fill(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0041C580, game::exe::fn::other::STL_Pod8Range_Fill_0041C580, 0, {a1, a2, a3}); }
inline s32 STL_Pod8Range_CopyBackward(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0041D9F0, game::exe::fn::other::STL_Pod8Range_CopyBackward_0041D9F0, 0, {a1, a2, a3}); }
inline s32 function_41E2D0(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0041E2D0, game::exe::fn::other::fn_41E2D0, self, {a1, a2, a3}); }
inline s32 CountedPtrArray_Resize(Word self, Word a1) { return callVia<s32>(k3_0041F370, game::exe::fn::other::BSP_CountedPtrArray_Resize, self, {a1}); }
inline s32 function_41F4B0(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0041F4B0, game::exe::fn::other::fn_41F4B0, self, {a1, a2, a3}); }
inline s32 function_41FD60() { return callVia<s32>(k3_0041FD60, game::exe::fn::scene::fn_41FD60, 0); }
}
}
