// xai9c8200e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9c8200e_types.h"

namespace game::xai9c8200e {
constexpr u32 kTable_Vt00D20E84 = 0xD20E84;   // table of functions
inline u8& g_E17BF2 = global<u8>(0xE17BF2);
inline Ref<World>& g_E188A8 = global<Ref<World>>(0xE188A8);
inline float& g_F8A5BC = global<float>(0xF8A5BC);
inline float& g_F8A5C0 = global<float>(0xF8A5C0);
inline float& g_F8A5C4 = global<float>(0xF8A5C4);
inline float& g_F8A5C8 = global<float>(0xF8A5C8);
inline float& g_F8A5CC = global<float>(0xF8A5CC);
inline float& g_F8A5D0 = global<float>(0xF8A5D0);
inline float& g_F8A5D4 = global<float>(0xF8A5D4);
inline float& g_F8A5D8 = global<float>(0xF8A5D8);
inline u8& g_F8A5DC = global<u8>(0xF8A5DC);
namespace exe {
inline float PilotCommand_GetPitchTargetOrLive(Word self) { return callFloatVia(k3_0099B630, 0x99B630, self); }
inline s32 BotTask_DescribeAvoidFlags(Word self, Word a1) { return callVia<s32>(k3_009A1A90, 0x9A1A90, self, {a1}); }
inline float BotStateFollow_WaitValue(Word self) { return callFloatVia(k3_009BE3E0, 0x9BE3E0, self); }
inline s32 BotTaskDiveBomb_DestructApproachBlock(Word self) { return call<s32>(0x9C70A0, self); }
inline s32 BotTaskDiveBomb_SetState(Word self, Word a1) { return call<s32>(0x9C82D0, self, {a1}); }
inline s32 BotApproachZone_RefreshZone(Word self) { return call<s32>(0x9C8D40, self); }
inline s32 BotApproachZone_RefreshTarget(Word self) { return call<s32>(0x9C8F40, self); }
inline s32 BotApproach_ConstructSpeedReference(Word self, Word a1, Word a2) { return callVia<s32>(k3_009F9CE0, 0x9F9CE0, self, {a1, a2}); }
inline s32 Bot_SetDirectionFromHeadingPitch(Word self, Word a1, Word a2) { return callVia<s32>(k3_009FABE0, 0x9FABE0, self, {a1, a2}); }
inline s32 PilotBot_CommandPitchFromAltitude(Word self, Word a1, Word a2) { return callVia<s32>(k3_009FB800, 0x9FB800, self, {a1, a2}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloat(0xBD2F10, self, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 BotStateRegistry_NameOrUndefined(Word self, Word a1) { return callVia<s32>(k3_00411430, 0x411430, self, {a1}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return call<s32>(0x4134F0, self, {a1}); }
inline Matrix* Matrix_Multiply4x4(Word self, Word a1, Word a2) { return call<Matrix*>(0x413920, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloat(0x419010, 0, {a1, a2, a3, a4, a5}); }
inline float Vector2f_ReciprocalLength(Word self) { return callFloat(0x419260, self); }
inline Object_13* GameTuning_GetSingleton(Word self) { return call<Object_13*>(0x42E740, self); }
inline Object_11* function_489C40(Word self, Word a1) { return callVia<Object_11*>(k3_00489C40, 0x489C40, self, {a1}); }
inline Object_11* World_FindClosestBorderZone(Word self, Word a1, Word a2, Word a3, Word a4) { return call<Object_11*>(0x4C7730, self, {a1, a2, a3, a4}); }
inline bool Game_PointOutsideMapBounds(Word self, Word a1) { return callVia<bool>(k3_0071C4F0, 0x71C4F0, self, {a1}); }
inline s32 BotTask_DestructBase(Word self) { return callVia<s32>(k3_007B4030, 0x7B4030, self); }
inline s32 BotTask_BuildDebugString(Word a1, Word a2, Word a3) { return call<s32>(0x7B7E70, 0, {a1, a2, a3}); }
}
}
