// xai9b9140e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9b9140e_types.h"

namespace game::xai9b9140e {
constexpr u32 kText_condition = 0xD2033C;   // "condition"
namespace exe {
inline s32 BotTask_Retire(Word self) { return callVia<s32>(k3_0099B690, 0x99B690, self); }
inline s32 BotTaskSplitS_RollStep(Word self, Word a1) { return callVia<s32>(k3_009B94E0, 0x9B94E0, self, {a1}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloat(0xBD2F10, self, {a1, a2}); }
inline s32 ArchiveWriterRef_Open(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xBD5010, self, {a1, a2, a3}); }
inline s32 ArchiveWriterRef_Destroy(Word self) { return callVia<s32>(k3_004107B0, 0x4107B0, self); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloat(0x438B10, 0, {a1, a2}); }
inline s32 WeaponDirector_CurrentCommand(Word self) { return callVia<s32>(k3_0071BE40, 0x71BE40, self); }
inline s32 Unit_SetQueuedReleaseOrders(Word self, Word a1) { return callVia<s32>(k3_007BCBE0, 0x7BCBE0, self, {a1}); }
inline s32 PilotControl_ClearReleaseOrders(Word self) { return callVia<s32>(k3_007ED3C0, 0x7ED3C0, self); }
inline s32 PilotControl_RaiseForceReleaseFlag(Word self) { return callVia<s32>(k3_007EFB30, 0x7EFB30, self); }
}
}
