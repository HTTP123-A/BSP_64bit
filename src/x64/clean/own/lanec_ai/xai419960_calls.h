// xai419960_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai419960_types.h"

namespace game::xai419960 {
constexpr u32 kImport_xlive_5003 = 0xCE2640;   // import
constexpr u32 kImport_xlive_5311 = 0xCE2718;   // import
constexpr u32 kImport_xlive_56 = 0xCE2634;   // import
constexpr u32 kImport_xlive_69 = 0xCE2720;   // import
constexpr u32 kTable_Metric = 0xD01298;   // table of functions
constexpr u32 kTable_Metric_ = 0xD012A0;   // table of functions
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_u = 0xD01324;   // "`,u"
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
namespace exe {
inline s32 function_A4D45E(Word a1) { return call<s32>(0xA4D45E, 0, {a1}); }
inline Object_13* function_A51E50(Word a1) { return call<Object_13*>(0xA51E50, 0, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 DYN_ConvexHull_Destroy(Word self) { return callVia<s32>(k3_00C37450, 0xC37450, self); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, 0x411700, self, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 STL_CheckedDwordVector_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x4685A0, self, {a1, a2, a3, a4, a5}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, 0x75B430, self, {a1}); }
}
}
