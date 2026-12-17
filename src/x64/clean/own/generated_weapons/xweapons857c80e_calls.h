// xweapons857c80e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xweapons857c80e_types.h"

namespace game::xweapons857c80e {
constexpr u32 kTable_GunneryTargetRecord = game::exe::vtable::AimErrorTable;   // table of functions
constexpr u32 kTable_SessionMessageRoot = game::exe::vtable::Message;   // table of functions
constexpr u32 kText_horzAngle = game::exe::var::text::horzAngle;   // "horzAngle"
constexpr u32 kText_horzRotDir = game::exe::var::text::horzRotDir;   // "horzRotDir"
constexpr u32 kText_tHorzAngle = game::exe::var::text::tHorzAngle;   // "tHorzAngle"
constexpr u32 kText_tVertAngle = game::exe::var::text::tVertAngle;   // "tVertAngle"
constexpr u32 kText_turningGun = game::exe::var::text::turningGun;   // "_turningGun"
constexpr u32 kText_vertAngle = game::exe::var::text::vertAngle;   // "vertAngle"
inline Ref<Object_2>& g_E188A8 = global<Ref<Object_2>>(game::exe::var::theGame);
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 CallbackOwner_Destroy(Word self) { return callVia<s32>(k3_00695870, game::exe::fn::observer::end, self); }
inline s32 WeaponDirector_SendSubKind2Message(Word self, Word a1) { return callVia<s32>(k3_0071DD30, game::exe::fn::director::orderFlags, self, {a1}); }
inline s32 Gun_DebugDumpFields(Word self, Word a1) { return callVia<s32>(k3_0072ADC0, game::exe::fn::weapons::BSP_Gun_DebugDumpFields, self, {a1}); }
inline s32 NetEntityHolder_StampSyncTick(Word a1) { return callVia<s32>(k3_00779F80, game::exe::fn::other::BSP_NetEntityHolder_StampSyncTick, 0, {a1}); }
inline s32 Entity_SendMessageToPeer(Word self, Word a1, Word a2) { return callVia<s32>(k3_00779FC0, game::exe::fn::network::BSP_Entity_SendMessageToPeer, self, {a1, a2}); }
inline s32 UnitInstance_SEntityInit(Word self) { return callVia<s32>(k3_00822C20, game::exe::fn::ship::init, self); }
inline s32 SessionMessage_T_GUN_TURN_SYNC_ConstructFromGun(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return callVia<s32>(k3_00859410, game::exe::fn::weapons::BSP_SessionMessage_T_GUN_TURN_SYNC_ConstructFrom, self, {a1, a2, a3, a4, a5, a6, a7}); }
}
}
