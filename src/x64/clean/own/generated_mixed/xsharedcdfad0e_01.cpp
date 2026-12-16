// xsharedcdfad0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcdfad0e_calls.h"

namespace game::xsharedcdfad0e {
namespace {
// CDFAD0
void function_CDFAD0() {
    exe::AwardIndexList_DestroyActualStorage(game::exe::var::data::data_F8A0AC);
}

// CDFD30
void function_CDFD30() {
    exe::BotTaskFactory_Unregister(game::exe::var::data::data_F8A320);
}

// CDFD80
void function_CDFD80() {
    exe::BotTaskFactory_Unregister(game::exe::var::data::data_F8A370);
}

// CDFDD0
void function_CDFDD0() {
    exe::BotTaskFactory_Unregister(game::exe::var::data::data_F8A3E8);
}

// CDFE20
void function_CDFE20() {
    exe::BotTaskFactory_Unregister(game::exe::var::data::data_F8A424);
}

// CDFE70
void function_CDFE70() {
    exe::BotTaskFactory_Unregister(game::exe::var::data::data_F8A438);
}

// CDFEC0
void function_CDFEC0() {
    exe::BotTaskFactory_Unregister(game::exe::var::data::data_F8A474);
}

// CDFF10
void function_CDFF10() {
    exe::BotTaskFactory_Unregister(game::exe::var::data::data_F8A488);
}

// CDFF20
void function_CDFF20() {
    exe::BotTaskFactory_Unregister(game::exe::var::data::data_F8A498);
}

// CDFF30
void function_CDFF30() {
    exe::BotTaskFactory_Unregister(game::exe::var::data::data_F8A4A8);
}

// CDFF40
void function_CDFF40() {
    exe::BotTaskFactory_Unregister(game::exe::var::data::data_F8A4B8);
}

// CDFF50
void function_CDFF50() {
    exe::BotTaskFactory_Unregister(game::exe::var::data::data_F8A4C8);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::shared::fn_CDFAD0), "auto_mixed", "function_CDFAD0", GAME_STDCALL(function_CDFAD0)},
    {EXE_ROW(fn::shared::fn_CDFD30), "auto_mixed", "function_CDFD30", GAME_STDCALL(function_CDFD30)},
    {EXE_ROW(fn::shared::fn_CDFD80), "auto_mixed", "function_CDFD80", GAME_STDCALL(function_CDFD80)},
    {EXE_ROW(fn::shared::fn_CDFDD0), "auto_mixed", "function_CDFDD0", GAME_STDCALL(function_CDFDD0)},
    {EXE_ROW(fn::shared::fn_CDFE20), "auto_mixed", "function_CDFE20", GAME_STDCALL(function_CDFE20)},
    {EXE_ROW(fn::shared::fn_CDFE70), "auto_mixed", "function_CDFE70", GAME_STDCALL(function_CDFE70)},
    {EXE_ROW(fn::shared::fn_CDFEC0), "auto_mixed", "function_CDFEC0", GAME_STDCALL(function_CDFEC0)},
    {EXE_ROW(fn::shared::fn_CDFF10), "auto_mixed", "function_CDFF10", GAME_STDCALL(function_CDFF10)},
    {EXE_ROW(fn::shared::fn_CDFF20), "auto_mixed", "function_CDFF20", GAME_STDCALL(function_CDFF20)},
    {EXE_ROW(fn::shared::fn_CDFF30), "auto_mixed", "function_CDFF30", GAME_STDCALL(function_CDFF30)},
    {EXE_ROW(fn::shared::fn_CDFF40), "auto_mixed", "function_CDFF40", GAME_STDCALL(function_CDFF40)},
    {EXE_ROW(fn::shared::fn_CDFF50), "auto_mixed", "function_CDFF50", GAME_STDCALL(function_CDFF50)},
};
const bool installed = install(rows);
}  // namespace
}
