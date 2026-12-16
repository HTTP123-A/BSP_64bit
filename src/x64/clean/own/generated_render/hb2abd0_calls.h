#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "hb2abd0_types.h"

namespace game::hb2abd0 {
constexpr u32 kImport_GetCurrentThreadId = 0xCE223C;   // import
constexpr u32 kImport_GetFocus = 0xCE2310;   // import
inline s32& g_CE2230 = global<s32>(0xCE2230);
inline u8& g_108D4B8 = global<u8>(0x108D4B8);
inline u8& g_108D4B9 = global<u8>(0x108D4B9);
inline u32& g_108D4C4 = global<u32>(0x108D4C4);
inline s32& g_108D4C8 = global<s32>(0x108D4C8);
inline u8& g_108D6DC = global<u8>(0x108D6DC);
inline Ref<Platform>& g_109CF04 = global<Ref<Platform>>(0x109CF04);
namespace exe {
inline s32 D3D9Renderer_RestoreDynamicBuffers(Word self) { return call<s32>(0xB1FD90, self); }
inline bool Platform_IsActiveAndFocused(Word self) { return callVia<bool>(k3_00B20C50, 0xB20C50, self); }
inline s32 D3D9Renderer_ReleaseDynamicBuffersForReset(Word self) { return callVia<s32>(k3_00B237D0, 0xB237D0, self); }
inline s32 D3D9Renderer_RestoreResourcesAfterReset(Word self) { return callVia<s32>(k3_00B23B10, 0xB23B10, self); }
inline s32 D3D9Renderer_SetRenderStateCached(Word self, Word a1, Word a2) { return call<s32>(0xB24460, self, {a1, a2}); }
inline s32 D3D9Renderer_InitializeDefaultStates(Word self) { return callVia<s32>(k3_00B26170, 0xB26170, self); }
inline s32 D3D9Renderer_ReleaseResourcesForReset(Word self) { return call<s32>(0xB262C0, self); }
inline s32 D3D9Renderer_RecreateDevice(Word self) { return callVia<s32>(k3_00B29670, 0xB29670, self); }
inline u8 Renderer_EnterOptionalGuard(Word self) { return callVia<u8>(k3_00B33AD0, 0xB33AD0, self); }
inline s32 Renderer_LeaveOptionalGuard(Word self, Word a1) { return call<s32>(0xB33B00, self, {a1}); }
inline s32 Platform_GetWindow_Provisional(Word self) { return call<s32>(0xBEC230, self); }
}
}
