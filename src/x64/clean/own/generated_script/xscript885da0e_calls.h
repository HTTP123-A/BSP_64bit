// xscript885da0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript885da0e_types.h"

namespace game::xscript885da0e {
constexpr u32 kText_Scripts_missions = 0xD0E738;   // "Scripts/missions/"
constexpr u32 kText_d = 0xCE3A34;   // "%d"
constexpr u32 kText_lua = 0xCFD2C8;   // ".lua"
constexpr u32 kText_thisTable = 0xCE7494;   // "thisTable"
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return call<String*>(0x4261A0, self, {a1, a2}); }
inline s32 LuaMachine_Remove(Word self, Word a1) { return callVia<s32>(k3_006B7EA0, 0x6B7EA0, self, {a1}); }
inline s32 LuaMachine_PushBoolean(Word self, Word a1) { return callVia<s32>(k3_006B80C0, 0x6B80C0, self, {a1}); }
inline s32 LuaMachine_PushNumber(Word self, Word a1) { return callVia<s32>(k3_006B80E0, 0x6B80E0, self, {a1}); }
inline s32 LuaMachine_PushString(Word self, Word a1) { return call<s32>(0x6B8120, self, {a1}); }
inline s32 LuaMachine_PushNil(Word self) { return callVia<s32>(k3_006B8130, 0x6B8130, self); }
inline s32 LuaMachine_GetGlobal(Word self, Word a1) { return callVia<s32>(k3_006B8460, 0x6B8460, self, {a1}); }
inline s32 LuaMachine_GetTable(Word self, Word a1) { return call<s32>(0x6B8470, self, {a1}); }
inline s32 LuaMachine_CreateTable(Word self) { return callVia<s32>(k3_006B84B0, 0x6B84B0, self); }
inline s32 MissionLuaVariant_AdvancePair(Word self) { return call<s32>(0x6EDA20, self); }
template <class... A> s32 MissionLua_FormatSelfKey(A... a) { return callVia<s32>(k3_00884240, 0x884240, 0, {Word(a)...}); }
inline s32 variant_store_in_table(Word self, Word a1, Word a2) { return call<s32>(0x885A70, self, {a1, a2}); }
inline s32 MissionLuaHost_RunScriptWithVariants(Word self, Word a1, Word a2) { return call<s32>(0x885FB0, self, {a1, a2}); }
}
}
