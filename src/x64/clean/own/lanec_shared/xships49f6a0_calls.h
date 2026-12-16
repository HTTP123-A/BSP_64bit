// xships49f6a0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships49f6a0_types.h"

namespace game::xships49f6a0 {
constexpr u32 kFunction_48CE70 = 0x48CE70;
constexpr u32 kFunction_thunk_STL_List_Tidy = 0x488430;
constexpr u32 kTable_SessionMessageRoot = 0xCE4974;   // table of functions
constexpr u32 kTable_ShipPart = 0xCE6E10;   // table of functions
constexpr u32 kTable_ShipPart_ = 0xCE6DF8;   // table of functions
constexpr u32 kTable_ShipPart__ = 0xCE6DF0;   // table of functions
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 function_BF7289(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF7289, 0, {a1, a2, a3, a4}); }
inline s32 destroyArray(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF7C6E, 0, {a1, a2, a3, a4}); }
inline s32 function_BF7CD1(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xBF7CD1, 0, {a1, a2, a3, a4, a5}); }
inline s32 BitCursor_ReadUnsignedByte(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428C70, 0x428C70, self, {a1, a2}); }
inline s32 BitCursor_WriteByteBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428FF0, 0x428FF0, self, {a1, a2}); }
inline Object_4* function_485410() { return call<Object_4*>(0x485410, 0); }
inline s32 ClassEntity37_DestructBase(Word self, Word ebx_) { return callWith<s32>(0x487380, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 function_490130(Word self, Word a1) { return call<s32>(0x490130, self, {a1}); }
inline s32 STL_List_Sort(Word self, Word a1, Word a2) { return call<s32>(0x499E70, self, {a1, a2}); }
inline s32 ParentList_ClearRawHeaderStorage(Word self) { return call<s32>(0x4BF8E0, self); }
inline s32 STL_GameList0c_AllocateSentinel() { return call<s32>(0x4C1970, 0); }
inline s32 GameList_DestroyStorage(Word self) { return call<s32>(0x4C1990, self); }
inline s32 GameParticipantPairs_DestroyStorage(Word self) { return call<s32>(0x4C5860, self); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegisters<s32>(0x6952A0, self, edx_); }
inline s32 PointEffect_StopChildren(Word self) { return call<s32>(0x867B10, self); }
}
}
