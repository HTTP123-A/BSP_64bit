// xscene98e640e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene98e640e_types.h"

namespace game::xscene98e640e {
constexpr u32 kTable_StdBasicStreambuf = game::exe::var::rdata::rdata_D1D214;   // table of functions
constexpr u32 kTable_StdBasicStreambuf_ = game::exe::var::rdata::rdata_D1D434;   // table of functions
constexpr u32 kTable_vtable_D1D46C = game::exe::var::rdata::rdata_D1D46C;   // table of functions
inline s32& g_F8A2E8 = global<s32>(game::exe::var::data::data_F8A2E8);
namespace exe {
inline s32 function_98E250(Word self) { return callVia<s32>(k3_0098E250, game::exe::fn::scene::fn_98E250, self); }
inline s32 function_98E4E0(Word self) { return callVia<s32>(k3_0098E4E0, game::exe::fn::scene::fn_98E4E0, self); }
inline s32 function_98E640(Word self) { return callVia<s32>(k3_0098E640, game::exe::fn::scene::fn_98E640, self); }
inline s32 function_98F9A0(Word self, Word a1, Word a2) { return callVia<s32>(k3_0098F9A0, game::exe::fn::menu::fn_98F9A0, self, {a1, a2}); }
inline bool function_98FFE0(Word self) { return callVia<bool>(k3_0098FFE0, game::exe::fn::scene::fn_98FFE0, self); }
inline StdBasicStreambuf* std_basic_filebuf_close(Word self) { return callVia<StdBasicStreambuf*>(k3_00990970, game::exe::fn::other::std_basic_filebuf_close_00990970, self); }
inline s32 function_BF5993(Word self, Word a1) { return call<s32>(game::exe::fn::other::fn_BF5993, self, {a1}); }
inline s32 function_BF59B4(Word self) { return call<s32>(game::exe::fn::other::fn_BF59B4, self); }
inline Object_6* function_BF5ACC() { return call<Object_6*>(game::exe::fn::other::fn_BF5ACC, 0); }
inline s32 function_BF5CC2() { return call<s32>(game::exe::fn::other::fn_BF5CC2, 0); }
inline s32 function_BF5F01(Word self) { return call<s32>(game::exe::fn::other::fn_BF5F01, self); }
inline s32 AllocatorExceptionBase_DefaultConstruct(Word self) { return callVia<s32>(k3_00BF632F, game::exe::fn::other::BSP_AllocatorExceptionBase_DefaultConstruct, self); }
inline s32 function_BF672C(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BF672C, game::exe::fn::other::fn_BF672C, 0, {a1, a2, a3, a4}); }
inline s32 function_BF8081(Word a1) { return call<s32>(game::exe::fn::mission::closeFile, 0, {a1}); }
inline s32 function_BFB08B(Word a1, Word a2, Word a3, Word a4) { return call<s32>(game::exe::fn::mission::writeToFile, 0, {a1, a2, a3, a4}); }
inline s32 function_BFB72B(Word a1, Word a2, Word a3) { return call<s32>(game::exe::fn::mission::seekFile, 0, {a1, a2, a3}); }
inline s32 function_BFCF65(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BFCF65, 0, {a1, a2}); }
inline s32 function_BFCFD0(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BFCFD0, 0, {a1, a2}); }
inline s32 LegacySboString_Destroy(Word self) { return callVia<s32>(k3_004072D0, game::exe::fn::other::BSP_LegacySboString_Destroy, self); }
inline s32 LegacySboString_AssignSubstring(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00408120, game::exe::fn::other::BSP_LegacySboString_AssignSubstring, self, {a1, a2, a3}); }
}
}
