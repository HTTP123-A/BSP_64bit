// xships808ea0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships808ea0e_types.h"

namespace game::xships808ea0e {
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
constexpr u32 kTable_RepairZoneArea = 0xD09018;   // table of functions
constexpr u32 kTable_SensorClassRegistry = 0xD08FF4;   // table of functions
constexpr u32 kText_RepairZoneArea = 0xD09008;   // "RepairZoneArea"
inline Ref<Object_1>& g_F874E4 = global<Ref<Object_1>>(0xF874E4);
inline Ref<Object_18>& g_F874F0 = global<Ref<Object_18>>(0xF874F0);
inline u32& g_F874F4 = global<u32>(0xF874F4);
inline u32& g_F874F8 = global<u32>(0xF874F8);
inline s32& g_F89A0C = global<s32>(0xF89A0C);
inline s32& g_F89A10 = global<s32>(0xF89A10);
inline Ref<Object_14>& g_F89A54 = global<Ref<Object_14>>(0xF89A54);
inline s32& g_F89A60 = global<s32>(0xF89A60);
inline Ref<Object_13>& g_F89AA8 = global<Ref<Object_13>>(0xF89AA8);
namespace exe {
inline s32 SingletonLifetime_Register(Word self, Word a1) { return callVia<s32>(k3_00BD0C30, 0xBD0C30, self, {a1}); }
inline Object_18* operator_new(Word a1) { return call<Object_18*>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline Object_17* EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<Object_17*>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline SingletonLifetime* SingletonLifetime_GetManager() { return call<SingletonLifetime*>(0x415350, 0); }
inline s32 CallbackOwner_Destroy(Word self) { return call<s32>(0x695870, self); }
inline ScenePath* Entity_PathInterfaceForKind(Word self) { return callVia<ScenePath*>(k3_007AC9D0, 0x7AC9D0, self); }
inline Vec3* ScenePath_TransformPointToWorld(Word self, Word a1, Word a2) { return call<Vec3*>(0x7AF800, self, {a1, a2}); }
inline s32 SceneProperty_GetStringValue(Word self) { return callVia<s32>(k3_008F0DF0, 0x8F0DF0, self); }
inline SceneProperty* ScenePropertyBag_Find(Word self, Word a1) { return callVia<SceneProperty*>(k3_008F2260, 0x8F2260, self, {a1}); }
inline Entity* EntityRegistry_FindEntityByName(Word self, Word a1) { return callVia<Entity*>(k3_00925A90, 0x925A90, self, {a1}); }
}
}
