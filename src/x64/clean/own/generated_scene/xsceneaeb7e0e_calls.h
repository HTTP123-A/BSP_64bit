// xsceneaeb7e0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsceneaeb7e0e_types.h"

namespace game::xsceneaeb7e0e {

namespace exe {
inline s32 function_ADAC30(Word self) { return call<s32>(0xADAC30, self); }
inline s32 function_ADAC40(Word self) { return call<s32>(0xADAC40, self); }
inline Object_14* function_ADEA70(Word self) { return call<Object_14*>(0xADEA70, self); }
inline bool vsub_cross(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<bool>(k3_00AEAAA0, 0xAEAAA0, self, {a1, a2, a3, a4}); }
inline s32 function_AEADE0(Word self, Word a1) { return callVia<s32>(k3_00AEADE0, 0xAEADE0, self, {a1}); }
inline float function_AEAFA0(Word self, Word a1, Word a2, Word a3) { return callFloatVia(k3_00AEAFA0, 0xAEAFA0, self, {a1, a2, a3}); }
inline s32 function_AEB770(Word self, Word a1) { return callVia<s32>(k3_00AEB770, 0xAEB770, self, {a1}); }
inline s32 function_AEB890(Word self) { return callVia<s32>(k3_00AEB890, 0xAEB890, self); }
inline u8 vsub_cross_AEB940(Word self) { return callVia<u8>(k3_00AEB940, 0xAEB940, self); }
inline bool vsub_clip(Word self, Word a1, Word a2, Word a3) { return call<bool>(0xAEBA00, self, {a1, a2, a3}); }
inline bool function_AEBB90(Word self, Word a1, Word a2, Word a3) { return callVia<bool>(k3_00AEBB90, 0xAEBB90, self, {a1, a2, a3}); }
inline bool vsub_clip_AEBD20(Word self, Word a1, Word a2) { return callVia<bool>(k3_00AEBD20, 0xAEBD20, self, {a1, a2}); }
inline float vsub_ground(Word self, Word a1) { return callFloatVia(k3_00AEBDE0, 0xAEBDE0, self, {a1}); }
inline u8 vsub_tile(Word self) { return call<u8>(0xAEC3F0, self); }
inline u8 vsub_tile_walk(Word self, Word a1) { return call<u8>(0xAEC7C0, self, {a1}); }
inline Vec3* Float3_LerpRounded(Word self, Word edx_, Word a1, Word a2) { return callRegisters<Vec3*>(0x5803E0, self, edx_, {a1, a2}); }
}
}
