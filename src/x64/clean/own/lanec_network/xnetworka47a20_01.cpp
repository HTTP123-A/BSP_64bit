// xnetworka47a20_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetworka47a20_calls.h"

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
    {0xA47A20, "lanec_network", "XLiveSystem_ReturnTrue_Slot13C", GAME_STDCALL(XLiveSystem_ReturnTrue_Slot13C)},
    {0xA47A30, "lanec_network", "XLiveSystem_Nop_Slot148", GAME_STDCALL(XLiveSystem_Nop_Slot148)},
    {0xA47A50, "lanec_network", "XLiveSystem_ReturnTrue_Slot14C", GAME_STDCALL(XLiveSystem_ReturnTrue_Slot14C)},
    {0xA47A80, "lanec_network", "XLiveSystem_HasPlayers_Copy", GAME_MEMBER(XLiveSystem_HasPlayers_Copy)},
    {0xA48EA0, "lanec_network", "XLiveSystem_ReturnFalse_Slot1B0", GAME_STDCALL(XLiveSystem_ReturnFalse_Slot1B0)},
    {0xA48ED0, "lanec_network", "function_A48ED0", GAME_MEMBER(function_A48ED0)},
    {0xA4B470, "lanec_network", "PooledString_ReleaseStorage", GAME_MEMBER(PooledString_ReleaseStorage)},
    {0xA4C290, "lanec_network", "function_A4C290", GAME_STDCALL(function_A4C290)},
    {0xA4C29C, "lanec_network", "function_A4C29C", GAME_STDCALL(function_A4C29C)},
    {0xA4C2A2, "lanec_network", "function_A4C2A2", GAME_STDCALL(function_A4C2A2)},
    {0xA4C2C0, "lanec_network", "function_A4C2C0", GAME_STDCALL(function_A4C2C0)},
    {0xA4C700, "lanec_network", "MovieDecoder_Completed", GAME_MEMBER(MovieDecoder_Completed)},
    {0xA4C710, "lanec_network", "MovieDecoder_MarkCompleted", GAME_MEMBER(MovieDecoder_MarkCompleted)},
    {0xA4C730, "lanec_network", "MovieDecoder_Nop_Ret4", GAME_STDCALL(MovieDecoder_Nop_Ret4)},
    {0xA4C740, "lanec_network", "MovieDecoder_Nop", GAME_STDCALL(MovieDecoder_Nop)},
    {0xA4C8F0, "lanec_network", "MovieFileBase_Nop_Ret4", GAME_STDCALL(MovieFileBase_Nop_Ret4)},
    {0xA4C900, "lanec_network", "MovieFileBase_ReturnZero", GAME_STDCALL(MovieFileBase_ReturnZero)},
    {0xA4C910, "lanec_network", "MovieFileBase_ReturnZero_Ret4", GAME_STDCALL(MovieFileBase_ReturnZero_Ret4)},
    {0xA4D3FE, "lanec_network", "function_A4D3FE", GAME_STDCALL(function_A4D3FE)},
    {0xA4D404, "lanec_network", "function_A4D404", GAME_STDCALL(function_A4D404)},
    {0xA4D40A, "lanec_network", "function_A4D40A", GAME_STDCALL(function_A4D40A)},
    {0xA4D410, "lanec_network", "function_A4D410", GAME_STDCALL(function_A4D410)},
    {0xA4D428, "lanec_network", "function_A4D428", GAME_STDCALL(function_A4D428)},
    {0xA4D43A, "lanec_network", "function_A4D43A", GAME_STDCALL(function_A4D43A)},
    {0xA4D440, "lanec_network", "function_A4D440", GAME_STDCALL(function_A4D440)},
};
const bool installed = install(rows);
}  // namespace
}
