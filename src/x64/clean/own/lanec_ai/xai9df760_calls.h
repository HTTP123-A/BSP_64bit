// xai9df760_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9df760_types.h"

namespace game::xai9df760 {
constexpr u32 kTable_RobotConfig = game::exe::var::rdata::rdata_D17DC0;   // table of functions
constexpr u32 kTable_Vt00D056D0 = game::exe::var::rdata::rdata_D056D0;   // table of functions
namespace exe {
inline s32 ShipAi_ClearPathPlan(Word self) { return callVia<s32>(k3_009DA4E0, game::exe::fn::ships::BSP_ShipAi_ClearPathPlan, self); }
inline bool AutoTarget_SwitchAllowed(Word a1, Word a2) { return callVia<bool>(k3_009F52F0, game::exe::fn::ai::BSP_AutoTarget_SwitchAllowed, 0, {a1, a2}); }
inline bool WeaponDirector_AutoTargetEnabled(Word self) { return callVia<bool>(k3_009F5610, game::exe::fn::weapons::BSP_WeaponDirector_AutoTargetEnabled, self); }
inline s32 AutoTarget_ScanPartyList(Word self) { return callVia<s32>(k3_009F5D30, game::exe::fn::ai::BSP_AutoTarget_ScanPartyList, self); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 CommandTarget_FromEntity(Word self, Word a1, Word a2) { return callVia<s32>(k3_00465080, game::exe::fn::planes::targetOfUnit, self, {a1, a2}); }
inline s32 CommandTarget_ResolveObject(Word self) { return callVia<s32>(k3_00521EA0, game::exe::fn::crew::orderedTarget, self); }
inline s32 Math_WrapAngleInPlace_Provisional(Word self) { return callVia<s32>(k3_00605070, game::exe::fn::other::BSP_Math_WrapAngleInPlace_Provisional, self); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_006952A0, game::exe::fn::entity::watchEnds, self, edx_); }
inline bool WeaponDirector_CommandAcceptsTarget(Word a1, Word a2) { return callVia<bool>(k3_0071D6D0, game::exe::fn::weapons::BSP_WeaponDirector_CommandAcceptsTarget, 0, {a1, a2}); }
inline s32 WeaponDirector_SendOverrideCommand(Word self, Word a1, Word a2) { return callVia<s32>(k3_0071D980, game::exe::fn::weaponDirector::sendOverrideCommand, self, {a1, a2}); }
inline s32 WeaponDirector_RaiseOverrideStage(Word self, Word a1) { return callVia<s32>(k3_0071D9E0, game::exe::fn::planes::raiseStage, self, {a1}); }
inline bool WeaponDirector_AcceptsNewTarget(Word self) { return callVia<bool>(k3_0071DF70, game::exe::fn::weaponDirector::acceptsNewTarget, self); }
inline s32 TickSubnodeOwner_DestructBase(Word self) { return callVia<s32>(k3_007293D0, game::exe::fn::other::BSP_TickSubnodeOwner_DestructBase, self); }
template <class... A> bool Unit_IsFormationFollower(Word self, A... a) { return callVia<bool>(k3_007788B0, game::exe::fn::unit::isFormationFollower, self, {Word(a)...}); }
inline s32 UnitGroup_ReleaseMember(Word self, Word a1) { return callVia<s32>(k3_0077C980, game::exe::fn::unitLife::leaveGroup, self, {a1}); }
inline s32 WeaponDirector_SetFireTarget(Word self, Word a1, Word a2) { return callVia<s32>(k3_00835860, game::exe::fn::weaponDirector::setFireTarget, self, {a1, a2}); }
}
}
