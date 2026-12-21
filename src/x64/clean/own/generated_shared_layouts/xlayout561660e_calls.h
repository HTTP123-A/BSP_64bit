// xlayout561660e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xlayout561660e_types.h"

namespace game::xlayout561660e {
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_FE_main_leaderboards_title = game::exe::var::text::FE_main_leaderboards_title;   // "FE.main_leaderboards_title"
constexpr u32 kText_filter_Text = game::exe::var::text::filter_Text;   // "filter_Text"
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
inline s32* const table_E086B4 = &global<s32>(game::exe::var::data::data_E086B4);
inline Ref<MainMenuCommandBar>& g_E1930C = global<Ref<MainMenuCommandBar>>(game::exe::var::helpBar);
inline s32& g_E19430 = global<s32>(game::exe::var::data::filter);
inline s32& g_E19468 = global<s32>(game::exe::var::data::data_E19468);
inline s32& g_E1946C = global<s32>(game::exe::var::data::data_E1946C);
namespace exe {

}
}
