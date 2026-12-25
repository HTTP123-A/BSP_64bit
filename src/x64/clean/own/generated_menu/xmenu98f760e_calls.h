// xmenu98f760e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu98f760e_types.h"

namespace game::xmenu98f760e {
constexpr u32 kTable_CG = game::exe::var::rdata::rdata_D24D94;   // table of functions
constexpr u32 kTable_vtable_D1D46C = game::exe::var::rdata::rdata_D1D46C;   // table of functions
constexpr u32 kText_A = game::exe::vtable::NoTable;   // "@$A"
inline s32* const table_D1E918 = &global<s32>(game::exe::var::rdata::rdata_D1E918);
inline s32& g_F8A2E8 = global<s32>(game::exe::var::data::data_F8A2E8);
inline s32& g_F8AEF8 = global<s32>(game::exe::var::data::data_F8AEF8);
namespace exe {
inline s32 Localization_LanguageRowForLcid(Word self) { return callVia<s32>(k3_0098D400, game::exe::fn::other::BSP_Localization_LanguageRowForLcid, self); }
inline s32 function_98E1B0(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0098E1B0, game::exe::fn::menu::fn_98E1B0, self, {a1, a2, a3}); }
inline s32 function_98E250(Word self) { return callVia<s32>(k3_0098E250, game::exe::fn::scene::fn_98E250, self); }
inline bool std_basic_istream_Ipfx(Word self, Word a1) { return callVia<bool>(k3_00991A90, game::exe::fn::render::std_basic_istream_Ipfx_00991a90, self, {a1}); }
inline s32 HardwareInfo_Collect(Word self) { return callVia<s32>(k3_00992640, game::exe::fn::other::BSP_HardwareInfo_Collect, self); }
inline s32 OnlineSignin_BeginUser(Word self, Word a1) { return callVia<s32>(k3_00A3F100, game::exe::fn::other::BSP_OnlineSignin_BeginUser, self, {a1}); }
inline s32 function_A4C4A0() { return callVia<s32>(k3_00A4C4A0, game::exe::fn::other::fn_A4C4A0, 0); }
inline s32 MediaList_Destroy_Provisional(Word self) { return callVia<s32>(k3_00A4C510, game::exe::fn::other::BSP_MediaList_Destroy_Provisional, self); }
inline s32 function_BF5695(Word ebp_) { return callWith<s32>(game::exe::fn::crt::stringTooLong, {{&Cpu::ebp, ebp_}}, {}); }
inline s32 function_BF5F2E(Word self) { return call<s32>(game::exe::fn::other::fn_BF5F2E, self); }
inline s32 AllocatorExceptionBase_Cleanup(Word self) { return callVia<s32>(k3_00BF6454, game::exe::fn::other::BSP_AllocatorExceptionBase_Cleanup, self); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 function_BFCE67(Word a1, Word a2, Word a3, Word a4) { return call<s32>(game::exe::fn::other::fn_BFCE67, 0, {a1, a2, a3, a4}); }
inline s32 LegacySboString_GrowAllocation(Word self, Word a1, Word a2) { return callVia<s32>(k3_004089E0, game::exe::fn::other::BSP_LegacySboString_GrowAllocation, self, {a1, a2}); }
inline Object_5* LegacySboString_AllocateBytes(Word a1) { return callVia<Object_5*>(k3_00408B60, game::exe::fn::other::BSP_LegacySboString_AllocateBytes, 0, {a1}); }
inline s32 function_54AD60() { return callVia<s32>(k3_0054AD60, game::exe::fn::menu::fn_54AD60, 0); }
}
}
