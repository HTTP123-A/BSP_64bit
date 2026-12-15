// xai9c7280e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xai9c7280e_types.h"

namespace game::xai9c7280e {
constexpr u32 kText_DiveBomb = 0xD06E1C;   // "DiveBomb"
inline u8& g_E17BF2 = global<u8>(0xE17BF2);
inline float& g_F8A594 = global<float>(0xF8A594);
inline float& g_F8A598 = global<float>(0xF8A598);
inline float& g_F8A59C = global<float>(0xF8A59C);
inline float& g_F8A5A0 = global<float>(0xF8A5A0);
inline u32& g_F8A5A4 = global<u32>(0xF8A5A4);
inline float& g_F8A5A8 = global<float>(0xF8A5A8);
inline float& g_F8A5AC = global<float>(0xF8A5AC);
inline float& g_F8A5B0 = global<float>(0xF8A5B0);
inline float& g_F8A5B4 = global<float>(0xF8A5B4);
inline u32& g_F8A5B8 = global<u32>(0xF8A5B8);
namespace exe {
inline s32 function_99B6E0() { return call<s32>(0x99B6E0, 0); }
inline s32 BotTaskDiveBomb_DestructBody(Word self) { return call<s32>(0x9C8B60, self); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloat(0xBD2F10, self, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 CommandTarget_ResolveObject(Word self) { return call<s32>(0x521EA0, self); }
inline s32 FollowObserverMember_Destroy(Word self) { return call<s32>(0x6CDD70, self); }
inline s32 WeaponDirector_CurrentCommand(Word self) { return call<s32>(0x71BE40, self); }
inline CommandTarget* EntityCommand_ActiveTargetDescriptor(Word self) { return call<CommandTarget*>(0x71EB60, self); }
inline s32 LandSharedState_Destroy(Word self, Word ebx_) { return callWith<s32>(0x7B45F0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline bool WeaponController_HasGeneralBombOrdnance(Word self, Word a1) { return call<bool>(0x7B9320, self, {a1}); }
inline s32 DebugDraw_WireSphereMarker(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegisters<s32>(0x860BE0, self, edx_, {a1, a2, a3}); }
}
}
