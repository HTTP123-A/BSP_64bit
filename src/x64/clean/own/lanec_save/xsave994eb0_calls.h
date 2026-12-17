// xsave994eb0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsave994eb0_types.h"

namespace game::xsave994eb0 {
constexpr u32 kTable_BotCondition = game::exe::var::rdata::rdata_D05840;   // table of functions
constexpr u32 kText_Damaged_content_s = game::exe::var::text::Damaged_content_s;   // "Damaged content %s"
constexpr u32 kText_closetoship = game::exe::var::text::closetoship;   // "closetoship"
constexpr u32 kText_content = game::exe::var::text::content;   // "\content"
constexpr u32 kText_d_s = game::exe::var::text::d_s;   // "%d    %s"
constexpr u32 kText_mpkg = game::exe::var::text::mpkg;   // ".mpkg"
inline Ref<Object_13>& g_F8A30C = global<Ref<Object_13>>(game::exe::var::data::data_F8A30C);
inline Ref<VFS>& g_109CEEC = global<Ref<VFS>>(game::exe::var::mission::fileSystem);
namespace exe {
inline s32 function_4254B0_2(Word eax_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::planes::complain, {{&Cpu::eax, eax_}}, {a1, a2}); }
inline String* ContentPath_Compose(Word a1, Word a2, Word a3) { return callVia<String*>(k3_00994770, game::exe::fn::other::BSP_ContentPath_Compose, 0, {a1, a2, a3}); }
inline s32 function_A4D4B8(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00A4D4B8, game::exe::fn::shared::fn_A4D4B8, 0, {a1, a2, a3, a4}); }
inline s32 function_A4D4BE(Word a1, Word a2) { return callVia<s32>(k3_00A4D4BE, game::exe::fn::shared::fn_A4D4BE, 0, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 VFS_RemoveContentPackageName(Word self, Word a1) { return callVia<s32>(k3_00BDD020, game::exe::fn::files::BSP_VFS_RemoveContentPackageName, self, {a1}); }
inline s32 VfsManager_RegisterLuaScriptSuffix(Word self, Word a1) { return callVia<s32>(k3_00BDEF80, game::exe::fn::script::BSP_VfsManager_RegisterLuaScriptSuffix, self, {a1}); }
inline bool UnmountNativeVfsName(Word self, Word a1, Word a2) { return callVia<bool>(k3_00BE0750, game::exe::fn::files::BSP_UnmountNativeVfsName, self, {a1, a2}); }
inline Object_7* VFS_MountSystemPath(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<Object_7*>(k3_00BE1890, game::exe::fn::files::BSP_VFS_MountSystemPath, self, {a1, a2, a3, a4, a5}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 strstr(Word a1, Word a2) { return callVia<s32>(k3_00BF9440, game::exe::fn::other::strstr, 0, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 function_4254B0(Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::planes::complain, {{&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return callVia<String*>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline s32 NativeStringVector_Resize(Word self, Word a1) { return callVia<s32>(k3_00427110, game::exe::fn::stringArray::resize, self, {a1}); }
inline String* NativeString_ConstructFromWideLowBytes(Word self, Word a1) { return callVia<String*>(k3_00436630, game::exe::fn::other::BSP_NativeString_ConstructFromWideLowBytes, self, {a1}); }
inline String* NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return callVia<String*>(k3_00469840, game::exe::fn::other::BSP_NativeString_Substring, self, {a1, a2, a3}); }
inline s32 ObserverLink_DestroyBase(Word self) { return callVia<s32>(k3_004B7EF0, game::exe::fn::mission::endLink, self); }
inline s32 NativeStringVector_Append(Word self, Word a1) { return callVia<s32>(k3_004CDC20, game::exe::fn::stringArray::append, self, {a1}); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_00694A60, game::exe::fn::entity::watch, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_006952A0, game::exe::fn::entity::watchEnds, self, edx_); }
inline s32 PilotPlan_ResetCommandTimer(Word self) { return callVia<s32>(k3_007D7A40, game::exe::fn::planes::BSP_PilotPlan_ResetCommandTimer, self); }
}
}
