// xsharedcd4c70e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcd4c70e_calls.h"

namespace game::xsharedcd4c70e {
namespace {
// CD4C70
s32 function_CD4C70() {
    exe::BotTaskFactory_Register(game::exe::var::data::data_F8A424, kText_DropKamikaze);
    g_F8A424 = kTable_BotTask;
    return exe::function_BF6FF5(kFunction_CDFE20);
}

// CD4D20
s32 function_CD4D20() {
    exe::BotTaskFactory_Register(game::exe::var::data::data_F8A438, kText_Land);
    g_F8A438 = kTable_BotTaskLandFactory;
    return exe::function_BF6FF5(kFunction_CDFE70);
}

// CD4DD0
s32 function_CD4DD0() {
    exe::BotTaskFactory_Register(game::exe::var::data::data_F8A474, kText_LevelBomb);
    g_F8A474 = kTable_BotTaskLevelBombFactory;
    return exe::function_BF6FF5(kFunction_CDFEC0);
}

// CD4E80
s32 function_CD4E80() {
    exe::BotTaskFactory_Register(game::exe::var::data::data_F8A488, kText_BarrelRollCmd);
    g_F8A488 = kTable_BotTaskBarrelRollFactory;
    return exe::function_BF6FF5(kFunction_CDFF10);
}

// CD4EB0
s32 function_CD4EB0() {
    exe::BotTaskFactory_Register(game::exe::var::data::data_F8A498, kText_SplitSCmd);
    g_F8A498 = kTable_BotTaskSplitSFactory;
    return exe::function_BF6FF5(kFunction_CDFF20);
}

// CD4EE0
s32 function_CD4EE0() {
    exe::BotTaskFactory_Register(game::exe::var::data::data_F8A4A8, kText_LeaveAloneCmd);
    g_F8A4A8 = kTable_BotTaskLeaveAloneFactory;
    return exe::function_BF6FF5(kFunction_CDFF30);
}

// CD4F10
s32 function_CD4F10() {
    exe::BotTaskFactory_Register(game::exe::var::data::data_F8A4B8, kText_TightTurnCmd);
    g_F8A4B8 = kTable_BotTaskTightTurnFactory;
    return exe::function_BF6FF5(kFunction_CDFF40);
}

// CD4F40
s32 function_CD4F40() {
    exe::BotTaskFactory_Register(game::exe::var::data::data_F8A4C8, kText_FlikFlakCmd);
    g_F8A4C8 = kTable_BotTaskFlikFlakFactory;
    return exe::function_BF6FF5(kFunction_CDFF50);
}

// CD4F70
s32 function_CD4F70() {
    exe::BotTaskFactory_Register(game::exe::var::data::data_F8A4D8, kText_GainAltitudeCmd);
    g_F8A4D8 = kTable_BotTaskGainAltitudeFactory;
    return exe::function_BF6FF5(kFunction_CDFF60);
}

// CD4FA0
s32 function_CD4FA0() {
    exe::BotTaskFactory_Register(game::exe::var::data::data_F8A4E8, kText_ImmelmannCmd);
    g_F8A4E8 = kTable_BotTaskImmelmannFactory;
    return exe::function_BF6FF5(kFunction_CDFF70);
}

// CD4FD0
s32 function_CD4FD0() {
    exe::BotTaskFactory_Register(game::exe::var::data::data_F8A4F8, kText_StopCmd);
    g_F8A4F8 = kTable_BotTaskStopFactory;
    return exe::function_BF6FF5(kFunction_CDFF80);
}

// CD5080
s32 function_CD5080() {
    exe::BotTaskFactory_Register(game::exe::var::data::data_F8A534, kText_MoveOnPathCmd);
    g_F8A534 = kTable_BotTaskMoveOnPath;
    return exe::function_BF6FF5(kFunction_CDFFD0);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::mixed::function_CD4C70), "auto_mixed", "function_CD4C70", GAME_STDCALL(function_CD4C70)},
    {EXE_ROW(fn::mixed::function_CD4D20), "auto_mixed", "function_CD4D20", GAME_STDCALL(function_CD4D20)},
    {EXE_ROW(fn::mixed::function_CD4DD0), "auto_mixed", "function_CD4DD0", GAME_STDCALL(function_CD4DD0)},
    {EXE_ROW(fn::mixed::function_CD4E80), "auto_mixed", "function_CD4E80", GAME_STDCALL(function_CD4E80)},
    {EXE_ROW(fn::mixed::function_CD4EB0), "auto_mixed", "function_CD4EB0", GAME_STDCALL(function_CD4EB0)},
    {EXE_ROW(fn::mixed::function_CD4EE0), "auto_mixed", "function_CD4EE0", GAME_STDCALL(function_CD4EE0)},
    {EXE_ROW(fn::mixed::function_CD4F10), "auto_mixed", "function_CD4F10", GAME_STDCALL(function_CD4F10)},
    {EXE_ROW(fn::mixed::function_CD4F40), "auto_mixed", "function_CD4F40", GAME_STDCALL(function_CD4F40)},
    {EXE_ROW(fn::mixed::function_CD4F70), "auto_mixed", "function_CD4F70", GAME_STDCALL(function_CD4F70)},
    {EXE_ROW(fn::mixed::function_CD4FA0), "auto_mixed", "function_CD4FA0", GAME_STDCALL(function_CD4FA0)},
    {EXE_ROW(fn::mixed::function_CD4FD0), "auto_mixed", "function_CD4FD0", GAME_STDCALL(function_CD4FD0)},
    {EXE_ROW(fn::mixed::function_CD5080), "auto_mixed", "function_CD5080", GAME_STDCALL(function_CD5080)},
};
const bool installed = install(rows);
}  // namespace
}
