#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "award_tracker_drop_mission_seen_hint_types.h"

namespace game::menu_award_tracker_drop_mission_seen_hint {

namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BD1510, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, self, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline Object_5* PooledStringList_AllocateSentinel() { return callVia<Object_5*>(k3_004C3020, game::exe::fn::other::BSP_PooledStringList_AllocateSentinel, 0); }
inline Object_7* NativeRenderResourceAliasNode_AllocateCopy(Word a1, Word a2, Word a3) { return callVia<Object_7*>(k3_004CE6F0, game::exe::fn::render::BSP_NativeRenderResourceAliasNode_AllocateCopy, 0, {a1, a2, a3}); }
inline s32 NativeAliasList_GrowCount(Word self, Word a1) { return callVia<s32>(k3_004CE780, game::exe::fn::other::BSP_NativeAliasList_GrowCount, self, {a1}); }
inline s32 PooledStringList_ClearStorage(Word self) { return callVia<s32>(k3_004D05E0, game::exe::fn::other::BSP_PooledStringList_ClearStorage, self); }
inline s32 RenderAliasList_InsertRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return callVia<s32>(k3_004D26A0, game::exe::fn::render::BSP_RenderAliasList_InsertRange, self, {a1, a2, a3, a4, a5, a6, a7}); }
}
}
