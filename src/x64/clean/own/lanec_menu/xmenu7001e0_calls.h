// xmenu7001e0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu7001e0_types.h"

namespace game::xmenu7001e0 {
constexpr u32 kText_blastDist = game::exe::var::text::blastDist;   // "blastDist"
constexpr u32 kText_distErr = game::exe::var::text::distErr;   // "distErr"
constexpr u32 kText_flakBullet = game::exe::var::text::flakBullet;   // "_flakBullet"
constexpr u32 kText_minDist2 = game::exe::var::text::minDist2;   // "minDist2"
constexpr u32 kText_shouldBlast = game::exe::var::text::shouldBlast;   // "shouldBlast"
inline Ref<Object_9>& g_E188A8 = global<Ref<Object_9>>(game::exe::var::theGame);
namespace exe {
inline s32 LuaReader_Construct_placed(Word self, const void* arguments) { return callPlaced<s32>(game::exe::fn::script::BSP_LuaReader_Construct, {{&Cpu::ecx, self}}, {}, arguments); }
inline s32 LuaReader_ReadField(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BD6830, game::exe::fn::saved::readField, self, {a1, a2, a3, a4}); }
inline s32 LuaReader_LeaveKeyThunk(Word self) { return callVia<s32>(k3_00BD7A20, game::exe::fn::saved::leaveKey, self); }
inline s32 LuaReader_EnterKey(Word self, Word a1, Word a2) { return callVia<s32>(k3_00BD8E20, game::exe::fn::saved::enterKey, self, {a1, a2}); }
inline DummyTarget* operator_new(Word a1) { return call<DummyTarget*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 SceneNode_InvalidateSubtreePose(Word self) { return callVia<s32>(k3_0042ED50, game::exe::fn::entity::forgetWorld, self); }
inline s32 LuaReader_DestroyStackInstance(Word self) { return callVia<s32>(k3_00441A20, game::exe::fn::saved::endReader, self); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_00694A60, game::exe::fn::entity::watch, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_006952A0, game::exe::fn::entity::watchEnds, self, edx_); }
inline s32 Bullet_WriteState(Word self, Word a1) { return callVia<s32>(k3_006E71B0, game::exe::fn::weapons::BSP_Bullet_WriteState, self, {a1}); }
inline s32 Bullet_Activate(Word self) { return callVia<s32>(k3_006E7E80, game::exe::fn::weapons::BSP_Bullet_Activate, self); }
inline Object_6* DummyTarget_Construct(Word self, Word a1) { return callVia<Object_6*>(k3_00700A20, game::exe::fn::ai::BSP_DummyTarget_Construct, self, {a1}); }
inline s32 MessageTimedKey_Assign(Word self, Word a1) { return callVia<s32>(k3_00703230, game::exe::fn::other::BSP_MessageTimedKey_Assign, self, {a1}); }
inline s32 Matrix_OrthonormalizeBasisRows(Word self) { return callVia<s32>(k3_0085DC80, game::exe::fn::math::makeSquare, self); }
inline s32 SEntity_GetSavedEntityLuaData(Word self, Word a1) { return callVia<s32>(k3_009238A0, game::exe::fn::saved::data, self, {a1}); }
}
}
