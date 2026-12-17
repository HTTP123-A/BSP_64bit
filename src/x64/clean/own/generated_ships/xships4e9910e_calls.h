// xships4e9910e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships4e9910e_types.h"

namespace game::xships4e9910e {
constexpr u32 kText_Type = game::exe::var::planes::nameType;   // "Type"
inline Ref<Object_5>& g_E188A8 = global<Ref<Object_5>>(game::exe::var::theGame);
namespace exe {
inline LandingPoint* operator_new(Word a1) { return call<LandingPoint*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 SceneEntity_SetName(Word self, Word a1) { return callVia<s32>(k3_0048D6C0, game::exe::fn::other::BSP_SceneEntity_SetName, self, {a1}); }
inline Object_4* LandingPoint_ConstructBody(Word self, Word a1) { return callVia<Object_4*>(k3_004E9520, game::exe::fn::planes::BSP_LandingPoint_ConstructBody, self, {a1}); }
inline s32 SceneUnit_RegisterLaunchStock(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::other::BSP_SceneUnit_RegisterLaunchStock, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 SceneUnit_PlaceOrDefer(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_004F04C0, game::exe::fn::other::BSP_SceneUnit_PlaceOrDefer, self, edx_, {a1, a2}); }
inline s32 EntityNetworkId_FromNameStub(Word a1, Word a2) { return callVia<s32>(k3_006AF3D0, game::exe::fn::units::numberForName, 0, {a1, a2}); }
inline s32 Shipyard_RegisterStockFromProperties(Word self) { return callVia<s32>(k3_008433C0, game::exe::fn::ships::BSP_Shipyard_RegisterStockFromProperties, self); }
inline Object_9* StationaryClass_GetOrCreate(Word self) { return callVia<Object_9*>(k3_00851CB0, game::exe::fn::other::BSP_StationaryClass_GetOrCreate, self); }
inline s32 SceneProperty_GetStringValue(Word self) { return callVia<s32>(k3_008F0DF0, game::exe::fn::sceneProperty::getStringValue, self); }
inline SceneProperty* ScenePropertyBag_Find(Word self, Word a1) { return callVia<SceneProperty*>(k3_008F2260, game::exe::fn::scenePropertyBag::find, self, {a1}); }
}
}
