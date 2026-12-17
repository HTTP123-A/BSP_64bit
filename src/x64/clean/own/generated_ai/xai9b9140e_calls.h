// xai9b9140e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9b9140e_types.h"

namespace game::xai9b9140e {
constexpr u32 kText_condition = game::exe::var::text::condition;   // "condition"
namespace exe {
inline s32 BotTask_Retire(Word self) { return callVia<s32>(k3_0099B690, game::exe::fn::ai::BSP_BotTask_Retire, self); }
inline s32 BotTaskSplitS_RollStep(Word self, Word a1) { return callVia<s32>(k3_009B94E0, game::exe::fn::ai::BSP_BotTaskSplitS_RollStep, self, {a1}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, self, {a1, a2}); }
inline s32 ArchiveWriterRef_Open(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BD5010, game::exe::fn::files::BSP_ArchiveWriterRef_Open, self, {a1, a2, a3}); }
inline s32 ArchiveWriterRef_Destroy(Word self) { return callVia<s32>(k3_004107B0, game::exe::fn::files::BSP_ArchiveWriterRef_Destroy, self); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloatVia(k3_00438B10, game::exe::fn::math::turnBetween, 0, {a1, a2}); }
inline s32 WeaponDirector_CurrentCommand(Word self) { return callVia<s32>(k3_0071BE40, game::exe::fn::director::currentOrder, self); }
inline s32 Unit_SetQueuedReleaseOrders(Word self, Word a1) { return callVia<s32>(k3_007BCBE0, game::exe::fn::planes::setRoundsToDrop, self, {a1}); }
inline s32 PilotControl_ClearReleaseOrders(Word self) { return callVia<s32>(k3_007ED3C0, game::exe::fn::planes::BSP_PilotControl_ClearReleaseOrders, self); }
inline s32 PilotControl_RaiseForceReleaseFlag(Word self) { return callVia<s32>(k3_007EFB30, game::exe::fn::planes::BSP_PilotControl_RaiseForceReleaseFlag, self); }
}
}
