// xrenderb229d0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrenderb229d0e_types.h"

namespace game::xrenderb229d0e {
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
constexpr u32 kTable_RendererRecordGuard = game::exe::var::rdata::rdata_D5E60C;   // table of functions
constexpr u32 kTable_RendererSingletonSubobject = game::exe::var::rdata::rdata_D5E610;   // table of functions
inline Ref<Renderer>& g_F8D394 = global<Ref<Renderer>>(game::exe::var::mission::renderer);
inline u8& g_108D6DC = global<u8>(game::exe::var::render::guardFlag);
namespace exe {
inline s32 RendererRecords20_Reserve(Word self, Word a1) { return callVia<s32>(k3_00B22940, game::exe::fn::render::BSP_RendererRecords20_Reserve, self, {a1}); }
inline s32 RendererRecords24_Reserve(Word self, Word a1) { return callVia<s32>(k3_00B229D0, game::exe::fn::render::BSP_RendererRecords24_Reserve, self, {a1}); }
inline s32 RendererRecords40_Reserve(Word self, Word a1) { return callVia<s32>(k3_00B22A70, game::exe::fn::render::BSP_RendererRecords40_Reserve, self, {a1}); }
inline s32 RendererCapabilityRecords_Reserve(Word self, Word a1) { return callVia<s32>(k3_00B22B30, game::exe::fn::render::BSP_RendererCapabilityRecords_Reserve, self, {a1}); }
inline s32 RendererCapabilityRecords_Resize(Word self, Word a1) { return callVia<s32>(k3_00B23120, game::exe::fn::render::BSP_RendererCapabilityRecords_Resize, self, {a1}); }
inline u8 Renderer_EnterOptionalGuard(Word self) { return callVia<u8>(k3_00B33AD0, game::exe::fn::renderer::enterOptionalGuard, self); }
inline s32 Renderer_LeaveOptionalGuard(Word self, Word a1) { return callVia<s32>(k3_00B33B00, game::exe::fn::renderer::leaveOptionalGuard, self, {a1}); }
inline s32 SingletonLifetime_Register(Word self, Word a1) { return callVia<s32>(k3_00BD0C30, game::exe::fn::scene::endSingleton, self, {a1}); }
inline s32 CriticalSection_Create() { return callVia<s32>(k3_00BD1860, game::exe::fn::effects::newLock, 0); }
inline s32 operator_new(Word a1) { return call<s32>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline SingletonLifetime* SingletonLifetime_GetManager() { return callVia<SingletonLifetime*>(k3_00415350, game::exe::fn::shared::getSingletons, 0); }
}
}
