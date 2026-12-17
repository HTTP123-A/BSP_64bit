// xmission6f8830e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmission6f8830e_types.h"

namespace game::xmission6f8830e {
constexpr u32 kFunction_CommandClass_CompareFourthConstant = game::exe::fn::other::BSP_CommandClass_CompareFourthConstant;
constexpr u32 kTable_CommandClass = game::exe::var::rdata::rdata_CFB378;   // table of functions
constexpr u32 kTable_CommandClass_ = game::exe::var::rdata::rdata_CFB570;   // table of functions
constexpr u32 kText_Leave = game::exe::var::text::Leave;   // "Leave"
constexpr u32 kText_cruise = game::exe::var::text::cruise;   // "cruise"
constexpr u32 kText_disband = game::exe::var::text::disband;   // "disband"
constexpr u32 kText_follow = game::exe::var::text::follow_CFB52C;   // "follow"
constexpr u32 kText_land = game::exe::var::text::land;   // "land"
constexpr u32 kText_moveto = game::exe::var::text::moveto;   // "moveto"
constexpr u32 kText_retreat = game::exe::var::text::retreat;   // "retreat"
constexpr u32 kText_returntobase = game::exe::var::text::returntobase;   // "returntobase"
constexpr u32 kText_stop = game::exe::var::text::stop;   // "stop"
constexpr u32 kText_tutorial = game::exe::var::text::tutorial;   // "tutorial"
inline s32& g_E19A68 = global<s32>(game::exe::var::data::data_E19A68);
inline Ref<Object_4>& g_E19A70 = global<Ref<Object_4>>(game::exe::var::data::data_E19A70);
namespace exe {
inline s32 TMPL_NodeList_Clear(Word self) { return callVia<s32>(k3_005234F0, game::exe::fn::other::TMPL_NodeList_Clear_005234f0, self); }
inline s32 CommandRegistry_CollectMatching(Word self, Word a1) { return callVia<s32>(k3_006F7C20, game::exe::fn::other::BSP_CommandRegistry_CollectMatching, self, {a1}); }
inline s32 CommandList_Append(Word self, Word a1) { return callVia<s32>(k3_006F7D40, game::exe::fn::other::BSP_CommandList_Append, self, {a1}); }
}
}
