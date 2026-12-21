// xlayout562e60e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xlayout562e60e_types.h"

namespace game::xlayout562e60e {
constexpr u32 kTable_BriefingScreen = game::exe::vtable::ListListener;   // table of functions
constexpr u32 kTable_BriefingScreen_ = game::exe::vtable::WidgetListener;   // table of functions
constexpr u32 kTable_LeaderboardsScreen = game::exe::var::rdata::rdata_CEE9CC;   // table of functions
constexpr u32 kTable_LeaderboardsScreen_ = game::exe::var::rdata::rdata_CEE998;   // table of functions
constexpr u32 kText__4V = game::exe::var::rdata::rdata_CEE9B8;   // " 4V"
inline Ref<Object_9>& g_E19468 = global<Ref<Object_9>>(game::exe::var::data::data_E19468);
inline s32& g_E1946C = global<s32>(game::exe::var::data::data_E1946C);
namespace exe {
inline s32 LeaderboardRow_Destroy(Word self) { return callVia<s32>(k3_005617C0, game::exe::fn::other::BSP_LeaderboardRow_Destroy, self); }
}
}
