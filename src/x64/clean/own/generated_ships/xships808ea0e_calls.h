// xships808ea0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships808ea0e_types.h"

namespace game::xships808ea0e {
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
constexpr u32 kTable_RepairZoneArea = game::exe::var::rdata::rdata_D09018;   // table of functions
constexpr u32 kTable_SensorClassRegistry = game::exe::var::rdata::rdata_D08FF4;   // table of functions
constexpr u32 kText_RepairZoneArea = game::exe::var::text::RepairZoneArea;   // "RepairZoneArea"
inline Ref<Object_1>& g_F874E4 = global<Ref<Object_1>>(game::exe::var::data::data_F874E4);
inline Ref<Object_18>& g_F874F0 = global<Ref<Object_18>>(game::exe::var::ship::zoneAround);
inline u32& g_F874F4 = global<u32>(game::exe::var::buoys::count);
inline u32& g_F874F8 = global<u32>(game::exe::var::data::data_F874F8);
inline s32& g_F89A0C = global<s32>(game::exe::var::planes::lowNumbers);
inline s32& g_F89A10 = global<s32>(game::exe::var::data::endOfFirstUnits);
inline Ref<Object_14>& g_F89A54 = global<Ref<Object_14>>(game::exe::var::data::firstUnitTable);
inline s32& g_F89A60 = global<s32>(game::exe::var::planes::highNumbers);
inline Ref<Object_13>& g_F89AA8 = global<Ref<Object_13>>(game::exe::var::data::secondUnitTable);
namespace exe {
inline s32 SingletonLifetime_Register(Word self, Word a1) { return callVia<s32>(k3_00BD0C30, game::exe::fn::scene::endSingleton, self, {a1}); }
inline Object_18* operator_new(Word a1) { return call<Object_18*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline Object_17* EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<Object_17*>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline SingletonLifetime* SingletonLifetime_GetManager() { return callVia<SingletonLifetime*>(k3_00415350, game::exe::fn::shared::getSingletons, 0); }
inline s32 CallbackOwner_Destroy(Word self) { return callVia<s32>(k3_00695870, game::exe::fn::observer::end, self); }
inline ScenePath* Entity_PathInterfaceForKind(Word self) { return callVia<ScenePath*>(k3_007AC9D0, game::exe::fn::entity::pathOf, self); }
inline Vec3* ScenePath_TransformPointToWorld(Word self, Word a1, Word a2) { return callVia<Vec3*>(k3_007AF800, game::exe::fn::planes::pointOfPath, self, {a1, a2}); }
inline s32 SceneProperty_GetStringValue(Word self) { return callVia<s32>(k3_008F0DF0, game::exe::fn::sceneProperty::getStringValue, self); }
inline SceneProperty* ScenePropertyBag_Find(Word self, Word a1) { return callVia<SceneProperty*>(k3_008F2260, game::exe::fn::scenePropertyBag::find, self, {a1}); }
inline Entity* EntityRegistry_FindEntityByName(Word self, Word a1) { return callVia<Entity*>(k3_00925A90, game::exe::fn::other::BSP_EntityRegistry_FindEntityByName, self, {a1}); }
}
}
