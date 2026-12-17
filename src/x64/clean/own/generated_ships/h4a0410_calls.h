#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h4a0410_types.h"

namespace game::h4a0410 {
constexpr u32 kFunction_List_Construct = game::exe::fn::shared::fn_48CE70;
constexpr u32 kFunction_List_Destruct = game::exe::fn::other::thunk_STL_List_Tidy_00485430;
constexpr u32 kTable_LandingTroops = game::exe::var::rdata::rdata_CE66E0;   // table of functions
constexpr u32 kTable_VehicleType = game::exe::var::rdata::rdata_CE6794;   // table of functions
constexpr u32 kText_ClassId = game::exe::var::text::ClassId;   // "ClassId"
constexpr u32 kText_ClassName = game::exe::var::text::ClassName;   // "ClassName"
constexpr u32 kText_Classes = game::exe::var::text::Classes;   // "Classes"
constexpr u32 kText_DieChance = game::exe::var::text::DieChance;   // "DieChance"
constexpr u32 kText_Distance = game::exe::var::text::Distance;   // "Distance"
constexpr u32 kText_FireMaxTime = game::exe::var::text::FireMaxTime;   // "FireMaxTime"
constexpr u32 kText_FireMinTime = game::exe::var::text::FireMinTime;   // "FireMinTime"
constexpr u32 kText_LandingTroopClass = game::exe::var::text::LandingTroopClass;   // "LandingTroopClass"
constexpr u32 kText_MaxDeflection = game::exe::var::text::MaxDeflection;   // "MaxDeflection"
constexpr u32 kText_RunMaxTime = game::exe::var::text::RunMaxTime;   // "RunMaxTime"
constexpr u32 kText_RunMinTime = game::exe::var::text::RunMinTime;   // "RunMinTime"
constexpr u32 kText_Soldier = game::exe::var::text::Soldier;   // "Soldier"
constexpr u32 kText_Speed = game::exe::var::text::Speed;   // "Speed"
constexpr u32 kText_Type = game::exe::var::planes::nameType;   // "Type"
constexpr u32 kText_Vehicle = game::exe::var::text::Vehicle;   // "Vehicle"
inline Ref<Game>& g_game = global<Ref<Game>>(game::exe::var::theGame);

namespace exe {
inline void Matrix_Copy4x4X87(Word self, Word from) { callVia<u32>(k3_004134F0, game::exe::fn::other::BSP_Matrix_Copy4x4X87, self, {from}); }
inline Matrix* Matrix_Multiply4x4(Word self, Word result, Word next) { return callVia<Matrix*>(k3_00413920, game::exe::fn::ship::multiplied, self, {result, next}); }
inline void EntityPose_RefreshWorld(Word self) { callVia<u32>(k3_00414DB0, game::exe::fn::entity::refreshWorld, self); }
inline void Aabb3_IncludePoint(Word self, Word point) { callVia<u32>(k3_00427D10, game::exe::fn::other::BSP_Aabb3_IncludePoint, self, {point}); }
inline u32 VehicleVisualClass_GetOrCreate(Word vehicleClass) { return callVia<u32>(k3_0047B3C0, game::exe::fn::other::BSP_VehicleVisualClass_GetOrCreate, vehicleClass); }
inline void PodPointerArray_Reserve(Word self, Word count) { callVia<u32>(k3_00482570, game::exe::fn::other::BSP_PodPointerArray_Reserve_00482570, self, {count}); }
inline void SoldierType_ConstructFromLua(Word self, Word visualClass, Word description) { callVia<u32>(k3_0048DC40, game::exe::fn::script::BSP_SoldierType_ConstructFromLua, self, {visualClass, description}); }
inline void ListChildNode_Construct(Word self, Word parent) { callVia<u32>(k3_00496920, game::exe::fn::other::BSP_ListChildNode_Construct, self, {parent}); }
inline u32 SoldierType_ConstructWithAnims(Word self, Word soldierClass, Word description) { return callVia<u32>(k3_0049FC80, game::exe::fn::models::BSP_SoldierType_ConstructWithAnims, self, {soldierClass, description}); }
inline u32 SoldierClass_GetOrLoad(Word name) { return callVia<u32>(k3_004B1400, game::exe::fn::other::SoldierClass_GetOrLoad_004B1400, name); }
inline Entity* PathObject_GetEntity(Word path) { return callVia<Entity*>(k3_007ACA30, game::exe::fn::other::BSP_PathObject_GetEntity, path); }
inline Vec3* ScenePath_TransformPointToWorld(Word self, Word result, Word index) { return callVia<Vec3*>(k3_007AF800, game::exe::fn::planes::pointOfPath, self, {result, index}); }
inline u32 VehicleClass_GetOrCreate(Word id, Word load) { return callRegistersVia<u32>(k3_00964790, game::exe::fn::unitClass::byNumber, id, load); }
inline void LuaObject_Construct(Word self) { callVia<u32>(k3_00B65F50, game::exe::fn::luaObject::construct, self); }
inline float LuaObject_GetNumber(Word self) { return callFloatVia(k3_00B66270, game::exe::fn::scriptArgs::toNumber, self); }
inline s32 LuaObject_GetInteger(Word self) { return callVia<s32>(k3_00B66290, game::exe::fn::scriptArgs::toInteger, self); }
inline const char* LuaObject_GetString(Word self) { return callVia<const char*>(k3_00B662B0, game::exe::fn::lua::text, self); }
inline bool LuaObject_IsUnbound(Word self, Word value) { return callVia<bool>(k3_00B66420, game::exe::fn::mission::pairsOver, self, {value}); }
inline void LuaObject_IterateFirst(Word self, Word key, Word value) { callVia<u32>(k3_00B67080, game::exe::fn::mission::firstPair, self, {key, value}); }
inline void LuaObject_IterateNext(Word self, Word key, Word value) { callVia<u32>(k3_00B67190, game::exe::fn::mission::nextPair, self, {key, value}); }
inline void LuaObject_Destruct(Word self) { callVia<u32>(k3_00B67700, game::exe::fn::lua::end, self); }
inline LuaObject* LuaObject_GetByIndex(Word self, Word result, Word index) { return callVia<LuaObject*>(k3_00B67720, game::exe::fn::lua::byIndex, self, {result, index}); }
inline LuaObject* LuaObject_GetByName(Word self, Word result, Word name) { return callVia<LuaObject*>(k3_00B67800, game::exe::fn::lua::byName, self, {result, name}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word result) { return callVia<LuaObject*>(k3_00B67980, game::exe::fn::lua::globals, self, {result}); }
inline void constructArray(Word items, Word size, Word count, Word construct, Word destruct) { call(game::exe::fn::other::fn_BF7CD1, 0, {items, size, count, construct, destruct}); }
inline s32 stricmp(Word a, Word b) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a, b}); }
}
}
