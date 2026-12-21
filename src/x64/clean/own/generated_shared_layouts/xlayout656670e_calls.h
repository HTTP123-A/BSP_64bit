// xlayout656670e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xlayout656670e_types.h"

namespace game::xlayout656670e {
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
constexpr u32 kTable_MultiMenu = game::exe::var::rdata::rdata_CF7820;   // table of functions
constexpr u32 kTable_SessionMessageA9 = game::exe::var::rdata::rdata_CF6500;   // table of functions
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_GVMultiMenu_PushRequestInterface_req_s_s = game::exe::var::text::GVMultiMenu_PushRequestInterface_req_s_s;   // "GVMultiMenu::PushRequestInterface() req:%s set:%s"
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
inline u8& g_E08700 = global<u8>(game::exe::var::data::data_E08700);
inline s32* const table_E08CD8 = &global<s32>(game::exe::var::data::data_E08CD8);
inline s32& g_E188A8 = global<s32>(game::exe::var::theGame);
inline Ref<Object_15>& g_E198C4 = global<Ref<Object_15>>(game::exe::var::view);
inline Ref<Object_8>& g_F8894C = global<Ref<Object_8>>(game::exe::var::data::data_F8894C);
inline Ref<Object_16>& g_F8A2FC = global<Ref<Object_16>>(game::exe::var::networkSession);
namespace exe {

}
}
