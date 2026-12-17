// xmission876120e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmission876120e_types.h"

namespace game::xmission876120e {
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
constexpr u32 kTable_MissionLua = game::exe::var::rdata::rdata_D0E6F4;   // table of functions
namespace exe {
inline Object_17* operator_new(Word a1) { return call<Object_17*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 memmove(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BF87E0, game::exe::fn::other::memmove, 0, {a1, a2, a3}); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 TickSubList_UnlinkNode(Word self, Word a1) { return callVia<s32>(k3_00874E60, game::exe::fn::other::BSP_TickSubList_UnlinkNode, self, {a1}); }
inline Object_4* PendingRegistry_Get(Word self) { return callVia<Object_4*>(k3_00875280, game::exe::fn::shared::lockOfTree, self); }
inline s32 TickSubnode_Reparent(Word self, Word a1) { return callVia<s32>(k3_00876020, game::exe::fn::step::move, self, {a1}); }
inline s32 function_8DE960(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return callVia<s32>(k3_008DE960, game::exe::fn::other::fn_8DE960, self, {a1, a2, a3, a4, a5, a6, a7}); }
inline s32 TMPL_Array12_Reserve(Word self, Word a1) { return callVia<s32>(k3_008E4E10, game::exe::fn::other::TMPL_Array12_Reserve_008E4E10, self, {a1}); }
}
}
