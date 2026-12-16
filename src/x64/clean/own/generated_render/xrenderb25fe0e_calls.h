// xrenderb25fe0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrenderb25fe0e_types.h"

namespace game::xrenderb25fe0e {
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
constexpr u32 kTable_RendererBase = 0xD5E76C;   // table of functions
constexpr u32 kTable_RendererBase_ = 0xD5E628;   // table of functions
constexpr u32 kTable_RendererRecordGuard = 0xD5E60C;   // table of functions
constexpr u32 kTable_RendererSingletonSubobject = 0xD5E610;   // table of functions
constexpr u32 kText_A = 0xCE3818;   // "@$A"
constexpr u32 kText_Texture_db = 0xD5E618;   // "Texture db {"
inline s32& g_CE2220 = global<s32>(0xCE2220);
inline s32& g_CE2274 = global<s32>(0xCE2274);
inline s32& g_F8D394 = global<s32>(0xF8D394);
inline s32& g_108D5A0 = global<s32>(0x108D5A0);
inline u8& g_108D6DC = global<u8>(0x108D6DC);
namespace exe {
inline s32 D3D9Renderer_BindPixelShader(Word self, Word a1) { return call<s32>(0xB21C20, self, {a1}); }
inline s32 D3D9Renderer_BindVertexShader(Word self, Word a1) { return call<s32>(0xB21D10, self, {a1}); }
inline s32 D3D9Renderer_SetRenderStateCached(Word self, Word a1, Word a2) { return call<s32>(0xB24460, self, {a1, a2}); }
inline s32 FUN(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00B24510, 0xB24510, self, {a1, a2, a3}); }
inline s32 D3D9Renderer_SetSamplerStateCached(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xB24610, self, {a1, a2, a3}); }
inline s32 RendererSingletonSubobject_Construct(Word self) { return callVia<s32>(k3_00B25F40, 0xB25F40, self); }
inline s32 RendererSingletonSubobject_Destroy(Word self) { return call<s32>(0xB25FE0, self); }
inline s32 RendererBase_ScalarDelete(Word self, Word a1) { return call<s32>(0xB28540, self, {a1}); }
inline s32 RendererPrimaryBase_Construct(Word self) { return callVia<s32>(k3_00B33A70, 0xB33A70, self); }
inline u8 Renderer_EnterOptionalGuard(Word self) { return callVia<u8>(k3_00B33AD0, 0xB33AD0, self); }
inline s32 Renderer_LeaveOptionalGuard(Word self, Word a1) { return call<s32>(0xB33B00, self, {a1}); }
inline s32 RendererPrimaryBase_Destroy(Word self) { return callVia<s32>(k3_00B33D90, 0xB33D90, self); }
inline s32 Camera_GetViewMatrix(Word self) { return call<s32>(0xB6FCB0, self); }
inline s32 Camera_GetProjectionMatrix(Word self) { return callVia<s32>(k3_00B6FCF0, 0xB6FCF0, self); }
inline s32 SingletonLifetime_Unregister(Word self, Word a1) { return callVia<s32>(k3_00BCFCA0, 0xBCFCA0, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline SingletonLifetime* SingletonLifetime_GetManager() { return call<SingletonLifetime*>(0x415350, 0); }
inline s32 CriticalSection_DestroyOwned(Word self) { return callVia<s32>(k3_0041CC80, 0x41CC80, self); }
}
}
