// xai9bb6b0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9bb6b0_types.h"

namespace game::xai9bb6b0 {
constexpr u32 kTable_BotTaskSplitS = 0xD207C0;   // table of functions
constexpr u32 kText_flikflak = 0xD207B0;   // "flikflak"
constexpr u32 kText_moveonpath = 0xCFB654;   // "moveonpath"
constexpr u32 kText_moveto = 0xCFB54C;   // "moveto"
namespace exe {
inline s32 BotTask_ConstructBase(Word self, Word a1, Word a2) { return callVia<s32>(k3_0099C6F0, 0x99C6F0, self, {a1, a2}); }
inline s32 BotTaskMoveTo_DestructBody(Word self) { return callVia<s32>(k3_009C2920, 0x9C2920, self); }
inline s32 CG_scalar_deleting_dtor(Word self, Word a1) { return call<s32>(0x9C3D10, self, {a1}); }
inline s32 BotApproach_RefreshPathLeg(Word self, Word a1, Word a2) { return callVia<s32>(k3_009FD050, 0x9FD050, self, {a1, a2}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloat(0xBD2F10, self, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 LandMoveToState_Destroy(Word self) { return call<s32>(0x7B65E0, self); }
inline float PlaneClass_LevelFlightSpeed(Word self) { return callFloatVia(k3_007C47F0, 0x7C47F0, self); }
inline s32 DebugDraw_Circle64(Word self, Word edx_, Word a1) { return callRegisters<s32>(0x860710, self, edx_, {a1}); }
}
}
