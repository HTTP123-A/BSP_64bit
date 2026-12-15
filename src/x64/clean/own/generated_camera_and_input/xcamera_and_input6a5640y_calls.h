// xcamera_and_input6a5640y_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xcamera_and_input6a5640y_types.h"

namespace game::xcamera_and_input6a5640y {
constexpr u32 kText_Preset = 0xCEE818;   // "Preset"
constexpr u32 kText_deviceIdx = 0xCF8074;   // "deviceIdx"
constexpr u32 kText_deviceType = 0xCF8080;   // "deviceType"
constexpr u32 kText_inputSettings = 0xCF808C;   // "inputSettings"
constexpr u32 kText_key = 0xCF8070;   // "key"
constexpr u32 kText_reverse = 0xCF8060;   // "reverse"
constexpr u32 kText_sensitivitySettings = 0xCF804C;   // "sensitivitySettings"
constexpr u32 kText_slider = 0xCF8068;   // "slider"
namespace exe {
inline s32 increment_native_soldier_loop_iterator(Word self) { return call<s32>(0x443880, self); }
inline s32 STL_BitIterator_Advance(Word self, Word a1) { return call<s32>(0x48D3B0, self, {a1}); }
inline s32 function_552DB0(Word self) { return call<s32>(0x552DB0, self); }
inline s32 STL_InputDeviceIterator_Next(Word self) { return call<s32>(0x5540C0, self); }
inline Object_12* STL_BitVectorMap_Index_N2C(Word self, Word a1) { return call<Object_12*>(0x6A4CA0, self, {a1}); }
inline s32 InputSettings_ApplyKeyboardBindings(Word self) { return call<s32>(0x6AA640, self); }
}
}
