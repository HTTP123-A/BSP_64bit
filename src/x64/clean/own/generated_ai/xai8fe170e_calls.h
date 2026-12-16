// xai8fe170e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai8fe170e_types.h"

namespace game::xai8fe170e {
constexpr u32 kTable_GunBot = 0xD180A0;   // table of functions
constexpr u32 kTable_GunBot_ = 0xD18088;   // table of functions
constexpr u32 kTable_GunBot__ = 0xD18140;   // table of functions
constexpr u32 kTable_GunBot___ = 0xD18124;   // table of functions
constexpr u32 kText_actAngleErr = 0xD180FC;   // "actAngleErr"
constexpr u32 kText_angleErrTick = 0xD18108;   // "angleErrTick"
constexpr u32 kText_bot = 0xCF904C;   // "_bot"
constexpr u32 kText_calcTick = 0xD18118;   // "calcTick"
constexpr u32 kText_dAngleErr = 0xD180F0;   // "dAngleErr"
constexpr u32 kText_eId = 0xD18070;   // "eId"
constexpr u32 kText_level = 0xCFE9B8;   // "level"
constexpr u32 kText_pos = 0xCF8FA4;   // "pos"
constexpr u32 kText_process = 0xD1807C;   // "_process"
constexpr u32 kText_range = 0xD18064;   // "range"
constexpr u32 kText_trgType = 0xD18074;   // "trgType"
inline s32& g_E19998 = global<s32>(0xE19998);
inline s32& g_E199A0 = global<s32>(0xE199A0);
namespace exe {
inline s32 GunBot_SetFireTarget(Word self, Word a1) { return callVia<s32>(k3_006DF170, 0x6DF170, self, {a1}); }
inline s32 GunBot_ConstructBase(Word self, Word a1) { return call<s32>(0x72BBD0, self, {a1}); }
inline s32 GunBot_ClearFireTarget(Word self) { return callVia<s32>(k3_0072BD50, 0x72BD50, self); }
inline s32 function_8746F0(Word a1) { return call<s32>(0x8746F0, 0, {a1}); }
inline s32 function_874700(Word a1) { return call<s32>(0x874700, 0, {a1}); }
inline s32 GunBot_Attach(Word self, Word a1) { return callVia<s32>(k3_008FBC80, 0x8FBC80, self, {a1}); }
inline s32 AAFlakBot_RollError(Word self) { return callVia<s32>(k3_008FDBE0, 0x8FDBE0, self); }
inline s32 GunBot_ReadTargetTypeProperties(Word self, Word a1) { return callVia<s32>(k3_008FE170, 0x8FE170, self, {a1}); }
inline s32 GunBot_WriteTargetTypeProperties(Word self, Word a1) { return callVia<s32>(k3_008FE2A0, 0x8FE2A0, self, {a1}); }
inline s32 GunBot_ReadBaseProperties(Word self, Word a1) { return callVia<s32>(k3_008FE660, 0x8FE660, self, {a1}); }
inline s32 GunBot_WriteBaseProperties(Word self, Word a1) { return callVia<s32>(k3_008FE6D0, 0x8FE6D0, self, {a1}); }
inline bool PartySlot_IsAiHeld(Word a1) { return call<bool>(0x927F10, 0, {a1}); }
}
}
