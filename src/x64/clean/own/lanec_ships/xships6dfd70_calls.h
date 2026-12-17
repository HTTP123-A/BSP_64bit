// xships6dfd70_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships6dfd70_types.h"

namespace game::xships6dfd70 {
constexpr u32 kTable_SessionMessage = game::exe::var::rdata::rdata_CF9324;   // table of functions
constexpr u32 kText_bomb = game::exe::var::text::bomb;   // "_bomb"
constexpr u32 kText_bulletBase = game::exe::var::text::bulletBase;   // "_bulletBase"
constexpr u32 kText_bulletclass = game::exe::var::text::bulletclass;   // "bulletclass"
constexpr u32 kText_flying = game::exe::var::text::flying;   // "flying"
inline Ref<Object_21>& g_E188A8 = global<Ref<Object_21>>(game::exe::var::theGame);
namespace exe {
inline BombProjectile* operator_new(Word a1) { return call<BombProjectile*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 BitCursor_WriteBoolean(Word self, Word a1) { return callVia<s32>(k3_004290B0, game::exe::fn::other::BSP_BitCursor_WriteBoolean, self, {a1}); }
inline s32 BitCursor_WriteWordBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00429120, game::exe::fn::other::BSP_BitCursor_WriteWordBits, self, {a1, a2}); }
inline s32 SceneNode_InvalidateSubtreePose(Word self) { return callVia<s32>(k3_0042ED50, game::exe::fn::entity::forgetWorld, self); }
inline Object_4* UnitList_EraseNode(Word self, Word a1) { return callVia<Object_4*>(k3_004837D0, game::exe::fn::list::erase, self, {a1}); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_00694A60, game::exe::fn::entity::watch, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_006952A0, game::exe::fn::entity::watchEnds, self, edx_); }
inline s32 UnitInstance_DetachFromMidWorldLists(Word self) { return callVia<s32>(k3_006DFFC0, game::exe::fn::ship::leaves, self); }
inline s32 SessionMessage_BOMB_CREATE_Construct(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_006E0D20, game::exe::fn::weapons::BSP_SessionMessage_BOMB_CREATE_Construct, self, {a1, a2, a3}); }
inline Object_18* BombProjectile_Construct(Word self, Word a1) { return callVia<Object_18*>(k3_006E2670, game::exe::fn::weapons::BSP_BombProjectile_Construct, self, {a1}); }
inline s32 BulletBase_WriteState(Word self, Word a1) { return callVia<s32>(k3_006E6E80, game::exe::fn::saved::writeFlight, self, {a1}); }
inline s32 SessionMessage_WriteExtendedHeader(Word self, Word a1) { return callVia<s32>(k3_0075B480, game::exe::fn::network::BSP_SessionMessage_WriteExtendedHeader, self, {a1}); }
inline s32 NetEntityCreateMessage_Destruct(Word self) { return callVia<s32>(k3_007668E0, game::exe::fn::other::BSP_NetEntityCreateMessage_Destruct, self); }
inline s32 Entity_SendMessageToPeer(Word self, Word a1, Word a2) { return callVia<s32>(k3_00779FC0, game::exe::fn::network::BSP_Entity_SendMessageToPeer, self, {a1, a2}); }
inline s32 NetEntity_WriteReplicationState(Word self, Word a1) { return callVia<s32>(k3_0077C160, game::exe::fn::other::BSP_NetEntity_WriteReplicationState, self, {a1}); }
inline s32 Matrix_OrthonormalizeBasisRows(Word self) { return callVia<s32>(k3_0085DC80, game::exe::fn::math::makeSquare, self); }
}
}
