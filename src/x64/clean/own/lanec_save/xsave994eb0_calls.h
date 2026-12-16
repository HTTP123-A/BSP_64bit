// xsave994eb0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsave994eb0_types.h"

namespace game::xsave994eb0 {
constexpr u32 kTable_BotCondition = 0xD05840;   // table of functions
constexpr u32 kText_Damaged_content_s = 0xD1D804;   // "Damaged content %s"
constexpr u32 kText_closetoship = 0xCFB630;   // "closetoship"
constexpr u32 kText_content = 0xD1D82C;   // "\content"
constexpr u32 kText_d_s = 0xD1D820;   // "%d    %s"
constexpr u32 kText_mpkg = 0xD1D818;   // ".mpkg"
inline Ref<Object_13>& g_F8A30C = global<Ref<Object_13>>(0xF8A30C);
inline Ref<VFS>& g_109CEEC = global<Ref<VFS>>(0x109CEEC);
namespace exe {
inline s32 function_4254B0_2(Word eax_, Word a1, Word a2) { return callWith<s32>(0x4254B0, {{&Cpu::eax, eax_}}, {a1, a2}); }
inline String* ContentPath_Compose(Word a1, Word a2, Word a3) { return callVia<String*>(k3_00994770, 0x994770, 0, {a1, a2, a3}); }
inline s32 function_A4D4B8(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xA4D4B8, 0, {a1, a2, a3, a4}); }
inline s32 function_A4D4BE(Word a1, Word a2) { return call<s32>(0xA4D4BE, 0, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 VFS_RemoveContentPackageName(Word self, Word a1) { return callVia<s32>(k3_00BDD020, 0xBDD020, self, {a1}); }
inline s32 VfsManager_RegisterLuaScriptSuffix(Word self, Word a1) { return callVia<s32>(k3_00BDEF80, 0xBDEF80, self, {a1}); }
inline bool UnmountNativeVfsName(Word self, Word a1, Word a2) { return callVia<bool>(k3_00BE0750, 0xBE0750, self, {a1, a2}); }
inline Object_7* VFS_MountSystemPath(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<Object_7*>(k3_00BE1890, 0xBE1890, self, {a1, a2, a3, a4, a5}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 strstr(Word a1, Word a2) { return call<s32>(0xBF9440, 0, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 function_4254B0(Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0x4254B0, {{&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return call<String*>(0x4261A0, self, {a1, a2}); }
inline s32 NativeStringVector_Resize(Word self, Word a1) { return callVia<s32>(k3_00427110, 0x427110, self, {a1}); }
inline String* NativeString_ConstructFromWideLowBytes(Word self, Word a1) { return call<String*>(0x436630, self, {a1}); }
inline String* NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return call<String*>(0x469840, self, {a1, a2, a3}); }
inline s32 ObserverLink_DestroyBase(Word self) { return callVia<s32>(k3_004B7EF0, 0x4B7EF0, self); }
inline s32 NativeStringVector_Append(Word self, Word a1) { return callVia<s32>(k3_004CDC20, 0x4CDC20, self, {a1}); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegisters<s32>(0x694A60, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegisters<s32>(0x6952A0, self, edx_); }
inline s32 PilotPlan_ResetCommandTimer(Word self) { return call<s32>(0x7D7A40, self); }
}
}
