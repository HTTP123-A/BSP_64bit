// xmenu58d9e0f_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu58d9e0f_types.h"

namespace game::xmenu58d9e0f {
constexpr u32 kText_Icon = game::exe::var::text::Icon;   // "_Icon"
constexpr u32 kText_mission_mapflag = game::exe::var::text::mission_mapflag;   // "mission_mapflag_"
constexpr u32 kText_mission_mappoint = game::exe::var::text::mission_mappoint;   // "mission_mappoint_"
inline Ref<Object_5>& g_E198AC = global<Ref<Object_5>>(game::exe::var::menus::main);
namespace exe {
inline s32 GuiWidget_SetLocalPositionAndBounds(Word self, Word a1) { return callVia<s32>(k3_00AA7DC0, game::exe::fn::widget::setLocalPlace, self, {a1}); }
inline s32 function_AA83F0(Word self) { return callVia<s32>(k3_00AA83F0, game::exe::fn::network::fn_AA83F0, self); }
inline GuiWidget* GuiWidget_CloneSubtree(Word self, Word a1) { return callVia<GuiWidget*>(k3_00AAB4C0, game::exe::fn::widget::clone, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Concat(Word self, Word a1, Word a2) { return callVia<s32>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline String* NativeString_ConcatInt(Word self, Word a1, Word a2) { return callVia<String*>(k3_004263B0, game::exe::fn::other::BSP_NativeString_ConcatInt, self, {a1, a2}); }
inline s32 function_43DB60(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_0043DB60, game::exe::fn::other::addPowerUpIcon, self, {a1, a2, a3, a4}); }
inline s32 function_43DCA0(Word self, Word a1) { return callVia<s32>(k3_0043DCA0, game::exe::fn::other::fn_43DCA0, self, {a1}); }
}
}
