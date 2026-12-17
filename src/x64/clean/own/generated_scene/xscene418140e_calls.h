// xscene418140e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene418140e_types.h"

namespace game::xscene418140e {
constexpr u32 kTable_SpatialIndex = game::exe::var::rdata::rdata_CE3CEC;   // table of functions
constexpr u32 kTable_TerrainGridLayer = game::exe::var::rdata::rdata_CE38CC;   // table of functions
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_GROUP = game::exe::var::text::GROUP;   // "GROUP "
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
inline u8& g_E17659 = global<u8>(game::exe::var::data::data_E17659);
namespace exe {
inline s32 StringBuilder_AppendHeader(Word self, Word a1) { return callVia<s32>(k3_00BD1A20, game::exe::fn::other::BSP_StringBuilder_AppendHeader, self, {a1}); }
inline StringBuilder* StringBuilder_AppendCString(Word self, Word ebx_, Word a1) { return callWith<StringBuilder*>(game::exe::fn::other::BSP_StringBuilder_AppendCString, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline float Math_TangentX87Float(Word a1) { return callFloatVia(k3_00412E20, game::exe::fn::other::BSP_Math_TangentX87Float, 0, {a1}); }
inline s32 STL_ByteVector_ResizeFill(Word self, Word a1, Word a2) { return callVia<s32>(k3_004219A0, game::exe::fn::other::STL_ByteVector_ResizeFill_004219A0, self, {a1, a2}); }
inline s32 TerrainGridLayer_SetDimension(Word self, Word a1) { return callVia<s32>(k3_00423960, game::exe::fn::ocean::BSP_TerrainGridLayer_SetDimension, self, {a1}); }
inline s32 StringBuilder_Destroy(Word self) { return callVia<s32>(k3_00425F80, game::exe::fn::other::BSP_StringBuilder_Destroy, self); }
inline StringBuilder* StringBuilder_Construct(Word self) { return callVia<StringBuilder*>(k3_00426500, game::exe::fn::other::BSP_StringBuilder_Construct, self); }
}
}
