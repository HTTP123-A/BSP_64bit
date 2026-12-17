// xships6acb40e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships6acb40e_types.h"

namespace game::xships6acb40e {
constexpr u32 kTable_LandingPoint = game::exe::var::rdata::rdata_CE90E0;   // table of functions
constexpr u32 kTable_LandingPoint_ = game::exe::var::rdata::rdata_CE90C4;   // table of functions
constexpr u32 kTable_LandingPoint__ = game::exe::var::rdata::rdata_CE90BC;   // table of functions
constexpr u32 kTable_LandingPoint___ = game::exe::var::rdata::rdata_CE90B8;   // table of functions
constexpr u32 kTable_LandingSlotMessage = game::exe::var::rdata::rdata_CF8610;   // table of functions
constexpr u32 kTable_ObserverHandle = game::exe::vtable::EntityWatcher;   // table of functions
constexpr u32 kText_Path = game::exe::var::text::Path;   // "Path"
constexpr u32 kText_PathEndZ = game::exe::var::text::PathEndZ;   // "PathEndZ"
constexpr u32 kText_PathEnemy = game::exe::var::text::PathEnemy;   // "PathEnemy"
constexpr u32 kText_PathEnemyEndZ = game::exe::var::text::PathEnemyEndZ;   // "PathEnemyEndZ"
constexpr u32 kText_Paths = game::exe::var::text::Paths;   // "Paths"
inline Ref<Object_13>& g_E188A8 = global<Ref<Object_13>>(game::exe::var::theGame);
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_FromInt(Word self, Word a1) { return callVia<s32>(k3_004260B0, game::exe::fn::other::BSP_NativeString_FromInt, self, {a1}); }
inline s32 NativeString_Concat(Word self, Word a1, Word a2) { return callVia<s32>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_006952A0, game::exe::fn::entity::watchEnds, self, edx_); }
inline s32 CallbackOwner_Destroy(Word self) { return callVia<s32>(k3_00695870, game::exe::fn::observer::end, self); }
inline s32 STL_List_PushBack(Word self, Word a1) { return callVia<s32>(k3_006ACD80, game::exe::fn::other::STL_List_PushBack_006acd80, self, {a1}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, game::exe::fn::message::construct, self, {a1}); }
inline s32 SceneProperty_GetStringValue(Word self) { return callVia<s32>(k3_008F0DF0, game::exe::fn::sceneProperty::getStringValue, self); }
inline SceneProperty* ScenePropertyBag_Find(Word self, Word a1) { return callVia<SceneProperty*>(k3_008F2260, game::exe::fn::scenePropertyBag::find, self, {a1}); }
inline Object_12* EntityRegistry_FindEntityByName(Word self, Word a1) { return callVia<Object_12*>(k3_00925A90, game::exe::fn::other::BSP_EntityRegistry_FindEntityByName, self, {a1}); }
inline s32 GameEntity_Destruct(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::units::endEntity, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 SEntity_DefaultInitSlotA4(Word self) { return callVia<s32>(k3_009295B0, game::exe::fn::app::SEntity_DefaultInitSlotA4, self); }
inline s32 VehicleClass_GetRegistryId(Word self) { return callVia<s32>(k3_0095B9C0, game::exe::fn::other::BSP_VehicleClass_GetRegistryId, self); }
}
}
