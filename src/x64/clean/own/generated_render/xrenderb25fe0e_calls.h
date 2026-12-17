// xrenderb25fe0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrenderb25fe0e_types.h"

namespace game::xrenderb25fe0e {
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
constexpr u32 kTable_RendererBase = game::exe::var::rdata::rdata_D5E76C;   // table of functions
constexpr u32 kTable_RendererBase_ = game::exe::var::rdata::rdata_D5E628;   // table of functions
constexpr u32 kTable_RendererRecordGuard = game::exe::var::rdata::rdata_D5E60C;   // table of functions
constexpr u32 kTable_RendererSingletonSubobject = game::exe::var::rdata::rdata_D5E610;   // table of functions
constexpr u32 kText_A = game::exe::vtable::NoTable;   // "@$A"
constexpr u32 kText_Texture_db = game::exe::var::text::Texture_db;   // "Texture db {"
inline s32& g_CE2220 = global<s32>(game::exe::var::imports::interlockedDecrement);
inline s32& g_CE2274 = global<s32>(game::exe::var::import::kernel32_OutputDebugStringA);
inline s32& g_F8D394 = global<s32>(game::exe::var::mission::renderer);
inline s32& g_108D5A0 = global<s32>(game::exe::var::data::data_108D5A0);
inline u8& g_108D6DC = global<u8>(game::exe::var::render::guardFlag);
namespace exe {
inline s32 D3D9Renderer_BindPixelShader(Word self, Word a1) { return callVia<s32>(k3_00B21C20, game::exe::fn::render::BSP_D3D9Renderer_BindPixelShader, self, {a1}); }
inline s32 D3D9Renderer_BindVertexShader(Word self, Word a1) { return callVia<s32>(k3_00B21D10, game::exe::fn::render::BSP_D3D9Renderer_BindVertexShader, self, {a1}); }
inline s32 D3D9Renderer_SetRenderStateCached(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B24460, game::exe::fn::d3D9Renderer::setRenderStateCached, self, {a1, a2}); }
inline s32 FUN(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00B24510, game::exe::fn::other::fn_B24510, self, {a1, a2, a3}); }
inline s32 D3D9Renderer_SetSamplerStateCached(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00B24610, game::exe::fn::d3D9Renderer::setSamplerStateCached, self, {a1, a2, a3}); }
inline s32 RendererSingletonSubobject_Construct(Word self) { return callVia<s32>(k3_00B25F40, game::exe::fn::render::BSP_RendererSingletonSubobject_Construct, self); }
inline s32 RendererSingletonSubobject_Destroy(Word self) { return callVia<s32>(k3_00B25FE0, game::exe::fn::render::BSP_RendererSingletonSubobject_Destroy, self); }
inline s32 RendererBase_ScalarDelete(Word self, Word a1) { return callVia<s32>(k3_00B28540, game::exe::fn::render::BSP_RendererBase_ScalarDelete, self, {a1}); }
inline s32 RendererPrimaryBase_Construct(Word self) { return callVia<s32>(k3_00B33A70, game::exe::fn::render::BSP_RendererPrimaryBase_Construct, self); }
inline u8 Renderer_EnterOptionalGuard(Word self) { return callVia<u8>(k3_00B33AD0, game::exe::fn::renderer::enterOptionalGuard, self); }
inline s32 Renderer_LeaveOptionalGuard(Word self, Word a1) { return callVia<s32>(k3_00B33B00, game::exe::fn::renderer::leaveOptionalGuard, self, {a1}); }
inline s32 RendererPrimaryBase_Destroy(Word self) { return callVia<s32>(k3_00B33D90, game::exe::fn::render::BSP_RendererPrimaryBase_Destroy, self); }
inline s32 Camera_GetViewMatrix(Word self) { return callVia<s32>(k3_00B6FCB0, game::exe::fn::cameraInput::viewOfCamera, self); }
inline s32 Camera_GetProjectionMatrix(Word self) { return callVia<s32>(k3_00B6FCF0, game::exe::fn::render::projection, self); }
inline s32 SingletonLifetime_Unregister(Word self, Word a1) { return callVia<s32>(k3_00BCFCA0, game::exe::fn::shared::forgetSingleton, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline SingletonLifetime* SingletonLifetime_GetManager() { return callVia<SingletonLifetime*>(k3_00415350, game::exe::fn::shared::getSingletons, 0); }
inline s32 CriticalSection_DestroyOwned(Word self) { return callVia<s32>(k3_0041CC80, game::exe::fn::effects::endLock, self); }
}
}
