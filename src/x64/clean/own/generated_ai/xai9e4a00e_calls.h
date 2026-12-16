// xai9e4a00e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9e4a00e_types.h"

namespace game::xai9e4a00e {
constexpr u32 kTable_HudWeaponGroupArray = 0xCEDDA0;   // table of functions
constexpr u32 kTable_LandStateObserverVector = 0xCF5C94;   // table of functions
constexpr u32 kTable_ShipAi = 0xD21990;   // table of functions
constexpr u32 kTable_ShipAi_ = 0xD21994;   // table of functions
constexpr u32 kTable_Vt00D056D0 = 0xD056D0;   // table of functions
constexpr u32 kText_x = 0xD05704;   // "@>{"
namespace exe {
inline s32 ShipAiObserverMember_DestructBody(Word self) { return callVia<s32>(k3_009D60F0, 0x9D60F0, self); }
inline s32 ShipAiBrain_DestructMembers(Word self) { return callVia<s32>(k3_009DB470, 0x9DB470, self); }
inline s32 ShipAiTraffic_ListHeadNode() { return call<s32>(0x9DF8F0, 0); }
inline s32 Unknown_Dtor(Word self) { return callVia<s32>(k3_009E0130, 0x9E0130, self); }
inline s32 STL_List_Destroy(Word self) { return call<s32>(0x9E48A0, self); }
inline ShipAi* ShipAi_AttackMoveRingConstruct(Word self, Word a1) { return call<ShipAi*>(0x9E5530, self, {a1}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloat(0xBD2F10, self, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 CriticalSection_DestroyOwned(Word self) { return callVia<s32>(k3_0041CC80, 0x41CC80, self); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloat(0x438B10, 0, {a1, a2}); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegisters<s32>(0x694A60, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegisters<s32>(0x6952A0, self, edx_); }
inline s32 ObserverMember9348_Destruct(Word self) { return call<s32>(0x6E0860, self); }
inline s32 ShipAi_RangeCurveClear(Word self) { return callVia<s32>(k3_00954940, 0x954940, self); }
inline float Unit_RateExpectedWeaponDamage(Word self, Word a1) { return callFloat(0x95EB40, self, {a1}); }
}
}
