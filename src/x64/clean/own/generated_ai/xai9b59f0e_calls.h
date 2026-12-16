// xai9b59f0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9b59f0e_types.h"

namespace game::xai9b59f0e {
constexpr u32 kTable_ArchiveReaderRef = 0xCE3768;   // table of functions
constexpr u32 kTable_BotApproachLevelBomb = 0xD20204;   // table of functions
constexpr u32 kTable_BotApproachLevelBomb_ = 0xD20200;   // table of functions
constexpr u32 kTable_BotApproachLevelBomb__ = 0xD2015C;   // table of functions
constexpr u32 kTable_BotApproachLevelBomb___ = 0xD201A0;   // table of functions
constexpr u32 kTable_BotApproachLevelBomb____ = 0xD20140;   // table of functions
constexpr u32 kTable_BotApproachLevelBomb_____ = 0xD2011C;   // table of functions
constexpr u32 kTable_BotStateLevelBombMoveTo = 0xD201E0;   // table of functions
constexpr u32 kTable_BotStateLevelBombMoveTo_ = 0xD201C8;   // table of functions
constexpr u32 kText_state_moveTo = 0xD1F720;   // "_state_moveTo"
inline u16& g_F876B8 = global<u16>(0xF876B8);
namespace exe {
inline s32 BotTaskLevelBomb_RegisterStateNames(Word self) { return callVia<s32>(k3_009B42D0, 0x9B42D0, self); }
inline s32 BotApproachLevelBomb_RedrawAimError(Word self) { return callVia<s32>(k3_009B4400, 0x9B4400, self); }
inline s32 BotApproachLevelBomb_ConstructFromStream(Word self, Word a1, Word a2) { return call<s32>(0x9B4690, self, {a1, a2}); }
inline s32 BotStateLevelBombAttackRun_Construct(Word self, Word a1) { return callVia<s32>(k3_009B49B0, 0x9B49B0, self, {a1}); }
inline BotStateLevelBombRun* BotStateLevelBombRun_ConstructFromStream(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<BotStateLevelBombRun*>(k3_009B7480, 0x9B7480, self, {a1, a2, a3, a4}); }
inline s32 BotStateFollow_Enter_Provisional(Word self) { return callVia<s32>(k3_009BED80, 0x9BED80, self); }
inline s32 BotStateFollow_Tick(Word self, Word a1) { return call<s32>(0x9C1FD0, self, {a1}); }
inline s32 BotStateFollow_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_009C2980, 0x9C2980, self, {a1, a2}); }
inline s32 BotStateMoveTo_Construct(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_009C2AC0, 0x9C2AC0, self, {a1, a2, a3, a4, a5}); }
inline s32 BotState_ConstructBase(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_009C2B80, 0x9C2B80, self, {a1, a2, a3, a4}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloat(0xBD2F10, self, {a1, a2}); }
inline s32 ArchiveReaderRef_Open(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xBD4FE0, self, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 ArchiveReaderRef_Destroy(Word self) { return callVia<s32>(k3_00410630, 0x410630, self); }
inline s32 BotStateRegistry_Destroy(Word self) { return callVia<s32>(k3_004116D0, 0x4116D0, self); }
inline s32 BotStateRegistry_Construct(Word self) { return callVia<s32>(k3_00411E20, 0x411E20, self); }
inline float Vector2f_LengthWithCutoff(Word self) { return callFloatVia(k3_00414C60, 0x414C60, self); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Geometry_HeadingAngle(Word self) { return callFloat(0x414EB0, self); }
inline float Math_MinFloatByRef(Word self, Word edx_) { return callFloatRegisters(0x415510, self, edx_); }
inline float Math_MaxFloatByRef(Word self, Word edx_) { return callFloatRegisters(0x415550, self, edx_); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloat(0x419010, 0, {a1, a2, a3, a4, a5}); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloat(0x438B10, 0, {a1, a2}); }
inline s32 CallbackOwner_Destroy(Word self) { return call<s32>(0x695870, self); }
inline s32 FollowObserverMember_Destroy(Word self) { return callVia<s32>(k3_006CDD70, 0x6CDD70, self); }
inline s32 LandSharedState_Destroy(Word self, Word ebx_) { return callWith<s32>(0x7B45F0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 LandMoveToState_Destroy(Word self) { return call<s32>(0x7B65E0, self); }
inline s32 Unit_RequestOrdnanceRelease(Word self) { return callVia<s32>(k3_007BBBA0, 0x7BBBA0, self); }
inline float PlaneClass_LevelFlightSpeed(Word self) { return callFloatVia(k3_007C47F0, 0x7C47F0, self); }
template <class... A> s32 PlaneSquadron_AssignFormationIndices(Word self, A... a) { return callVia<s32>(k3_007ED260, 0x7ED260, self, {Word(a)...}); }
}
}
