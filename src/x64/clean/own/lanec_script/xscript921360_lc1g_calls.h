// xscript921360_lc1g_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript921360_lc1g_types.h"

namespace game::xscript921360_lc1g {
constexpr u32 kText_invalid = 0xD18C18;   // ": invalid\n"
constexpr u32 kText_ptr = 0xD18C00;   // ": ptr->"
constexpr u32 kText_ptr_x_invalid = 0xD18BEC;   // ": ptr->x (invalid)"
constexpr u32 kText_table = 0xD18C08;   // ": table ("
constexpr u32 kText_x = 0xCF1A80;   // ": "
constexpr u32 kText_x_ = 0xD18C14;   // ")\n"
constexpr u32 kText_x__ = 0xD08B78;   // " ("
inline s32& g_E188A8 = global<s32>(0xE188A8);
namespace exe {
inline Object_9* LuaTable_FormatSummary_placed(Word ebx_, Word a1, const void* arguments) { return callPlaced<Object_9*>(0x920F00, {{&Cpu::ebx, ebx_}}, {a1}, arguments); }
inline bool LuaObject_IsLightUserdata(Word self) { return call<bool>(0xB66160, self); }
inline bool LuaObject_IsTable(Word self) { return call<bool>(0xB661B0, self); }
inline Object_10* LuaObject_ToUserdata(Word self) { return call<Object_10*>(0xB662D0, self); }
inline s32 LuaObject_CopyConstruct(Word self, Word a1) { return call<s32>(0xB66FA0, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return call<LuaObject*>(0xB67980, self, {a1}); }
inline String* LuaObject_ResolveDotPath(Word self, Word a1, Word a2, Word a3) { return call<String*>(0xB68D70, self, {a1, a2, a3}); }
inline String* SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<String*>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline String* NativeString_Resize(Word self, Word a1, Word a2) { return call<String*>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return call<String*>(0x4261A0, self, {a1, a2}); }
inline String* NativeString_ConcatInt(Word self, Word a1, Word a2) { return call<String*>(0x4263B0, self, {a1, a2}); }
inline String* LuaValue_FormatSourceText(Word self, Word edx_) { return callRegistersVia<String*>(k3_0043C1C0, 0x43C1C0, self, edx_); }
}
}
