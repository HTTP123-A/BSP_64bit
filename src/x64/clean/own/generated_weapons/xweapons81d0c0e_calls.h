// xweapons81d0c0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xweapons81d0c0e_types.h"

namespace game::xweapons81d0c0e {
constexpr u32 kTable_GunShotCommand = 0xCFE4F8;   // table of functions
constexpr u32 kTable_SessionMessage = 0xD037BC;   // table of functions
constexpr u32 kTable_SessionMessage_ = 0xCF9324;   // table of functions
constexpr u32 kText_cruiseIsHeading = 0xD09E54;   // "cruiseIsHeading"
constexpr u32 kText_cruiseSteerOrHeading = 0xD09E3C;   // "cruiseSteerOrHeading"
constexpr u32 kText_cruiseThrust = 0xD09E2C;   // "cruiseThrust"
constexpr u32 kText_landCollisionAvoidance = 0xD09E64;   // "landCollisionAvoidance"
constexpr u32 kText_shipCollisionAvoidance = 0xD09E7C;   // "shipCollisionAvoidance"
constexpr u32 kText_torpedoAvoidance = 0xD09E94;   // "torpedoAvoidance"
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 SessionMessage_BOMB_CREATE_Construct(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_006E0D20, 0x6E0D20, self, {a1, a2, a3}); }
inline s32 Gun_SelectFireMode(Word self, Word a1, Word a2) { return callVia<s32>(k3_0072D5B0, 0x72D5B0, self, {a1, a2}); }
inline s32 NetEntityCreateMessage_Destruct(Word self) { return callVia<s32>(k3_007668E0, 0x7668E0, self); }
inline s32 Entity_SendMessageToPeer(Word self, Word a1, Word a2) { return callVia<s32>(k3_00779FC0, 0x779FC0, self, {a1, a2}); }
inline u32 function_80F110(Word self) { return call<u32>(0x80F110, self); }
inline s32 STL_UninitializedCopy8(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x815340, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_81CB10() { return callVia<s32>(k3_0081CB10, 0x81CB10, 0); }
inline s32 ShipWeaponDirector_Destruct(Word self) { return callVia<s32>(k3_00835F10, 0x835F10, self); }
inline s32 WeaponDirector_VisitProperties(Word self, Word a1) { return call<s32>(0x8360C0, self, {a1}); }
inline TorpedoCreateMessage* TorpedoCreateMessage_Construct(Word self, Word a1, Word a2) { return callVia<TorpedoCreateMessage*>(k3_00855CC0, 0x855CC0, self, {a1, a2}); }
inline s32 TurningGun_SetAnglesImmediate(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_0085B0F0, 0x85B0F0, self, {a1, a2, a3, a4}); }
}
}
