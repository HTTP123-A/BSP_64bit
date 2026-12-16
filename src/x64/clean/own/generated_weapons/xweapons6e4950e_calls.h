// xweapons6e4950e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xweapons6e4950e_types.h"

namespace game::xweapons6e4950e {
constexpr u32 kText_A = 0xCE3818;   // "@$A"
inline s32& g_E199A8 = global<s32>(0xE199A8);
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 BitCursor_ReadBoolean(Word self, Word a1) { return callVia<s32>(k3_00428D70, 0x428D70, self, {a1}); }
inline s32 BitCursor_ReadWordBits(Word self, Word a1, Word a2) { return call<s32>(0x428E30, self, {a1, a2}); }
inline s32 BitCursor_ReadNumericFloatArray(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_004294F0, 0x4294F0, self, {a1, a2, a3, a4, a5, a6}); }
inline float Bullet_RandomDamageRoll(Word self) { return callFloat(0x6E7C60, self); }
inline float bullet_weapon_scale(Word self) { return callFloat(0x6E7C90, self); }
inline s32 bullet_velocity(Word self, Word a1) { return call<s32>(0x6E7CA0, self, {a1}); }
inline float Bullet_GetSpeed(Word self) { return callFloatVia(k3_006E7CD0, 0x6E7CD0, self); }
inline s32 BulletClassCache_Resize(Word self, Word a1) { return call<s32>(0x6E86F0, self, {a1}); }
inline s32 SessionMessage_ReadExtendedHeader(Word self, Word a1) { return callVia<s32>(k3_0075B4C0, 0x75B4C0, self, {a1}); }
}
}
