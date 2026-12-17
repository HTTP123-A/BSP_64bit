// xscript8d1a10e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript8d1a10e_types.h"

namespace game::xscript8d1a10e {
constexpr u32 kTable_PerfTimingRegistry = game::exe::var::rdata::rdata_D15860;   // table of functions
constexpr u32 kText_A = game::exe::vtable::NoTable;   // "@$A"
constexpr u32 kText_luaMW_PerfTimingStart_failed = game::exe::var::text::luaMW_PerfTimingStart_failed;   // "luaMW_PerfTimingStart failed:"
inline s32& g_F87908 = global<s32>(game::exe::var::data::data_F87908);
namespace exe {
inline s32 LuaObject_GetString(Word self) { return callVia<s32>(k3_00B662B0, game::exe::fn::lua::text, self); }
inline s32 LuaObject_ResultCount(Word self) { return callVia<s32>(k3_00B66400, game::exe::fn::script::BSP_LuaObject_ResultCount, self); }
inline s32 LuaStateOwner_Close(Word self) { return callVia<s32>(k3_00B669A0, game::exe::fn::mission::endScripts, self); }
inline s32 LuaStateOwner_ConstructBorrowed(Word self, Word a1) { return callVia<s32>(k3_00B66C00, game::exe::fn::script::BSP_LuaStateOwner_ConstructBorrowed, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_ArgumentAt(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B677E0, game::exe::fn::scriptArgs::argument, self, {a1, a2}); }
inline s32 LuaObject_OpenCallFrame(Word self, Word a1) { return callVia<s32>(k3_00B679B0, game::exe::fn::script::BSP_LuaObject_OpenCallFrame, self, {a1}); }
inline char* SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<char*>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline char* NativeString_Assign(Word self, Word a1) { return callVia<char*>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32* STL_CaseInsensitiveStringIntMap_Index(Word self, Word a1) { return callVia<s32*>(k3_005070C0, game::exe::fn::other::STL_CaseInsensitiveStringIntMap_Index, self, {a1}); }
inline Object_5* STL_WarningTree28_AllocateBlankNode() { return callVia<Object_5*>(k3_005826B0, game::exe::fn::other::STL_WarningTree28_AllocateBlankNode_005826b0, 0); }
inline s32 STL_NativeStringIntTree_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_0058D860, game::exe::fn::stl::nativeStringIntTreeEraseRange, self, {a1, a2, a3, a4, a5}); }
inline Object_4* function_88A520() { return callVia<Object_4*>(k3_0088A520, game::exe::fn::other::fn_88A520, 0); }
inline s32* function_8CFB20(Word self, Word a1) { return callVia<s32*>(k3_008CFB20, game::exe::fn::other::fn_8CFB20, self, {a1}); }
inline s32 function_8CFD30(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_008CFD30, game::exe::fn::other::fn_8CFD30, self, {a1, a2, a3, a4, a5}); }
inline s32 PerfTimingRegistry_GetSingleton(Word self) { return callVia<s32>(k3_008D1B80, game::exe::fn::app::BSP_PerfTimingRegistry_GetSingleton, self); }
}
}
