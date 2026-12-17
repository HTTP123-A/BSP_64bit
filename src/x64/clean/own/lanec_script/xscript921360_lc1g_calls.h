// xscript921360_lc1g_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript921360_lc1g_types.h"

namespace game::xscript921360_lc1g {
constexpr u32 kText_invalid = game::exe::var::rdata::rdata_D18C18;   // ": invalid\n"
constexpr u32 kText_ptr = game::exe::var::text::ptr_D18C00;   // ": ptr->"
constexpr u32 kText_ptr_x_invalid = game::exe::var::text::ptr_x_invalid;   // ": ptr->x (invalid)"
constexpr u32 kText_table = game::exe::var::text::table_D18C08;   // ": table ("
constexpr u32 kText_x = game::exe::var::rdata::rdata_CF1A80;   // ": "
constexpr u32 kText_x_ = game::exe::var::rdata::rdata_D18C14;   // ")\n"
constexpr u32 kText_x__ = game::exe::var::rdata::rdata_D08B78;   // " ("
inline s32& g_E188A8 = global<s32>(game::exe::var::theGame);
namespace exe {
inline Object_9* LuaTable_FormatSummary_placed(Word ebx_, Word a1, const void* arguments) { return callPlaced<Object_9*>(game::exe::fn::script::BSP_LuaTable_FormatSummary, {{&Cpu::ebx, ebx_}}, {a1}, arguments); }
inline bool LuaObject_IsLightUserdata(Word self) { return callVia<bool>(k3_00B66160, game::exe::fn::render::BSP_LuaObject_IsLightUserdata, self); }
inline bool LuaObject_IsTable(Word self) { return callVia<bool>(k3_00B661B0, game::exe::fn::luaObject::isTable, self); }
inline Object_10* LuaObject_ToUserdata(Word self) { return callVia<Object_10*>(k3_00B662D0, game::exe::fn::mission::asUserdata, self); }
inline s32 LuaObject_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00B66FA0, game::exe::fn::luaObject::copyConstruct, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return callVia<LuaObject*>(k3_00B67980, game::exe::fn::lua::globals, self, {a1}); }
inline String* LuaObject_ResolveDotPath(Word self, Word a1, Word a2, Word a3) { return callVia<String*>(k3_00B68D70, game::exe::fn::script::BSP_LuaObject_ResolveDotPath, self, {a1, a2, a3}); }
inline String* SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<String*>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline String* NativeString_Resize(Word self, Word a1, Word a2) { return callVia<String*>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return callVia<String*>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline String* NativeString_ConcatInt(Word self, Word a1, Word a2) { return callVia<String*>(k3_004263B0, game::exe::fn::other::BSP_NativeString_ConcatInt, self, {a1, a2}); }
inline String* LuaValue_FormatSourceText(Word self, Word edx_) { return callRegistersVia<String*>(k3_0043C1C0, game::exe::fn::script::BSP_LuaValue_FormatSourceText, self, edx_); }
}
}
