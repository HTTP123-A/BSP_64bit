#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h5a8600_types.h"

namespace game::h5a8600 {
constexpr u32 kTable_HudMapScreen = game::exe::var::rdata::inGameInterfaceScreenVtable;   // table of functions
constexpr u32 kTable_HudMapScreen_ = game::exe::var::rdata::mapSceneVtable;   // table of functions
constexpr u32 kTable_HudMapScreen__ = game::exe::var::rdata::mapObserverVtable;   // table of functions
constexpr u32 kText_BushGroup = game::exe::var::text::BushGroup;   // "BushGroup"
constexpr u32 kText_Terrain_Visibility_Group = game::exe::var::text::Terrain_Visibility_Group;   // "Terrain Visibility Group"
constexpr u32 kText_TreeGroup = game::exe::var::text::TreeGroup;   // "TreeGroup"
inline Ref<Object_21>& g_E188A8 = global<Ref<Object_21>>(game::exe::var::theGame);
namespace exe {
inline s32 GuiManager_RemoveAndDestroyPage(Word self, Word a1) { return callVia<s32>(k3_00AA31F0, game::exe::fn::gui::removePage, self, {a1}); }
inline Object_18* Node_GetNameHeader(Word self) { return callVia<Object_18*>(k3_00B6D800, game::exe::fn::node::nameOf, self); }
inline s32 Node_PropagateRootRegistration(Word self, Word a1) { return callVia<s32>(k3_00B6D890, game::exe::fn::ship::initModel, self, {a1}); }
inline s32 SceneNode_SetVisibilityFactor(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B6DA70, game::exe::fn::node::setVisibility, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BD1510, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, self, {a1, a2, a3}); }
inline Object_20* operator_new(Word a1) { return call<Object_20*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return callVia<GuiManager*>(k3_004C12B0, game::exe::fn::gui::managerOf, self); }
inline s32 FrontEndScreen_Destruct(Word self) { return callVia<s32>(k3_004F71A0, game::exe::fn::weaponGroups::endScreen, self); }
inline s32 function_538360(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00538360, game::exe::fn::other::fn_538360, self, {a1, a2, a3, a4, a5}); }
inline s32 PointerArray_Reserve(Word self, Word a1) { return callVia<s32>(k3_0059E5E0, game::exe::fn::other::BSP_PointerArray_Reserve, self, {a1}); }
inline s32 PointerArray_Resize(Word self, Word a1) { return callVia<s32>(k3_0059FCE0, game::exe::fn::other::BSP_PointerArray_Resize, self, {a1}); }
inline s32 function_5A5E40(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_005A5E40, game::exe::fn::other::fn_5A5E40, self, {a1, a2, a3, a4, a5}); }
inline s32 function_5A6350(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_005A6350, game::exe::fn::other::fn_5A6350, self, {a1, a2, a3, a4, a5}); }
inline s32 CallbackOwner_Destroy(Word self) { return callVia<s32>(k3_00695870, game::exe::fn::observer::end, self); }
inline s32 Simple3dScene_Destruct(Word self) { return callVia<s32>(k3_0093CC80, game::exe::fn::other::BSP_Simple3dScene_Destruct, self); }
}
}
