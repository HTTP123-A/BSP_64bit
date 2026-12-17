// xeffects729420e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xeffects729420e_types.h"

namespace game::xeffects729420e {
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kTable_DecalListCFF230 = game::exe::var::rdata::decalListVtable;   // table of functions
constexpr u32 kTable_DecalSystem = game::exe::var::rdata::rdata_CFF2A0;   // table of functions
constexpr u32 kText_A = game::exe::vtable::NoTable;   // "@$A"
constexpr u32 kText_Decals = game::exe::var::text::Decals;   // "Decals"
constexpr u32 kText_FadeOutTime = game::exe::var::text::FadeOutTime;   // "FadeOutTime"
constexpr u32 kText_LifeTime = game::exe::var::text::LifeTime;   // "LifeTime"
constexpr u32 kText_Maxnum = game::exe::var::text::Maxnum;   // "Maxnum"
constexpr u32 kText_Radius = game::exe::var::text::Radius;   // "Radius"
constexpr u32 kText_Shader = game::exe::var::text::Shader;   // "Shader"
constexpr u32 kText_Size = game::exe::var::text::Size;   // "Size"
constexpr u32 kText_Texture = game::exe::var::text::Texture;   // "Texture"
constexpr u32 kText_cDecalList_AddDecal = game::exe::var::text::cDecalList_AddDecal;   // "cDecalList::AddDecal"
constexpr u32 kText_cDecalManager_Update = game::exe::var::text::cDecalManager_Update;   // "cDecalManager::Update"
constexpr u32 kText_decal_mvfm = game::exe::var::text::decal_mvfm;   // "decal.mvfm"
constexpr u32 kText_scripts_datatables_decals_lua = game::exe::var::text::scripts_datatables_decals_lua;   // "scripts/datatables/decals.lua"
inline s32& g_CE2220 = global<s32>(game::exe::var::imports::interlockedDecrement);
inline s32& g_E1AEA4 = global<s32>(game::exe::var::data::data_E1AEA4);
inline u8& g_E1AEA8 = global<u8>(game::exe::var::data::data_E1AEA8);
inline s32& g_E1AEAC = global<s32>(game::exe::var::data::data_E1AEAC);
inline u8& g_E1AEB0 = global<u8>(game::exe::var::data::data_E1AEB0);
inline Ref<Object_33>& g_F8D394 = global<Ref<Object_33>>(game::exe::var::mission::renderer);
inline s32& g_108FF50 = global<s32>(game::exe::var::data::lightLockSlot);
namespace exe {
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, game::exe::fn::luaObject::construct, self); }
inline bool LuaObject_IsString(Word self) { return callVia<bool>(k3_00B660A0, game::exe::fn::script::BSP_LuaObject_IsString, self); }
inline float LuaObject_GetNumber(Word self) { return callFloatVia(k3_00B66270, game::exe::fn::scriptArgs::toNumber, self); }
inline LuaObject* LuaObject_GetInteger(Word self) { return callVia<LuaObject*>(k3_00B66290, game::exe::fn::scriptArgs::toInteger, self); }
inline DecalDefinition* LuaObject_GetString(Word self) { return callVia<DecalDefinition*>(k3_00B662B0, game::exe::fn::lua::text, self); }
inline u8 LuaObject_IsUnbound(Word a1) { return callVia<u8>(k3_00B66420, game::exe::fn::mission::pairsOver, 0, {a1}); }
inline s32 LuaStateOwner_Close(Word self) { return callVia<s32>(k3_00B669A0, game::exe::fn::mission::endScripts, self); }
inline s32 LuaStateOwner_Construct(Word self) { return callVia<s32>(k3_00B66BD0, game::exe::fn::mission::constructScripts, self); }
inline s32 LuaObject_IterateFirst(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67080, game::exe::fn::mission::firstPair, self, {a1, a2}); }
inline s32 LuaObject_IterateNext(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67190, game::exe::fn::mission::nextPair, self, {a1, a2}); }
inline LuaObject* LuaObject_Destruct(Word self, Word eax_) { return callWith<LuaObject*>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return callVia<LuaObject*>(k3_00B67980, game::exe::fn::lua::globals, self, {a1}); }
inline s32 LuaStateOwner_RunScriptWithOverrides(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B69D40, game::exe::fn::mission::runFile, self, {a1, a2}); }
inline s32 LuaStateOwner_Open(Word self, Word a1) { return callVia<s32>(k3_00B6A020, game::exe::fn::mission::openScripts, self, {a1}); }
inline s32 Transform_RefreshWorldMatrix(Word self) { return callVia<s32>(k3_00B6DB70, game::exe::fn::node::refreshWorld, self); }
inline s32 RefChain_UnlinkAndRelease(Word self, Word a1) { return callVia<s32>(k3_00B85B30, game::exe::fn::other::BSP_RefChain_UnlinkAndRelease, self, {a1}); }
inline char* SizedStoragePool_AllocateBlock(Word self, Word a1, Word a2) { return callVia<char*>(k3_00BD1120, game::exe::fn::other::BSP_SizedStoragePool_AllocateBlock, self, {a1, a2}); }
inline char* SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<char*>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 RefCounted_DestroyBase(Word self) { return callVia<s32>(k3_00BD30F0, game::exe::fn::counted::end, self); }
inline s32 free_BF65AC(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 Matrix_Multiply4x4(Word self, Word a1, Word a2) { return callVia<s32>(k3_00413920, game::exe::fn::ship::multiplied, self, {a1, a2}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 RetainedReference_Assign(Word self, Word a1) { return callVia<s32>(k3_004845D0, game::exe::fn::effect::keepEffect, self, {a1}); }
inline Object_27* EffectReference_AdoptWithoutRetain(Word self, Word a1) { return callVia<Object_27*>(k3_00484620, game::exe::fn::other::BSP_EffectReference_AdoptWithoutRetain, self, {a1}); }
inline s32 DecalRecordVector_Reserve(Word self, Word a1) { return callVia<s32>(k3_0073E9A0, game::exe::fn::effects::BSP_DecalRecordVector_Reserve, self, {a1}); }
inline s32 NativeDwordVector_Resize_73EA40(Word self, Word a1) { return callVia<s32>(k3_0073EA40, game::exe::fn::other::BSP_NativeDwordVector_Resize_0073ea40, self, {a1}); }
inline s32 DecalSystem_BaseCtor(Word self) { return callVia<s32>(k3_0073FA70, game::exe::fn::effects::BSP_DecalSystem_BaseCtor, self); }
inline s32 DecalManager_Destruct(Word self) { return callVia<s32>(k3_0073FB10, game::exe::fn::effects::BSP_DecalManager_Destruct, self); }
inline s32 NativeDwordVector_Resize(Word self, Word a1) { return callVia<s32>(k3_0073FC70, game::exe::fn::other::BSP_NativeDwordVector_Resize_0073fc70, self, {a1}); }
inline s32 DecalRecordVector_Resize(Word self, Word a1) { return callVia<s32>(k3_0073FD00, game::exe::fn::effects::BSP_DecalRecordVector_Resize, self, {a1}); }
inline s32 RefPairHolder_ReleaseAll(Word self) { return callVia<s32>(k3_007401B0, game::exe::fn::other::BSP_RefPairHolder_ReleaseAll, self); }
inline DecalDefinition* DecalDefinition_Ctor(Word self) { return callVia<DecalDefinition*>(k3_00740410, game::exe::fn::effects::BSP_DecalDefinition_Ctor, self); }
inline s32 function_744C40(Word self, Word a1) { return callVia<s32>(k3_00744C40, game::exe::fn::effects::fn_744C40, self, {a1}); }
inline s32 LandFort_SetEffectAnchor(Word self, Word a1) { return callVia<s32>(k3_00745130, game::exe::fn::landFort::setEffectAnchor, self, {a1}); }
inline s32 PointEffect_StopChildren(Word self) { return callVia<s32>(k3_00867B10, game::exe::fn::pointEffect::stopAllParts, self); }
inline Ref<LandFort>* PointEffect_CreateWithParentMatrix(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5) { return callRegistersVia<Ref<LandFort>*>(k3_008687C0, game::exe::fn::effect::startOnNode, self, edx_, {a1, a2, a3, a4, a5}); }
inline s32 PointEffect_Create(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5) { return callRegistersVia<s32>(k3_008689C0, game::exe::fn::planes::effectOnPart, self, edx_, {a1, a2, a3, a4, a5}); }
inline s32 Unit_ReleaseEffects(Word self) { return callVia<s32>(k3_0095D400, game::exe::fn::planes::releaseUnitEffects, self); }
}
}
