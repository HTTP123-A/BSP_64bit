// xai9b9f20e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9b9f20e_types.h"

namespace game::xai9b9f20e {
constexpr u32 kTable_BotTaskConditioned = 0xD20388;   // table of functions
constexpr u32 kTable_BotTaskImmelmann = 0xD20400;   // table of functions
constexpr u32 kText_barrelRollSpeed = 0xD20374;   // "barrelRollSpeed"
constexpr u32 kText_condition = 0xD2033C;   // "condition"
constexpr u32 kText_conditioned = 0xD203F0;   // "conditioned"
constexpr u32 kText_immelmann = 0xD20468;   // "immelmann"
constexpr u32 kText_left = 0xD20368;   // "left"
constexpr u32 kText_refPitch = 0xD20350;   // "refPitch"
constexpr u32 kText_safePitch = 0xD2035C;   // "safePitch"
constexpr u32 kText_stage = 0xD20474;   // "stage"
constexpr u32 kText_started = 0xD20348;   // "started"
constexpr u32 kText_timer = 0xD06BE4;   // "timer"
namespace exe {
inline s32 BotCondition_LoadFromReader(Word a1, Word a2, Word a3) { return call<s32>(0x996BB0, 0, {a1, a2, a3}); }
inline s32 BotTask_Retire(Word self) { return callVia<s32>(k3_0099B690, 0x99B690, self); }
inline s32 BotTask_ConstructBaseFromStream(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0099C8B0, 0x99C8B0, self, {a1, a2, a3}); }
inline bool BotTaskManeuver_RollCompleted(Word self) { return callVia<bool>(k3_009B9680, 0x9B9680, self); }
inline s32 BotTaskConditioned_Save(Word self, Word a1) { return callVia<s32>(k3_009B9EA0, 0x9B9EA0, self, {a1}); }
inline s32 BotTaskPullUp_Save(Word self, Word a1) { return callVia<s32>(k3_009B9F20, 0x9B9F20, self, {a1}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloat(0xBD2F10, self, {a1, a2}); }
inline s32 ArchiveReaderRef_Open(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xBD4FE0, self, {a1, a2, a3}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloat(0x419010, 0, {a1, a2, a3, a4, a5}); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloat(0x438B10, 0, {a1, a2}); }
inline float PlaneClass_MinControlSpeed(Word self) { return callFloatVia(k3_007C4810, 0x7C4810, self); }
}
}
