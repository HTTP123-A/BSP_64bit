// xai9ca310e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9ca310e_types.h"

namespace game::xai9ca310e {
constexpr u32 kTable_BotCondition = 0xD05870;   // table of functions
constexpr u32 kTable_BotStateStrafeAttackRun = 0xD21004;   // table of functions
constexpr u32 kTable_BotStateStrafeGoAway = 0xD2103C;   // table of functions
namespace exe {
inline s32 PilotBot_PrependActiveTask(Word self, Word a1) { return call<s32>(0x999F50, self, {a1}); }
inline float BotTask_CommandedHeading(Word self) { return callFloatVia(k3_009A1A20, 0x9A1A20, self); }
inline s32 BotTask_MakeTightTurn(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_009BC030, 0x9BC030, self, edx_, {a1}); }
inline s32 BotTask_MakeFlikFlak(Word self, Word edx_) { return callRegistersVia<s32>(k3_009BC0A0, 0x9BC0A0, self, edx_); }
inline s32 BotApproachStrafe_SeedGlide(Word self) { return callVia<s32>(k3_009CA3B0, 0x9CA3B0, self); }
inline s32 BotApproachStrafe_RearmTargetPoint(Word self) { return callVia<s32>(k3_009CA780, 0x9CA780, self); }
inline s32 BotStateStrafeGoAway_ReplanPitch(Word self) { return callVia<s32>(k3_009CB650, 0x9CB650, self); }
inline s32 BotStateStrafeGoAway_ReplanBank(Word self) { return callVia<s32>(k3_009CB780, 0x9CB780, self); }
inline BotTask* PilotBot_CommandHeadingToPoint(Word self, Word a1) { return callVia<BotTask*>(k3_009F9E40, 0x9F9E40, self, {a1}); }
inline s32 BotApproachTargetRef_PickBodyFrameAimOffset(Word self) { return callVia<s32>(k3_009FA260, 0x9FA260, self); }
inline s32 Bot_SetDirectionFromHeadingPitch(Word self, Word a1, Word a2) { return callVia<s32>(k3_009FABE0, 0x9FABE0, self, {a1, a2}); }
inline float PilotBot_PitchForAltitude(Word self, Word a1) { return callFloatVia(k3_009FB700, 0x9FB700, self, {a1}); }
inline s32 Matrix_BuildOrthogonalScaledAffineInverse(Word self, Word edx_) { return callRegisters<s32>(0xB63D50, self, edx_); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloat(0xBD2F10, self, {a1, a2}); }
inline float Math_TangentX87Float(Word a1) { return callFloat(0x412E20, 0, {a1}); }
inline s32 Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { return call<s32>(0x4142E0, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Vector3_LengthFloatThreshold(Word self) { return callFloat(0x42B2F0, self); }
inline Object_16* GameTuning_GetSingleton(Word self) { return call<Object_16*>(0x42E740, self); }
inline s32 BotCondition_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_007B5C70, 0x7B5C70, self, {a1}); }
inline s32 BotCondition_PointDistance_Construct(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_007B5E20, 0x7B5E20, self, {a1, a2, a3}); }
inline s32 PilotBot_OpportunisticRocketSetTarget(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_007B7870, 0x7B7870, self, {a1, a2, a3, a4}); }
}
}
