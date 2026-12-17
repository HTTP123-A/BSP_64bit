// xships49f6a0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships49f6a0_types.h"

namespace game::xships49f6a0 {
constexpr u32 kFunction_48CE70 = game::exe::fn::shared::fn_48CE70;
constexpr u32 kFunction_thunk_STL_List_Tidy = game::exe::fn::other::thunk_STL_List_Tidy_00485430;
constexpr u32 kTable_SessionMessageRoot = game::exe::vtable::Message;   // table of functions
constexpr u32 kTable_ShipPart = game::exe::var::rdata::rdata_CE6E10;   // table of functions
constexpr u32 kTable_ShipPart_ = game::exe::var::rdata::rdata_CE6DF8;   // table of functions
constexpr u32 kTable_ShipPart__ = game::exe::var::rdata::rdata_CE6DF0;   // table of functions
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 function_BF7289(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BF7289, game::exe::fn::other::fn_BF7289, 0, {a1, a2, a3, a4}); }
inline s32 destroyArray(Word a1, Word a2, Word a3, Word a4) { return call<s32>(game::exe::fn::other::fn_BF7C6E, 0, {a1, a2, a3, a4}); }
inline s32 function_BF7CD1(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(game::exe::fn::other::fn_BF7CD1, 0, {a1, a2, a3, a4, a5}); }
inline s32 BitCursor_ReadUnsignedByte(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428C70, game::exe::fn::other::BSP_BitCursor_ReadUnsignedByte, self, {a1, a2}); }
inline s32 BitCursor_WriteByteBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428FF0, game::exe::fn::other::BSP_BitCursor_WriteByteBits, self, {a1, a2}); }
inline Object_4* function_485410() { return callVia<Object_4*>(k3_00485410, game::exe::fn::other::fn_485410, 0); }
inline s32 ClassEntity37_DestructBase(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::other::BSP_ClassEntity37_DestructBase, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 function_490130(Word self, Word a1) { return callVia<s32>(k3_00490130, game::exe::fn::other::fn_490130, self, {a1}); }
inline s32 STL_List_Sort(Word self, Word a1, Word a2) { return callVia<s32>(k3_00499E70, game::exe::fn::other::STL_List_Sort_00499E70, self, {a1, a2}); }
inline s32 ParentList_ClearRawHeaderStorage(Word self) { return callVia<s32>(k3_004BF8E0, game::exe::fn::mission::clearUnitLinks, self); }
inline s32 STL_GameList0c_AllocateSentinel() { return callVia<s32>(k3_004C1970, game::exe::fn::other::STL_GameList0c_AllocateSentinel, 0); }
inline s32 GameList_DestroyStorage(Word self) { return callVia<s32>(k3_004C1990, game::exe::fn::other::BSP_GameList_DestroyStorage, self); }
inline s32 GameParticipantPairs_DestroyStorage(Word self) { return callVia<s32>(k3_004C5860, game::exe::fn::other::BSP_GameParticipantPairs_DestroyStorage, self); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_006952A0, game::exe::fn::entity::watchEnds, self, edx_); }
inline s32 PointEffect_StopChildren(Word self) { return callVia<s32>(k3_00867B10, game::exe::fn::pointEffect::stopAllParts, self); }
}
}
