// xai419960_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai419960_types.h"

namespace game::xai419960 {
constexpr u32 kImport_xlive_5003 = game::exe::var::import::xlive_ordinal_5003;   // import
constexpr u32 kImport_xlive_5311 = game::exe::var::import::xlive_ordinal_5311;   // import
constexpr u32 kImport_xlive_56 = game::exe::var::import::xlive_ordinal_56;   // import
constexpr u32 kImport_xlive_69 = game::exe::var::import::xlive_ordinal_69;   // import
constexpr u32 kTable_Metric = game::exe::var::rdata::rdata_D01298;   // table of functions
constexpr u32 kTable_Metric_ = game::exe::var::rdata::rdata_D012A0;   // table of functions
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_u = game::exe::var::rdata::rdata_D01324;   // "`,u"
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
namespace exe {
inline s32 function_A4D45E(Word a1) { return callVia<s32>(k3_00A4D45E, game::exe::fn::network::fn_A4D45E, 0, {a1}); }
inline Object_13* function_A51E50(Word a1) { return call<Object_13*>(game::exe::fn::other::fn_A51E50, 0, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 DYN_ConvexHull_Destroy(Word self) { return callVia<s32>(k3_00C37450, game::exe::fn::physics::endHull, self); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 STL_CheckedDwordVector_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_004685A0, game::exe::fn::other::STL_CheckedDwordVector_EraseRange_004685A0, self, {a1, a2, a3, a4, a5}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, game::exe::fn::message::construct, self, {a1}); }
}
}
