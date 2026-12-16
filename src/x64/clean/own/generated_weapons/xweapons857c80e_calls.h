// xweapons857c80e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xweapons857c80e_types.h"

namespace game::xweapons857c80e {
constexpr u32 kTable_GunneryTargetRecord = 0xD0D2FC;   // table of functions
constexpr u32 kTable_SessionMessageRoot = 0xCE4974;   // table of functions
constexpr u32 kText_horzAngle = 0xD0CB88;   // "horzAngle"
constexpr u32 kText_horzRotDir = 0xD0CB58;   // "horzRotDir"
constexpr u32 kText_tHorzAngle = 0xD0CB70;   // "tHorzAngle"
constexpr u32 kText_tVertAngle = 0xD0CB64;   // "tVertAngle"
constexpr u32 kText_turningGun = 0xD0CB94;   // "_turningGun"
constexpr u32 kText_vertAngle = 0xD0CB7C;   // "vertAngle"
inline Ref<Object_2>& g_E188A8 = global<Ref<Object_2>>(0xE188A8);
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 CallbackOwner_Destroy(Word self) { return call<s32>(0x695870, self); }
inline s32 WeaponDirector_SendSubKind2Message(Word self, Word a1) { return callVia<s32>(k3_0071DD30, 0x71DD30, self, {a1}); }
inline s32 Gun_DebugDumpFields(Word self, Word a1) { return call<s32>(0x72ADC0, self, {a1}); }
inline s32 NetEntityHolder_StampSyncTick(Word a1) { return callVia<s32>(k3_00779F80, 0x779F80, 0, {a1}); }
inline s32 Entity_SendMessageToPeer(Word self, Word a1, Word a2) { return callVia<s32>(k3_00779FC0, 0x779FC0, self, {a1, a2}); }
inline s32 UnitInstance_SEntityInit(Word self) { return call<s32>(0x822C20, self); }
inline s32 SessionMessage_T_GUN_TURN_SYNC_ConstructFromGun(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return callVia<s32>(k3_00859410, 0x859410, self, {a1, a2, a3, a4, a5, a6, a7}); }
}
}
