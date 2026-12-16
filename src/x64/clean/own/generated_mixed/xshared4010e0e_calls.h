// xshared4010e0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared4010e0e_types.h"

namespace game::xshared4010e0e {
constexpr u32 kImport_DeleteCriticalSection = 0xCE2214;   // import
constexpr u32 kImport_InitializeCriticalSection = 0xCE220C;   // import
constexpr u32 kTable_Shape_Dyn = 0xD7A04C;   // table of functions
constexpr u32 kTable_allocator_list_elem_Mit = 0xD7A0C0;   // table of functions
constexpr u32 kTable_bad_alloc_std = 0xD6923C;   // table of functions
constexpr u32 kText_Pw = 0xD7A1DC;   // "Pw@"
inline s32& g_CE2210 = global<s32>(0xCE2210);
inline Ref<Object_6>& g_E188B4 = global<Ref<Object_6>>(0xE188B4);
inline s32& g_109EA0C = global<s32>(0x109EA0C);
inline Ref<Object_5>& g_109EA10 = global<Ref<Object_5>>(0x109EA10);
inline Ref<Object_6>& g_109EA14 = global<Ref<Object_6>>(0x109EA14);
inline s32& g_109EA30 = global<s32>(0x109EA30);
inline Ref<s32>& g_109EA34 = global<Ref<s32>>(0x109EA34);
inline u32& g_109EA38 = global<u32>(0x109EA38);
inline s32& g_109EA3C = global<s32>(0x109EA3C);
inline s32& g_109EA40 = global<s32>(0x109EA40);
namespace exe {
inline s32* operator_new(Word a1) { return call<s32*>(0xBF55BE, 0, {a1}); }
inline s32 function_BF5695(Word ebp_) { return callWith<s32>(0xBF5695, {{&Cpu::ebp, ebp_}}, {}); }
inline s32 function_BF56D4(Word ebp_) { return callWith<s32>(0xBF56D4, {{&Cpu::ebp, ebp_}}, {}); }
inline s32 AllocatorExceptionBase_Cleanup(Word self) { return call<s32>(0xBF6454, self); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 function_BF672C(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF672C, 0, {a1, a2, a3, a4}); }
inline s32 free_BF6989(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 LegacySboString_Erase(Word self, Word a1, Word a2) { return call<s32>(0x4087F0, self, {a1, a2}); }
inline s32 LegacySboString_GrowAllocation(Word self, Word a1, Word a2) { return callVia<s32>(k3_004089E0, 0x4089E0, self, {a1, a2}); }
}
}
