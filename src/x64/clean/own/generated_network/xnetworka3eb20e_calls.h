// xnetworka3eb20e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetworka3eb20e_types.h"

namespace game::xnetworka3eb20e {
constexpr u32 kImport_RegCloseKey = game::exe::var::mission::closeKey;   // import
constexpr u32 kImport_RegOpenKeyExA = game::exe::var::mission::importRegOpenKeyExA;   // import
constexpr u32 kImport_RegQueryValueExA = game::exe::var::mission::importRegQueryValueExA;   // import
constexpr u32 kText_Achievement_Upload_ERROR_x = game::exe::var::text::Achievement_Upload_ERROR_x;   // "Achievement Upload ERROR %x"
constexpr u32 kText_ApplicationDir = game::exe::var::text::ApplicationDir;   // "ApplicationDir"
constexpr u32 kText_BattlestationsPacific_exe = game::exe::var::text::BattlestationsPacific_exe;   // "BattlestationsPacific.exe"
constexpr u32 kText_LIVE = game::exe::var::text::LIVE;   // "LIVE"
constexpr u32 kText_Local = game::exe::var::text::Local;   // "Local"
constexpr u32 kText_ONLINE___DropRateRead = game::exe::var::text::ONLINE_DropRateRead;   // "__ONLINE__ DropRateRead"
constexpr u32 kText_ONLINE___DropRateWrite = game::exe::var::text::ONLINE_DropRateWrite;   // "__ONLINE__ DropRateWrite"
constexpr u32 kText_ONLINE___XStorage_Error_s_File_was_not_w = game::exe::var::text::ONLINE_XStorage_Error_s_File_was_not_wri;   // "__ONLINE__ XStorage Error %s File was not written. Error code %d"
constexpr u32 kText_ONLINE___XStorage_Write_Error_Code_d = game::exe::var::text::ONLINE_XStorage_Write_Error_Code_d;   // "__ONLINE__ XStorage Write Error Code %d"
constexpr u32 kText_ONLINE___XStorage_Write_Succeed = game::exe::var::text::ONLINE_XStorage_Write_Succeed;   // "__ONLINE__ XStorage Write Succeed"
constexpr u32 kText_ONLINE___XStorage_s_File_was_successfull = game::exe::var::text::ONLINE_XStorage_s_File_was_successfully;   // "__ONLINE__ XStorage %s File was successfully written. block"
constexpr u32 kText_SOFTWARE_Eidos_Battlestations_Pacific = game::exe::var::text::SOFTWARE_Eidos_Battlestations_Pacific;   // "SOFTWARE\Eidos\Battlestations Pacific"
constexpr u32 kText_Write_to_UpLoad_Queue_Achievement_s_d_d = game::exe::var::text::Write_to_UpLoad_Queue_Achievement_s_d_d;   // "Write to UpLoad Queue Achievement %s %d: %d "
inline Ref<Object_16>& g_1090AB0 = global<Ref<Object_16>>(game::exe::var::timer);
namespace exe {
inline s32 function_4254B0_1(Word eax_, Word a1) { return callWith<s32>(game::exe::fn::planes::complain, {{&Cpu::eax, eax_}}, {a1}); }
inline s32 function_4254B0_2(Word eax_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::planes::complain, {{&Cpu::eax, eax_}}, {a1, a2}); }
inline s32 function_4254B0_3(Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::planes::complain, {{&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 function_4254B0_4(Word eax_, Word a1, Word a2, Word a3, Word a4) { return callWith<s32>(game::exe::fn::planes::complain, {{&Cpu::eax, eax_}}, {a1, a2, a3, a4}); }
inline s32 XLiveManager_RestartSignin_Provisional(Word self) { return callVia<s32>(k3_00A3E6A0, game::exe::fn::network::BSP_XLiveManager_RestartSignin_Provisional, self); }
inline s32 XLiveManager_RefreshCachedLocalUser_Provisional(Word self, Word a1) { return callVia<s32>(k3_00A3EBD0, game::exe::fn::network::BSP_XLiveManager_RefreshCachedLocalUser_Provisio, self, {a1}); }
inline s32 XLiveSystem_DownloadStorage(Word self) { return callVia<s32>(k3_00A3ED60, game::exe::fn::network::BSP_XLiveSystem_DownloadStorage, self); }
inline s32 XLiveSystem_UploadStorage(Word self) { return callVia<s32>(k3_00A3EF20, game::exe::fn::network::BSP_XLiveSystem_UploadStorage, self); }
inline s32 function_A4D422(Word a1) { return callVia<s32>(k3_00A4D422, game::exe::fn::network::fn_A4D422, 0, {a1}); }
inline s32 function_A4D42E(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A4D42E, game::exe::fn::network::fn_A4D42E, 0, {a1, a2, a3}); }
inline s32 function_A4D482(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A4D482, game::exe::fn::network::fn_A4D482, 0, {a1, a2, a3}); }
inline s32 function_A4D566(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A4D566, game::exe::fn::network::fn_A4D566, 0, {a1, a2, a3}); }
inline s32 function_A4D56C(Word a1, Word a2) { return callVia<s32>(k3_00A4D56C, game::exe::fn::network::fn_A4D56C, 0, {a1, a2}); }
inline s32 function_A4D572(Word a1) { return callVia<s32>(k3_00A4D572, game::exe::fn::network::fn_A4D572, 0, {a1}); }
inline s32 XStorageBuildServerPath(Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return callVia<s32>(k3_00A4D578, game::exe::fn::other::XStorageBuildServerPath, 0, {a1, a2, a3, a4, a5, a6, a7}); }
inline s32 XStorageDownloadToMemoryGetProgress(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00A4D57E, game::exe::fn::other::XStorageDownloadToMemoryGetProgress, 0, {a1, a2, a3, a4}); }
inline s32 XStorageDownloadToMemory(Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return callVia<s32>(k3_00A4D584, game::exe::fn::other::XStorageDownloadToMemory, 0, {a1, a2, a3, a4, a5, a6, a7}); }
inline s32 XStorageUploadFromMemoryGetProgress(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00A4D58A, game::exe::fn::other::XStorageUploadFromMemoryGetProgress, 0, {a1, a2, a3, a4}); }
inline s32 XStorageUploadFromMemory(Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00A4D590, game::exe::fn::other::XStorageUploadFromMemory, 0, {a1, a2, a3, a4, a5}); }
inline s32 XUserWriteAchievements(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A4D596, game::exe::fn::other::XUserWriteAchievements, 0, {a1, a2, a3}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline Object_8* operator_new(Word a1) { return call<Object_8*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BF67A7, game::exe::fn::other::memmove_s, 0, {a1, a2, a3, a4}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_AssignCString(Word self, Word a1) { return callVia<s32>(k3_0041E350, game::exe::fn::other::BSP_NativeString_AssignCString, self, {a1}); }
inline s32 function_4254B0(Word eax_) { return callWith<s32>(game::exe::fn::planes::complain, {{&Cpu::eax, eax_}}, {}); }
inline Object_9* Timestamp_Subtract(Word self, Word a1, Word a2) { return callVia<Object_9*>(k3_00530890, game::exe::fn::other::BSP_Timestamp_Subtract, self, {a1, a2}); }
}
}
