#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "hb2abd0_types.h"

namespace game::hb2abd0 {
constexpr u32 kImport_GetCurrentThreadId = game::exe::var::import::kernel32_GetCurrentThreadId;   // import
constexpr u32 kImport_GetFocus = game::exe::var::import::user32_GetFocus;   // import
inline s32& g_CE2230 = global<s32>(game::exe::var::import::kernel32_Sleep);
inline u8& g_108D4B8 = global<u8>(game::exe::var::data::data_108D4B8);
inline u8& g_108D4B9 = global<u8>(game::exe::var::render::wasHung);
inline u32& g_108D4C4 = global<u32>(game::exe::var::data::data_108D4C4);
inline s32& g_108D4C8 = global<s32>(game::exe::var::data::data_108D4C8);
inline u8& g_108D6DC = global<u8>(game::exe::var::render::guardFlag);
inline Ref<Platform>& g_109CF04 = global<Ref<Platform>>(game::exe::var::application);
namespace exe {
inline s32 D3D9Renderer_RestoreDynamicBuffers(Word self) { return callVia<s32>(k3_00B1FD90, game::exe::fn::render::BSP_D3D9Renderer_RestoreDynamicBuffers, self); }
inline bool Platform_IsActiveAndFocused(Word self) { return callVia<bool>(k3_00B20C50, game::exe::fn::other::BSP_Platform_IsActiveAndFocused, self); }
inline s32 D3D9Renderer_ReleaseDynamicBuffersForReset(Word self) { return callVia<s32>(k3_00B237D0, game::exe::fn::render::BSP_D3D9Renderer_ReleaseDynamicBuffersForReset, self); }
inline s32 D3D9Renderer_RestoreResourcesAfterReset(Word self) { return callVia<s32>(k3_00B23B10, game::exe::fn::render::BSP_D3D9Renderer_RestoreResourcesAfterReset, self); }
inline s32 D3D9Renderer_SetRenderStateCached(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B24460, game::exe::fn::d3D9Renderer::setRenderStateCached, self, {a1, a2}); }
inline s32 D3D9Renderer_InitializeDefaultStates(Word self) { return callVia<s32>(k3_00B26170, game::exe::fn::render::BSP_D3D9Renderer_InitializeDefaultStates, self); }
inline s32 D3D9Renderer_ReleaseResourcesForReset(Word self) { return callVia<s32>(k3_00B262C0, game::exe::fn::render::BSP_D3D9Renderer_ReleaseResourcesForReset, self); }
inline s32 D3D9Renderer_RecreateDevice(Word self) { return callVia<s32>(k3_00B29670, game::exe::fn::render::recreate, self); }
inline u8 Renderer_EnterOptionalGuard(Word self) { return callVia<u8>(k3_00B33AD0, game::exe::fn::renderer::enterOptionalGuard, self); }
inline s32 Renderer_LeaveOptionalGuard(Word self, Word a1) { return callVia<s32>(k3_00B33B00, game::exe::fn::renderer::leaveOptionalGuard, self, {a1}); }
inline s32 Platform_GetWindow_Provisional(Word self) { return callVia<s32>(k3_00BEC230, game::exe::fn::application::window, self); }
}
}
