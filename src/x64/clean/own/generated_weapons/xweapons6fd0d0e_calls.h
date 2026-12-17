// xweapons6fd0d0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xweapons6fd0d0e_types.h"

namespace game::xweapons6fd0d0e {
constexpr u32 kTable_DepthCharge = game::exe::var::rdata::rdata_CFBC28;   // table of functions
constexpr u32 kTable_SessionMessage = game::exe::var::rdata::rdata_CF9324;   // table of functions
namespace exe {
inline DummyKamikazePlane* operator_new(Word a1) { return call<DummyKamikazePlane*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 SessionMessage_BOMB_CREATE_Construct(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_006E0D20, game::exe::fn::weapons::BSP_SessionMessage_BOMB_CREATE_Construct, self, {a1, a2, a3}); }
inline s32 BulletClass_ResolveLinkedClass(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::weapons::BSP_BulletClass_ResolveLinkedClass, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline Object_6* DummyKamikazePlane_Construct(Word self, Word a1) { return callVia<Object_6*>(k3_006FE950, game::exe::fn::launch::makeFlyingBomb, self, {a1}); }
inline s32 NetEntityCreateMessage_Destruct(Word self) { return callVia<s32>(k3_007668E0, game::exe::fn::other::BSP_NetEntityCreateMessage_Destruct, self); }
inline s32 Entity_SendMessageToPeer(Word self, Word a1, Word a2) { return callVia<s32>(k3_00779FC0, game::exe::fn::network::BSP_Entity_SendMessageToPeer, self, {a1, a2}); }
}
}
