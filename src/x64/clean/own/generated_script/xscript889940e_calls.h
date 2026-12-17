// xscript889940e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript889940e_types.h"

namespace game::xscript889940e {
constexpr u32 kTable_SessionMessage = game::exe::vtable::SessionMessage2;   // table of functions
constexpr u32 kText_ID = game::exe::var::text::ID;   // "ID"
constexpr u32 kText_Ptr = game::exe::var::text::Ptr;   // "Ptr"
inline float& g_F87574 = global<float>(game::exe::var::nowhere);
inline float& g_F87578 = global<float>(game::exe::var::data::data_F87578);
inline float& g_F8757C = global<float>(game::exe::var::data::data_F8757C);
namespace exe {
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, game::exe::fn::luaObject::construct, self); }
inline bool LuaObject_IsNil(Word self) { return callVia<bool>(k3_00B65FB0, game::exe::fn::planes::luaIsNil, self); }
inline Object_5* LuaObject_ToUserdata(Word self) { return callVia<Object_5*>(k3_00B662D0, game::exe::fn::mission::asUserdata, self); }
inline u8 LuaObject_IsUnbound(Word a1) { return callVia<u8>(k3_00B66420, game::exe::fn::mission::pairsOver, 0, {a1}); }
inline s32 LuaObject_IterateFirst(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67080, game::exe::fn::mission::firstPair, self, {a1, a2}); }
inline s32 LuaObject_IterateNext(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67190, game::exe::fn::mission::nextPair, self, {a1, a2}); }
inline Object_5* LuaObject_Destruct(Word self, Word eax_) { return callWith<Object_5*>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline s32 LuaObject_GetByLiteral(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67910, game::exe::fn::lua::byText, self, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 NativeString_Duplicate(Word self) { return callVia<s32>(k3_00438E40, game::exe::fn::other::BSP_NativeString_Duplicate, self); }
inline s32 TMPL_PtrArray_Reserve(Word self, Word a1) { return callVia<s32>(k3_00529760, game::exe::fn::other::TMPL_PtrArray_Reserve_00529760, self, {a1}); }
inline s32 MissionLuaVariant_AdvancePair(Word self) { return callVia<s32>(k3_006EDA20, game::exe::fn::script::BSP_MissionLuaVariant_AdvancePair, self); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, game::exe::fn::message::construct, self, {a1}); }
inline Object_5* LuaObject_ReadVector3(Word self, Word edx_) { return callRegistersVia<Object_5*>(k3_00888760, game::exe::fn::script::BSP_LuaObject_ReadVector3, self, edx_); }
inline Object_5* ObjectHandle_FromLuaTable(Word self) { return callVia<Object_5*>(k3_00888AA0, game::exe::fn::script::BSP_ObjectHandle_FromLuaTable, self); }
inline s32 EntityList_PushBackEntity(Word self, Word a1) { return callVia<s32>(k3_0088A240, game::exe::fn::other::BSP_EntityList_PushBackEntity, self, {a1}); }
inline s32 variant_map_walk(Word self) { return callVia<s32>(k3_0088B120, game::exe::fn::other::variant_map_walk_0088b120, self); }
inline s32 variant_walk(Word self) { return callVia<s32>(k3_0088B190, game::exe::fn::other::variant_walk_0088b190, self); }
}
}
