// xnetworka4d554_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetworka4d554_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xlayouta4d554 {
namespace {
// A4D554
s32 XSocketSend(s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    return call<s32>(imported(kImport_xlive_22), 0, {arg1, arg2, arg3, arg4});
}

// A4D578
s32 XStorageBuildServerPath(s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7) {
    return call<s32>(imported(kImport_xlive_5344), 0, {arg1, arg2, arg3, arg4, arg5, arg6, arg7});
}

// A4D57E
void XStorageDownloadToMemoryGetProgress(s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    call(imported(kImport_xlive_5307), 0, {arg1, arg2, arg3, arg4});
}

// A4D584
s32 XStorageDownloadToMemory(s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7) {
    return call<s32>(imported(kImport_xlive_5345), 0, {arg1, arg2, arg3, arg4, arg5, arg6, arg7});
}

// A4D58A
void XStorageUploadFromMemoryGetProgress(s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    call(imported(kImport_xlive_5304), 0, {arg1, arg2, arg3, arg4});
}

// A4D590
s32 XStorageUploadFromMemory(s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    return call<s32>(imported(kImport_xlive_5305), 0, {arg1, arg2, arg3, arg4, arg5});
}

// A4D59C
s32 XLiveGetUpdateInformation(s32 arg1) {
    return call<s32>(imported(kImport_xlive_5022), 0, {arg1});
}

// A4D5E4
void XUserMuteListQuery(s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    call(imported(kImport_xlive_5314), 0, {arg1, arg2, arg3, arg4});
}

// A4D5F0
s32 XHVCreateEngine(s32 arg1, s32 arg2, s32 arg3) {
    return call<s32>(imported(kImport_xlive_5008), 0, {arg1, arg2, arg3});
}

// A4D5FC
s32 XNetQosLookup(s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11, s32 arg12) {
    return call<s32>(imported(kImport_xlive_70), 0, {arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9, arg10, arg11, arg12});
}

// A4D602
void XUserSetProperty(s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    call(imported(kImport_xlive_5276), 0, {arg1, arg2, arg3, arg4});
}

// A4D608
s32 XSessionSearchEx(s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11) {
    return call<s32>(imported(kImport_xlive_5319), 0, {arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9, arg10, arg11});
}

// A607D0
s32 function_A607D0(s32 arg1, s32 arg2) {
    return call<s32>(imported(kImport_Process32NextW), 0, {arg1, arg2});
}

// A607D6
s32 function_A607D6(s32 arg1, s32 arg2) {
    return call<s32>(imported(kImport_Process32FirstW), 0, {arg1, arg2});
}

// A607E2
s32 function_A607E2(s32 arg1, s32 arg2) {
    return call<s32>(imported(kImport_CreateToolhelp32Snapshot), 0, {arg1, arg2});
}


x32::Rep rows[] = {
    {EXE_ROW(fn::network::XSocketSend), "lanec_network", "XSocketSend", GAME_STDCALL(XSocketSend)},
    {EXE_ROW(fn::other::XStorageBuildServerPath), "lanec_network", "XStorageBuildServerPath", GAME_STDCALL(XStorageBuildServerPath)},
    {EXE_ROW(fn::other::XStorageDownloadToMemoryGetProgress), "lanec_network", "XStorageDownloadToMemoryGetProgress", GAME_STDCALL(XStorageDownloadToMemoryGetProgress)},
    {EXE_ROW(fn::other::XStorageDownloadToMemory), "lanec_network", "XStorageDownloadToMemory", GAME_STDCALL(XStorageDownloadToMemory)},
    {EXE_ROW(fn::other::XStorageUploadFromMemoryGetProgress), "lanec_network", "XStorageUploadFromMemoryGetProgress", GAME_STDCALL(XStorageUploadFromMemoryGetProgress)},
    {EXE_ROW(fn::other::XStorageUploadFromMemory), "lanec_network", "XStorageUploadFromMemory", GAME_STDCALL(XStorageUploadFromMemory)},
    {EXE_ROW(fn::ai::XLiveGetUpdateInformation), "lanec_network", "XLiveGetUpdateInformation", GAME_STDCALL(XLiveGetUpdateInformation)},
    {EXE_ROW(fn::other::XUserMuteListQuery), "lanec_network", "XUserMuteListQuery", GAME_STDCALL(XUserMuteListQuery)},
    {EXE_ROW(fn::planes::XHVCreateEngine), "lanec_network", "XHVCreateEngine", GAME_STDCALL(XHVCreateEngine)},
    {EXE_ROW(fn::other::XNetQosLookup), "lanec_network", "XNetQosLookup", GAME_STDCALL(XNetQosLookup)},
    {EXE_ROW(fn::other::XUserSetProperty), "lanec_network", "XUserSetProperty", GAME_STDCALL(XUserSetProperty)},
    {EXE_ROW(fn::network::XSessionSearchEx), "lanec_network", "XSessionSearchEx", GAME_STDCALL(XSessionSearchEx)},
    {EXE_ROW(fn::network::function_A607D0), "lanec_network", "function_A607D0", GAME_STDCALL(function_A607D0)},
    {EXE_ROW(fn::network::function_A607D6), "lanec_network", "function_A607D6", GAME_STDCALL(function_A607D6)},
    {EXE_ROW(fn::network::function_A607E2), "lanec_network", "function_A607E2", GAME_STDCALL(function_A607E2)},
};
const bool installed = install(rows);
}  // namespace
}
