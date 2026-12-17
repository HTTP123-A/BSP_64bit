// xscene470ba0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene470ba0e_types.h"

namespace game::xscene470ba0e {
constexpr u32 kTable_AnimClass = game::exe::var::rdata::animClassVtable;   // table of functions
constexpr u32 kTable_AnimClassRegistry = game::exe::var::rdata::rdata_CE5B60;   // table of functions
constexpr u32 kTable_AnimEntity = game::exe::var::rdata::rdata_CE5A20;   // table of functions
constexpr u32 kTable_AnimEntity_ = game::exe::var::rdata::rdata_CE5A08;   // table of functions
constexpr u32 kTable_AnimEntity__ = game::exe::var::rdata::rdata_CE5A00;   // table of functions
constexpr u32 kTable_BulletVisualEntity = game::exe::var::rdata::rdata_CE5B90;   // table of functions
constexpr u32 kTable_BulletVisualEntity_ = game::exe::var::rdata::rdata_CE5B70;   // table of functions
constexpr u32 kText_A = game::exe::vtable::NoTable;   // "@$A"
constexpr u32 kText_AnimClass = game::exe::var::text::AnimClass;   // "AnimClass"
constexpr u32 kText_P_G = game::exe::var::text::P_G;   // "P(G"
inline s32& g_E18688 = global<s32>(game::exe::var::scene::animClassRegistry);
inline Ref<Object_7>& g_E188A8 = global<Ref<Object_7>>(game::exe::var::theGame);
inline float& g_F87574 = global<float>(game::exe::var::nowhere);
inline float& g_F87578 = global<float>(game::exe::var::data::data_F87578);
inline float& g_F8757C = global<float>(game::exe::var::data::data_F8757C);
namespace exe {
inline Ref<NamedClassBase>* LuaObject_Destruct(Word self, Word eax_) { return callWith<Ref<NamedClassBase>*>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline s32 LuaStateOwner_GetGlobals(Word self, Word a1) { return callVia<s32>(k3_00B67980, game::exe::fn::lua::globals, self, {a1}); }
inline float function_B6DC90(Word self, Word a1) { return callFloatVia(k3_00B6DC90, game::exe::fn::shared::fn_B6DC90, self, {a1}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, self, {a1, a2}); }
inline ClassEntity37* operator_new(Word a1) { return call<ClassEntity37*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 function_470F30(Word self) { return callVia<s32>(k3_00470F30, game::exe::fn::other::fn_470F30, self); }
inline Object_13* function_471210() { return callVia<Object_13*>(k3_00471210, game::exe::fn::other::fn_471210, 0); }
inline s32 function_4718B0(Word self, Word a1) { return callVia<s32>(k3_004718B0, game::exe::fn::other::fn_4718B0, self, {a1}); }
inline s32 function_471C50(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00471C50, game::exe::fn::other::fn_471C50, self, {a1, a2, a3, a4, a5}); }
inline Ref<NamedClassBase>* AnimClassRegistry_Index(Word self, Word a1) { return callVia<Ref<NamedClassBase>*>(k3_00471F60, game::exe::fn::models::BSP_AnimClassRegistry_Index, self, {a1}); }
inline Object_17* AnimClassRegistry_GetSingleton(Word self) { return callVia<Object_17*>(k3_00472200, game::exe::fn::models::BSP_AnimClassRegistry_GetSingleton, self); }
inline s32 Node_OrFlagsRecursive(Word self, Word a1) { return callVia<s32>(k3_00475E60, game::exe::fn::node::setFlags, self, {a1}); }
inline s32 ClassEntity_SetClass(Word self, Word a1) { return callVia<s32>(k3_0047B9E0, game::exe::fn::classEntity::setClass, self, {a1}); }
inline s32 SceneEntity_RefreshVisibilityFactor(Word self) { return callVia<s32>(k3_00484940, game::exe::fn::other::BSP_SceneEntity_RefreshVisibilityFactor, self); }
inline s32 NamedClassBase_Construct(Word self) { return callVia<s32>(k3_00489E60, game::exe::fn::other::NamedClassBase_Construct_00489E60, self); }
inline s32 ClassEntity37_ConstructBase(Word self) { return callVia<s32>(k3_00489F30, game::exe::fn::ship::createBuoy, self); }
inline s32 ClassEntity37_SEntityInitBase(Word self) { return callVia<s32>(k3_0048DBD0, game::exe::fn::app::BSP_ClassEntity37_SEntityInitBase, self); }
inline s32 SEntity_PushPending(Word self) { return callVia<s32>(k3_00926BE0, game::exe::fn::other::BSP_SEntity_PushPending, self); }
}
}
