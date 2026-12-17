// xscript8d1dd0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript8d1dd0e_types.h"

namespace game::xscript8d1dd0e {
constexpr u32 kText_luaMW_PerfTimingEnd_failed = game::exe::var::text::luaMW_PerfTimingEnd_failed;   // "luaMW_PerfTimingEnd failed:"
namespace exe {
inline s32 LuaObject_GetString(Word self) { return callVia<s32>(k3_00B662B0, game::exe::fn::lua::text, self); }
inline s32 LuaObject_ResultCount(Word self) { return callVia<s32>(k3_00B66400, game::exe::fn::script::BSP_LuaObject_ResultCount, self); }
inline s32 LuaStateOwner_Close(Word self) { return callVia<s32>(k3_00B669A0, game::exe::fn::mission::endScripts, self); }
inline s32 LuaStateOwner_ConstructBorrowed(Word self, Word a1) { return callVia<s32>(k3_00B66C00, game::exe::fn::script::BSP_LuaStateOwner_ConstructBorrowed, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_ArgumentAt(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B677E0, game::exe::fn::scriptArgs::argument, self, {a1, a2}); }
inline s32 LuaObject_OpenCallFrame(Word self, Word a1) { return callVia<s32>(k3_00B679B0, game::exe::fn::script::BSP_LuaObject_OpenCallFrame, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32* STL_CaseInsensitiveStringIntMap_Index(Word self, Word a1) { return callVia<s32*>(k3_005070C0, game::exe::fn::other::STL_CaseInsensitiveStringIntMap_Index, self, {a1}); }
inline s32* function_8CFB20(Word self, Word a1) { return callVia<s32*>(k3_008CFB20, game::exe::fn::other::fn_8CFB20, self, {a1}); }
inline s32 PerfTimingRegistry_GetSingleton(Word self) { return callVia<s32>(k3_008D1B80, game::exe::fn::app::BSP_PerfTimingRegistry_GetSingleton, self); }
}
}
