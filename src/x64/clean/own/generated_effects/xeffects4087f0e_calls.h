// xeffects4087f0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xeffects4087f0e_types.h"

namespace game::xeffects4087f0e {
inline Ref<s32>& g_F87674 = global<Ref<s32>>(game::exe::var::data::data_F87674);
inline s32& g_F87678 = global<s32>(game::exe::var::data::data_F87678);
namespace exe {
inline s32 NativeModelPool_ReturnCanonicalSlot(Word self) { return callVia<s32>(k3_00B748C0, game::exe::fn::effects::giveNode, self); }
inline s32 LightningSegmentVector_Reserve(Word self, Word a1) { return callVia<s32>(k3_00BC7FA0, game::exe::fn::render::BSP_LightningSegmentVector_Reserve, self, {a1}); }
inline s32 LightningModel_DestructBody(Word self) { return callVia<s32>(k3_00BC8380, game::exe::fn::render::BSP_LightningModel_DestructBody, self); }
inline s32 function_BF56D4(Word ebp_) { return callWith<s32>(game::exe::fn::crt::invalidStringPosition, {{&Cpu::ebp, ebp_}}, {}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BF67A7, game::exe::fn::other::memmove_s, 0, {a1, a2, a3, a4}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 STL_NativeStringIntTree_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_0058D860, game::exe::fn::stl::nativeStringIntTreeEraseRange, self, {a1, a2, a3, a4, a5}); }
}
}
