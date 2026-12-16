#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h4a0410_types.h"

namespace game::h4a0410 {
constexpr u32 kFunction_List_Construct = 0x48CE70;
constexpr u32 kFunction_List_Destruct = 0x488430;
constexpr u32 kTable_LandingTroops = 0xCE66E0;   // table of functions
constexpr u32 kTable_VehicleType = 0xCE6794;   // table of functions
constexpr u32 kText_ClassId = 0xCE6920;   // "ClassId"
constexpr u32 kText_ClassName = 0xCE6930;   // "ClassName"
constexpr u32 kText_Classes = 0xCE6944;   // "Classes"
constexpr u32 kText_DieChance = 0xCE694C;   // "DieChance"
constexpr u32 kText_Distance = 0xCE6988;   // "Distance"
constexpr u32 kText_FireMaxTime = 0xCE6958;   // "FireMaxTime"
constexpr u32 kText_FireMinTime = 0xCE6964;   // "FireMinTime"
constexpr u32 kText_LandingTroopClass = 0xCE69AC;   // "LandingTroopClass"
constexpr u32 kText_MaxDeflection = 0xCE6994;   // "MaxDeflection"
constexpr u32 kText_RunMaxTime = 0xCE6970;   // "RunMaxTime"
constexpr u32 kText_RunMinTime = 0xCE697C;   // "RunMinTime"
constexpr u32 kText_Soldier = 0xCE693C;   // "Soldier"
constexpr u32 kText_Speed = 0xCE69A4;   // "Speed"
constexpr u32 kText_Type = 0xCE4780;   // "Type"
constexpr u32 kText_Vehicle = 0xCE6928;   // "Vehicle"
inline Ref<Game>& g_game = global<Ref<Game>>(0xE188A8);

namespace exe {
inline void Matrix_Copy4x4X87(Word self, Word from) { call(0x4134F0, self, {from}); }
inline Matrix* Matrix_Multiply4x4(Word self, Word result, Word next) { return call<Matrix*>(0x413920, self, {result, next}); }
inline void EntityPose_RefreshWorld(Word self) { call(0x414DB0, self); }
inline void Aabb3_IncludePoint(Word self, Word point) { call(0x427D10, self, {point}); }
inline u32 VehicleVisualClass_GetOrCreate(Word vehicleClass) { return callVia<u32>(k3_0047B3C0, 0x47B3C0, vehicleClass); }
inline void PodPointerArray_Reserve(Word self, Word count) { call(0x482570, self, {count}); }
inline void SoldierType_ConstructFromLua(Word self, Word visualClass, Word description) { call(0x48DC40, self, {visualClass, description}); }
inline void ListChildNode_Construct(Word self, Word parent) { callVia<u32>(k3_00496920, 0x496920, self, {parent}); }
inline u32 SoldierType_ConstructWithAnims(Word self, Word soldierClass, Word description) { return call<u32>(0x49FC80, self, {soldierClass, description}); }
inline u32 SoldierClass_GetOrLoad(Word name) { return callVia<u32>(k3_004B1400, 0x4B1400, name); }
inline Entity* PathObject_GetEntity(Word path) { return call<Entity*>(0x7ACA30, path); }
inline Vec3* ScenePath_TransformPointToWorld(Word self, Word result, Word index) { return call<Vec3*>(0x7AF800, self, {result, index}); }
inline u32 VehicleClass_GetOrCreate(Word id, Word load) { return callRegisters<u32>(0x964790, id, load); }
inline void LuaObject_Construct(Word self) { callVia<u32>(k3_00B65F50, 0xB65F50, self); }
inline float LuaObject_GetNumber(Word self) { return callFloat(0xB66270, self); }
inline s32 LuaObject_GetInteger(Word self) { return call<s32>(0xB66290, self); }
inline const char* LuaObject_GetString(Word self) { return call<const char*>(0xB662B0, self); }
inline bool LuaObject_IsUnbound(Word self, Word value) { return callVia<bool>(k3_00B66420, 0xB66420, self, {value}); }
inline void LuaObject_IterateFirst(Word self, Word key, Word value) { callVia<u32>(k3_00B67080, 0xB67080, self, {key, value}); }
inline void LuaObject_IterateNext(Word self, Word key, Word value) { call(0xB67190, self, {key, value}); }
inline void LuaObject_Destruct(Word self) { call(0xB67700, self); }
inline LuaObject* LuaObject_GetByIndex(Word self, Word result, Word index) { return call<LuaObject*>(0xB67720, self, {result, index}); }
inline LuaObject* LuaObject_GetByName(Word self, Word result, Word name) { return call<LuaObject*>(0xB67800, self, {result, name}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word result) { return call<LuaObject*>(0xB67980, self, {result}); }
inline void constructArray(Word items, Word size, Word count, Word construct, Word destruct) { call(0xBF7CD1, 0, {items, size, count, construct, destruct}); }
inline s32 stricmp(Word a, Word b) { return call<s32>(0xBF7FBF, 0, {a, b}); }
}
}
