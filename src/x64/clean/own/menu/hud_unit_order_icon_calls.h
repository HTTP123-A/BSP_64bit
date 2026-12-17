#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "hud_unit_order_icon_types.h"

namespace game::menu_hud_unit_order_icon {
namespace exe {
inline s32 GuiListbox_GetSelectedIndex(Word self) { return callVia<s32>(k3_00A9C920, game::exe::fn::listbox::selectedRow, self); }
inline Ref<Unit>* UnitGroup_MemberRecordAt(Word self, Word a1) { return callVia<Ref<Unit>*>(k3_0070D070, game::exe::fn::unitGroup::memberRecordAt, self, {a1}); }
inline u32 WeaponDirector_CurrentCommand(Word self) { return callVia<u32>(k3_0071BE40, game::exe::fn::director::currentOrder, self); }
inline s32 GuiText_SetLocalisedCString(Word self, Word a1, Word a2) { return callVia<s32>(k3_00ABBE50, game::exe::fn::widget::setText, self, {a1, a2}); }
inline float UnitInstance_GetHealth(Word self) { return callFloatVia(k3_00923BE0, game::exe::fn::entity::health, self); }
inline float function_939F70(Word self) { return callFloatVia(k3_00939F70, game::exe::fn::shared::fn_939F70, self); }
inline float function_939F80(Word self) { return callFloatVia(k3_00939F80, game::exe::fn::shared::fn_939F80, self); }
inline float function_939FB0(Word self) { return callFloatVia(k3_00939FB0, game::exe::fn::menu::fn_939FB0, self); }
inline float function_939FC0(Word self) { return callFloatVia(k3_00939FC0, game::exe::fn::menu::fn_939FC0, self); }
inline s32 Hud_PayloadIconFrame(Word a1) { return callVia<s32>(k3_00653200, game::exe::fn::weapons::BSP_Hud_PayloadIconFrame, 0, {a1}); }
}
}
