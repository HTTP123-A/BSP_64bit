// xrenderb1f330e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrenderb1f330e_types.h"

namespace game::xrenderb1f330e {
constexpr u32 kImport_GetFocus = game::exe::var::import::user32_GetFocus;   // import
constexpr u32 kTable_FrameTargets = game::exe::vtable::FrameTargets;   // table of functions
constexpr u32 kTable_LogicalTextureBase = game::exe::vtable::EffectsCounted;   // table of functions
constexpr u32 kTable_RenderCommandQueue = game::exe::var::rdata::rdata_D5E5F4;   // table of functions
constexpr u32 kTable_Viewport = game::exe::var::rdata::rdata_D5E5F8;   // table of functions
constexpr u32 kText_A = game::exe::vtable::NoTable;   // "@$A"
inline Ref<Object_26>& g_F8D394 = global<Ref<Object_26>>(game::exe::var::mission::renderer);
inline s32& g_F8D440 = global<s32>(game::exe::var::data::data_F8D440);
inline s32& g_108D5A0 = global<s32>(game::exe::var::data::data_108D5A0);
inline u8& g_108D6DC = global<u8>(game::exe::var::render::guardFlag);
namespace exe {
inline s32 RenderCommandPointers_Reserve(Word self, Word a1) { return callVia<s32>(k3_00B1C6C0, game::exe::fn::render::BSP_RenderCommandPointers_Reserve, self, {a1}); }
inline s32 RenderCommandPointers_ResizeCleared(Word self, Word a1) { return callVia<s32>(k3_00B1CC80, game::exe::fn::render::BSP_RenderCommandPointers_ResizeCleared, self, {a1}); }
inline s32 RenderQueueRows_Resize(Word self, Word a1) { return callVia<s32>(k3_00B1E7F0, game::exe::fn::render::BSP_RenderQueueRows_Resize, self, {a1}); }
inline s32 InstanceGroups_UploadAndQueue(Word self) { return callVia<s32>(k3_00B1E990, game::exe::fn::other::BSP_InstanceGroups_UploadAndQueue, self); }
inline s32 RenderCommandQueue_Execute(Word self) { return callVia<s32>(k3_00B1EBE0, game::exe::fn::render::drawQueue, self); }
inline InstanceGroups* RenderCommand_Construct(Word self, Word a1, Word a2, Word a3) { return callVia<InstanceGroups*>(k3_00B1F170, game::exe::fn::render::BSP_RenderCommand_Construct, self, {a1, a2, a3}); }
inline s32 FrameTargets_ReserveRecordStorage(Word self, Word a1) { return callVia<s32>(k3_00B1F970, game::exe::fn::ai::BSP_FrameTargets_ReserveRecordStorage, self, {a1}); }
inline s32 FrameTargets_ResizeRecords(Word self, Word a1) { return callVia<s32>(k3_00B1F9F0, game::exe::fn::ai::BSP_FrameTargets_ResizeRecords, self, {a1}); }
inline s32 Renderer_SetOptionalSynchronization(Word a1) { return callVia<s32>(k3_00B33AA0, game::exe::fn::render::BSP_Renderer_SetOptionalSynchronization, 0, {a1}); }
inline s32 Renderer_LeaveOptionalGuard(Word self, Word a1) { return callVia<s32>(k3_00B33B00, game::exe::fn::renderer::leaveOptionalGuard, self, {a1}); }
inline s32 RenderWorker_Start(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00B33BC0, game::exe::fn::render::BSP_RenderWorker_Start, self, {a1, a2, a3}); }
inline s32 RefCounted_DestroyBase(Word self) { return callVia<s32>(k3_00BD30F0, game::exe::fn::counted::end, self); }
inline s32 operator_new(Word a1) { return call<s32>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
}
}
