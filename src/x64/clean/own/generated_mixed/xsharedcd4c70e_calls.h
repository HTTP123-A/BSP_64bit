// xsharedcd4c70e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsharedcd4c70e_types.h"

namespace game::xsharedcd4c70e {
constexpr u32 kFunction_CDFE20 = game::exe::fn::shared::fn_CDFE20;
constexpr u32 kFunction_CDFE70 = game::exe::fn::shared::fn_CDFE70;
constexpr u32 kFunction_CDFEC0 = game::exe::fn::shared::fn_CDFEC0;
constexpr u32 kFunction_CDFF10 = game::exe::fn::shared::fn_CDFF10;
constexpr u32 kFunction_CDFF20 = game::exe::fn::shared::fn_CDFF20;
constexpr u32 kFunction_CDFF30 = game::exe::fn::shared::fn_CDFF30;
constexpr u32 kFunction_CDFF40 = game::exe::fn::shared::fn_CDFF40;
constexpr u32 kFunction_CDFF50 = game::exe::fn::shared::fn_CDFF50;
constexpr u32 kFunction_CDFF60 = game::exe::fn::shared::fn_CDFF60;
constexpr u32 kFunction_CDFF70 = game::exe::fn::shared::fn_CDFF70;
constexpr u32 kFunction_CDFF80 = game::exe::fn::shared::fn_CDFF80;
constexpr u32 kFunction_CDFFD0 = game::exe::fn::shared::fn_CDFFD0;
constexpr u32 kTable_BotTask = game::exe::var::rdata::rdata_D1FAD4;   // table of functions
constexpr u32 kTable_BotTaskBarrelRollFactory = game::exe::var::rdata::rdata_D2027C;   // table of functions
constexpr u32 kTable_BotTaskFlikFlakFactory = game::exe::var::rdata::rdata_D202D8;   // table of functions
constexpr u32 kTable_BotTaskGainAltitudeFactory = game::exe::var::rdata::rdata_D202EC;   // table of functions
constexpr u32 kTable_BotTaskImmelmannFactory = game::exe::var::rdata::rdata_D20304;   // table of functions
constexpr u32 kTable_BotTaskLandFactory = game::exe::var::rdata::rdata_D1FDA8;   // table of functions
constexpr u32 kTable_BotTaskLeaveAloneFactory = game::exe::var::rdata::rdata_D202A8;   // table of functions
constexpr u32 kTable_BotTaskLevelBombFactory = game::exe::var::rdata::rdata_D200A0;   // table of functions
constexpr u32 kTable_BotTaskMoveOnPath = game::exe::var::rdata::rdata_D2086C;   // table of functions
constexpr u32 kTable_BotTaskSplitSFactory = game::exe::var::rdata::rdata_D20294;   // table of functions
constexpr u32 kTable_BotTaskStopFactory = game::exe::var::rdata::rdata_D2031C;   // table of functions
constexpr u32 kTable_BotTaskTightTurnFactory = game::exe::var::rdata::rdata_D202C0;   // table of functions
constexpr u32 kText_BarrelRollCmd = game::exe::var::text::BarrelRollCmd;   // "BarrelRollCmd"
constexpr u32 kText_DropKamikaze = game::exe::var::text::DropKamikaze;   // "DropKamikaze"
constexpr u32 kText_FlikFlakCmd = game::exe::var::text::FlikFlakCmd;   // "FlikFlakCmd"
constexpr u32 kText_GainAltitudeCmd = game::exe::var::text::GainAltitudeCmd;   // "GainAltitudeCmd"
constexpr u32 kText_ImmelmannCmd = game::exe::var::text::ImmelmannCmd;   // "ImmelmannCmd"
constexpr u32 kText_Land = game::exe::var::text::Land;   // "Land"
constexpr u32 kText_LeaveAloneCmd = game::exe::var::text::LeaveAloneCmd;   // "LeaveAloneCmd"
constexpr u32 kText_LevelBomb = game::exe::var::text::LevelBomb;   // "LevelBomb"
constexpr u32 kText_MoveOnPathCmd = game::exe::var::text::MoveOnPathCmd;   // "MoveOnPathCmd"
constexpr u32 kText_SplitSCmd = game::exe::var::text::SplitSCmd;   // "SplitSCmd"
constexpr u32 kText_StopCmd = game::exe::var::text::StopCmd;   // "StopCmd"
constexpr u32 kText_TightTurnCmd = game::exe::var::text::TightTurnCmd;   // "TightTurnCmd"
inline s32& g_F8A424 = global<s32>(game::exe::var::data::data_F8A424);
inline s32& g_F8A438 = global<s32>(game::exe::var::data::data_F8A438);
inline s32& g_F8A474 = global<s32>(game::exe::var::data::data_F8A474);
inline s32& g_F8A488 = global<s32>(game::exe::var::data::data_F8A488);
inline s32& g_F8A498 = global<s32>(game::exe::var::data::data_F8A498);
inline s32& g_F8A4A8 = global<s32>(game::exe::var::data::data_F8A4A8);
inline s32& g_F8A4B8 = global<s32>(game::exe::var::data::data_F8A4B8);
inline s32& g_F8A4C8 = global<s32>(game::exe::var::data::data_F8A4C8);
inline s32& g_F8A4D8 = global<s32>(game::exe::var::data::data_F8A4D8);
inline s32& g_F8A4E8 = global<s32>(game::exe::var::data::data_F8A4E8);
inline s32& g_F8A4F8 = global<s32>(game::exe::var::data::data_F8A4F8);
inline s32& g_F8A534 = global<s32>(game::exe::var::data::data_F8A534);
namespace exe {
inline s32 BotTaskFactory_Register(Word self, Word a1) { return callVia<s32>(k3_0099EBB0, game::exe::fn::ai::BSP_BotTaskFactory_Register, self, {a1}); }
inline s32 function_BF6FF5(Word a1) { return call<s32>(game::exe::fn::scene::atEnd, 0, {a1}); }
}
}
