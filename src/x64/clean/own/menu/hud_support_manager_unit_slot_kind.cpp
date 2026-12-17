// by hand: fix_network, 15.12.2026; the judge: proven
#include "hud_support_manager_unit_slot_kind_calls.h"

namespace game::menu_hud_support_manager_unit_slot_kind {
namespace {
// 65A4D0
s32 HudSupportManager_UnitSlotKind(s32 it, Object_1* host) {
    if (callVirtual<bool>(host->field_8.get(), 23, {69})) return 0;
    if (!callVirtual<bool>(host->field_8.get(), 23, {9})) return (callVirtual<bool>(host->field_8.get(), 23, {70}) ? 3 : 0) - 1;
    return 1;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::hud::BSP_HudSupportManager_UnitSlotKind), "menu_hud_support_manager_unit_slot_kind", "HudSupportManager_UnitSlotKind", GAME_STDCALL(HudSupportManager_UnitSlotKind)},
};
const bool installed = install(rows);
}  // namespace
}
