// xmenu661b50y_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu661b50y_types.h"

namespace game::xmenu661b50y {
constexpr u32 kText_deviceIdx = 0xCF8074;   // "deviceIdx"
constexpr u32 kText_deviceType = 0xCF8080;   // "deviceType"
constexpr u32 kText_icon_L_Icon = 0xCF4DDC;   // "icon_L_Icon"
constexpr u32 kText_inputSettings = 0xCF808C;   // "inputSettings"
constexpr u32 kText_key = 0xCF8070;   // "key"
constexpr u32 kText_reverse = 0xCF8060;   // "reverse"
constexpr u32 kText_sensitivitySettings = 0xCF804C;   // "sensitivitySettings"
constexpr u32 kText_slider = 0xCF8068;   // "slider"
namespace exe {
inline Object_8* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return call<Object_8*>(0xAA7E00, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline bool TaggedValue_Equals(Word self, Word a1) { return callVia<bool>(k3_00BD5680, 0xBD5680, self, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 increment_native_soldier_loop_iterator(Word self) { return call<s32>(0x443880, self); }
inline s32 STL_BitIterator_Advance(Word self, Word a1) { return call<s32>(0x48D3B0, self, {a1}); }
inline s32 function_552DB0(Word self) { return call<s32>(0x552DB0, self); }
inline s32 STL_InputDeviceIterator_Next(Word self) { return call<s32>(0x5540C0, self); }
inline s32 HudRadialIcon_SetLargeIconAlpha(Word a1, Word a2) { return callVia<s32>(k3_0065E870, 0x65E870, 0, {a1, a2}); }
inline Object_24* STL_BitVectorMap_Index_N2C(Word self, Word a1) { return call<Object_24*>(0x6A4CA0, self, {a1}); }
}
}
