// xmission876120e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmission876120e_types.h"

namespace game::xmission876120e {
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
constexpr u32 kTable_MissionLua = 0xD0E6F4;   // table of functions
namespace exe {
inline Object_17* operator_new(Word a1) { return call<Object_17*>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 memmove(Word a1, Word a2, Word a3) { return call<s32>(0xBF87E0, 0, {a1, a2, a3}); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 TickSubList_UnlinkNode(Word self, Word a1) { return callVia<s32>(k3_00874E60, 0x874E60, self, {a1}); }
inline Object_4* PendingRegistry_Get(Word self) { return call<Object_4*>(0x875280, self); }
inline s32 TickSubnode_Reparent(Word self, Word a1) { return call<s32>(0x876020, self, {a1}); }
inline s32 function_8DE960(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return call<s32>(0x8DE960, self, {a1, a2, a3, a4, a5, a6, a7}); }
inline s32 TMPL_Array12_Reserve(Word self, Word a1) { return callVia<s32>(k3_008E4E10, 0x8E4E10, self, {a1}); }
}
}
