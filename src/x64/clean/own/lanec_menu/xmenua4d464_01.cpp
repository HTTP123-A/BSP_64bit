// xmenua4d464_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenua4d464_calls.h"

namespace game::xmenua4d464 {
namespace {
// A4D464
s32 function_A4D464(s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7) {
    return call<s32>(imported(kImport_xlive_5303), 0, {arg1, arg2, arg3, arg4, arg5, arg6, arg7});
}

// A4D470
s32 function_A4D470(s32 arg1, s32 arg2, s32 arg3) {
    return call<s32>(imported(kImport_xlive_5214), 0, {arg1, arg2, arg3});
}

// A4D47C
s32 function_A4D47C(s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    return call<s32>(imported(kImport_xlive_5264), 0, {arg1, arg2, arg3, arg4, arg5});
}

// A4D48E
s32 function_A4D48E(s32 arg1, s32 arg2, s32 arg3) {
    return call<s32>(imported(kImport_xlive_57), 0, {arg1, arg2, arg3});
}

// A4D49A
s32 function_A4D49A(s32 arg1, s32 arg2, s32 arg3) {
    return call<s32>(imported(kImport_xlive_60), 0, {arg1, arg2, arg3});
}

// A4D4B8
s32 function_A4D4B8(s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    return call<s32>(imported(kImport_xlive_5355), 0, {arg1, arg2, arg3, arg4});
}

// A4D4BE
s32 function_A4D4BE(s32 arg1, s32 arg2) {
    return call<s32>(imported(kImport_xlive_5354), 0, {arg1, arg2});
}

// A4D4D0
s32 function_A4D4D0(s32 arg1) {
    return call<s32>(imported(kImport_xlive_73), 0, {arg1});
}

// A4D4D6
s32 function_A4D4D6(s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    return call<s32>(imported(kImport_xlive_7), 0, {arg1, arg2, arg3, arg4, arg5});
}

// A4D4DC
s32 function_A4D4DC(s32 arg1, s32 arg2, s32 arg3) {
    return call<s32>(imported(kImport_xlive_6), 0, {arg1, arg2, arg3});
}

// A4D4E2
s32 function_A4D4E2(s32 arg1, s32 arg2, s32 arg3) {
    return call<s32>(imported(kImport_xlive_11), 0, {arg1, arg2, arg3});
}

// A4D4EE
s32 XSocketCreate(s32 arg1, s32 arg2, s32 arg3) {
    return call<s32>(imported(kImport_xlive_3), 0, {arg1, arg2, arg3});
}

// A4D4F4
void XNetRegisterKey(s32 arg1, s32 arg2) {
    call(imported(kImport_xlive_55), 0, {arg1, arg2});
}

// A4D4FA
s32 XNetCreateKey(s32 arg1, s32 arg2) {
    return call<s32>(imported(kImport_xlive_54), 0, {arg1, arg2});
}

// A4D500
s32 XSocketClose(s32 arg1) {
    return call<s32>(imported(kImport_xlive_4), 0, {arg1});
}

// A4D506
s32 XSessionArbitrationRegister(s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7) {
    return call<s32>(imported(kImport_xlive_5333), 0, {arg1, arg2, arg3, arg4, arg5, arg6, arg7});
}

// A4D50C
void XSessionStart(s32 arg1, s32 arg2, s32 arg3) {
    call(imported(kImport_xlive_5318), 0, {arg1, arg2, arg3});
}

// A4D512
void XSessionEnd(s32 arg1, s32 arg2) {
    call(imported(kImport_xlive_5332), 0, {arg1, arg2});
}

// A4D518
s32 XSessionJoinRemote(s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    return call<s32>(imported(kImport_xlive_5326), 0, {arg1, arg2, arg3, arg4, arg5});
}

// A4D51E
void XSessionDelete(s32 arg1, s32 arg2) {
    call(imported(kImport_xlive_5330), 0, {arg1, arg2});
}

// A4D524
s32 XSessionCreate(s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8) {
    return call<s32>(imported(kImport_xlive_5300), 0, {arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8});
}

// A4D52A
s32 XSessionJoinLocal(s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    return call<s32>(imported(kImport_xlive_5327), 0, {arg1, arg2, arg3, arg4, arg5});
}

// A4D530
s32 XSessionLeaveLocal(s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    return call<s32>(imported(kImport_xlive_5325), 0, {arg1, arg2, arg3, arg4});
}

// A4D536
s32 XSessionLeaveRemote(s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    return call<s32>(imported(kImport_xlive_5336), 0, {arg1, arg2, arg3, arg4});
}

// A4D53C
void XNetRandom(s32 arg1, s32 arg2) {
    call(imported(kImport_xlive_53), 0, {arg1, arg2});
}

x32::Rep rows[] = {
    {0xA4D464, "lanec_menu", "function_A4D464", GAME_STDCALL(function_A4D464)},
    {0xA4D470, "lanec_menu", "function_A4D470", GAME_STDCALL(function_A4D470)},
    {0xA4D47C, "lanec_menu", "function_A4D47C", GAME_STDCALL(function_A4D47C)},
    {0xA4D48E, "lanec_menu", "function_A4D48E", GAME_STDCALL(function_A4D48E)},
    {0xA4D49A, "lanec_menu", "function_A4D49A", GAME_STDCALL(function_A4D49A)},
    {0xA4D4B8, "lanec_menu", "function_A4D4B8", GAME_STDCALL(function_A4D4B8)},
    {0xA4D4BE, "lanec_menu", "function_A4D4BE", GAME_STDCALL(function_A4D4BE)},
    {0xA4D4D0, "lanec_menu", "function_A4D4D0", GAME_STDCALL(function_A4D4D0)},
    {0xA4D4D6, "lanec_menu", "function_A4D4D6", GAME_STDCALL(function_A4D4D6)},
    {0xA4D4DC, "lanec_menu", "function_A4D4DC", GAME_STDCALL(function_A4D4DC)},
    {0xA4D4E2, "lanec_menu", "function_A4D4E2", GAME_STDCALL(function_A4D4E2)},
    {0xA4D4EE, "lanec_menu", "XSocketCreate", GAME_STDCALL(XSocketCreate)},
    {0xA4D4F4, "lanec_menu", "XNetRegisterKey", GAME_STDCALL(XNetRegisterKey)},
    {0xA4D4FA, "lanec_menu", "XNetCreateKey", GAME_STDCALL(XNetCreateKey)},
    {0xA4D500, "lanec_menu", "XSocketClose", GAME_STDCALL(XSocketClose)},
    {0xA4D506, "lanec_menu", "XSessionArbitrationRegister", GAME_STDCALL(XSessionArbitrationRegister)},
    {0xA4D50C, "lanec_menu", "XSessionStart", GAME_STDCALL(XSessionStart)},
    {0xA4D512, "lanec_menu", "XSessionEnd", GAME_STDCALL(XSessionEnd)},
    {0xA4D518, "lanec_menu", "XSessionJoinRemote", GAME_STDCALL(XSessionJoinRemote)},
    {0xA4D51E, "lanec_menu", "XSessionDelete", GAME_STDCALL(XSessionDelete)},
    {0xA4D524, "lanec_menu", "XSessionCreate", GAME_STDCALL(XSessionCreate)},
    {0xA4D52A, "lanec_menu", "XSessionJoinLocal", GAME_STDCALL(XSessionJoinLocal)},
    {0xA4D530, "lanec_menu", "XSessionLeaveLocal", GAME_STDCALL(XSessionLeaveLocal)},
    {0xA4D536, "lanec_menu", "XSessionLeaveRemote", GAME_STDCALL(XSessionLeaveRemote)},
    {0xA4D53C, "lanec_menu", "XNetRandom", GAME_STDCALL(XNetRandom)},
};
const bool installed = install(rows);
}  // namespace
}
