// xsharedcd3910e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsharedcd3910e_types.h"

namespace game::xsharedcd3910e {
constexpr u32 kFunction_CDF4D0 = 0xCDF4D0;
constexpr u32 kFunction_CDF5A0 = 0xCDF5A0;
constexpr u32 kFunction_CDF5B0 = 0xCDF5B0;
constexpr u32 kFunction_CDF9F0 = 0xCDF9F0;
constexpr u32 kFunction_CDFA90 = 0xCDFA90;
constexpr u32 kFunction_CDFAD0 = 0xCDFAD0;
constexpr u32 kFunction_CDFD30 = 0xCDFD30;
constexpr u32 kFunction_CDFD80 = 0xCDFD80;
constexpr u32 kFunction_CDFDD0 = 0xCDFDD0;
constexpr u32 kFunction_destroy_native_pending_destroy_owner = 0xCDF4A0;
constexpr u32 kFunction_destroy_native_pending_kill_owner = 0xCDF4B0;
constexpr u32 kTable_BotTask = 0xD1F55C;   // table of functions
constexpr u32 kTable_BotTaskCloseToShipFactory = 0xD1F420;   // table of functions
constexpr u32 kTable_BotTaskDogfightFactory = 0xD1F83C;   // table of functions
constexpr u32 kText_CloseToShip = 0xD06EF0;   // "CloseToShip"
constexpr u32 kText_DepthCharge = 0xCFA700;   // "DepthCharge"
constexpr u32 kText_Dogfight = 0xD06CE8;   // "Dogfight"
inline float& g_E0CF40 = global<float>(0xE0CF40);
inline float& g_E0CF44 = global<float>(0xE0CF44);
inline float& g_E0CF48 = global<float>(0xE0CF48);
inline float& g_E0CF4C = global<float>(0xE0CF4C);
inline float& g_E0CF50 = global<float>(0xE0CF50);
inline float& g_E0CF54 = global<float>(0xE0CF54);
inline float& g_E0CF58 = global<float>(0xE0CF58);
inline float& g_E0CF5C = global<float>(0xE0CF5C);
inline s32& g_F899AC = global<s32>(0xF899AC);
inline s32& g_F899B0 = global<s32>(0xF899B0);
inline s32& g_F899B8 = global<s32>(0xF899B8);
inline s32& g_F899BC = global<s32>(0xF899BC);
inline s32& g_F899C4 = global<s32>(0xF899C4);
inline s32& g_F899C8 = global<s32>(0xF899C8);
inline float& g_F89AE4 = global<float>(0xF89AE4);
inline float& g_F89AE8 = global<float>(0xF89AE8);
inline float& g_F89AEC = global<float>(0xF89AEC);
inline float& g_F89AF0 = global<float>(0xF89AF0);
inline s32& g_F8A0B0 = global<s32>(0xF8A0B0);
inline s32& g_F8A0B4 = global<s32>(0xF8A0B4);
inline s32& g_F8A320 = global<s32>(0xF8A320);
inline s32& g_F8A370 = global<s32>(0xF8A370);
inline s32& g_F8A3E8 = global<s32>(0xF8A3E8);
namespace exe {
inline s32 BotTaskFactory_Register(Word self, Word a1) { return callVia<s32>(k3_0099EBB0, 0x99EBB0, self, {a1}); }
inline s32 function_BF6FF5(Word a1) { return call<s32>(0xBF6FF5, 0, {a1}); }
inline s32 function_4870F0() { return call<s32>(0x4870F0, 0); }
inline s32 STL_list_BuySentinelNode() { return call<s32>(0x924A50, 0); }
inline s32 SentinelListBuyHead() { return call<s32>(0x924AC0, 0); }
}
}
