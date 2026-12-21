// xlayout4c5f10e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xlayout4c5f10e_types.h"

namespace game::xlayout4c5f10e {
constexpr u32 kTable_SessionMessageRoot = game::exe::vtable::Message;   // table of functions
constexpr u32 kText_After_GGame_deinit = game::exe::var::text::After_GGame_deinit;   // "After GGame::deinit"
constexpr u32 kText_ONLINE_Update_Stats_Write_Status_code_x = game::exe::var::text::ONLINE_Update_Stats_Write_Status_code_x;   // " - - ONLINE - - Update Stats Write Status code %x and %x"
constexpr u32 kText_ONLINE_WriteStats_kaput = game::exe::var::text::ONLINE_WriteStats_kaput;   // " - - ONLINE - - WriteStats kaput"
constexpr u32 kText_ONLINE_WriteStats_userleft_d = game::exe::var::text::ONLINE_WriteStats_userleft_d;   // " - - ONLINE - - WriteStats userleft %d"
constexpr u32 kText_bL = game::exe::var::text::bL;   // "`bL"
inline Ref<Object_17>& g_E18678 = global<Ref<Object_17>>(game::exe::var::data::data_E18678);
inline Ref<Object_18>& g_E1867C = global<Ref<Object_18>>(game::exe::var::data::data_E1867C);
inline Ref<Object_12>& g_E188A8 = global<Ref<Object_12>>(game::exe::var::theGame);
inline Ref<Object_21>& g_E18DB0 = global<Ref<Object_21>>(game::exe::var::data::data_E18DB0);
inline Ref<Object_23>& g_E1930C = global<Ref<Object_23>>(game::exe::var::helpBar);
inline Ref<Object_22>& g_E19698 = global<Ref<Object_22>>(game::exe::var::menu::pleaseWait);
inline Ref<AwardRegistry>& g_E19900 = global<Ref<AwardRegistry>>(game::exe::var::mission::awards);
inline Ref<Object_9>& g_F8A2FC = global<Ref<Object_9>>(game::exe::var::networkSession);
inline Ref<Object_27>& g_F8A304 = global<Ref<Object_27>>(game::exe::var::data::onlineEntry);
namespace exe {
inline s32 function_4C0FD0(Word self) { return callVia<s32>(k3_004C0FD0, game::exe::fn::network::fn_4C0FD0, self); }
inline s32 function_4C1F70(Word self) { return callVia<s32>(k3_004C1F70, game::exe::fn::other::fn_4C1F70, self); }
}
}
