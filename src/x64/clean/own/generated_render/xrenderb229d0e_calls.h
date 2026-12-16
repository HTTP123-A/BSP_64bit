// xrenderb229d0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrenderb229d0e_types.h"

namespace game::xrenderb229d0e {
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
constexpr u32 kTable_RendererRecordGuard = 0xD5E60C;   // table of functions
constexpr u32 kTable_RendererSingletonSubobject = 0xD5E610;   // table of functions
inline Ref<Renderer>& g_F8D394 = global<Ref<Renderer>>(0xF8D394);
inline u8& g_108D6DC = global<u8>(0x108D6DC);
namespace exe {
inline s32 RendererRecords20_Reserve(Word self, Word a1) { return callVia<s32>(k3_00B22940, 0xB22940, self, {a1}); }
inline s32 RendererRecords24_Reserve(Word self, Word a1) { return call<s32>(0xB229D0, self, {a1}); }
inline s32 RendererRecords40_Reserve(Word self, Word a1) { return callVia<s32>(k3_00B22A70, 0xB22A70, self, {a1}); }
inline s32 RendererCapabilityRecords_Reserve(Word self, Word a1) { return call<s32>(0xB22B30, self, {a1}); }
inline s32 RendererCapabilityRecords_Resize(Word self, Word a1) { return call<s32>(0xB23120, self, {a1}); }
inline u8 Renderer_EnterOptionalGuard(Word self) { return callVia<u8>(k3_00B33AD0, 0xB33AD0, self); }
inline s32 Renderer_LeaveOptionalGuard(Word self, Word a1) { return call<s32>(0xB33B00, self, {a1}); }
inline s32 SingletonLifetime_Register(Word self, Word a1) { return callVia<s32>(k3_00BD0C30, 0xBD0C30, self, {a1}); }
inline s32 CriticalSection_Create() { return callVia<s32>(k3_00BD1860, 0xBD1860, 0); }
inline s32 operator_new(Word a1) { return call<s32>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline SingletonLifetime* SingletonLifetime_GetManager() { return call<SingletonLifetime*>(0x415350, 0); }
}
}
