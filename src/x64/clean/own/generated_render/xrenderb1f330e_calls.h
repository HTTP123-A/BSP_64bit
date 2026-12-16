// xrenderb1f330e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrenderb1f330e_types.h"

namespace game::xrenderb1f330e {
constexpr u32 kImport_GetFocus = 0xCE2310;   // import
constexpr u32 kTable_FrameTargets = 0xD5E600;   // table of functions
constexpr u32 kTable_LogicalTextureBase = 0xCEB130;   // table of functions
constexpr u32 kTable_RenderCommandQueue = 0xD5E5F4;   // table of functions
constexpr u32 kTable_Viewport = 0xD5E5F8;   // table of functions
constexpr u32 kText_A = 0xCE3818;   // "@$A"
inline Ref<Object_26>& g_F8D394 = global<Ref<Object_26>>(0xF8D394);
inline s32& g_F8D440 = global<s32>(0xF8D440);
inline s32& g_108D5A0 = global<s32>(0x108D5A0);
inline u8& g_108D6DC = global<u8>(0x108D6DC);
namespace exe {
inline s32 RenderCommandPointers_Reserve(Word self, Word a1) { return call<s32>(0xB1C6C0, self, {a1}); }
inline s32 RenderCommandPointers_ResizeCleared(Word self, Word a1) { return call<s32>(0xB1CC80, self, {a1}); }
inline s32 RenderQueueRows_Resize(Word self, Word a1) { return callVia<s32>(k3_00B1E7F0, 0xB1E7F0, self, {a1}); }
inline s32 InstanceGroups_UploadAndQueue(Word self) { return call<s32>(0xB1E990, self); }
inline s32 RenderCommandQueue_Execute(Word self) { return call<s32>(0xB1EBE0, self); }
inline InstanceGroups* RenderCommand_Construct(Word self, Word a1, Word a2, Word a3) { return call<InstanceGroups*>(0xB1F170, self, {a1, a2, a3}); }
inline s32 FrameTargets_ReserveRecordStorage(Word self, Word a1) { return call<s32>(0xB1F970, self, {a1}); }
inline s32 FrameTargets_ResizeRecords(Word self, Word a1) { return callVia<s32>(k3_00B1F9F0, 0xB1F9F0, self, {a1}); }
inline s32 Renderer_SetOptionalSynchronization(Word a1) { return callVia<s32>(k3_00B33AA0, 0xB33AA0, 0, {a1}); }
inline s32 Renderer_LeaveOptionalGuard(Word self, Word a1) { return call<s32>(0xB33B00, self, {a1}); }
inline s32 RenderWorker_Start(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00B33BC0, 0xB33BC0, self, {a1, a2, a3}); }
inline s32 RefCounted_DestroyBase(Word self) { return callVia<s32>(k3_00BD30F0, 0xBD30F0, self); }
inline s32 operator_new(Word a1) { return call<s32>(0xBF55BE, 0, {a1}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
}
}
