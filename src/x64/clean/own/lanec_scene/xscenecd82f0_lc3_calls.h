// xscenecd82f0_lc3_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscenecd82f0_lc3_types.h"

namespace game::xscenecd82f0_lc3 {
constexpr u32 kText_cAnimationResource = 0xD63258;   // "cAnimationResource"
constexpr u32 kText_cBoneResource = 0xD6326C;   // "cBoneResource"
inline s32& g_1090210 = global<s32>(0x1090210);
inline Ref<TypeId>& g_1090214 = global<Ref<TypeId>>(0x1090214);
inline u8& g_1090264 = global<u8>(0x1090264);
inline u8& g_1090265 = global<u8>(0x1090265);
inline s32& g_1090268 = global<s32>(0x1090268);
inline s32& g_109026C = global<s32>(0x109026C);
inline Ref<TypeId>& g_1090270 = global<Ref<TypeId>>(0x1090270);
inline s32& g_1090274 = global<s32>(0x1090274);
inline s32& g_1090278 = global<s32>(0x1090278);
inline s32& g_109027C = global<s32>(0x109027C);
inline Ref<TypeId>& g_1090280 = global<Ref<TypeId>>(0x1090280);
inline s32& g_1090284 = global<s32>(0x1090284);
namespace exe {
inline s32 InitializeSceneResource(Word self) { return callVia<s32>(k3_00B869C0, 0xB869C0, self); }
inline Object_2* TypeId_GetCounterSingleton(Word self) { return callVia<Object_2*>(k3_006FAC20, 0x6FAC20, self); }
}
}
