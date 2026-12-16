// xsharedcd3910e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcd3910e_calls.h"

namespace game::xsharedcd3910e {
namespace {
// CD3910
s32 initialize_native_pending_destroy_owner() {
    g_F899AC = exe::STL_list_BuySentinelNode();
    g_F899B0 = 0;
    return exe::function_BF6FF5(kFunction_destroy_native_pending_destroy_owner);
}

// CD3940
s32 initialize_native_pending_kill_owner() {
    g_F899B8 = exe::STL_list_BuySentinelNode();
    g_F899BC = 0;
    return exe::function_BF6FF5(kFunction_destroy_native_pending_kill_owner);
}

// CD3970
s32 function_CD3970() {
    g_F899C4 = exe::SentinelListBuyHead();
    g_F899C8 = 0;
    return exe::function_BF6FF5(kFunction_CDF4D0);
}

// CD3AD0
s32 function_CD3AD0() {
    return exe::function_BF6FF5(kFunction_CDF5A0);
}

// CD3AE0
s32 function_CD3AE0() {
    return exe::function_BF6FF5(kFunction_CDF5B0);
}

// CD3D10
void function_CD3D10() {
    const float global_E0CF4C = g_E0CF4C;
    g_F89AE4 = g_E0CF40 * g_E0CF50 / global_E0CF4C;
    g_F89AE8 = g_E0CF44 * g_E0CF54 / global_E0CF4C;
    g_F89AEC = g_E0CF48 * g_E0CF58 / global_E0CF4C;
    g_F89AF0 = g_E0CF5C * global_E0CF4C / global_E0CF4C;
}

// CD43B0
s32 function_CD43B0() {
    return exe::function_BF6FF5(kFunction_CDF9F0);
}

// CD44E0
s32 function_CD44E0() {
    return exe::function_BF6FF5(kFunction_CDFA90);
}

// CD44F0
s32 function_CD44F0() {
    g_F8A0B0 = exe::function_4870F0();
    g_F8A0B4 = 0;
    return exe::function_BF6FF5(kFunction_CDFAD0);
}

// CD4A60
s32 function_CD4A60() {
    exe::BotTaskFactory_Register(game::exe::var::data::data_F8A320, kText_CloseToShip);
    g_F8A320 = kTable_BotTaskCloseToShipFactory;
    return exe::function_BF6FF5(kFunction_CDFD30);
}

// CD4B10
s32 function_CD4B10() {
    exe::BotTaskFactory_Register(game::exe::var::data::data_F8A370, kText_DepthCharge);
    g_F8A370 = kTable_BotTask;
    return exe::function_BF6FF5(kFunction_CDFD80);
}

// CD4BC0
s32 function_CD4BC0() {
    exe::BotTaskFactory_Register(game::exe::var::data::data_F8A3E8, kText_Dogfight);
    g_F8A3E8 = kTable_BotTaskDogfightFactory;
    return exe::function_BF6FF5(kFunction_CDFDD0);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::mixed::initialize_native_pending_destroy_owner), "auto_mixed", "initialize_native_pending_destroy_owner", GAME_STDCALL(initialize_native_pending_destroy_owner)},
    {EXE_ROW(fn::mixed::initialize_native_pending_kill_owner), "auto_mixed", "initialize_native_pending_kill_owner", GAME_STDCALL(initialize_native_pending_kill_owner)},
    {EXE_ROW(fn::mixed::function_CD3970), "auto_mixed", "function_CD3970", GAME_STDCALL(function_CD3970)},
    {EXE_ROW(fn::mixed::function_CD3AD0), "auto_mixed", "function_CD3AD0", GAME_STDCALL(function_CD3AD0)},
    {EXE_ROW(fn::mixed::function_CD3AE0), "auto_mixed", "function_CD3AE0", GAME_STDCALL(function_CD3AE0)},
    {EXE_ROW(fn::mixed::function_CD3D10), "auto_mixed", "function_CD3D10", GAME_STDCALL(function_CD3D10)},
    {EXE_ROW(fn::mixed::function_CD43B0), "auto_mixed", "function_CD43B0", GAME_STDCALL(function_CD43B0)},
    {EXE_ROW(fn::mixed::function_CD44E0), "auto_mixed", "function_CD44E0", GAME_STDCALL(function_CD44E0)},
    {EXE_ROW(fn::mixed::function_CD44F0), "auto_mixed", "function_CD44F0", GAME_STDCALL(function_CD44F0)},
    {EXE_ROW(fn::mixed::function_CD4A60), "auto_mixed", "function_CD4A60", GAME_STDCALL(function_CD4A60)},
    {EXE_ROW(fn::mixed::function_CD4B10), "auto_mixed", "function_CD4B10", GAME_STDCALL(function_CD4B10)},
    {EXE_ROW(fn::mixed::function_CD4BC0), "auto_mixed", "function_CD4BC0", GAME_STDCALL(function_CD4BC0)},
};
const bool installed = install(rows);
}  // namespace
}
