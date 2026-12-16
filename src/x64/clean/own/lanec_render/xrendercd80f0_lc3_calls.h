// xrendercd80f0_lc3_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrendercd80f0_lc3_types.h"

namespace game::xrendercd80f0_lc3 {
constexpr u32 kText_cDirectionalLight = 0xD62F1C;   // "cDirectionalLight"
constexpr u32 kText_cLight = 0xD62F14;   // "cLight"
constexpr u32 kText_cPointLight = 0xD62F30;   // "cPointLight"
inline Ref<TypeId>& g_108FF90 = global<Ref<TypeId>>(0x108FF90);
inline Ref<TypeId>& g_108FF94 = global<Ref<TypeId>>(0x108FF94);
inline u8& g_109010D = global<u8>(0x109010D);
inline u8& g_109010E = global<u8>(0x109010E);
inline u8& g_109010F = global<u8>(0x109010F);
inline s32& g_109018C = global<s32>(0x109018C);
inline Ref<TypeId>& g_1090190 = global<Ref<TypeId>>(0x1090190);
inline Ref<TypeId>& g_1090194 = global<Ref<TypeId>>(0x1090194);
inline s32& g_1090198 = global<s32>(0x1090198);
inline s32& g_109019C = global<s32>(0x109019C);
inline s32& g_10901A0 = global<s32>(0x10901A0);
inline Ref<TypeId>& g_10901A4 = global<Ref<TypeId>>(0x10901A4);
inline Ref<TypeId>& g_10901A8 = global<Ref<TypeId>>(0x10901A8);
inline s32& g_10901AC = global<s32>(0x10901AC);
inline s32& g_10901B0 = global<s32>(0x10901B0);
inline s32& g_10901B4 = global<s32>(0x10901B4);
inline Ref<TypeId>& g_10901B8 = global<Ref<TypeId>>(0x10901B8);
inline Ref<TypeId>& g_10901BC = global<Ref<TypeId>>(0x10901BC);
inline s32& g_10901C0 = global<s32>(0x10901C0);
namespace exe {
inline s32 TypeInfo_Initialize3dNode(Word self) { return call<s32>(0xB6F110, self); }
inline Object_2* TypeId_GetCounterSingleton(Word self) { return callVia<Object_2*>(k3_006FAC20, 0x6FAC20, self); }
}
}
