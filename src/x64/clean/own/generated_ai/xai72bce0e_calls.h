// xai72bce0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai72bce0e_types.h"

namespace game::xai72bce0e {
constexpr u32 kTable_GunBot = 0xCFE000;   // table of functions
constexpr u32 kTable_GunBot_ = 0xCFDFE8;   // table of functions
constexpr u32 kTable_UnitGroup = 0xD02D44;   // table of functions
inline Ref<Object_19>& g_E188A8 = global<Ref<Object_19>>(0xE188A8);
inline s32& g_E19990 = global<s32>(0xE19990);
inline float& g_F87574 = global<float>(0xF87574);
inline float& g_F87578 = global<float>(0xF87578);
inline float& g_F8757C = global<float>(0xF8757C);
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline Observer* CommandTarget_ResolveObject(Word self) { return callVia<Observer*>(k3_00521EA0, 0x521EA0, self); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegisters<s32>(0x6952A0, self, edx_); }
inline s32 UnitGroup_SetLeader(Word self, Word a1, Word a2) { return callVia<s32>(k3_0070D0C0, 0x70D0C0, self, {a1, a2}); }
inline UnitGroup* UnitGroup_SelectSuccessor(Word self, Word a1) { return callVia<UnitGroup*>(k3_0070D8D0, 0x70D8D0, self, {a1}); }
inline s32 UnitGroup_DetachMember(Word self, Word edi_, Word a1, Word a2) { return callWith<s32>(0x70E4C0, {{&Cpu::ecx, self}, {&Cpu::edi, edi_}}, {a1, a2}); }
inline s32 TickSubnodeOwner_DestructBase(Word self) { return callVia<s32>(k3_007293D0, 0x7293D0, self); }
inline s32 GunBot_ConstructBase(Word self, Word a1) { return call<s32>(0x72BBD0, self, {a1}); }
inline GunBot* GunBot_ConstructMuzzleClass(Word self) { return callVia<GunBot*>(k3_0072BE40, 0x72BE40, self); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, 0x75B430, self, {a1}); }
inline s32 Session_RouteMessage(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x77C2A0, self, {a1, a2, a3}); }
inline Object_7* GunBot_ConstructLeadClass(Word self) { return callVia<Object_7*>(k3_008FE740, 0x8FE740, self); }
inline Object_7* GunBot_ConstructTurretClass(Word self) { return callVia<Object_7*>(k3_008FE9F0, 0x8FE9F0, self); }
inline Object_8* GunBot_ConstructBallisticClass(Word self) { return call<Object_8*>(0x8FEFD0, self); }
inline Object_9* GunBot_ConstructTorpedoClass(Word self) { return callVia<Object_9*>(k3_008FF260, 0x8FF260, self); }
inline Object_10* GunBot_ConstructDepthChargeClass(Word self) { return callVia<Object_10*>(k3_008FF4A0, 0x8FF4A0, self); }
inline s32 SlotCounter_Increment(Word self, Word a1) { return callVia<s32>(k3_00905300, 0x905300, self, {a1}); }
inline s32 Entity_FindAncestorOfKind(Word self, Word a1) { return callVia<s32>(k3_00922E90, 0x922E90, self, {a1}); }
}
}
