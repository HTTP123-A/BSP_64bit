// xnetworka3e510e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetworka3e510e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetworka3e510e {
namespace {
// A3E530
s32 XenonSystemManager_GetSlotState8C(XenonSystemManager* self, s32 slot) {
    return at<s32>(self, slot * 4 + 140);
}

// A3E560
bool XLiveSystem_LaunchUpdate(s32 arg1, s32 arg2) {
    if (arg1 == 0) return false;
    struct { Object_2 part; u8 rest[28]; } local_{};
    Object_2& local = local_.part;
    std::memset(&local, 0, 60u);
    local.field_0 = 60;
    local.field_4 = 1024;
    local.field_C = kText_open;
    local.field_10 = arg1;
    local.field_14 = arg2;
    local.field_1C = 5;
    return call<s32>(imported(kImport_ShellExecuteExA), 0, {&local}) != 0;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_XenonSystemManager_GetSlotState8C), "auto_network", "XenonSystemManager_GetSlotState8C", GAME_MEMBER(XenonSystemManager_GetSlotState8C)},
    {EXE_ROW(fn::network::BSP_XLiveSystem_LaunchUpdate), "auto_network", "XLiveSystem_LaunchUpdate", GAME_STDCALL(XLiveSystem_LaunchUpdate)},
};
extern "C" const x32::Fn k3a_00A3E560 = GAME_STDCALL(XLiveSystem_LaunchUpdate); extern "C" void k3_00A3E560(x32::Cpu& c) { k3a_00A3E560(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A3E530 = GAME_MEMBER(XenonSystemManager_GetSlotState8C); extern "C" void k3_00A3E530(x32::Cpu& c) { k3a_00A3E530(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
