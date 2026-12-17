// xscript470820e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript470820e_types.h"

namespace game::xscript470820e {
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kTable_SoldierType = game::exe::var::rdata::rdata_CE66DC;   // table of functions
constexpr u32 kText_AirDrag = game::exe::var::text::AirDrag;   // "AirDrag"
constexpr u32 kText_BuoyClass_nil = game::exe::var::rdata::rdata_CE5E24;   // "BuoyClass=nil\n"
constexpr u32 kText_CloudClass_nil = game::exe::var::rdata::rdata_CE5FA0;   // "CloudClass=nil\n"
constexpr u32 kText_CloudType = game::exe::var::text::CloudType;   // "CloudType"
constexpr u32 kText_Damage = game::exe::var::text::Damage;   // "Damage"
constexpr u32 kText_Defence = game::exe::var::text::Defence;   // "Defence"
constexpr u32 kText_ExplosionEfx = game::exe::var::text::ExplosionEfx;   // "ExplosionEfx"
constexpr u32 kText_FakeEffects = game::exe::var::text::FakeEffects;   // "FakeEffects"
constexpr u32 kText_FakeFireEfx = game::exe::var::text::FakeFireEfx;   // "FakeFireEfx"
constexpr u32 kText_FireChance = game::exe::var::text::FireChance;   // "FireChance"
constexpr u32 kText_GravityMul = game::exe::var::text::GravityMul;   // "GravityMul"
constexpr u32 kText_MaxDistance = game::exe::var::text::MaxDistance;   // "MaxDistance"
constexpr u32 kText_MaxEntity = game::exe::var::text::MaxEntity;   // "MaxEntity"
constexpr u32 kText_MaxTime = game::exe::var::text::MaxTime;   // "MaxTime"
constexpr u32 kText_MaxinRow = game::exe::var::text::MaxinRow;   // "MaxinRow"
constexpr u32 kText_Mesh = game::exe::var::scene::textMesh;   // "Mesh"
constexpr u32 kText_MinDistance = game::exe::var::text::MinDistance;   // "MinDistance"
constexpr u32 kText_MinTime = game::exe::var::text::MinTime;   // "MinTime"
constexpr u32 kText_MininRow = game::exe::var::text::MininRow;   // "MininRow"
constexpr u32 kText_OutingDelay = game::exe::var::text::OutingDelay;   // "OutingDelay"
constexpr u32 kText_ParticleMultiplier = game::exe::var::text::ParticleMultiplier;   // "ParticleMultiplier"
constexpr u32 kText_PlanePartClass_nil = game::exe::var::rdata::rdata_CE6A78;   // "PlanePartClass=nil\n"
constexpr u32 kText_Radius = game::exe::var::text::Radius;   // "Radius"
constexpr u32 kText_RotationDecline = game::exe::var::text::RotationDecline;   // "RotationDecline"
constexpr u32 kText_RotationSpeed = game::exe::var::text::RotationSpeed;   // "RotationSpeed"
constexpr u32 kText_SmokeEfx = game::exe::var::text::SmokeEfx;   // "SmokeEfx"
constexpr u32 kText_StartVelocity = game::exe::var::text::StartVelocity;   // "StartVelocity"
constexpr u32 kText_StartVelocityAdd = game::exe::var::text::StartVelocityAdd;   // "StartVelocityAdd"
constexpr u32 kText_StartVelocityAngle = game::exe::var::text::StartVelocityAngle;   // "StartVelocityAngle"
constexpr u32 kText_StartVelocityDirAdd = game::exe::var::text::StartVelocityDirAdd;   // "StartVelocityDirAdd"
constexpr u32 kText_Texture = game::exe::var::text::Texture;   // "Texture"
constexpr u32 kText_TimeToLive = game::exe::var::text::TimeToLive;   // "TimeToLive"
constexpr u32 kText_WaterSplashEfx = game::exe::var::text::WaterSplashEfx;   // "WaterSplashEfx"
constexpr u32 kText_Weight = game::exe::var::text::Weight;   // "Weight"
constexpr u32 kText_fire = game::exe::var::text::fire;   // "fire"
inline s32& g_CE2220 = global<s32>(game::exe::var::imports::interlockedDecrement);
inline Ref<Object_2>& g_E188A8 = global<Ref<Object_2>>(game::exe::var::theGame);
namespace exe {
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, game::exe::fn::luaObject::construct, self); }
inline u8 LuaObject_IsNil(Word self) { return callVia<u8>(k3_00B65FB0, game::exe::fn::planes::luaIsNil, self); }
inline u8 LuaObject_IsTable(Word self) { return callVia<u8>(k3_00B661B0, game::exe::fn::luaObject::isTable, self); }
inline float LuaObject_GetNumber(Word self) { return callFloatVia(k3_00B66270, game::exe::fn::scriptArgs::toNumber, self); }
inline char* LuaObject_GetString(Word self) { return callVia<char*>(k3_00B662B0, game::exe::fn::lua::text, self); }
inline bool LuaReference_GetBooleanOrDefault(Word self, Word a1) { return callVia<bool>(k3_00B662F0, game::exe::fn::script::BSP_LuaReference_GetBooleanOrDefault, self, {a1}); }
inline float LuaReference_GetFloatOrDefault(Word self, Word a1) { return callFloatVia(k3_00B66330, game::exe::fn::luaReference::getFloatOrDefault, self, {a1}); }
inline char* LuaReference_GetIntegerOrDefault(Word self, Word a1) { return callVia<char*>(k3_00B66380, game::exe::fn::luaReference::getIntegerOrDefault, self, {a1}); }
inline u8 LuaObject_IsUnbound(Word a1) { return callVia<u8>(k3_00B66420, game::exe::fn::mission::pairsOver, 0, {a1}); }
inline s32 LuaObject_IterateFirst(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67080, game::exe::fn::mission::firstPair, self, {a1, a2}); }
inline s32 LuaObject_IterateNext(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67190, game::exe::fn::mission::nextPair, self, {a1, a2}); }
inline char* LuaObject_Destruct(Word self, Word eax_) { return callWith<char*>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline char* LuaObject_GetByIndex(Word self, Word a1, Word a2) { return callVia<char*>(k3_00B67720, game::exe::fn::lua::byIndex, self, {a1, a2}); }
inline char* LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<char*>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline s32 CloudManager_CreateCloudClass(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BBD6C0, game::exe::fn::ocean::BSP_CloudManager_CreateCloudClass, self, {a1, a2, a3}); }
inline CloudManager* Atmosphere_GetCloudManager(Word self) { return callVia<CloudManager*>(k3_00BBDDF0, game::exe::fn::ocean::BSP_Atmosphere_GetCloudManager, self); }
inline char* SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<char*>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline char* NativeString_Assign(Word self, Word a1) { return callVia<char*>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 LuaTable_CopyIntoPropertyBag(Word self, Word edx_) { return callRegistersVia<s32>(k3_0043D8F0, game::exe::fn::luaTable::copyIntoPropertyBag, self, edx_); }
inline s32 PodPointerArray_Reserve(Word self, Word a1) { return callVia<s32>(k3_00482510, game::exe::fn::other::BSP_PodPointerArray_Reserve_00482510, self, {a1}); }
inline Vec3* STL_inst(Word self, Word a1, Word a2) { return callVia<Vec3*>(k3_00484270, game::exe::fn::other::STL_inst_00484270, self, {a1, a2}); }
inline SoldierFakeEffect* SoldierFakeEffect_ConstructFromLua(Word self, Word a1) { return callVia<SoldierFakeEffect*>(k3_00487770, game::exe::fn::script::BSP_SoldierFakeEffect_ConstructFromLua, self, {a1}); }
inline s32 NamedClassBase_ReadLua(Word self, Word a1) { return callVia<s32>(k3_0048F670, game::exe::fn::script::NamedClassBase_ReadLua_0048F670, self, {a1}); }
inline s32 TrafficRecord_ApplyProperties(Word self, Word a1) { return callVia<s32>(k3_0049CF80, game::exe::fn::other::BSP_TrafficRecord_ApplyProperties, self, {a1}); }
inline s32 LuaMachine_RunString(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_006B8AD0, game::exe::fn::script::BSP_LuaMachine_RunString, self, {a1, a2, a3, a4}); }
inline s32 GameResource_LookupNamedPointGroup(Word self, Word a1, Word a2) { return callVia<s32>(k3_00718870, game::exe::fn::files::BSP_GameResource_LookupNamedPointGroup, self, {a1, a2}); }
inline GameResource* Resource_LoadWithGameFactory(Word self) { return callVia<GameResource*>(k3_007188A0, game::exe::fn::effect::load, self); }
inline Ref<Object_12>* EffectHandle_Acquire(Word self, Word edx_, Word a1) { return callRegistersVia<Ref<Object_12>*>(k3_00870CD0, game::exe::fn::units::effectByName, self, edx_, {a1}); }
inline s32 ScenePropertyBag_Construct(Word self, Word a1) { return callVia<s32>(k3_008F41A0, game::exe::fn::bag::make, self, {a1}); }
inline s32 ScenePropertyBag_DestroyOwnedRecords(Word self) { return callVia<s32>(k3_008F5410, game::exe::fn::bag::end, self); }
}
}
