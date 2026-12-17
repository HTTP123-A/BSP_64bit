// by hand: fix_menu, 15.12.2026; the judge: proven
#include "hud_support_manager_screen_select_deck_slot_calls.h"

namespace game::menu_hud_support_manager_screen_select_deck_slot {
namespace {
// 660190
// to polish: 16 places without a name, block left with break
void HudSupportManagerScreen_SelectDeckSlot(HudSupportManagerScreen* self, AirOpsSlotRecord* item) {
    auto* object = &self->field_CC;
    auto* object2 = pointer<Object_4>(4);
    Object_4* object3{};
    for (;;) {
        callVirtual(object->field_0.get(), 13, {0});
        object = advance(object, 4);
        object3 = advance(object2, -1);
        if (object2 == pointer<Object_4>(1)) break;
        object2 = object3;
    }
    callVirtual(pointer<void>(at<s32>(&self->field_CC, self->field_30C * 4)), 13, {object3});
    callVirtual(pointer<void>(at<s32>(self, s32(self->field_324.address) * 4 + 220)), 13, {object3});
    if (self->field_34C.get() == object3) {
        if (self->field_1F4.get() != object3) {
            if (!callVirtual<bool>(self->selectedNode->field_8.get(), 23, {9}) && !callVirtual<bool>(self->selectedNode->field_8.get(), 23, {69})) {
                if (callVirtual<bool>(self->selectedNode->field_8.get(), 23, {70})) {
                    auto* child_8 = self->selectedNode->field_8.get();
                    s32 value = 0;
                    for (;;) {
                        const s32 value_794 = child_8->field_794;
                        if (value_794 == 0) break;
                        const u32 value2 = (child_8->field_798 - value_794) / 76;
                        if (addressOf(object3) >= value2) break;
                        const s32 value_7942 = child_8->field_794;
                        Object_6* object4 = pointer<Object_6>(child_8->field_794 + value);
                        if (object4->field_4 != 0) self->field_220 = object4->field_30;
                        object3 = advance(object3, 1);
                        value += 76;
                    }
                }
            }
            else {
                Object_4* object5{};
                Object_4* object6{};
                do {
                    if (!callVirtual<bool>(self->selectedNode->field_8.get(), 23, {69})) {
                        auto* child_82 = self->selectedNode->field_8.get();
                        if (child_82 != object3) {
                            object5 = advance(child_82, 4488);
                            object6 = object3;
                            break;
                        }
                    }
                    else {
                        auto* child_83 = self->selectedNode->field_8.get();
                        if (child_83 != object3) {
                            object5 = advance(child_83, 1836);
                            object6 = object3;
                            break;
                        }
                    }
                    object5 = object3;
                    object6 = object3;
                } while (false);
                bool leave = false;
                for (;;) {
                    auto* child_C = object5->field_C.get();
                    if (child_C) {
                        call(imported(game::exe::var::imports::enterCriticalSection), 0, {child_C});
                        ++child_C->field_18;
                    }
                    const s32 value_50 = object5->field_50;
                    if (child_C) {
                        --child_C->field_18;
                        call(imported(game::exe::var::imports::leaveCriticalSection), 0, {child_C});
                    }
                    if (s32(addressOf(object3)) >= value_50) {
                        leave = true;
                        break;
                    }
                    exe::AirOpsSlotRecord_Assign(item, object5->field_4C + s32(addressOf(object6)));
                    if (exe::AirOpsSlotRecord_IsOut(item)) break;
                    const s32 value_2C = item->field_2C;
                    if (value_2C == 2 || value_2C == 5) break;
                    object3 = advance(object3, 1);
                    object6 = advance(object6, 88);
                }
                if (!leave) {
                    if (s32(addressOf(object3)) <= 3) {
                        self->field_324.address = addressOf(object3);
                        self->field_320.address = 0;
                    }
                    else {
                        self->field_320.address = addressOf(advance(object3, -3));
                        self->field_324.address = addressOf(pointer<Object_4>(3));
                    }
                    exe::AirOpsSlotRecord_Assign(item, s32(addressOf(object3)) * 88 + object5->field_4C);
                    self->field_220 = item->field_28;
                }
            }
        }
    }
    else {
        self->field_320.address = addressOf(object3);
    }
    callVirtual(pointer<void>(at<s32>(&self->field_CC, self->field_30C * 4)), 13, {0});
    callVirtual(pointer<void>(at<s32>(self, s32(self->field_324.address) * 4 + 220)), 13, {1});
}

x32::Rep rows[] = {
    {EXE_ROW(fn::hud::BSP_HudSupportManagerScreen_SelectDeckSlot), "menu_hud_support_manager_screen_select_deck_slot", "HudSupportManagerScreen_SelectDeckSlot", GAME_MEMBER(HudSupportManagerScreen_SelectDeckSlot)},
};
const bool installed = install(rows);
}  // namespace
}
