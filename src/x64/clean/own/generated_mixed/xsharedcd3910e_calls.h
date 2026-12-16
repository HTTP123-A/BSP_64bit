// xsharedcd3910e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsharedcd3910e_types.h"

namespace game::xsharedcd3910e {
constexpr u32 kFunction_CDF4D0 = game::exe::fn::shared::fn_CDF4D0;
constexpr u32 kFunction_CDF5A0 = game::exe::fn::shared::fn_CDF5A0;
constexpr u32 kFunction_CDF5B0 = game::exe::fn::shared::fn_CDF5B0;
constexpr u32 kFunction_CDF9F0 = game::exe::fn::shared::fn_CDF9F0;
constexpr u32 kFunction_CDFA90 = game::exe::fn::shared::fn_CDFA90;
constexpr u32 kFunction_CDFAD0 = game::exe::fn::shared::fn_CDFAD0;
constexpr u32 kFunction_CDFD30 = game::exe::fn::shared::fn_CDFD30;
constexpr u32 kFunction_CDFD80 = game::exe::fn::shared::fn_CDFD80;
constexpr u32 kFunction_CDFDD0 = game::exe::fn::shared::fn_CDFDD0;
constexpr u32 kFunction_destroy_native_pending_destroy_owner = game::exe::fn::other::destroy_native_pending_destroy_owner_00cdf4a0;
constexpr u32 kFunction_destroy_native_pending_kill_owner = game::exe::fn::other::destroy_native_pending_kill_owner_00cdf4b0;
constexpr u32 kTable_BotTask = game::exe::var::rdata::rdata_D1F55C;   // table of functions
constexpr u32 kTable_BotTaskCloseToShipFactory = game::exe::var::rdata::rdata_D1F420;   // table of functions
constexpr u32 kTable_BotTaskDogfightFactory = game::exe::var::rdata::rdata_D1F83C;   // table of functions
constexpr u32 kText_CloseToShip = game::exe::var::text::CloseToShip;   // "CloseToShip"
constexpr u32 kText_DepthCharge = game::exe::var::text::DepthCharge;   // "DepthCharge"
constexpr u32 kText_Dogfight = game::exe::var::text::Dogfight;   // "Dogfight"
inline float& g_E0CF40 = global<float>(game::exe::var::data::data_E0CF40);
inline float& g_E0CF44 = global<float>(game::exe::var::data::data_E0CF44);
inline float& g_E0CF48 = global<float>(game::exe::var::data::data_E0CF48);
inline float& g_E0CF4C = global<float>(game::exe::var::data::data_E0CF4C);
inline float& g_E0CF50 = global<float>(game::exe::var::data::data_E0CF50);
inline float& g_E0CF54 = global<float>(game::exe::var::data::data_E0CF54);
inline float& g_E0CF58 = global<float>(game::exe::var::data::data_E0CF58);
inline float& g_E0CF5C = global<float>(game::exe::var::data::data_E0CF5C);
inline s32& g_F899AC = global<s32>(game::exe::var::data::data_F899AC);
inline s32& g_F899B0 = global<s32>(game::exe::var::data::data_F899B0);
inline s32& g_F899B8 = global<s32>(game::exe::var::data::data_F899B8);
inline s32& g_F899BC = global<s32>(game::exe::var::data::data_F899BC);
inline s32& g_F899C4 = global<s32>(game::exe::var::data::queueHead);
inline s32& g_F899C8 = global<s32>(game::exe::var::data::data_F899C8);
inline float& g_F89AE4 = global<float>(game::exe::var::data::data_F89AE4);
inline float& g_F89AE8 = global<float>(game::exe::var::data::data_F89AE8);
inline float& g_F89AEC = global<float>(game::exe::var::data::data_F89AEC);
inline float& g_F89AF0 = global<float>(game::exe::var::data::data_F89AF0);
inline s32& g_F8A0B0 = global<s32>(game::exe::var::data::data_F8A0B0);
inline s32& g_F8A0B4 = global<s32>(game::exe::var::data::data_F8A0B4);
inline s32& g_F8A320 = global<s32>(game::exe::var::data::data_F8A320);
inline s32& g_F8A370 = global<s32>(game::exe::var::data::data_F8A370);
inline s32& g_F8A3E8 = global<s32>(game::exe::var::data::data_F8A3E8);
namespace exe {
inline s32 BotTaskFactory_Register(Word self, Word a1) { return callVia<s32>(k3_0099EBB0, game::exe::fn::ai::BSP_BotTaskFactory_Register, self, {a1}); }
inline s32 function_BF6FF5(Word a1) { return call<s32>(game::exe::fn::scene::atEnd, 0, {a1}); }
inline s32 function_4870F0() { return callVia<s32>(k3_004870F0, game::exe::fn::other::makeRowListHead, 0); }
inline s32 STL_list_BuySentinelNode() { return callVia<s32>(k3_00924A50, game::exe::fn::other::STL_list_BuySentinelNode_00924a50, 0); }
inline s32 SentinelListBuyHead() { return callVia<s32>(k3_00924AC0, game::exe::fn::other::BSP_SentinelListBuyHead, 0); }
}
}
