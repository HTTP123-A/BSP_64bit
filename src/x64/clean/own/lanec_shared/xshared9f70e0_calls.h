// xshared9f70e0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared9f70e0_types.h"

namespace game::xshared9f70e0 {
constexpr u32 kTable_CG = 0xD21B50;   // table of functions
constexpr u32 kTable_bad_alloc_std = 0xD6923C;   // table of functions
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
namespace exe {
inline Object_12* Ai_ActiveModeTuning() { return callVia<Object_12*>(k3_00A371A0, 0xA371A0, 0); }
inline s32 exception(Word self, Word a1) { return call<s32>(0xBF6340, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline bool ParticipantSlot_IsActiveAi(Word self) { return callVia<bool>(k3_004B5510, 0x4B5510, self); }
inline u32 Game_GetEffectiveGameMode(Word self) { return callVia<u32>(k3_004BCA50, 0x4BCA50, self); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegisters<s32>(0x6952A0, self, edx_); }
inline bool TargetState_FieldE0NotPositive(Word self) { return callVia<bool>(k3_006E3260, 0x6E3260, self); }
inline bool Target_FlagE4SetOrGlobalF874FD(Word self) { return callVia<bool>(k3_007B80A0, 0x7B80A0, self); }
inline bool Target_FlagE4ClearOrGlobalF874FD(Word self) { return call<bool>(0x7B80C0, self); }
inline bool VehicleClass_IsTorpedoBoatOrSmallLandingShip(Word self) { return callVia<bool>(k3_00827F70, 0x827F70, self); }
inline u32 function_9413B0(Word self) { return call<u32>(0x9413B0, self); }
}
}
