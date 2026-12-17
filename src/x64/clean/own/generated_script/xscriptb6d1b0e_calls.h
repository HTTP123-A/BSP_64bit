// xscriptb6d1b0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscriptb6d1b0e_types.h"

namespace game::xscriptb6d1b0e {
constexpr u32 kTable_LuaStateOwner = game::exe::var::rdata::rdata_D682F0;   // table of functions
inline s32& g_1090268 = global<s32>(game::exe::var::data::data_1090268);
inline s32& g_109042C = global<s32>(game::exe::var::data::data_109042C);
inline Ref<VfsManager>& g_109CEEC = global<Ref<VfsManager>>(game::exe::var::mission::fileSystem);
namespace exe {
inline s32 LuaStateOwner_Close(Word self) { return callVia<s32>(k3_00B669A0, game::exe::fn::mission::endScripts, self); }
inline bool STL_NativeStringVector_Equal(Word self, Word edx_) { return callRegistersVia<bool>(k3_00B6C990, game::exe::fn::other::STL_NativeStringVector_Equal_00b6c990, self, edx_); }
inline s32 function_B6CEF0(Word self, Word a1) { return callVia<s32>(k3_00B6CEF0, game::exe::fn::other::fn_B6CEF0, self, {a1}); }
inline s32 LuaGlobalVectors_ClearOwnedPayloads() { return callVia<s32>(k3_00B6CF90, game::exe::fn::weapons::BSP_LuaGlobalVectors_ClearOwnedPayloads, 0); }
inline s32 LuaScriptCache_BuildCompressed(Word self, Word edx_, Word ebx_) { return callWith<s32>(game::exe::fn::script::BSP_LuaScriptCache_BuildCompressed, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 function_BC9610(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00BC9610, game::exe::fn::mission::pack, self, edx_, {a1, a2}); }
inline s32 SingletonLifetimeClient_Destruct(Word self) { return callVia<s32>(k3_00BD38B0, game::exe::fn::app::BSP_SingletonLifetimeClient_Destruct, self); }
inline s32 VfsManager_AppendLuaScriptOverrides(Word self, Word a1, Word a2) { return callVia<s32>(k3_00BDEF90, game::exe::fn::script::BSP_VfsManager_AppendLuaScriptOverrides, self, {a1, a2}); }
inline s32 operator_new(Word a1) { return call<s32>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 NativeStringVector_Resize(Word self, Word a1) { return callVia<s32>(k3_00427110, game::exe::fn::stringArray::resize, self, {a1}); }
inline u32 NativeStringVector_Size(Word self) { return callVia<u32>(k3_00427AC0, game::exe::fn::other::BSP_NativeStringVector_Size, self); }
inline s32 NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00469840, game::exe::fn::other::BSP_NativeString_Substring, self, {a1, a2, a3}); }
inline s32 NativeStringVector_Append(Word self, Word a1) { return callVia<s32>(k3_004CDC20, game::exe::fn::stringArray::append, self, {a1}); }
inline s32 StringVector_Assign(Word self, Word a1) { return callVia<s32>(k3_00506C80, game::exe::fn::other::BSP_StringVector_Assign, self, {a1}); }
}
}
