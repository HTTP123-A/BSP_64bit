// xai9b9f20e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9b9f20e_types.h"

namespace game::xai9b9f20e {
constexpr u32 kTable_BotTaskConditioned = game::exe::var::rdata::rdata_D20388;   // table of functions
constexpr u32 kTable_BotTaskImmelmann = game::exe::var::rdata::rdata_D20400;   // table of functions
constexpr u32 kText_barrelRollSpeed = game::exe::var::text::barrelRollSpeed;   // "barrelRollSpeed"
constexpr u32 kText_condition = game::exe::var::text::condition;   // "condition"
constexpr u32 kText_conditioned = game::exe::var::text::conditioned;   // "conditioned"
constexpr u32 kText_immelmann = game::exe::var::text::immelmann;   // "immelmann"
constexpr u32 kText_left = game::exe::var::text::left;   // "left"
constexpr u32 kText_refPitch = game::exe::var::text::refPitch;   // "refPitch"
constexpr u32 kText_safePitch = game::exe::var::text::safePitch;   // "safePitch"
constexpr u32 kText_stage = game::exe::var::text::stage;   // "stage"
constexpr u32 kText_started = game::exe::var::text::started;   // "started"
constexpr u32 kText_timer = game::exe::var::text::timer;   // "timer"
namespace exe {
inline s32 BotCondition_LoadFromReader(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00996BB0, game::exe::fn::other::BSP_BotCondition_LoadFromReader, 0, {a1, a2, a3}); }
inline s32 BotTask_Retire(Word self) { return callVia<s32>(k3_0099B690, game::exe::fn::ai::BSP_BotTask_Retire, self); }
inline s32 BotTask_ConstructBaseFromStream(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0099C8B0, game::exe::fn::ai::BSP_BotTask_ConstructBaseFromStream, self, {a1, a2, a3}); }
inline bool BotTaskManeuver_RollCompleted(Word self) { return callVia<bool>(k3_009B9680, game::exe::fn::ai::BSP_BotTaskManeuver_RollCompleted, self); }
inline s32 BotTaskConditioned_Save(Word self, Word a1) { return callVia<s32>(k3_009B9EA0, game::exe::fn::ai::BSP_BotTaskConditioned_Save, self, {a1}); }
inline s32 BotTaskPullUp_Save(Word self, Word a1) { return callVia<s32>(k3_009B9F20, game::exe::fn::ai::BSP_BotTaskPullUp_Save, self, {a1}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, self, {a1, a2}); }
inline s32 ArchiveReaderRef_Open(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BD4FE0, game::exe::fn::files::BSP_ArchiveReaderRef_Open, self, {a1, a2, a3}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloatVia(k3_00419010, game::exe::fn::math::rampThroughTwo, 0, {a1, a2, a3, a4, a5}); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloatVia(k3_00438B10, game::exe::fn::math::turnBetween, 0, {a1, a2}); }
inline float PlaneClass_MinControlSpeed(Word self) { return callFloatVia(k3_007C4810, game::exe::fn::planes::BSP_PlaneClass_MinControlSpeed, self); }
}
}
