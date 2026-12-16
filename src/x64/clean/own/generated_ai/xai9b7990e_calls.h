// xai9b7990e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9b7990e_types.h"

namespace game::xai9b7990e {
constexpr u32 kTable_BotTaskLevelBomb = 0xD2020C;   // table of functions
constexpr u32 kTable_BotTaskLevelBomb_ = 0xD20208;   // table of functions
constexpr u32 kText_LevelBomb = 0xD06EB0;   // "LevelBomb"
inline u8& g_E17BF2 = global<u8>(0xE17BF2);
inline float& g_F8A448 = global<float>(0xF8A448);
inline float& g_F8A44C = global<float>(0xF8A44C);
inline float& g_F8A450 = global<float>(0xF8A450);
inline float& g_F8A454 = global<float>(0xF8A454);
inline u32& g_F8A458 = global<u32>(0xF8A458);
inline float& g_F8A45C = global<float>(0xF8A45C);
inline float& g_F8A460 = global<float>(0xF8A460);
inline float& g_F8A464 = global<float>(0xF8A464);
inline float& g_F8A468 = global<float>(0xF8A468);
inline u32& g_F8A46C = global<u32>(0xF8A46C);
namespace exe {
inline s32 function_99B6E0() { return call<s32>(0x99B6E0, 0); }
inline s32 BotTask_ConstructBase(Word self, Word a1, Word a2) { return callVia<s32>(k3_0099C6F0, 0x99C6F0, self, {a1, a2}); }
inline s32 BotApproachLevelBomb_Construct(Word self, Word a1, Word a2) { return call<s32>(0x9B75E0, self, {a1, a2}); }
inline s32 BotStateLevelBombPrepare_ArmReleaseTimer(Word self) { return callVia<s32>(k3_009B8100, 0x9B8100, self); }
inline s32 BotApproach_BindToTask(Word self, Word a1) { return callVia<s32>(k3_009F9980, 0x9F9980, self, {a1}); }
inline s32 CommandTarget_ResolveObject(Word self) { return callVia<s32>(k3_00521EA0, 0x521EA0, self); }
inline s32 WeaponDirector_CurrentCommand(Word self) { return callVia<s32>(k3_0071BE40, 0x71BE40, self); }
inline CommandTarget* EntityCommand_ActiveTargetDescriptor(Word self) { return callVia<CommandTarget*>(k3_0071EB60, 0x71EB60, self); }
inline bool Unit_IsSquadronFlightLeader(Word self) { return callVia<bool>(k3_007B8AD0, 0x7B8AD0, self); }
inline float Unit_LongestRackStickTime(Word self) { return callFloat(0x7C1FB0, self); }
inline float PlaneClass_LevelFlightSpeed(Word self) { return callFloatVia(k3_007C47F0, 0x7C47F0, self); }
inline s32 DebugDraw_WireSphereMarker(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegisters<s32>(0x860BE0, self, edx_, {a1, a2, a3}); }
}
}
