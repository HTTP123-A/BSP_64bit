// xscene418140e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene418140e_types.h"

namespace game::xscene418140e {
constexpr u32 kTable_SpatialIndex = 0xCE3CEC;   // table of functions
constexpr u32 kTable_TerrainGridLayer = 0xCE38CC;   // table of functions
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_GROUP = 0xCE3A74;   // "GROUP "
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
inline u8& g_E17659 = global<u8>(0xE17659);
namespace exe {
inline s32 StringBuilder_AppendHeader(Word self, Word a1) { return callVia<s32>(k3_00BD1A20, 0xBD1A20, self, {a1}); }
inline StringBuilder* StringBuilder_AppendCString(Word self, Word ebx_, Word a1) { return callWith<StringBuilder*>(0xBD1A60, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, 0x411700, self, {a1}); }
inline float Math_TangentX87Float(Word a1) { return callFloat(0x412E20, 0, {a1}); }
inline s32 STL_ByteVector_ResizeFill(Word self, Word a1, Word a2) { return call<s32>(0x4219A0, self, {a1, a2}); }
inline s32 TerrainGridLayer_SetDimension(Word self, Word a1) { return callVia<s32>(k3_00423960, 0x423960, self, {a1}); }
inline s32 StringBuilder_Destroy(Word self) { return callVia<s32>(k3_00425F80, 0x425F80, self); }
inline StringBuilder* StringBuilder_Construct(Word self) { return callVia<StringBuilder*>(k3_00426500, 0x426500, self); }
}
}
