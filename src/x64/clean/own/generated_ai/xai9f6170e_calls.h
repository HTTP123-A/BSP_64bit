// xai9f6170e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9f6170e_types.h"

namespace game::xai9f6170e {
constexpr u32 kTable_AutoTargetBase = 0xD21B40;   // table of functions
constexpr u32 kTable_BotApproach = 0xD21C74;   // table of functions
constexpr u32 kTable_CG = 0xD21B50;   // table of functions
constexpr u32 kTable_WeaponDirectorAutoTarget = 0xD21B48;   // table of functions
constexpr u32 kText_A = 0xCE3818;   // "@$A"
inline float& g_F87574 = global<float>(0xF87574);
inline float& g_F87578 = global<float>(0xF87578);
inline float& g_F8757C = global<float>(0xF8757C);
inline s32& g_F8A30C = global<s32>(0xF8A30C);
inline s32& g_F8A724 = global<s32>(0xF8A724);
namespace exe {
inline s32 function_9F6520(Word self, Word a1) { return call<s32>(0x9F6520, self, {a1}); }
inline bool Unit_IsClass17WithFlag824(Word self) { return callVia<bool>(k3_009F6BE0, 0x9F6BE0, self); }
inline s32 function_9F7B00(Word a1, Word a2) { return callVia<s32>(k3_009F7B00, 0x9F7B00, 0, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 GameSingleton_00f8a71c_GetOrCreate(Word self) { return call<s32>(0x4D6CE0, self); }
inline s32 Unit_ChooseAttackCommand(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x7EEC50, self, {a1, a2, a3}); }
}
}
