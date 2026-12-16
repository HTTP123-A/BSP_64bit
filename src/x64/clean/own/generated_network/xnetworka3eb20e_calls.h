// xnetworka3eb20e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetworka3eb20e_types.h"

namespace game::xnetworka3eb20e {
constexpr u32 kImport_RegCloseKey = 0xCE2008;   // import
constexpr u32 kImport_RegOpenKeyExA = 0xCE2010;   // import
constexpr u32 kImport_RegQueryValueExA = 0xCE200C;   // import
constexpr u32 kText_Achievement_Upload_ERROR_x = 0xD24140;   // "Achievement Upload ERROR %x"
constexpr u32 kText_ApplicationDir = 0xD241B8;   // "ApplicationDir"
constexpr u32 kText_BattlestationsPacific_exe = 0xD2419C;   // "BattlestationsPacific.exe"
constexpr u32 kText_LIVE = 0xD24194;   // "LIVE"
constexpr u32 kText_Local = 0xD2418C;   // "Local"
constexpr u32 kText_ONLINE___DropRateRead = 0xD24120;   // "__ONLINE__ DropRateRead"
constexpr u32 kText_ONLINE___DropRateWrite = 0xD24104;   // "__ONLINE__ DropRateWrite"
constexpr u32 kText_ONLINE___XStorage_Error_s_File_was_not_w = 0xD23FF0;   // "__ONLINE__ XStorage Error %s File was not written. Error code %d"
constexpr u32 kText_ONLINE___XStorage_Write_Error_Code_d = 0xD23FA0;   // "__ONLINE__ XStorage Write Error Code %d"
constexpr u32 kText_ONLINE___XStorage_Write_Succeed = 0xD23FC8;   // "__ONLINE__ XStorage Write Succeed"
constexpr u32 kText_ONLINE___XStorage_s_File_was_successfull = 0xD24034;   // "__ONLINE__ XStorage %s File was successfully written. block"
constexpr u32 kText_SOFTWARE_Eidos_Battlestations_Pacific = 0xD15E24;   // "SOFTWARE\Eidos\Battlestations Pacific"
constexpr u32 kText_Write_to_UpLoad_Queue_Achievement_s_d_d = 0xD2415C;   // "Write to UpLoad Queue Achievement %s %d: %d "
inline Ref<Object_16>& g_1090AB0 = global<Ref<Object_16>>(0x1090AB0);
namespace exe {
inline s32 function_4254B0_1(Word eax_, Word a1) { return callWith<s32>(0x4254B0, {{&Cpu::eax, eax_}}, {a1}); }
inline s32 function_4254B0_2(Word eax_, Word a1, Word a2) { return callWith<s32>(0x4254B0, {{&Cpu::eax, eax_}}, {a1, a2}); }
inline s32 function_4254B0_3(Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0x4254B0, {{&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 function_4254B0_4(Word eax_, Word a1, Word a2, Word a3, Word a4) { return callWith<s32>(0x4254B0, {{&Cpu::eax, eax_}}, {a1, a2, a3, a4}); }
inline s32 XLiveManager_RestartSignin_Provisional(Word self) { return callVia<s32>(k3_00A3E6A0, 0xA3E6A0, self); }
inline s32 XLiveManager_RefreshCachedLocalUser_Provisional(Word self, Word a1) { return call<s32>(0xA3EBD0, self, {a1}); }
inline s32 XLiveSystem_DownloadStorage(Word self) { return call<s32>(0xA3ED60, self); }
inline s32 XLiveSystem_UploadStorage(Word self) { return call<s32>(0xA3EF20, self); }
inline s32 function_A4D422(Word a1) { return call<s32>(0xA4D422, 0, {a1}); }
inline s32 function_A4D42E(Word a1, Word a2, Word a3) { return call<s32>(0xA4D42E, 0, {a1, a2, a3}); }
inline s32 function_A4D482(Word a1, Word a2, Word a3) { return call<s32>(0xA4D482, 0, {a1, a2, a3}); }
inline s32 function_A4D566(Word a1, Word a2, Word a3) { return call<s32>(0xA4D566, 0, {a1, a2, a3}); }
inline s32 function_A4D56C(Word a1, Word a2) { return call<s32>(0xA4D56C, 0, {a1, a2}); }
inline s32 function_A4D572(Word a1) { return call<s32>(0xA4D572, 0, {a1}); }
inline s32 XStorageBuildServerPath(Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return call<s32>(0xA4D578, 0, {a1, a2, a3, a4, a5, a6, a7}); }
inline s32 XStorageDownloadToMemoryGetProgress(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xA4D57E, 0, {a1, a2, a3, a4}); }
inline s32 XStorageDownloadToMemory(Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return call<s32>(0xA4D584, 0, {a1, a2, a3, a4, a5, a6, a7}); }
inline s32 XStorageUploadFromMemoryGetProgress(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xA4D58A, 0, {a1, a2, a3, a4}); }
inline s32 XStorageUploadFromMemory(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xA4D590, 0, {a1, a2, a3, a4, a5}); }
inline s32 XUserWriteAchievements(Word a1, Word a2, Word a3) { return call<s32>(0xA4D596, 0, {a1, a2, a3}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline Object_8* operator_new(Word a1) { return call<Object_8*>(0xBF55BE, 0, {a1}); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF67A7, 0, {a1, a2, a3, a4}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_AssignCString(Word self, Word a1) { return callVia<s32>(k3_0041E350, 0x41E350, self, {a1}); }
inline s32 function_4254B0(Word eax_) { return callWith<s32>(0x4254B0, {{&Cpu::eax, eax_}}, {}); }
inline Object_9* Timestamp_Subtract(Word self, Word a1, Word a2) { return call<Object_9*>(0x530890, self, {a1, a2}); }
}
}
