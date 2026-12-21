// xnetwork468cd0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork468cd0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xlayout468cd0 {
namespace {
// 752020
bool Metrics_StartLibrary() {
    if (!(g_F1AF20 & 1)) {
        global<u32>(game::exe::var::data::data_F1AF20) |= 1;
        exe::function_A54010(game::exe::var::data::data_E1AEE0, game::exe::var::data::data_E1AF20, 0x100000);
        g_E1AEE0 = kTable_MetricsStaticPool;
        exe::function_BF6FF5(kFunction_CDD6E0);
    }
    exe::function_A51EE0(game::exe::var::data::data_E1AEE0);
    exe::function_A51D40();
    return true;
}

// A4D494
s32 function_A4D494(s32 value) {
    return call<s32>(imported(kImport_xlive_38), 0, {value});
}

// A4D5C6
void XNetSetSystemLinkPort(s32 arg1) {
    call(imported(kImport_xlive_84), 0, {arg1});
}

// A4D5CC
void XWSACleanup() {
    call(imported(kImport_xlive_2), 0);
}

// A4D5D2
void XWSAStartup(s32 arg1, s32 arg2) {
    call(imported(kImport_xlive_1), 0, {arg1, arg2});
}

// A4D5D8
s32 XOnlineStartup() {
    return call<s32>(imported(kImport_xlive_5310), 0);
}

// A4D5DE
void XLiveInitializeEx(s32 arg1, s32 arg2) {
    call(imported(kImport_xlive_5297), 0, {arg1, arg2});
}

// AA0F30
void function_AA0F30() {

}


x32::Rep rows[] = {
    {EXE_ROW(fn::network::Metrics_StartLibrary), "lanec_network", "Metrics_StartLibrary", GAME_STDCALL(Metrics_StartLibrary)},
    {EXE_ROW(fn::network::fn_A4D494), "lanec_network", "function_A4D494", GAME_STDCALL(function_A4D494)},
    {EXE_ROW(fn::network::XNetSetSystemLinkPort), "lanec_network", "XNetSetSystemLinkPort", GAME_STDCALL(XNetSetSystemLinkPort)},
    {EXE_ROW(fn::network::XWSACleanup), "lanec_network", "XWSACleanup", GAME_STDCALL(XWSACleanup)},
    {EXE_ROW(fn::network::XWSAStartup), "lanec_network", "XWSAStartup", GAME_STDCALL(XWSAStartup)},
    {EXE_ROW(fn::network::XOnlineStartup), "lanec_network", "XOnlineStartup", GAME_STDCALL(XOnlineStartup)},
    {EXE_ROW(fn::network::XLiveInitializeEx), "lanec_network", "XLiveInitializeEx", GAME_STDCALL(XLiveInitializeEx)},
    {EXE_ROW(fn::network::fn_AA0F30), "lanec_network", "function_AA0F30", GAME_STDCALL(function_AA0F30)},
};
extern "C" const x32::Fn k3a_00AA0F30 = GAME_STDCALL(function_AA0F30); extern "C" void k3_00AA0F30(x32::Cpu& c) { k3a_00AA0F30(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
