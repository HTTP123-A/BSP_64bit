#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h9926a0_types.h"

namespace game::h9926a0 {
constexpr u32 kTable_StdBasicStreambuf = game::exe::var::rdata::rdata_D1D434;   // table of functions
constexpr u32 kTable_vtable_D1D20C = game::exe::var::rdata::rdata_D1D20C;   // table of functions
constexpr u32 kTable_vtable_D1D210 = game::exe::var::rdata::rdata_D1D210;   // table of functions
constexpr u32 kTable_vtable_D1D50C = game::exe::var::rdata::rdata_D1D50C;   // table of functions
inline s32& g_F8A2E8 = global<s32>(game::exe::var::data::data_F8A2E8);
namespace exe {
inline s32 function_98E250(Word self) { return callVia<s32>(k3_0098E250, game::exe::fn::scene::fn_98E250, self); }
inline s32 function_98F180(Word self) { return callVia<s32>(k3_0098F180, game::exe::fn::scene::fn_98F180, self); }
inline s32 std_ios_base_clear(Word self, Word a1, Word a2) { return callVia<s32>(k3_00991000, game::exe::fn::other::std_ios_base_clear_00991000, self, {a1, a2}); }
inline s32 function_991150(Word self) { return callVia<s32>(k3_00991150, game::exe::fn::scene::fn_991150, self); }
inline char function_991610(Word self, Word a1) { return callVia<char>(k3_00991610, game::exe::fn::scene::fn_991610, self, {a1}); }
inline s32 std_basic_filebuf_open(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00992370, game::exe::fn::other::std_basic_filebuf_open_00992370, self, {a1, a2, a3}); }
}
}
