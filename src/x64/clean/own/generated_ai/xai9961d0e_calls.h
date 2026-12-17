// xai9961d0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9961d0e_types.h"

namespace game::xai9961d0e {
constexpr u32 kTable_BotCondition = game::exe::var::rdata::rdata_D05840;   // table of functions
constexpr u32 kTable_BotConditionTurnTo = game::exe::var::rdata::rdata_D1EA40;   // table of functions
constexpr u32 kText_angle = game::exe::var::text::angle;   // "angle"
constexpr u32 kText_decorated = game::exe::var::text::decorated;   // "decorated"
constexpr u32 kText_heading = game::exe::var::text::heading;   // "heading"
constexpr u32 kText_pos = game::exe::var::text::pos;   // "pos"
constexpr u32 kText_simpletimed = game::exe::var::text::simpletimed;   // "simpletimed"
constexpr u32 kText_timeLeft = game::exe::var::text::timeLeft;   // "timeLeft"
constexpr u32 kText_timed = game::exe::var::text::timed;   // "timed"
constexpr u32 kText_turnAway = game::exe::var::text::turnAway;   // "turnAway"
constexpr u32 kText_turnToHdg = game::exe::var::text::turnToHdg;   // "turnToHdg"
constexpr u32 kText_type = game::exe::var::strings::type;   // "type"
inline float& g_F876A4 = global<float>(game::exe::var::gameTime);
namespace exe {
inline s32 BotCondition_CreateFromArchive(Word self) { return callVia<s32>(k3_009968D0, game::exe::fn::files::BSP_BotCondition_CreateFromArchive, self); }
inline s32 BotTargetCondition_Save(Word self, Word a1) { return callVia<s32>(k3_00996CA0, game::exe::fn::ai::BSP_BotTargetCondition_Save, self, {a1}); }
inline s32 Matrix_BuildOrthogonalScaledAffineInverse(Word self, Word edx_) { return callRegistersVia<s32>(k3_00B63D50, game::exe::fn::math::invertAffine, self, edx_); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 ArchiveReaderRef_Destroy(Word self) { return callVia<s32>(k3_00410630, game::exe::fn::files::BSP_ArchiveReaderRef_Destroy, self); }
inline s32 Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { return callVia<s32>(k3_004142E0, game::exe::fn::ship::showImpact, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Vector2f_ReciprocalLength(Word self) { return callFloatVia(k3_00419260, game::exe::fn::other::BSP_Vector2f_ReciprocalLength, self); }
inline s32 TargetObserver_Destruct(Word self) { return callVia<s32>(k3_0042BCA0, game::exe::fn::ai::BSP_TargetObserver_Destruct, self); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloatVia(k3_00438B10, game::exe::fn::math::turnBetween, 0, {a1, a2}); }
inline s32 BotCondition_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_007B5C70, game::exe::fn::other::BSP_BotCondition_ConstructBase, self, {a1}); }
}
}
