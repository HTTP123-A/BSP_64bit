// xscene98e640e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene98e640e_types.h"

namespace game::xscene98e640e {
constexpr u32 kTable_StdBasicStreambuf = 0xD1D214;   // table of functions
constexpr u32 kTable_StdBasicStreambuf_ = 0xD1D434;   // table of functions
constexpr u32 kTable_vtable_D1D46C = 0xD1D46C;   // table of functions
inline s32& g_F8A2E8 = global<s32>(0xF8A2E8);
namespace exe {
inline s32 function_98E250(Word self) { return callVia<s32>(k3_0098E250, 0x98E250, self); }
inline s32 function_98E4E0(Word self) { return call<s32>(0x98E4E0, self); }
inline s32 function_98E640(Word self) { return callVia<s32>(k3_0098E640, 0x98E640, self); }
inline s32 function_98F9A0(Word self, Word a1, Word a2) { return call<s32>(0x98F9A0, self, {a1, a2}); }
inline bool function_98FFE0(Word self) { return call<bool>(0x98FFE0, self); }
inline StdBasicStreambuf* std_basic_filebuf_close(Word self) { return call<StdBasicStreambuf*>(0x990970, self); }
inline s32 function_BF5993(Word self, Word a1) { return call<s32>(0xBF5993, self, {a1}); }
inline s32 function_BF59B4(Word self) { return call<s32>(0xBF59B4, self); }
inline Object_6* function_BF5ACC() { return call<Object_6*>(0xBF5ACC, 0); }
inline s32 function_BF5CC2() { return call<s32>(0xBF5CC2, 0); }
inline s32 function_BF5F01(Word self) { return call<s32>(0xBF5F01, self); }
inline s32 AllocatorExceptionBase_DefaultConstruct(Word self) { return call<s32>(0xBF632F, self); }
inline s32 function_BF672C(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF672C, 0, {a1, a2, a3, a4}); }
inline s32 function_BF8081(Word a1) { return call<s32>(0xBF8081, 0, {a1}); }
inline s32 function_BFB08B(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBFB08B, 0, {a1, a2, a3, a4}); }
inline s32 function_BFB72B(Word a1, Word a2, Word a3) { return call<s32>(0xBFB72B, 0, {a1, a2, a3}); }
inline s32 function_BFCF65(Word a1, Word a2) { return call<s32>(0xBFCF65, 0, {a1, a2}); }
inline s32 function_BFCFD0(Word a1, Word a2) { return call<s32>(0xBFCFD0, 0, {a1, a2}); }
inline s32 LegacySboString_Destroy(Word self) { return callVia<s32>(k3_004072D0, 0x4072D0, self); }
inline s32 LegacySboString_AssignSubstring(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00408120, 0x408120, self, {a1, a2, a3}); }
}
}
