// xweapons6e4950e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xweapons6e4950e_types.h"

namespace game::xweapons6e4950e {
constexpr u32 kText_A = game::exe::vtable::NoTable;   // "@$A"
inline s32& g_E199A8 = global<s32>(game::exe::var::data::data_E199A8);
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 BitCursor_ReadBoolean(Word self, Word a1) { return callVia<s32>(k3_00428D70, game::exe::fn::other::BSP_BitCursor_ReadBoolean, self, {a1}); }
inline s32 BitCursor_ReadWordBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428E30, game::exe::fn::reader::bits, self, {a1, a2}); }
inline s32 BitCursor_ReadNumericFloatArray(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_004294F0, game::exe::fn::other::BSP_BitCursor_ReadNumericFloatArray, self, {a1, a2, a3, a4, a5, a6}); }
inline float Bullet_RandomDamageRoll(Word self) { return callFloatVia(k3_006E7C60, game::exe::fn::weapons::BSP_Bullet_RandomDamageRoll, self); }
inline float bullet_weapon_scale(Word self) { return callFloatVia(k3_006E7C90, game::exe::fn::weapons::BSP_bullet_weapon_scale_006e7c90, self); }
inline s32 bullet_velocity(Word self, Word a1) { return callVia<s32>(k3_006E7CA0, game::exe::fn::weapons::BSP_bullet_velocity_006e7ca0, self, {a1}); }
inline float Bullet_GetSpeed(Word self) { return callFloatVia(k3_006E7CD0, game::exe::fn::weapons::BSP_Bullet_GetSpeed, self); }
inline s32 BulletClassCache_Resize(Word self, Word a1) { return callVia<s32>(k3_006E86F0, game::exe::fn::shotClass::resizeCache, self, {a1}); }
inline s32 SessionMessage_ReadExtendedHeader(Word self, Word a1) { return callVia<s32>(k3_0075B4C0, game::exe::fn::message::readHeader, self, {a1}); }
}
}
