// xsounda89250e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsounda89250e_types.h"

namespace game::xsounda89250e {
constexpr u32 kTable_SoundEventQueryLock = game::exe::var::rdata::rdata_D5B478;   // table of functions
constexpr u32 kText_A = game::exe::vtable::NoTable;   // "@$A"
inline s32& g_F8BBDC = global<s32>(game::exe::var::data::data_F8BBDC);
namespace exe {
inline s32 SoundInstance_AdvanceFade(Word self, Word a1) { return callVia<s32>(k3_00A7A2E0, game::exe::fn::sound::BSP_SoundInstance_AdvanceFade, self, {a1}); }
inline float SoundInstance_GetMixedVolume(Word self) { return callFloatVia(k3_00A7AAA0, game::exe::fn::sound::BSP_SoundInstance_GetMixedVolume, self); }
inline float SoundEvent_MaxGroupAudibility(Word self, Word a1) { return callFloatVia(k3_00A89250, game::exe::fn::sound::BSP_SoundEvent_MaxGroupAudibility, self, {a1}); }
inline s32 SoundEventParameters_Reserve(Word self, Word a1) { return callVia<s32>(k3_00A893D0, game::exe::fn::sound::BSP_SoundEventParameters_Reserve, self, {a1}); }
inline s32 SoundEvent_CreateAndStart(Word self) { return callVia<s32>(k3_00A894E0, game::exe::fn::sound::BSP_SoundEvent_CreateAndStart, self); }
inline s32 SoundEvent_UpdateParameters(Word self) { return callVia<s32>(k3_00A89560, game::exe::fn::sound::BSP_SoundEvent_UpdateParameters, self); }
inline s32 CriticalSection_Create() { return callVia<s32>(k3_00BD1860, game::exe::fn::effects::newLock, 0); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 function_C2DE1E(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_C2DE1E, 0, {a1, a2}); }
inline s32 function_C2DF26(Word a1, Word a2, Word a3) { return call<s32>(game::exe::fn::other::fn_C2DF26, 0, {a1, a2, a3}); }
inline s32 function_C2DF2C(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_C2DF2C, 0, {a1, a2}); }
inline s32 function_C2DF32(Word a1, Word a2, Word a3) { return call<s32>(game::exe::fn::other::fn_C2DF32, 0, {a1, a2, a3}); }
inline s32 function_C2DF38(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_C2DF38, 0, {a1, a2}); }
inline s32 function_C2DF98(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_C2DF98, 0, {a1, a2}); }
inline s32 function_C2DFB0(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_C2DFB0, 0, {a1, a2}); }
inline s32 function_C2DFB6(Word a1, Word a2, Word a3) { return call<s32>(game::exe::fn::other::fn_C2DFB6, 0, {a1, a2, a3}); }
inline s32 CriticalSection_DestroyOwned(Word self) { return callVia<s32>(k3_0041CC80, game::exe::fn::effects::endLock, self); }
}
}
