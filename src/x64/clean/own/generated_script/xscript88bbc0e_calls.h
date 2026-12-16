// xscript88bbc0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript88bbc0e_types.h"

namespace game::xscript88bbc0e {
constexpr u32 kText_luaMW_LogToFile_failed = 0xD1129C;   // "luaMW_LogToFile failed:"
constexpr u32 kText_luakod = 0xD11294;   // "luakod"
inline s32& g_F87910 = global<s32>(0xF87910);
inline u8& g_F87914 = global<u8>(0xF87914);
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 LuaStateHolder_Construct(Word self, Word a1) { return callVia<s32>(k3_006B7E30, 0x6B7E30, self, {a1}); }
inline s32 LuaStateHolder_Destruct(Word self) { return callVia<s32>(k3_006B7E50, 0x6B7E50, self); }
inline s32 result_sink_collect(Word self, Word a1, Word a2) { return callVia<s32>(k3_00887120, 0x887120, self, {a1, a2}); }
inline s32 LuaScriptOverrideList_Construct(Word self, Word a1) { return callVia<s32>(k3_008875F0, 0x8875F0, self, {a1}); }
inline s32 LuaVariantVector_Tidy(Word self) { return callVia<s32>(k3_00887670, 0x887670, self); }
inline s32 variant_map_walk(Word self) { return callVia<s32>(k3_0088B120, 0x88B120, self); }
inline s32 variant_array_walk(Word self) { return callVia<s32>(k3_0088BBC0, 0x88BBC0, self); }
}
}
