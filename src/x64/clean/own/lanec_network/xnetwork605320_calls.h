// xnetwork605320_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork605320_types.h"

namespace game::xnetwork605320 {
constexpr u32 kTable_SessionMessageRoot = game::exe::vtable::Message;   // table of functions
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloatVia(k3_00419010, game::exe::fn::math::rampThroughTwo, 0, {a1, a2, a3, a4, a5}); }
inline s32 function_4D6790(Word self, Word a1) { return callVia<s32>(k3_004D6790, game::exe::fn::gui::addPage, self, {a1}); }
inline s32 FrontEndScreen_Register(Word self) { return callVia<s32>(k3_004F71D0, game::exe::fn::weaponGroups::beginScreen, self); }
inline s32 HudScoreRow_Destroy(Word self) { return callVia<s32>(k3_0060DE10, game::exe::fn::hud::BSP_HudScoreRow_Destroy, self); }
inline s32 HudScoreRow_Assign(Word self, Word a1) { return callVia<s32>(k3_0060DFB0, game::exe::fn::hud::BSP_HudScoreRow_Assign, self, {a1}); }
inline HudScoreRow* STL_HudScoreRowVector_CopyForward(Word a1, Word a2, Word a3) { return callVia<HudScoreRow*>(k3_0060F0F0, game::exe::fn::hud::STL_HudScoreRowVector_CopyForward, 0, {a1, a2, a3}); }
inline s32 STL_HudScoreRowVector_UninitializedFill(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_0060F6E0, game::exe::fn::hud::STL_HudScoreRowVector_UninitializedFill, self, edx_, {a1, a2, a3, a4}); }
inline s32 STL_Tree_NodeConstruct(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00614FF0, game::exe::fn::other::STL_Tree_NodeConstruct_00614FF0, self, {a1, a2, a3, a4, a5}); }
inline Object_20* function_616440(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_20*>(k3_00616440, game::exe::fn::other::fn_616440, self, {a1, a2, a3, a4}); }
inline Object_9* Observer_UnregisterPair(Word self, Word edx_) { return callRegistersVia<Object_9*>(k3_006952A0, game::exe::fn::entity::watchEnds, self, edx_); }
}
}
