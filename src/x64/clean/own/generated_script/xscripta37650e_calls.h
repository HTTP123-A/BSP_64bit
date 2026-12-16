// xscripta37650e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscripta37650e_types.h"

namespace game::xscripta37650e {
constexpr u32 kText_luakod = 0xD11294;   // "luakod"
inline s32& g_F8AB7C = global<s32>(0xF8AB7C);
inline u8& g_F8AB80 = global<u8>(0xF8AB80);
inline s32& g_F8AB84 = global<s32>(0xF8AB84);
inline u8& g_F8AB88 = global<u8>(0xF8AB88);
inline s32& g_F8AB8C = global<s32>(0xF8AB8C);
inline u8& g_F8AB90 = global<u8>(0xF8AB90);
namespace exe {
inline AiGroup* AiGroup_FromLuaEntityArgument_placed(const void* arguments) { return callPlaced<AiGroup*>(0xA37250, {}, {}, arguments); }
inline s32 AiGroup_Merge(Word self, Word a1) { return callVia<s32>(k3_00A2DB80, 0xA2DB80, self, {a1}); }
inline s32 AiGroup_FillLuaInfo(Word self, Word ebx_, Word a1) { return callWith<s32>(0xA2EEE0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline bool LuaObject_GetBoolean(Word self) { return call<bool>(0xB66250, self); }
inline s32 LuaObject_ResultCount(Word self) { return call<s32>(0xB66400, self); }
inline s32 LuaStateOwner_Close(Word self) { return call<s32>(0xB669A0, self); }
inline s32 LuaStateOwner_ConstructBorrowed(Word self, Word a1) { return call<s32>(0xB66C00, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_ArgumentAt(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB677E0, self, {a1, a2}); }
inline s32 LuaObject_NewTable(Word self, Word a1) { return call<s32>(0xB67930, self, {a1}); }
inline s32 LuaObject_OpenCallFrame(Word self, Word a1) { return call<s32>(0xB679B0, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
}
}
