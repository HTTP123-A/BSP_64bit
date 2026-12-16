// xai9df760_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9df760_types.h"

namespace game::xai9df760 {
constexpr u32 kTable_RobotConfig = 0xD17DC0;   // table of functions
constexpr u32 kTable_Vt00D056D0 = 0xD056D0;   // table of functions
namespace exe {
inline s32 ShipAi_ClearPathPlan(Word self) { return call<s32>(0x9DA4E0, self); }
inline bool AutoTarget_SwitchAllowed(Word a1, Word a2) { return call<bool>(0x9F52F0, 0, {a1, a2}); }
inline bool WeaponDirector_AutoTargetEnabled(Word self) { return callVia<bool>(k3_009F5610, 0x9F5610, self); }
inline s32 AutoTarget_ScanPartyList(Word self) { return callVia<s32>(k3_009F5D30, 0x9F5D30, self); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 CommandTarget_FromEntity(Word self, Word a1, Word a2) { return callVia<s32>(k3_00465080, 0x465080, self, {a1, a2}); }
inline s32 CommandTarget_ResolveObject(Word self) { return callVia<s32>(k3_00521EA0, 0x521EA0, self); }
inline s32 Math_WrapAngleInPlace_Provisional(Word self) { return call<s32>(0x605070, self); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegisters<s32>(0x6952A0, self, edx_); }
inline bool WeaponDirector_CommandAcceptsTarget(Word a1, Word a2) { return callVia<bool>(k3_0071D6D0, 0x71D6D0, 0, {a1, a2}); }
inline s32 WeaponDirector_SendOverrideCommand(Word self, Word a1, Word a2) { return callVia<s32>(k3_0071D980, 0x71D980, self, {a1, a2}); }
inline s32 WeaponDirector_RaiseOverrideStage(Word self, Word a1) { return callVia<s32>(k3_0071D9E0, 0x71D9E0, self, {a1}); }
inline bool WeaponDirector_AcceptsNewTarget(Word self) { return callVia<bool>(k3_0071DF70, 0x71DF70, self); }
inline s32 TickSubnodeOwner_DestructBase(Word self) { return callVia<s32>(k3_007293D0, 0x7293D0, self); }
template <class... A> bool Unit_IsFormationFollower(Word self, A... a) { return call<bool>(0x7788B0, self, {Word(a)...}); }
inline s32 UnitGroup_ReleaseMember(Word self, Word a1) { return callVia<s32>(k3_0077C980, 0x77C980, self, {a1}); }
inline s32 WeaponDirector_SetFireTarget(Word self, Word a1, Word a2) { return callVia<s32>(k3_00835860, 0x835860, self, {a1, a2}); }
}
}
