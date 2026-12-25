// xscript885da0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript885da0e_types.h"

namespace game::xscript885da0e {
constexpr u32 kText_Scripts_missions = game::exe::var::text::Scripts_missions;   // "Scripts/missions/"
constexpr u32 kText_d = game::exe::var::text::formatOfInteger;   // "%d"
constexpr u32 kText_lua = game::exe::var::text::lua;   // ".lua"
constexpr u32 kText_thisTable = game::exe::var::text::thisTable;   // "thisTable"
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return callVia<String*>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline s32 LuaMachine_Remove(Word self, Word a1) { return callVia<s32>(k3_006B7EA0, game::exe::fn::script::BSP_LuaMachine_Remove, self, {a1}); }
inline s32 LuaMachine_PushBoolean(Word self, Word a1) { return callVia<s32>(k3_006B80C0, game::exe::fn::script::BSP_LuaMachine_PushBoolean, self, {a1}); }
inline s32 LuaMachine_PushNumber(Word self, Word a1) { return callVia<s32>(k3_006B80E0, game::exe::fn::script::BSP_LuaMachine_PushNumber, self, {a1}); }
inline s32 LuaMachine_PushString(Word self, Word a1) { return callVia<s32>(k3_006B8120, game::exe::fn::script::BSP_LuaMachine_PushString, self, {a1}); }
inline s32 LuaMachine_PushNil(Word self) { return callVia<s32>(k3_006B8130, game::exe::fn::script::BSP_LuaMachine_PushNil, self); }
inline s32 LuaMachine_GetGlobal(Word self, Word a1) { return callVia<s32>(k3_006B8460, game::exe::fn::script::BSP_LuaMachine_GetGlobal, self, {a1}); }
inline s32 LuaMachine_GetTable(Word self, Word a1) { return callVia<s32>(k3_006B8470, game::exe::fn::script::BSP_LuaMachine_GetTable, self, {a1}); }
inline s32 LuaMachine_CreateTable(Word self) { return callVia<s32>(k3_006B84B0, game::exe::fn::script::BSP_LuaMachine_CreateTable, self); }
inline s32 MissionLuaVariant_AdvancePair(Word self) { return callVia<s32>(k3_006EDA20, game::exe::fn::script::BSP_MissionLuaVariant_AdvancePair, self); }
template <class... A> s32 MissionLua_FormatSelfKey(A... a) { return callVia<s32>(k3_00884240, game::exe::fn::script::BSP_MissionLua_FormatSelfKey, 0, {Word(a)...}); }
inline s32 variant_store_in_table(Word self, Word a1, Word a2) { return callVia<s32>(k3_00885A70, game::exe::fn::other::variant_store_in_table_00885a70, self, {a1, a2}); }
inline s32 MissionLuaHost_RunScriptWithVariants(Word self, Word a1, Word a2) { return callVia<s32>(k3_00885FB0, game::exe::fn::script::BSP_MissionLuaHost_RunScriptWithVariants, self, {a1, a2}); }
}
}
