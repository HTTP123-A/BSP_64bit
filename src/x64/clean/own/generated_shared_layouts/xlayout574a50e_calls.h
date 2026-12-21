// xlayout574a50e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xlayout574a50e_types.h"

namespace game::xlayout574a50e {
constexpr u32 kTable_MultiLobbyOptionRegistry = game::exe::var::rdata::rdata_CEF164;   // table of functions
constexpr u32 kText_Connection_Group = game::exe::var::text::Connection_Group;   // "Connection_Group"
constexpr u32 kText_FE_unknown_mapname = game::exe::var::text::FE_unknown_mapname;   // "FE.unknown_mapname"
constexpr u32 kText_mode_Text = game::exe::var::text::mode_Text;   // "mode_Text"
constexpr u32 kText_players_Text = game::exe::var::text::players_Text;   // "players_Text"
constexpr u32 kText_server_Text = game::exe::var::text::server_Text;   // "server_Text"
constexpr u32 kText_x = game::exe::var::rdata::rdata_CEF1AC;   // " %"
inline s32& g_E086C0 = global<s32>(game::exe::var::data::data_E086C0);
inline Ref<Object_33>& g_E188A8 = global<Ref<Object_33>>(game::exe::var::theGame);
inline float& g_E19484 = global<float>(game::exe::var::data::data_E19484);
inline float& g_E19488 = global<float>(game::exe::var::data::data_E19488);
inline float& g_E1948C = global<float>(game::exe::var::data::data_E1948C);
inline float& g_E19490 = global<float>(game::exe::var::data::data_E19490);
inline u8& g_E19494 = global<u8>(game::exe::var::data::data_E19494);
inline float& g_E19498 = global<float>(game::exe::var::data::data_E19498);
inline float& g_E1949C = global<float>(game::exe::var::data::data_E1949C);
inline float& g_E194A0 = global<float>(game::exe::var::data::data_E194A0);
inline float& g_E194A4 = global<float>(game::exe::var::data::data_E194A4);
inline u8& g_E194A8 = global<u8>(game::exe::var::data::data_E194A8);
inline Ref<Object_45>& g_E198AC = global<Ref<Object_45>>(game::exe::var::menus::main);
inline Ref<Object_53>& g_F8A2FC = global<Ref<Object_53>>(game::exe::var::networkSession);
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 function_572270(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00572270, game::exe::fn::other::fn_572270, self, {a1, a2, a3, a4, a5}); }
inline s32 function_573340(Word self, Word a1) { return callVia<s32>(k3_00573340, game::exe::fn::other::fn_573340, self, {a1}); }
}
}
