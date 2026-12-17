// xcamera_and_input6a5640y_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xcamera_and_input6a5640y_types.h"

namespace game::xcamera_and_input6a5640y {
constexpr u32 kText_Preset = game::exe::var::text::Preset;   // "Preset"
constexpr u32 kText_deviceIdx = game::exe::var::text::deviceIdx;   // "deviceIdx"
constexpr u32 kText_deviceType = game::exe::var::text::deviceType;   // "deviceType"
constexpr u32 kText_inputSettings = game::exe::var::text::inputSettings;   // "inputSettings"
constexpr u32 kText_key = game::exe::var::text::key;   // "key"
constexpr u32 kText_reverse = game::exe::var::text::reverse;   // "reverse"
constexpr u32 kText_sensitivitySettings = game::exe::var::text::sensitivitySettings;   // "sensitivitySettings"
constexpr u32 kText_slider = game::exe::var::text::slider;   // "slider"
namespace exe {
inline s32 increment_native_soldier_loop_iterator(Word self) { return callVia<s32>(k3_00443880, game::exe::fn::other::BSP_increment_native_soldier_loop_iterator_00443, self); }
inline s32 STL_BitIterator_Advance(Word self, Word a1) { return callVia<s32>(k3_0048D3B0, game::exe::fn::other::STL_BitIterator_Advance_0048D3B0, self, {a1}); }
inline s32 function_552DB0(Word self) { return callVia<s32>(k3_00552DB0, game::exe::fn::other::fn_552DB0, self); }
inline s32 STL_InputDeviceIterator_Next(Word self) { return callVia<s32>(k3_005540C0, game::exe::fn::camera::STL_InputDeviceIterator_Next_005540C0, self); }
inline Object_12* STL_BitVectorMap_Index_N2C(Word self, Word a1) { return callVia<Object_12*>(k3_006A4CA0, game::exe::fn::other::STL_BitVectorMap_Index_N2C_006A4CA0, self, {a1}); }
inline s32 InputSettings_ApplyKeyboardBindings(Word self) { return callVia<s32>(k3_006AA640, game::exe::fn::camera::BSP_InputSettings_ApplyKeyboardBindings, self); }
}
}
