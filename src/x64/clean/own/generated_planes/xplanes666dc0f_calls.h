// xplanes666dc0f_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xplanes666dc0f_types.h"

namespace game::xplanes666dc0f {
constexpr u32 kText_circle_HL_Icon = game::exe::var::text::circle_HL_Icon;   // "circle_HL_Icon"
constexpr u32 kText_circle_s_Icon = game::exe::var::text::circle_s_Icon;   // "circle_s_Icon"
constexpr u32 kText_icon_s_Icon = game::exe::var::text::icon_s_Icon;   // "icon_s_Icon"
namespace exe {
inline s32 GuiWidget_GetResolvedPosition(Word self, Word a1) { return callVia<s32>(k3_00AA6750, game::exe::fn::widget::place, self, {a1}); }
inline GuiIcon* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return callVia<GuiIcon*>(k3_00AA7E00, game::exe::fn::widget::findChild, self, {a1, a2}); }
inline s32 GuiWidget_SetResolvedPosition(Word self, Word a1) { return callVia<s32>(k3_00AA8240, game::exe::fn::widget::setPlace, self, {a1}); }
inline s32 GuiWidget_CloneSubtree(Word self, Word a1) { return callVia<s32>(k3_00AAB4C0, game::exe::fn::widget::clone, self, {a1}); }
inline s32 GuiIcon_AddState(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AB64C0, game::exe::fn::hud::BSP_GuiIcon_AddState, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline Object_10* DeviceClass_ResolveAndActivate(Word self, Word edx_) { return callRegistersVia<Object_10*>(k3_00443490, game::exe::fn::gun::loadedClass, self, edx_); }
inline Ref<GuiWidget>* function_659070(Word self) { return callVia<Ref<GuiWidget>*>(k3_00659070, game::exe::fn::menu::fn_659070, self); }
inline char* function_659BE0(Word a1, Word a2, Word a3) { return callVia<char*>(k3_00659BE0, game::exe::fn::menu::fn_659BE0, 0, {a1, a2, a3}); }
inline s32 HudSupportManager_ClearLoadoutIcons(Word self) { return callVia<s32>(k3_0065ABB0, game::exe::fn::hud::BSP_HudSupportManager_ClearLoadoutIcons, self); }
inline s32 function_662FB0(Word self, Word a1) { return callVia<s32>(k3_00662FB0, game::exe::fn::other::fn_662FB0, self, {a1}); }
inline s32 STL_List_PushBack(Word self, Word a1) { return callVia<s32>(k3_00665150, game::exe::fn::other::STL_List_PushBack_00665150, self, {a1}); }
inline s32 function_951F10(Word self) { return callVia<s32>(k3_00951F10, game::exe::fn::shared::fn_951F10, self); }
inline Object_9* class_loadout_record(Word self, Word a1) { return callVia<Object_9*>(k3_009552E0, game::exe::fn::rack::loadoutOf, self, {a1}); }
}
}
