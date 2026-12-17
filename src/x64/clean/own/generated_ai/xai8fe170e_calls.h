// xai8fe170e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai8fe170e_types.h"

namespace game::xai8fe170e {
constexpr u32 kTable_GunBot = game::exe::var::rdata::rdata_D180A0;   // table of functions
constexpr u32 kTable_GunBot_ = game::exe::var::rdata::rdata_D18088;   // table of functions
constexpr u32 kTable_GunBot__ = game::exe::var::rdata::rdata_D18140;   // table of functions
constexpr u32 kTable_GunBot___ = game::exe::var::rdata::rdata_D18124;   // table of functions
constexpr u32 kText_actAngleErr = game::exe::var::text::actAngleErr;   // "actAngleErr"
constexpr u32 kText_angleErrTick = game::exe::var::text::angleErrTick;   // "angleErrTick"
constexpr u32 kText_bot = game::exe::var::text::bot;   // "_bot"
constexpr u32 kText_calcTick = game::exe::var::text::calcTick;   // "calcTick"
constexpr u32 kText_dAngleErr = game::exe::var::text::dAngleErr;   // "dAngleErr"
constexpr u32 kText_eId = game::exe::var::text::eId;   // "eId"
constexpr u32 kText_level = game::exe::var::text::level;   // "level"
constexpr u32 kText_pos = game::exe::var::text::pos;   // "pos"
constexpr u32 kText_process = game::exe::var::text::process;   // "_process"
constexpr u32 kText_range = game::exe::var::text::range;   // "range"
constexpr u32 kText_trgType = game::exe::var::text::trgType;   // "trgType"
inline s32& g_E19998 = global<s32>(game::exe::var::skills::bullet);
inline s32& g_E199A0 = global<s32>(game::exe::var::skills::spot);
namespace exe {
inline s32 GunBot_SetFireTarget(Word self, Word a1) { return callVia<s32>(k3_006DF170, game::exe::fn::weapons::BSP_GunBot_SetFireTarget, self, {a1}); }
inline s32 GunBot_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0072BBD0, game::exe::fn::weapons::BSP_GunBot_ConstructBase, self, {a1}); }
inline s32 GunBot_ClearFireTarget(Word self) { return callVia<s32>(k3_0072BD50, game::exe::fn::weapons::BSP_GunBot_ClearFireTarget, self); }
inline s32 function_8746F0(Word a1) { return callVia<s32>(k3_008746F0, game::exe::fn::AI::fn_8746F0, 0, {a1}); }
inline s32 function_874700(Word a1) { return callVia<s32>(k3_00874700, game::exe::fn::AI::fn_874700, 0, {a1}); }
inline s32 GunBot_Attach(Word self, Word a1) { return callVia<s32>(k3_008FBC80, game::exe::fn::weapons::BSP_GunBot_Attach, self, {a1}); }
inline s32 AAFlakBot_RollError(Word self) { return callVia<s32>(k3_008FDBE0, game::exe::fn::crew::newError, self); }
inline s32 GunBot_ReadTargetTypeProperties(Word self, Word a1) { return callVia<s32>(k3_008FE170, game::exe::fn::weapons::BSP_GunBot_ReadTargetTypeProperties, self, {a1}); }
inline s32 GunBot_WriteTargetTypeProperties(Word self, Word a1) { return callVia<s32>(k3_008FE2A0, game::exe::fn::weapons::BSP_GunBot_WriteTargetTypeProperties, self, {a1}); }
inline s32 GunBot_ReadBaseProperties(Word self, Word a1) { return callVia<s32>(k3_008FE660, game::exe::fn::weapons::BSP_GunBot_ReadBaseProperties, self, {a1}); }
inline s32 GunBot_WriteBaseProperties(Word self, Word a1) { return callVia<s32>(k3_008FE6D0, game::exe::fn::weapons::BSP_GunBot_WriteBaseProperties, self, {a1}); }
inline bool PartySlot_IsAiHeld(Word a1) { return call<bool>(game::exe::fn::entity::isComputerPlayer, 0, {a1}); }
}
}
