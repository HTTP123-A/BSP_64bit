// xsharedcd8270_lc4_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xsharedcd8270_lc4_types.h"

namespace game::xsharedcd8270_lc4 {
constexpr u32 kText_cCameraResource = 0xD6327C;   // "cCameraResource"
constexpr u32 kText_cSceneResource = 0xD631E4;   // "cSceneResource"
inline u8& g_109020C = global<u8>(0x109020C);
inline s32& g_1090210 = global<s32>(0x1090210);
inline Ref<TypeId>& g_1090214 = global<Ref<TypeId>>(0x1090214);
inline s32& g_1090218 = global<s32>(0x1090218);
inline u8& g_1090266 = global<u8>(0x1090266);
inline s32& g_1090288 = global<s32>(0x1090288);
inline s32& g_109028C = global<s32>(0x109028C);
inline Ref<TypeId>& g_1090290 = global<Ref<TypeId>>(0x1090290);
inline s32& g_1090294 = global<s32>(0x1090294);
inline Ref<TypeId>& g_109DB84 = global<Ref<TypeId>>(0x109DB84);
namespace exe {
inline s32 InitializeSceneResource(Word self) { return call<s32>(0xB869C0, self); }
inline s32 TypeInfo_InitializeRoot(Word self) { return call<s32>(0xBEA780, self); }
inline Object_1* TypeId_GetCounterSingleton(Word self) { return call<Object_1*>(0x6FAC20, self); }
}
}
