// xships712c80m_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships712c80m_types.h"

namespace game::xships712c80m {
constexpr u32 kText_eN = game::exe::var::text::eN_CFD7B8;   // "`eN"
constexpr u32 kText_eN_ = game::exe::vtable::Node;   // "`eN"
inline s32& g_E188DC = global<s32>(game::exe::var::shipUnit::controlledUnit);
namespace exe {
inline s32 SpatialIndex_DetachNode(Word self, Word a1) { return callVia<s32>(k3_0098A500, game::exe::fn::other::BSP_SpatialIndex_DetachNode, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline SpatialIndex* SpatialIndex_GetSingleton(Word self) { return callVia<SpatialIndex*>(k3_0042E630, game::exe::fn::hit::space, self); }
inline s32 ControlledListener_Publish(Word self) { return callVia<s32>(k3_004BCA80, game::exe::fn::shipUnit::endControl, self); }
inline s32 UnitPartEntryPointers_ResizeCleared(Word self, Word a1) { return callVia<s32>(k3_00710420, game::exe::fn::other::BSP_UnitPartEntryPointers_ResizeCleared, self, {a1}); }
inline s32 UnitPartEntry_Destroy(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::other::BSP_UnitPartEntry_Destroy, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
}
}
