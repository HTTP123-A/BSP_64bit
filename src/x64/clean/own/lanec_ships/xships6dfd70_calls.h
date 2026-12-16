// xships6dfd70_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships6dfd70_types.h"

namespace game::xships6dfd70 {
constexpr u32 kTable_SessionMessage = 0xCF9324;   // table of functions
constexpr u32 kText_bomb = 0xCF9378;   // "_bomb"
constexpr u32 kText_bulletBase = 0xCF936C;   // "_bulletBase"
constexpr u32 kText_bulletclass = 0xCF9380;   // "bulletclass"
constexpr u32 kText_flying = 0xCF9364;   // "flying"
inline Ref<Object_21>& g_E188A8 = global<Ref<Object_21>>(0xE188A8);
namespace exe {
inline BombProjectile* operator_new(Word a1) { return call<BombProjectile*>(0xBF55BE, 0, {a1}); }
inline s32 BitCursor_WriteBoolean(Word self, Word a1) { return call<s32>(0x4290B0, self, {a1}); }
inline s32 BitCursor_WriteWordBits(Word self, Word a1, Word a2) { return call<s32>(0x429120, self, {a1, a2}); }
inline s32 SceneNode_InvalidateSubtreePose(Word self) { return call<s32>(0x42ED50, self); }
inline Object_4* UnitList_EraseNode(Word self, Word a1) { return callVia<Object_4*>(k3_004837D0, 0x4837D0, self, {a1}); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegisters<s32>(0x694A60, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegisters<s32>(0x6952A0, self, edx_); }
inline s32 UnitInstance_DetachFromMidWorldLists(Word self) { return call<s32>(0x6DFFC0, self); }
inline s32 SessionMessage_BOMB_CREATE_Construct(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_006E0D20, 0x6E0D20, self, {a1, a2, a3}); }
inline Object_18* BombProjectile_Construct(Word self, Word a1) { return call<Object_18*>(0x6E2670, self, {a1}); }
inline s32 BulletBase_WriteState(Word self, Word a1) { return call<s32>(0x6E6E80, self, {a1}); }
inline s32 SessionMessage_WriteExtendedHeader(Word self, Word a1) { return callVia<s32>(k3_0075B480, 0x75B480, self, {a1}); }
inline s32 NetEntityCreateMessage_Destruct(Word self) { return callVia<s32>(k3_007668E0, 0x7668E0, self); }
inline s32 Entity_SendMessageToPeer(Word self, Word a1, Word a2) { return callVia<s32>(k3_00779FC0, 0x779FC0, self, {a1, a2}); }
inline s32 NetEntity_WriteReplicationState(Word self, Word a1) { return callVia<s32>(k3_0077C160, 0x77C160, self, {a1}); }
inline s32 Matrix_OrthonormalizeBasisRows(Word self) { return call<s32>(0x85DC80, self); }
}
}
