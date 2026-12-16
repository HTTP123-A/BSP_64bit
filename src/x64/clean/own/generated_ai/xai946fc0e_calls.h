// xai946fc0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai946fc0e_types.h"

namespace game::xai946fc0e {
constexpr u32 kTable_BotCondition = 0xD05840;   // table of functions
constexpr u32 kTable_BotConditionTimed = 0xD1EA00;   // table of functions
constexpr u32 kTable_KillSubscription = 0xD1B670;   // table of functions
constexpr u32 kTable_KillSubscription_ = 0xD1AF88;   // table of functions
constexpr u32 kTable_TargetSubscription = 0xD1B6FC;   // table of functions
constexpr u32 kText_callback = 0xCE49C0;   // "callback"
constexpr u32 kText_entity = 0xCE5818;   // "entity"
constexpr u32 kText_target = 0xCFD964;   // "target"
inline float& g_E0CFB4 = global<float>(0xE0CFB4);
inline Ref<Object_3>& g_E188A8 = global<Ref<Object_3>>(0xE188A8);
inline float& g_F876A4 = global<float>(0xF876A4);
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloat(0x419010, 0, {a1, a2, a3, a4, a5}); }
inline s32 SessionMessage66_Destroy(Word self) { return callVia<s32>(k3_00766DA0, 0x766DA0, self); }
inline s32 Session_SendMessageToSecondaryFirstPeer(Word self, Word a1) { return callVia<s32>(k3_00770AF0, 0x770AF0, self, {a1}); }
inline bool Unit_IsSquadronFlightLeader(Word self) { return callVia<bool>(k3_007B8AD0, 0x7B8AD0, self); }
inline float queued_resource_usage_for_team(Word a1) { return callFloatVia(k3_009469F0, 0x9469F0, 0, {a1}); }
inline s32 spawn_message_construct(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return callVia<s32>(k3_00947BC0, 0x947BC0, self, {a1, a2, a3, a4, a5, a6, a7}); }
inline s32 spawn_manager_handle_message(Word self, Word a1, Word a2) { return call<s32>(0x94B600, self, {a1, a2}); }
inline Object_16* function_96BA00() { return call<Object_16*>(0x96BA00, 0); }
inline s32 function_971840(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x971840, self, {a1, a2, a3, a4, a5}); }
inline s32 ArchiveReader_LoadEntitySet(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x9721C0, self, edx_, {a1, a2}); }
}
}
