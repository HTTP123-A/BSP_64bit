// xnetwork412010e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork412010e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xlayout412010e {
namespace {
// CE09B5
void XLivePipeGlobals_CleanupWideB() {
    auto* object_1 = g_F8B858.get();
    if (object_1) callVirtual(object_1, 0, {1});
}

// CE09C6
void XLivePipeGlobals_CleanupSeed() {
    auto* object_2 = g_F8B8CC.get();
    if (object_2) callVirtual(object_2, 0, {1});
}

// CE09D7
void XLivePipeGlobals_CleanupFrameValue() {
    auto* object_3 = g_F8BBA0.get();
    if (object_3) callVirtual(object_3, 0, {1});
}

// CE09E8
void XLivePipeGlobals_CleanupKey() {
    auto* object_4 = g_F8BADC.get();
    if (object_4) callVirtual(object_4, 0, {1});
}


x32::Rep rows[] = {
    {EXE_ROW(fn::network::XLivePipeGlobals_CleanupWideB), "auto_network", "XLivePipeGlobals_CleanupWideB", GAME_STDCALL(XLivePipeGlobals_CleanupWideB)},
    {EXE_ROW(fn::network::XLivePipeGlobals_CleanupSeed), "auto_network", "XLivePipeGlobals_CleanupSeed", GAME_STDCALL(XLivePipeGlobals_CleanupSeed)},
    {EXE_ROW(fn::network::XLivePipeGlobals_CleanupFrameValue), "auto_network", "XLivePipeGlobals_CleanupFrameValue", GAME_STDCALL(XLivePipeGlobals_CleanupFrameValue)},
    {EXE_ROW(fn::network::XLivePipeGlobals_CleanupKey), "auto_network", "XLivePipeGlobals_CleanupKey", GAME_STDCALL(XLivePipeGlobals_CleanupKey)},
};
const bool installed = install(rows);
}  // namespace
}
