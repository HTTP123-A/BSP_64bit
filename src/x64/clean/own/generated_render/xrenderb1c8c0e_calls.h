// xrenderb1c8c0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrenderb1c8c0e_types.h"

namespace game::xrenderb1c8c0e {
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
constexpr u32 kTable_PooledRenderBatch = 0xD5E5AC;   // table of functions
constexpr u32 kTable_RenderBatchLock = 0xD5E5D4;   // table of functions
constexpr u32 kTable_RenderCommandContext = 0xD5E5C4;   // table of functions
constexpr u32 kTable_RenderLabelLock = 0xD5E5D8;   // table of functions
constexpr u32 kText_A = 0xCE3818;   // "@$A"
inline s32& g_CE2220 = global<s32>(0xCE2220);
inline s32& g_109DBBC = global<s32>(0x109DBBC);
namespace exe {
inline s32 RenderEntries_PushHeap(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegisters<s32>(0xB1C1B0, self, edx_, {a1, a2, a3}); }
inline s32 RenderEntries_RotatePointers(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegisters<s32>(0xB1C210, self, edx_, {a1, a2, a3}); }
inline s32 RenderEntries_OrderThreeSamples(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0xB1C8C0, self, edx_, {a1, a2}); }
inline s32 RenderEntries_AdjustHeap(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegistersVia<s32>(k3_00B1C910, 0xB1C910, self, edx_, {a1, a2, a3}); }
inline Object_10* RenderBatchLock_GetSingleton(Word self) { return call<Object_10*>(0xB1CD90, self); }
inline s32 RenderEntries_ChooseMedianPivot(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0xB1CF80, self, edx_, {a1, a2}); }
inline s32 RenderBatch_Construct(Word self) { return callVia<s32>(k3_00B51D20, 0xB51D20, self); }
inline s32 CriticalSection_Create() { return callVia<s32>(k3_00BD1860, 0xBD1860, 0); }
inline s32 RefCounted_DestroyBase(Word self) { return callVia<s32>(k3_00BD30F0, 0xBD30F0, self); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 CriticalSection_DestroyOwned(Word self) { return callVia<s32>(k3_0041CC80, 0x41CC80, self); }
}
}
