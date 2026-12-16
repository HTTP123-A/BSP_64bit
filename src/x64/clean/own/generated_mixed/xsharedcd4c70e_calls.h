// xsharedcd4c70e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsharedcd4c70e_types.h"

namespace game::xsharedcd4c70e {
constexpr u32 kFunction_CDFE20 = 0xCDFE20;
constexpr u32 kFunction_CDFE70 = 0xCDFE70;
constexpr u32 kFunction_CDFEC0 = 0xCDFEC0;
constexpr u32 kFunction_CDFF10 = 0xCDFF10;
constexpr u32 kFunction_CDFF20 = 0xCDFF20;
constexpr u32 kFunction_CDFF30 = 0xCDFF30;
constexpr u32 kFunction_CDFF40 = 0xCDFF40;
constexpr u32 kFunction_CDFF50 = 0xCDFF50;
constexpr u32 kFunction_CDFF60 = 0xCDFF60;
constexpr u32 kFunction_CDFF70 = 0xCDFF70;
constexpr u32 kFunction_CDFF80 = 0xCDFF80;
constexpr u32 kFunction_CDFFD0 = 0xCDFFD0;
constexpr u32 kTable_BotTask = 0xD1FAD4;   // table of functions
constexpr u32 kTable_BotTaskBarrelRollFactory = 0xD2027C;   // table of functions
constexpr u32 kTable_BotTaskFlikFlakFactory = 0xD202D8;   // table of functions
constexpr u32 kTable_BotTaskGainAltitudeFactory = 0xD202EC;   // table of functions
constexpr u32 kTable_BotTaskImmelmannFactory = 0xD20304;   // table of functions
constexpr u32 kTable_BotTaskLandFactory = 0xD1FDA8;   // table of functions
constexpr u32 kTable_BotTaskLeaveAloneFactory = 0xD202A8;   // table of functions
constexpr u32 kTable_BotTaskLevelBombFactory = 0xD200A0;   // table of functions
constexpr u32 kTable_BotTaskMoveOnPath = 0xD2086C;   // table of functions
constexpr u32 kTable_BotTaskSplitSFactory = 0xD20294;   // table of functions
constexpr u32 kTable_BotTaskStopFactory = 0xD2031C;   // table of functions
constexpr u32 kTable_BotTaskTightTurnFactory = 0xD202C0;   // table of functions
constexpr u32 kText_BarrelRollCmd = 0xD20284;   // "BarrelRollCmd"
constexpr u32 kText_DropKamikaze = 0xD1FADC;   // "DropKamikaze"
constexpr u32 kText_FlikFlakCmd = 0xD202E0;   // "FlikFlakCmd"
constexpr u32 kText_GainAltitudeCmd = 0xD202F4;   // "GainAltitudeCmd"
constexpr u32 kText_ImmelmannCmd = 0xD2030C;   // "ImmelmannCmd"
constexpr u32 kText_Land = 0xD1FDB0;   // "Land"
constexpr u32 kText_LeaveAloneCmd = 0xD202B0;   // "LeaveAloneCmd"
constexpr u32 kText_LevelBomb = 0xD06EB0;   // "LevelBomb"
constexpr u32 kText_MoveOnPathCmd = 0xD20874;   // "MoveOnPathCmd"
constexpr u32 kText_SplitSCmd = 0xD2029C;   // "SplitSCmd"
constexpr u32 kText_StopCmd = 0xD20324;   // "StopCmd"
constexpr u32 kText_TightTurnCmd = 0xD202C8;   // "TightTurnCmd"
inline s32& g_F8A424 = global<s32>(0xF8A424);
inline s32& g_F8A438 = global<s32>(0xF8A438);
inline s32& g_F8A474 = global<s32>(0xF8A474);
inline s32& g_F8A488 = global<s32>(0xF8A488);
inline s32& g_F8A498 = global<s32>(0xF8A498);
inline s32& g_F8A4A8 = global<s32>(0xF8A4A8);
inline s32& g_F8A4B8 = global<s32>(0xF8A4B8);
inline s32& g_F8A4C8 = global<s32>(0xF8A4C8);
inline s32& g_F8A4D8 = global<s32>(0xF8A4D8);
inline s32& g_F8A4E8 = global<s32>(0xF8A4E8);
inline s32& g_F8A4F8 = global<s32>(0xF8A4F8);
inline s32& g_F8A534 = global<s32>(0xF8A534);
namespace exe {
inline s32 BotTaskFactory_Register(Word self, Word a1) { return callVia<s32>(k3_0099EBB0, 0x99EBB0, self, {a1}); }
inline s32 function_BF6FF5(Word a1) { return call<s32>(0xBF6FF5, 0, {a1}); }
}
}
