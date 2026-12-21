// xlayout4ce860e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xlayout4ce860e_types.h"

namespace game::xlayout4ce860e {
constexpr u32 kFunction_PromptResult_LeaveSession = game::exe::fn::network::BSP_PromptResult_LeaveSession_004d7b10;
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_FE_multi_cablelost_live = game::exe::var::text::FE_multi_cablelost_live;   // "FE.multi_cablelost_live"
constexpr u32 kText_FE_multi_conlost = game::exe::var::text::FE_multi_conlost;   // "FE.multi_conlost"
constexpr u32 kText_ingame_multi_kicked = game::exe::var::text::ingame_multi_kicked;   // "ingame.multi_kicked"
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(game::exe::var::theGame);
inline Ref<Object_26>& g_E19698 = global<Ref<Object_26>>(game::exe::var::menu::pleaseWait);
inline Ref<MultiMenu>& g_E198B4 = global<Ref<MultiMenu>>(game::exe::var::menus::network);
inline s32& g_E198C4 = global<s32>(game::exe::var::view);
inline s32& g_F1B038 = global<s32>(game::exe::var::data::data_F1B038);
inline Ref<Object_28>& g_F8A2FC = global<Ref<Object_28>>(game::exe::var::networkSession);
namespace exe {

}
}
