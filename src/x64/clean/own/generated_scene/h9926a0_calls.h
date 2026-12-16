#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h9926a0_types.h"

namespace game::h9926a0 {
constexpr u32 kTable_StdBasicStreambuf = 0xD1D434;   // table of functions
constexpr u32 kTable_vtable_D1D20C = 0xD1D20C;   // table of functions
constexpr u32 kTable_vtable_D1D210 = 0xD1D210;   // table of functions
constexpr u32 kTable_vtable_D1D50C = 0xD1D50C;   // table of functions
inline s32& g_F8A2E8 = global<s32>(0xF8A2E8);
namespace exe {
inline s32 function_98E250(Word self) { return callVia<s32>(k3_0098E250, 0x98E250, self); }
inline s32 function_98F180(Word self) { return callVia<s32>(k3_0098F180, 0x98F180, self); }
inline s32 std_ios_base_clear(Word self, Word a1, Word a2) { return callVia<s32>(k3_00991000, 0x991000, self, {a1, a2}); }
inline s32 function_991150(Word self) { return callVia<s32>(k3_00991150, 0x991150, self); }
inline char function_991610(Word self, Word a1) { return callVia<char>(k3_00991610, 0x991610, self, {a1}); }
inline s32 std_basic_filebuf_open(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00992370, 0x992370, self, {a1, a2, a3}); }
}
}
