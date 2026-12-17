// xmenu661b50y_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu661b50y_types.h"

namespace game::xmenu661b50y {
constexpr u32 kText_deviceIdx = game::exe::var::text::deviceIdx;   // "deviceIdx"
constexpr u32 kText_deviceType = game::exe::var::text::deviceType;   // "deviceType"
constexpr u32 kText_icon_L_Icon = game::exe::var::text::icon_L_Icon;   // "icon_L_Icon"
constexpr u32 kText_inputSettings = game::exe::var::text::inputSettings;   // "inputSettings"
constexpr u32 kText_key = game::exe::var::text::key;   // "key"
constexpr u32 kText_reverse = game::exe::var::text::reverse;   // "reverse"
constexpr u32 kText_sensitivitySettings = game::exe::var::text::sensitivitySettings;   // "sensitivitySettings"
constexpr u32 kText_slider = game::exe::var::text::slider;   // "slider"
namespace exe {
inline Object_8* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return callVia<Object_8*>(k3_00AA7E00, game::exe::fn::widget::findChild, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline bool TaggedValue_Equals(Word self, Word a1) { return callVia<bool>(k3_00BD5680, game::exe::fn::taggedValue::equals, self, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 increment_native_soldier_loop_iterator(Word self) { return callVia<s32>(k3_00443880, game::exe::fn::other::BSP_increment_native_soldier_loop_iterator_00443, self); }
inline s32 STL_BitIterator_Advance(Word self, Word a1) { return callVia<s32>(k3_0048D3B0, game::exe::fn::other::STL_BitIterator_Advance_0048D3B0, self, {a1}); }
inline s32 function_552DB0(Word self) { return callVia<s32>(k3_00552DB0, game::exe::fn::other::fn_552DB0, self); }
inline s32 STL_InputDeviceIterator_Next(Word self) { return callVia<s32>(k3_005540C0, game::exe::fn::camera::STL_InputDeviceIterator_Next_005540C0, self); }
inline s32 HudRadialIcon_SetLargeIconAlpha(Word a1, Word a2) { return callVia<s32>(k3_0065E870, game::exe::fn::hud::BSP_HudRadialIcon_SetLargeIconAlpha, 0, {a1, a2}); }
inline Object_24* STL_BitVectorMap_Index_N2C(Word self, Word a1) { return callVia<Object_24*>(k3_006A4CA0, game::exe::fn::other::STL_BitVectorMap_Index_N2C_006A4CA0, self, {a1}); }
}
}
