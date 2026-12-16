// xnetworka47a20_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetworka47a20_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetworka47a20 {
namespace {
// A47A20
bool XLiveSystem_ReturnTrue_Slot13C(u32) {
    return true;
}

// A47A30
void XLiveSystem_Nop_Slot148(u32, u32) {

}

// A47A50
bool XLiveSystem_ReturnTrue_Slot14C(u32) {
    return true;
}

// A47A80
bool XLiveSystem_HasPlayers_Copy(XLiveSystem* self) {
    auto* result = callVirtual<Object_2*>(self, 32 /* GetPlayerList */);
    return result->field_8 != 0;
}

// A48EA0
s32 XLiveSystem_ReturnFalse_Slot1B0() {
    return 0;
}

// A48ED0
XLiveSystem* function_A48ED0(XLiveSystem* self, u32 arg1) {
    self->table = kTable_XLiveTaskStubPair;
    exe::function_A48F00();
    if (arg1 & 1) exe::free(self);
    return self;
}

// A4B470
void PooledString_ReleaseStorage(PooledString* self) {
    as<String>(self)->destroy();
}

// A4C290
void function_A4C290(s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    call(imported(kImport_getCPUUsage_System_FMOD_QAG_AW4FMOD_RESULT_PAM000_Z), 0, {arg1, arg2, arg3, arg4, arg5});
}

// A4C29C
s32 function_A4C29C(s32 arg1, s32 arg2, s32 arg3) {
    return call<s32>(imported(kImport_DSOUND_1), 0, {arg1, arg2, arg3});
}

// A4C2A2
s32 function_A4C2A2(s32 arg1, s32 arg2) {
    return call<s32>(imported(kImport_DSOUND_2), 0, {arg1, arg2});
}

// A4C2C0
void function_A4C2C0() {

}

// A4C700
u8 MovieDecoder_Completed(MovieDecoder* self) {
    return self->finished;
}

// A4C710
u8 MovieDecoder_MarkCompleted(MovieDecoder* self, s32 arg1) {
    const s32 value = u8(arg1);
    self->finished = u8(value);
    return u8(value);
}

// A4C730
void MovieDecoder_Nop_Ret4(u32) {

}

// A4C740
void MovieDecoder_Nop() {

}

// A4C8F0
void MovieFileBase_Nop_Ret4(u32) {

}

// A4C900
s32 MovieFileBase_ReturnZero() {
    return 0;
}

// A4C910
s32 MovieFileBase_ReturnZero_Ret4(u32) {
    return 0;
}

// A4D3FE
s32 function_A4D3FE(s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    return call<s32>(imported(kImport_xlive_5312), 0, {arg1, arg2, arg3, arg4, arg5});
}

// A4D404
s32 function_A4D404(s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8) {
    return call<s32>(imported(kImport_xlive_5281), 0, {arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8});
}

// A4D40A
void function_A4D40A(s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8) {
    call(imported(kImport_xlive_5286), 0, {arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8});
}

// A4D410
void function_A4D410(s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7) {
    call(imported(kImport_xlive_5284), 0, {arg1, arg2, arg3, arg4, arg5, arg6, arg7});
}

// A4D428
s32 function_A4D428(s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    return call<s32>(imported(kImport_xlive_5317), 0, {arg1, arg2, arg3, arg4, arg5, arg6});
}

// A4D43A
s32 function_A4D43A(s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8) {
    return call<s32>(imported(kImport_xlive_5216), 0, {arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8});
}

// A4D440
s32 function_A4D440(s32 arg1, s32 arg2, s32 arg3) {
    return call<s32>(imported(kImport_xlive_5252), 0, {arg1, arg2, arg3});
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::XLiveSystem_ReturnTrue_Slot13C), "lanec_network", "XLiveSystem_ReturnTrue_Slot13C", GAME_STDCALL(XLiveSystem_ReturnTrue_Slot13C)},
    {EXE_ROW(fn::network::XLiveSystem_Nop_Slot148), "lanec_network", "XLiveSystem_Nop_Slot148", GAME_STDCALL(XLiveSystem_Nop_Slot148)},
    {EXE_ROW(fn::network::XLiveSystem_ReturnTrue_Slot14C), "lanec_network", "XLiveSystem_ReturnTrue_Slot14C", GAME_STDCALL(XLiveSystem_ReturnTrue_Slot14C)},
    {EXE_ROW(fn::network::XLiveSystem_HasPlayers_Copy), "lanec_network", "XLiveSystem_HasPlayers_Copy", GAME_MEMBER(XLiveSystem_HasPlayers_Copy)},
    {EXE_ROW(fn::network::XLiveSystem_ReturnFalse_Slot1B0), "lanec_network", "XLiveSystem_ReturnFalse_Slot1B0", GAME_STDCALL(XLiveSystem_ReturnFalse_Slot1B0)},
    {EXE_ROW(fn::network::function_A48ED0), "lanec_network", "function_A48ED0", GAME_MEMBER(function_A48ED0)},
    {EXE_ROW(fn::other::BSP_PooledString_ReleaseStorage), "lanec_network", "PooledString_ReleaseStorage", GAME_MEMBER(PooledString_ReleaseStorage)},
    {EXE_ROW(fn::sound::fn_A4C290), "lanec_network", "function_A4C290", GAME_STDCALL(function_A4C290)},
    {EXE_ROW(fn::network::function_A4C29C), "lanec_network", "function_A4C29C", GAME_STDCALL(function_A4C29C)},
    {EXE_ROW(fn::menu::fn_A4C2A2), "lanec_network", "function_A4C2A2", GAME_STDCALL(function_A4C2A2)},
    {EXE_ROW(fn::network::fn_A4C2C0), "lanec_network", "function_A4C2C0", GAME_STDCALL(function_A4C2C0)},
    {EXE_ROW(fn::network::MovieDecoder_Completed), "lanec_network", "MovieDecoder_Completed", GAME_MEMBER(MovieDecoder_Completed)},
    {EXE_ROW(fn::network::MovieDecoder_MarkCompleted), "lanec_network", "MovieDecoder_MarkCompleted", GAME_MEMBER(MovieDecoder_MarkCompleted)},
    {EXE_ROW(fn::network::MovieDecoder_Nop_Ret4), "lanec_network", "MovieDecoder_Nop_Ret4", GAME_STDCALL(MovieDecoder_Nop_Ret4)},
    {EXE_ROW(fn::network::MovieDecoder_Nop), "lanec_network", "MovieDecoder_Nop", GAME_STDCALL(MovieDecoder_Nop)},
    {EXE_ROW(fn::network::MovieFileBase_Nop_Ret4), "lanec_network", "MovieFileBase_Nop_Ret4", GAME_STDCALL(MovieFileBase_Nop_Ret4)},
    {EXE_ROW(fn::network::MovieFileBase_ReturnZero), "lanec_network", "MovieFileBase_ReturnZero", GAME_STDCALL(MovieFileBase_ReturnZero)},
    {EXE_ROW(fn::network::MovieFileBase_ReturnZero_Ret4), "lanec_network", "MovieFileBase_ReturnZero_Ret4", GAME_STDCALL(MovieFileBase_ReturnZero_Ret4)},
    {EXE_ROW(fn::mission::fn_A4D3FE), "lanec_network", "function_A4D3FE", GAME_STDCALL(function_A4D3FE)},
    {EXE_ROW(fn::network::fn_A4D404), "lanec_network", "function_A4D404", GAME_STDCALL(function_A4D404)},
    {EXE_ROW(fn::network::fn_A4D40A), "lanec_network", "function_A4D40A", GAME_STDCALL(function_A4D40A)},
    {EXE_ROW(fn::network::fn_A4D410), "lanec_network", "function_A4D410", GAME_STDCALL(function_A4D410)},
    {EXE_ROW(fn::network::fn_A4D428), "lanec_network", "function_A4D428", GAME_STDCALL(function_A4D428)},
    {EXE_ROW(fn::menu::fn_A4D43A), "lanec_network", "function_A4D43A", GAME_STDCALL(function_A4D43A)},
    {EXE_ROW(fn::network::showGamerCard), "lanec_network", "function_A4D440", GAME_STDCALL(function_A4D440)},
};
extern "C" const x32::Fn k3a_00A4C2C0 = GAME_STDCALL(function_A4C2C0); extern "C" void k3_00A4C2C0(x32::Cpu& c) { k3a_00A4C2C0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
