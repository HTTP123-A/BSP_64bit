// xai9f6170e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9f6170e_types.h"

namespace game::xai9f6170e {
constexpr u32 kTable_AutoTargetBase = game::exe::var::rdata::rdata_D21B40;   // table of functions
constexpr u32 kTable_BotApproach = game::exe::var::rdata::rdata_D21C74;   // table of functions
constexpr u32 kTable_CG = game::exe::var::rdata::rdata_D21B50;   // table of functions
constexpr u32 kTable_WeaponDirectorAutoTarget = game::exe::var::rdata::rdata_D21B48;   // table of functions
constexpr u32 kText_A = game::exe::vtable::NoTable;   // "@$A"
inline float& g_F87574 = global<float>(game::exe::var::nowhere);
inline float& g_F87578 = global<float>(game::exe::var::data::data_F87578);
inline float& g_F8757C = global<float>(game::exe::var::data::data_F8757C);
inline s32& g_F8A30C = global<s32>(game::exe::var::data::data_F8A30C);
inline s32& g_F8A724 = global<s32>(game::exe::var::data::data_F8A724);
namespace exe {
inline s32 function_9F6520(Word self, Word a1) { return callVia<s32>(k3_009F6520, game::exe::fn::other::fn_9F6520, self, {a1}); }
inline bool Unit_IsClass17WithFlag824(Word self) { return callVia<bool>(k3_009F6BE0, game::exe::fn::other::BSP_Unit_IsClass17WithFlag824, self); }
inline s32 function_9F7B00(Word a1, Word a2) { return callVia<s32>(k3_009F7B00, game::exe::fn::other::fn_9F7B00, 0, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 GameSingleton_00f8a71c_GetOrCreate(Word self) { return callVia<s32>(k3_004D6CE0, game::exe::fn::app::BSP_GameSingleton_00f8a71c_GetOrCreate, self); }
inline s32 Unit_ChooseAttackCommand(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_007EEC50, game::exe::fn::planes::chooseAttack, self, {a1, a2, a3}); }
}
}
