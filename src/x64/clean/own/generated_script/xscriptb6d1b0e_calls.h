// xscriptb6d1b0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscriptb6d1b0e_types.h"

namespace game::xscriptb6d1b0e {
constexpr u32 kTable_LuaStateOwner = 0xD682F0;   // table of functions
inline s32& g_1090268 = global<s32>(0x1090268);
inline s32& g_109042C = global<s32>(0x109042C);
inline Ref<VfsManager>& g_109CEEC = global<Ref<VfsManager>>(0x109CEEC);
namespace exe {
inline s32 LuaStateOwner_Close(Word self) { return call<s32>(0xB669A0, self); }
inline bool STL_NativeStringVector_Equal(Word self, Word edx_) { return callRegisters<bool>(0xB6C990, self, edx_); }
inline s32 function_B6CEF0(Word self, Word a1) { return call<s32>(0xB6CEF0, self, {a1}); }
inline s32 LuaGlobalVectors_ClearOwnedPayloads() { return call<s32>(0xB6CF90, 0); }
inline s32 LuaScriptCache_BuildCompressed(Word self, Word edx_, Word ebx_) { return callWith<s32>(0xB6D1B0, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 function_BC9610(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0xBC9610, self, edx_, {a1, a2}); }
inline s32 SingletonLifetimeClient_Destruct(Word self) { return call<s32>(0xBD38B0, self); }
inline s32 VfsManager_AppendLuaScriptOverrides(Word self, Word a1, Word a2) { return call<s32>(0xBDEF90, self, {a1, a2}); }
inline s32 operator_new(Word a1) { return call<s32>(0xBF55BE, 0, {a1}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 NativeStringVector_Resize(Word self, Word a1) { return callVia<s32>(k3_00427110, 0x427110, self, {a1}); }
inline u32 NativeStringVector_Size(Word self) { return callVia<u32>(k3_00427AC0, 0x427AC0, self); }
inline s32 NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x469840, self, {a1, a2, a3}); }
inline s32 NativeStringVector_Append(Word self, Word a1) { return callVia<s32>(k3_004CDC20, 0x4CDC20, self, {a1}); }
inline s32 StringVector_Assign(Word self, Word a1) { return callVia<s32>(k3_00506C80, 0x506C80, self, {a1}); }
}
}
