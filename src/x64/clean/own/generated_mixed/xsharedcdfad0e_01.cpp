// xsharedcdfad0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcdfad0e_calls.h"

namespace game::xsharedcdfad0e {
namespace {
// CDFAD0
void function_CDFAD0() {
    exe::AwardIndexList_DestroyActualStorage(0xF8A0ACu);
}

// CDFD30
void function_CDFD30() {
    exe::BotTaskFactory_Unregister(0xF8A320u);
}

// CDFD80
void function_CDFD80() {
    exe::BotTaskFactory_Unregister(0xF8A370u);
}

// CDFDD0
void function_CDFDD0() {
    exe::BotTaskFactory_Unregister(0xF8A3E8u);
}

// CDFE20
void function_CDFE20() {
    exe::BotTaskFactory_Unregister(0xF8A424u);
}

// CDFE70
void function_CDFE70() {
    exe::BotTaskFactory_Unregister(0xF8A438u);
}

// CDFEC0
void function_CDFEC0() {
    exe::BotTaskFactory_Unregister(0xF8A474u);
}

// CDFF10
void function_CDFF10() {
    exe::BotTaskFactory_Unregister(0xF8A488u);
}

// CDFF20
void function_CDFF20() {
    exe::BotTaskFactory_Unregister(0xF8A498u);
}

// CDFF30
void function_CDFF30() {
    exe::BotTaskFactory_Unregister(0xF8A4A8u);
}

// CDFF40
void function_CDFF40() {
    exe::BotTaskFactory_Unregister(0xF8A4B8u);
}

// CDFF50
void function_CDFF50() {
    exe::BotTaskFactory_Unregister(0xF8A4C8u);
}

x32::Rep rows[] = {
    {0xCDFAD0, "auto_mixed", "function_CDFAD0", GAME_STDCALL(function_CDFAD0)},
    {0xCDFD30, "auto_mixed", "function_CDFD30", GAME_STDCALL(function_CDFD30)},
    {0xCDFD80, "auto_mixed", "function_CDFD80", GAME_STDCALL(function_CDFD80)},
    {0xCDFDD0, "auto_mixed", "function_CDFDD0", GAME_STDCALL(function_CDFDD0)},
    {0xCDFE20, "auto_mixed", "function_CDFE20", GAME_STDCALL(function_CDFE20)},
    {0xCDFE70, "auto_mixed", "function_CDFE70", GAME_STDCALL(function_CDFE70)},
    {0xCDFEC0, "auto_mixed", "function_CDFEC0", GAME_STDCALL(function_CDFEC0)},
    {0xCDFF10, "auto_mixed", "function_CDFF10", GAME_STDCALL(function_CDFF10)},
    {0xCDFF20, "auto_mixed", "function_CDFF20", GAME_STDCALL(function_CDFF20)},
    {0xCDFF30, "auto_mixed", "function_CDFF30", GAME_STDCALL(function_CDFF30)},
    {0xCDFF40, "auto_mixed", "function_CDFF40", GAME_STDCALL(function_CDFF40)},
    {0xCDFF50, "auto_mixed", "function_CDFF50", GAME_STDCALL(function_CDFF50)},
};
const bool installed = install(rows);
}  // namespace
}
