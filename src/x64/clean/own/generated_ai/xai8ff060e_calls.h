// xai8ff060e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai8ff060e_types.h"

namespace game::xai8ff060e {
constexpr u32 kTable_GunBot = 0xD182B0;   // table of functions
constexpr u32 kTable_GunBot_ = 0xD18294;   // table of functions
constexpr u32 kTable_GunBot__ = 0xD18338;   // table of functions
constexpr u32 kTable_GunBot___ = 0xD1831C;   // table of functions
constexpr u32 kText_bot = 0xCF904C;   // "_bot"
constexpr u32 kText_distError = 0xD18288;   // "distError"
constexpr u32 kText_horzAngleError = 0xD181E4;   // "horzAngleError"
constexpr u32 kText_targetAngle = 0xD18300;   // "targetAngle"
constexpr u32 kText_thinkTimeLeft = 0xD1830C;   // "thinkTimeLeft"
constexpr u32 kText_vertAngleError = 0xD181D4;   // "vertAngleError"
inline s32& g_E19988 = global<s32>(0xE19988);
inline s32& g_E1998C = global<s32>(0xE1998C);
namespace exe {
inline s32 GunBot_SetFireTarget(Word self, Word a1) { return callVia<s32>(k3_006DF170, 0x6DF170, self, {a1}); }
inline s32 GunBot_ConstructBase(Word self, Word a1) { return call<s32>(0x72BBD0, self, {a1}); }
inline s32 GunBot_ClearFireTarget(Word self) { return callVia<s32>(k3_0072BD50, 0x72BD50, self); }
inline s32 Gun_SelectFireMode(Word self, Word a1, Word a2) { return callVia<s32>(k3_0072D5B0, 0x72D5B0, self, {a1, a2}); }
inline s32 GunBot_Attach(Word self, Word a1) { return callVia<s32>(k3_008FBC80, 0x8FBC80, self, {a1}); }
inline s32 AAFlakBot_RollError(Word self) { return callVia<s32>(k3_008FDBE0, 0x8FDBE0, self); }
inline s32 GunBot_ReadBaseProperties(Word self, Word a1) { return callVia<s32>(k3_008FE660, 0x8FE660, self, {a1}); }
inline s32 GunBot_WriteBaseProperties(Word self, Word a1) { return callVia<s32>(k3_008FE6D0, 0x8FE6D0, self, {a1}); }
inline bool PartySlot_IsAiHeld(Word a1) { return call<bool>(0x927F10, 0, {a1}); }
}
}
