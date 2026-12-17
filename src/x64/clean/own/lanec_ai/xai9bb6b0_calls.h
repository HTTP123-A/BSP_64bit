// xai9bb6b0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9bb6b0_types.h"

namespace game::xai9bb6b0 {
constexpr u32 kTable_BotTaskSplitS = game::exe::var::rdata::rdata_D207C0;   // table of functions
constexpr u32 kText_flikflak = game::exe::var::text::flikflak;   // "flikflak"
constexpr u32 kText_moveonpath = game::exe::var::scene::textMoveonpath;   // "moveonpath"
constexpr u32 kText_moveto = game::exe::var::text::moveto;   // "moveto"
namespace exe {
inline s32 BotTask_ConstructBase(Word self, Word a1, Word a2) { return callVia<s32>(k3_0099C6F0, game::exe::fn::ai::BSP_BotTask_ConstructBase, self, {a1, a2}); }
inline s32 BotTaskMoveTo_DestructBody(Word self) { return callVia<s32>(k3_009C2920, game::exe::fn::ai::BSP_BotTaskMoveTo_DestructBody, self); }
inline s32 CG_scalar_deleting_dtor(Word self, Word a1) { return callVia<s32>(k3_009C3D10, game::exe::fn::other::CG_scalar_deleting_dtor_009c3d10, self, {a1}); }
inline s32 BotApproach_RefreshPathLeg(Word self, Word a1, Word a2) { return callVia<s32>(k3_009FD050, game::exe::fn::other::BSP_BotApproach_RefreshPathLeg, self, {a1, a2}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, self, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 LandMoveToState_Destroy(Word self) { return callVia<s32>(k3_007B65E0, game::exe::fn::other::BSP_LandMoveToState_Destroy, self); }
inline float PlaneClass_LevelFlightSpeed(Word self) { return callFloatVia(k3_007C47F0, game::exe::fn::planes::levelSpeed, self); }
inline s32 DebugDraw_Circle64(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00860710, game::exe::fn::render::BSP_DebugDraw_Circle64, self, edx_, {a1}); }
}
}
