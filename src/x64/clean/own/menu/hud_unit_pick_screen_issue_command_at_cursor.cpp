// by hand: fix_menu, 15.12.2026; the judge: proven
#include "hud_unit_pick_screen_issue_command_at_cursor_calls.h"

namespace game::menu_hud_unit_pick_screen_issue_command_at_cursor {
namespace {
// 525250
bool HudUnitPickScreen_IssueCommandAtCursor(HudUnitPickScreen* self) {
    Ref<Object_3> local{};
    local.address = 0;
    auto* commandTarget = exe::HudUnitPickScreen_FindCommandTarget(&local);
    if (!commandTarget) {
        exe::SoundManager_CreateTrackedSound(g_F8BBD8, &local, self->field_DC, self->field_E4, self->field_E8, 1);
        auto* local3 = local.get();
        if (local3 && call<s32>(imported(game::exe::var::imports::interlockedDecrement), 0, {advance(local3, 4)}) == 0) callVirtual(local3, 0);
        return false;
    }
    exe::function_525170(&self->field_C0);
    Object_2 local2{};
    local2.field_8 = g_F87574;
    local2.field_C = g_F87578;
    local2.field_0 = 0;
    local2.field_10 = g_F8757C;
    local2.field_4.address = addressOf(commandTarget);
    part<u8>(local2.field_0, 0) = 1;
    local2.field_2 = commandTarget->field_174;
    local2.field_14 = 0.0f;
    const s32 result = callVirtual<s32>(g_E188D8.get(), 23 /* IsKindOf */, {24});
    exe::Entity_IssueCommand(g_E188D8, local, &local2, result);
    return true;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::hud::BSP_HudUnitPickScreen_IssueCommandAtCursor), "menu_hud_unit_pick_screen_issue_command_at_cursor", "HudUnitPickScreen_IssueCommandAtCursor", GAME_MEMBER(HudUnitPickScreen_IssueCommandAtCursor)},
};
const bool installed = install(rows);
}  // namespace
}
