// xscripta38a50m_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscripta38a50m_types.h"

namespace game::xscripta38a50m {
constexpr u32 kText_luakod = game::exe::var::text::luakod;   // "luakod"
inline s32& g_F8ABD4 = global<s32>(game::exe::var::data::data_F8ABD4);
inline u8& g_F8ABD8 = global<u8>(game::exe::var::data::data_F8ABD8);
namespace exe {
inline s32 AiGroup_AddEntity(Word self, Word a1) { return callVia<s32>(k3_00A2D8E0, game::exe::fn::other::BSP_AiGroup_AddEntity, self, {a1}); }
inline s32 AiGroup_RemoveEntity(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A2D9D0, game::exe::fn::other::BSP_AiGroup_RemoveEntity, self, {a1, a2}); }
inline AiGroup* AiGroup_Construct(Word self, Word a1) { return callVia<AiGroup*>(k3_00A2DFA0, game::exe::fn::aiGroup::construct, self, {a1}); }
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, game::exe::fn::luaObject::construct, self); }
inline Ref<Object_6>* LuaObject_ResultCount(Word self) { return callVia<Ref<Object_6>*>(k3_00B66400, game::exe::fn::script::BSP_LuaObject_ResultCount, self); }
inline bool LuaObject_IsUnbound(Word a1) { return callVia<bool>(k3_00B66420, game::exe::fn::mission::pairsOver, 0, {a1}); }
inline s32 LuaStateOwner_Close(Word self) { return callVia<s32>(k3_00B669A0, game::exe::fn::mission::endScripts, self); }
inline s32 LuaStateOwner_ConstructBorrowed(Word self, Word a1) { return callVia<s32>(k3_00B66C00, game::exe::fn::script::BSP_LuaStateOwner_ConstructBorrowed, self, {a1}); }
inline Ref<Object_6>* LuaObject_IterateFirst(Word self, Word a1, Word a2) { return callVia<Ref<Object_6>*>(k3_00B67080, game::exe::fn::mission::firstPair, self, {a1, a2}); }
inline Ref<Object_6>* LuaObject_IterateNext(Word self, Word a1, Word a2) { return callVia<Ref<Object_6>*>(k3_00B67190, game::exe::fn::mission::nextPair, self, {a1, a2}); }
inline Ref<Object_6>* LuaObject_Destruct(Word self, Word eax_) { return callWith<Ref<Object_6>*>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_ArgumentAt(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B677E0, game::exe::fn::scriptArgs::argument, self, {a1, a2}); }
inline s32 LuaObject_OpenCallFrame(Word self, Word a1) { return callVia<s32>(k3_00B679B0, game::exe::fn::script::BSP_LuaObject_OpenCallFrame, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline Ref<Object_6>* free(Word a1) { return call<Ref<Object_6>*>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 function_647A10(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00647A10, game::exe::fn::other::fn_647A10, self, {a1, a2, a3, a4}); }
inline AiGroup* LuaTable_GetPtrField(Word self) { return callVia<AiGroup*>(k3_00888D20, game::exe::fn::script::BSP_LuaTable_GetPtrField, self); }
}
}
