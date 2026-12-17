// xai9b59f0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9b59f0e_types.h"

namespace game::xai9b59f0e {
constexpr u32 kTable_ArchiveReaderRef = game::exe::vtable::ReadPart;   // table of functions
constexpr u32 kTable_BotApproachLevelBomb = game::exe::var::rdata::rdata_D20204;   // table of functions
constexpr u32 kTable_BotApproachLevelBomb_ = game::exe::var::rdata::rdata_D20200;   // table of functions
constexpr u32 kTable_BotApproachLevelBomb__ = game::exe::var::rdata::rdata_D2015C;   // table of functions
constexpr u32 kTable_BotApproachLevelBomb___ = game::exe::var::rdata::rdata_D201A0;   // table of functions
constexpr u32 kTable_BotApproachLevelBomb____ = game::exe::var::rdata::rdata_D20140;   // table of functions
constexpr u32 kTable_BotApproachLevelBomb_____ = game::exe::var::rdata::rdata_D2011C;   // table of functions
constexpr u32 kTable_BotStateLevelBombMoveTo = game::exe::var::rdata::rdata_D201E0;   // table of functions
constexpr u32 kTable_BotStateLevelBombMoveTo_ = game::exe::var::rdata::rdata_D201C8;   // table of functions
constexpr u32 kText_state_moveTo = game::exe::var::text::state_moveTo;   // "_state_moveTo"
inline u16& g_F876B8 = global<u16>(game::exe::var::pictureParity);
namespace exe {
inline s32 BotTaskLevelBomb_RegisterStateNames(Word self) { return callVia<s32>(k3_009B42D0, game::exe::fn::weapons::BSP_BotTaskLevelBomb_RegisterStateNames, self); }
inline s32 BotApproachLevelBomb_RedrawAimError(Word self) { return callVia<s32>(k3_009B4400, game::exe::fn::render::BSP_BotApproachLevelBomb_RedrawAimError, self); }
inline s32 BotApproachLevelBomb_ConstructFromStream(Word self, Word a1, Word a2) { return callVia<s32>(k3_009B4690, game::exe::fn::weapons::BSP_BotApproachLevelBomb_ConstructFromStream, self, {a1, a2}); }
inline s32 BotStateLevelBombAttackRun_Construct(Word self, Word a1) { return callVia<s32>(k3_009B49B0, game::exe::fn::weapons::BSP_BotStateLevelBombAttackRun_Construct, self, {a1}); }
inline BotStateLevelBombRun* BotStateLevelBombRun_ConstructFromStream(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<BotStateLevelBombRun*>(k3_009B7480, game::exe::fn::weapons::BSP_BotStateLevelBombRun_ConstructFromStream, self, {a1, a2, a3, a4}); }
inline s32 BotStateFollow_Enter_Provisional(Word self) { return callVia<s32>(k3_009BED80, game::exe::fn::other::BSP_BotStateFollow_Enter_Provisional, self); }
inline s32 BotStateFollow_Tick(Word self, Word a1) { return callVia<s32>(k3_009C1FD0, game::exe::fn::other::BSP_BotStateFollow_Tick, self, {a1}); }
inline s32 BotStateFollow_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_009C2980, game::exe::fn::other::BSP_BotStateFollow_Construct, self, {a1, a2}); }
inline s32 BotStateMoveTo_Construct(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_009C2AC0, game::exe::fn::other::BSP_BotStateMoveTo_Construct, self, {a1, a2, a3, a4, a5}); }
inline s32 BotState_ConstructBase(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_009C2B80, game::exe::fn::other::BSP_BotState_ConstructBase, self, {a1, a2, a3, a4}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, self, {a1, a2}); }
inline s32 ArchiveReaderRef_Open(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BD4FE0, game::exe::fn::files::BSP_ArchiveReaderRef_Open, self, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 ArchiveReaderRef_Destroy(Word self) { return callVia<s32>(k3_00410630, game::exe::fn::files::BSP_ArchiveReaderRef_Destroy, self); }
inline s32 BotStateRegistry_Destroy(Word self) { return callVia<s32>(k3_004116D0, game::exe::fn::other::BSP_BotStateRegistry_Destroy, self); }
inline s32 BotStateRegistry_Construct(Word self) { return callVia<s32>(k3_00411E20, game::exe::fn::other::BSP_BotStateRegistry_Construct, self); }
inline float Vector2f_LengthWithCutoff(Word self) { return callFloatVia(k3_00414C60, game::exe::fn::other::BSP_Vector2f_LengthWithCutoff, self); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Geometry_HeadingAngle(Word self) { return callFloatVia(k3_00414EB0, game::exe::fn::other::BSP_Geometry_HeadingAngle, self); }
inline float Math_MinFloatByRef(Word self, Word edx_) { return callFloatRegistersVia(k3_00415510, game::exe::fn::other::BSP_Math_MinFloatByRef, self, edx_); }
inline float Math_MaxFloatByRef(Word self, Word edx_) { return callFloatRegistersVia(k3_00415550, game::exe::fn::other::BSP_Math_MaxFloatByRef, self, edx_); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloatVia(k3_00419010, game::exe::fn::math::rampThroughTwo, 0, {a1, a2, a3, a4, a5}); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloatVia(k3_00438B10, game::exe::fn::math::turnBetween, 0, {a1, a2}); }
inline s32 CallbackOwner_Destroy(Word self) { return callVia<s32>(k3_00695870, game::exe::fn::observer::end, self); }
inline s32 FollowObserverMember_Destroy(Word self) { return callVia<s32>(k3_006CDD70, game::exe::fn::followObserverMember::destroy, self); }
inline s32 LandSharedState_Destroy(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::other::BSP_LandSharedState_Destroy, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 LandMoveToState_Destroy(Word self) { return callVia<s32>(k3_007B65E0, game::exe::fn::other::BSP_LandMoveToState_Destroy, self); }
inline s32 Unit_RequestOrdnanceRelease(Word self) { return callVia<s32>(k3_007BBBA0, game::exe::fn::planes::releaseOrdnance, self); }
inline float PlaneClass_LevelFlightSpeed(Word self) { return callFloatVia(k3_007C47F0, game::exe::fn::planes::levelSpeed, self); }
template <class... A> s32 PlaneSquadron_AssignFormationIndices(Word self, A... a) { return callVia<s32>(k3_007ED260, game::exe::fn::planes::numberPlanes, self, {Word(a)...}); }
}
}
