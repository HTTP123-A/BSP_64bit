// xscripta38a50m_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscripta38a50m_types.h"

namespace game::xscripta38a50m {
constexpr u32 kText_luakod = 0xD11294;   // "luakod"
inline s32& g_F8ABD4 = global<s32>(0xF8ABD4);
inline u8& g_F8ABD8 = global<u8>(0xF8ABD8);
namespace exe {
inline s32 AiGroup_AddEntity(Word self, Word a1) { return callVia<s32>(k3_00A2D8E0, 0xA2D8E0, self, {a1}); }
inline s32 AiGroup_RemoveEntity(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A2D9D0, 0xA2D9D0, self, {a1, a2}); }
inline AiGroup* AiGroup_Construct(Word self, Word a1) { return call<AiGroup*>(0xA2DFA0, self, {a1}); }
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, 0xB65F50, self); }
inline Ref<Object_6>* LuaObject_ResultCount(Word self) { return call<Ref<Object_6>*>(0xB66400, self); }
inline bool LuaObject_IsUnbound(Word a1) { return callVia<bool>(k3_00B66420, 0xB66420, 0, {a1}); }
inline s32 LuaStateOwner_Close(Word self) { return call<s32>(0xB669A0, self); }
inline s32 LuaStateOwner_ConstructBorrowed(Word self, Word a1) { return call<s32>(0xB66C00, self, {a1}); }
inline Ref<Object_6>* LuaObject_IterateFirst(Word self, Word a1, Word a2) { return callVia<Ref<Object_6>*>(k3_00B67080, 0xB67080, self, {a1, a2}); }
inline Ref<Object_6>* LuaObject_IterateNext(Word self, Word a1, Word a2) { return call<Ref<Object_6>*>(0xB67190, self, {a1, a2}); }
inline Ref<Object_6>* LuaObject_Destruct(Word self, Word eax_) { return callWith<Ref<Object_6>*>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_ArgumentAt(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB677E0, self, {a1, a2}); }
inline s32 LuaObject_OpenCallFrame(Word self, Word a1) { return call<s32>(0xB679B0, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline Ref<Object_6>* free(Word a1) { return call<Ref<Object_6>*>(0xBF65AC, 0, {a1}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 function_647A10(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x647A10, self, {a1, a2, a3, a4}); }
inline AiGroup* LuaTable_GetPtrField(Word self) { return callVia<AiGroup*>(k3_00888D20, 0x888D20, self); }
}
}
