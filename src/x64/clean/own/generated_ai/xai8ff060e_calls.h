// xai8ff060e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai8ff060e_types.h"

namespace game::xai8ff060e {
constexpr u32 kTable_GunBot = game::exe::var::rdata::rdata_D182B0;   // table of functions
constexpr u32 kTable_GunBot_ = game::exe::var::rdata::rdata_D18294;   // table of functions
constexpr u32 kTable_GunBot__ = game::exe::var::rdata::rdata_D18338;   // table of functions
constexpr u32 kTable_GunBot___ = game::exe::var::rdata::rdata_D1831C;   // table of functions
constexpr u32 kText_bot = game::exe::var::text::bot;   // "_bot"
constexpr u32 kText_distError = game::exe::var::text::distError;   // "distError"
constexpr u32 kText_horzAngleError = game::exe::var::text::horzAngleError;   // "horzAngleError"
constexpr u32 kText_targetAngle = game::exe::var::text::targetAngle;   // "targetAngle"
constexpr u32 kText_thinkTimeLeft = game::exe::var::text::thinkTimeLeft;   // "thinkTimeLeft"
constexpr u32 kText_vertAngleError = game::exe::var::text::vertAngleError;   // "vertAngleError"
inline s32& g_E19988 = global<s32>(game::exe::var::skills::depthCharge);
inline s32& g_E1998C = global<s32>(game::exe::var::skills::torpedo);
namespace exe {
inline s32 GunBot_SetFireTarget(Word self, Word a1) { return callVia<s32>(k3_006DF170, game::exe::fn::weapons::BSP_GunBot_SetFireTarget, self, {a1}); }
inline s32 GunBot_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0072BBD0, game::exe::fn::weapons::BSP_GunBot_ConstructBase, self, {a1}); }
inline s32 GunBot_ClearFireTarget(Word self) { return callVia<s32>(k3_0072BD50, game::exe::fn::weapons::BSP_GunBot_ClearFireTarget, self); }
inline s32 Gun_SelectFireMode(Word self, Word a1, Word a2) { return callVia<s32>(k3_0072D5B0, game::exe::fn::gun::selectMode, self, {a1, a2}); }
inline s32 GunBot_Attach(Word self, Word a1) { return callVia<s32>(k3_008FBC80, game::exe::fn::weapons::BSP_GunBot_Attach, self, {a1}); }
inline s32 AAFlakBot_RollError(Word self) { return callVia<s32>(k3_008FDBE0, game::exe::fn::crew::newError, self); }
inline s32 GunBot_ReadBaseProperties(Word self, Word a1) { return callVia<s32>(k3_008FE660, game::exe::fn::weapons::BSP_GunBot_ReadBaseProperties, self, {a1}); }
inline s32 GunBot_WriteBaseProperties(Word self, Word a1) { return callVia<s32>(k3_008FE6D0, game::exe::fn::weapons::BSP_GunBot_WriteBaseProperties, self, {a1}); }
inline bool PartySlot_IsAiHeld(Word a1) { return call<bool>(game::exe::fn::entity::isComputerPlayer, 0, {a1}); }
}
}
