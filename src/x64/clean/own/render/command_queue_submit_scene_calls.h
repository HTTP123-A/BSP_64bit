#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "command_queue_submit_scene_types.h"

namespace game::render_command_queue_submit_scene {

namespace exe {
inline s32 RenderCommandPointers_Reserve(Word self, Word a1) { return callVia<s32>(k3_00B1C6C0, game::exe::fn::render::BSP_RenderCommandPointers_Reserve, self, {a1}); }
inline s32 InstanceGroups_UploadAndQueue(Word self) { return callVia<s32>(k3_00B1E990, game::exe::fn::other::BSP_InstanceGroups_UploadAndQueue, self); }
inline InstanceGroups* RenderCommand_Construct(Word self, Word a1, Word a2, Word a3) { return callVia<InstanceGroups*>(k3_00B1F170, game::exe::fn::render::BSP_RenderCommand_Construct, self, {a1, a2, a3}); }
inline s32 Scene_TraverseVisibleNodes(Word self, Word a1) { return callVia<s32>(k3_00B72190, game::exe::fn::other::BSP_Scene_TraverseVisibleNodes, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BD1510, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, self, {a1, a2, a3}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
}
}
