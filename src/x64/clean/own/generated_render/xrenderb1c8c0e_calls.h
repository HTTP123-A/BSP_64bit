// xrenderb1c8c0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrenderb1c8c0e_types.h"

namespace game::xrenderb1c8c0e {
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
constexpr u32 kTable_PooledRenderBatch = game::exe::var::rdata::rdata_D5E5AC;   // table of functions
constexpr u32 kTable_RenderBatchLock = game::exe::var::rdata::rdata_D5E5D4;   // table of functions
constexpr u32 kTable_RenderCommandContext = game::exe::var::rdata::rdata_D5E5C4;   // table of functions
constexpr u32 kTable_RenderLabelLock = game::exe::var::rdata::rdata_D5E5D8;   // table of functions
constexpr u32 kText_A = game::exe::vtable::NoTable;   // "@$A"
inline s32& g_CE2220 = global<s32>(game::exe::var::imports::interlockedDecrement);
inline s32& g_109DBBC = global<s32>(game::exe::var::data::data_109DBBC);
namespace exe {
inline s32 RenderEntries_PushHeap(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegistersVia<s32>(k3_00B1C1B0, game::exe::fn::render::BSP_RenderEntries_PushHeap, self, edx_, {a1, a2, a3}); }
inline s32 RenderEntries_RotatePointers(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegistersVia<s32>(k3_00B1C210, game::exe::fn::render::BSP_RenderEntries_RotatePointers, self, edx_, {a1, a2, a3}); }
inline s32 RenderEntries_OrderThreeSamples(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00B1C8C0, game::exe::fn::render::BSP_RenderEntries_OrderThreeSamples, self, edx_, {a1, a2}); }
inline s32 RenderEntries_AdjustHeap(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegistersVia<s32>(k3_00B1C910, game::exe::fn::render::BSP_RenderEntries_AdjustHeap, self, edx_, {a1, a2, a3}); }
inline Object_10* RenderBatchLock_GetSingleton(Word self) { return callVia<Object_10*>(k3_00B1CD90, game::exe::fn::render::lockOf, self); }
inline s32 RenderEntries_ChooseMedianPivot(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00B1CF80, game::exe::fn::render::BSP_RenderEntries_ChooseMedianPivot, self, edx_, {a1, a2}); }
inline s32 RenderBatch_Construct(Word self) { return callVia<s32>(k3_00B51D20, game::exe::fn::render::BSP_RenderBatch_Construct, self); }
inline s32 CriticalSection_Create() { return callVia<s32>(k3_00BD1860, game::exe::fn::effects::newLock, 0); }
inline s32 RefCounted_DestroyBase(Word self) { return callVia<s32>(k3_00BD30F0, game::exe::fn::counted::end, self); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 CriticalSection_DestroyOwned(Word self) { return callVia<s32>(k3_0041CC80, game::exe::fn::effects::endLock, self); }
}
}
