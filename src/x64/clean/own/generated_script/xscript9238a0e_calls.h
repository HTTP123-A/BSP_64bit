// xscript9238a0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript9238a0e_types.h"

namespace game::xscript9238a0e {
constexpr u32 kText_entities = game::exe::var::text::entities;   // "_entities"
constexpr u32 kText_savedata = game::exe::var::text::savedata;   // "_savedata"
constexpr u32 kText_thisTable = game::exe::var::text::thisTable;   // "thisTable"
inline s32& g_E188A8 = global<s32>(game::exe::var::theGame);
namespace exe {
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 LuaObject_GetByIndex(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67720, game::exe::fn::lua::byIndex, self, {a1, a2}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return callVia<LuaObject*>(k3_00B67980, game::exe::fn::lua::globals, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 function_BF9010(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BF9010, game::exe::fn::other::fn_BF9010, 0, {a1, a2, a3}); }
inline s32 LuaMachine_Remove(Word self, Word a1) { return callVia<s32>(k3_006B7EA0, game::exe::fn::script::BSP_LuaMachine_Remove, self, {a1}); }
inline s32 LuaMachine_PushString(Word self, Word a1) { return callVia<s32>(k3_006B8120, game::exe::fn::script::BSP_LuaMachine_PushString, self, {a1}); }
inline s32 LuaMachine_GetGlobal(Word self, Word a1) { return callVia<s32>(k3_006B8460, game::exe::fn::script::BSP_LuaMachine_GetGlobal, self, {a1}); }
inline s32 LuaMachine_GetTable(Word self, Word a1) { return callVia<s32>(k3_006B8470, game::exe::fn::script::BSP_LuaMachine_GetTable, self, {a1}); }
inline s32 STL_list_InsertRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return callVia<s32>(k3_009269B0, game::exe::fn::other::STL_list_InsertRange_009269b0, self, {a1, a2, a3, a4, a5, a6, a7}); }
}
}
