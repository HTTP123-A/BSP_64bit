// xships846320e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships846320e_types.h"

namespace game::xships846320e {
constexpr u32 kText_classid = game::exe::var::text::classid;   // "classid"
constexpr u32 kText_count = game::exe::var::text::count;   // "count"
constexpr u32 kText_stock = game::exe::var::text::stock;   // "stock"
inline Ref<Object_10>& g_E188A8 = global<Ref<Object_10>>(game::exe::var::theGame);
inline float& g_F87574 = global<float>(game::exe::var::nowhere);
inline float& g_F87578 = global<float>(game::exe::var::data::data_F87578);
inline float& g_F8757C = global<float>(game::exe::var::data::data_F8757C);
namespace exe {
inline s32 LuaObject_SetNewTableAtIndex(Word self, Word a1) { return callVia<s32>(k3_00B66670, game::exe::fn::mission::setTableAtIndex, self, {a1}); }
inline s32 LuaObject_SetNativeStringInteger(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67460, game::exe::fn::scriptArgs::setField, self, {a1, a2}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 LuaObject_GetByIndex(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67720, game::exe::fn::lua::byIndex, self, {a1, a2}); }
inline s32 LuaObject_NewTable(Word self, Word a1) { return callVia<s32>(k3_00B67930, game::exe::fn::luaObject::newTable, self, {a1}); }
inline char* SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<char*>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 Unit_GetPropertyReconLevel(Word self, Word a1, Word a2) { return callVia<s32>(k3_00779BB0, game::exe::fn::entity::property, self, {a1, a2}); }
inline s32 Entity_IssueCommand(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0077D600, game::exe::fn::unit::orderGiven, self, {a1, a2, a3}); }
inline Vec3* ScenePath_TransformPointToWorld(Word self, Word a1, Word a2) { return callVia<Vec3*>(k3_007AF800, game::exe::fn::planes::pointOfPath, self, {a1, a2}); }
inline s32 Shipyard_CreateLaunchedUnit(Word self, Word a1) { return callVia<s32>(k3_00844FC0, game::exe::fn::ships::BSP_Shipyard_CreateLaunchedUnit, self, {a1}); }
inline s32 UnitGameObject_TickAdvance(Word self, Word a1) { return callVia<s32>(k3_00953CC0, game::exe::fn::ship::stepShip, self, {a1}); }
}
}
