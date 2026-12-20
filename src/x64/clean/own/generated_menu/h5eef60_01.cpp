// by hand: fix_menu, 15.12.2026; the judge: weak
#include "own/auto/checked_iterators.h"
#include "h5eef60_calls.h"

namespace game::h5eef60 {
namespace {
// 5EEF60
// to polish: block left with break
void HudObjectivesScreen_Update(HudObjectivesScreen* self, u32) {
    do {
        auto* child_6C = self->field_6C.get();
        if (!child_6C) {
            if (exe::InputAction_WasPressedThisFrame(75) == 0) {
                const s32 global_E18D1C = g_E18D1C;
                if (global_E18D1C != 0 && g_E18D20 - global_E18D1C >> 2 != 0) break;
            }
            exe::HudObjectivesScreen_SetExpanded(self, 0);
        }
        else {
            if (self->field_68.get() != child_6C) {
                self->field_68.address = addressOf(child_6C);
                u32 value = 0u;
                for (;;) {
                    auto* child_54 = self->field_54.get();
                    if (!child_54 || value >= u32(self->field_58 - s32(addressOf(child_54)) >> 2)) break;
                    checked::checkIndex<4>(advance(self, 80), value);
                    if (self->field_54.get()[s32(value)].get() == self->field_68.get()) self->field_60 = value;
                    ++value;
                }
                exe::GuiListbox_SelectIndex(self->guiListbox_34, self->field_60);
            }
            self->field_6C.address = 0;
        }
    } while (false);
    if (exe::InputAction_WasPressedThisFrame(200) != 0) exe::HudObjectivesScreen_SetExpanded(self, self->guiListbox_34->field_85 == 0);
    if (self->field_65 == 0) exe::HudObjectivesScreen_RefreshRows(self);
    Object_2 local{};
    if (self->field_70 != 0) {
        s32 value3{};
        if (self->field_64 == 0) {
            exe::GuiText_SetLocalisedCString(self->guiText_28, 1, kText_ingame_objgui_noactive, 1);
            value3 = 0;
        }
        else {
            if (exe::InputAction_WasPressedThisFrame(201) != 0) {
                auto* result = exe::function_A9AC50(self->guiListbox_34);
                const u32 value_8 = result->field_8;
                const u32 selectedIndex = exe::GuiListbox_GetSelectedIndex(self->guiListbox_34);
                exe::GuiListbox_SelectIndex(self->guiListbox_34, (selectedIndex + 1) % value_8);
            }
            const u32 selectedIndex2 = exe::GuiListbox_GetSelectedIndex(self->guiListbox_34);
            self->field_60 = selectedIndex2;
            checked::checkIndex<4>(advance(self, 80), selectedIndex2);
            const s32 value4 = addressOf(advance(self->field_54.get()[s32(selectedIndex2)].get(), 12));
            exe::GuiText_SetLocalisedSource(self->guiText_28, 1, value4, 1);
            const u32 value_60 = self->field_60;
            checked::checkIndex<4>(advance(self, 80), value_60);
            auto* guiText_28 = self->guiText_28.get();
            exe::GuiText_SetLocalisedSource(guiText_28, 1, advance(self->field_54.get()[s32(value_60)].get(), 12), 1);
            const u32 value_602 = self->field_60;
            checked::checkIndex<4>(advance(self, 64), value_602);
            auto* resolvedPosition = exe::GuiWidget_GetResolvedPosition(self->field_44.get()[s32(value_602)], &local.field_2C);
            auto* guiWidget_3C = self->guiWidget_3C.get();
            const float x = resolvedPosition->y + 0.0f;
            local.field_0 = resolvedPosition->z - 1.0f;
            local.field_C = 0.0f + resolvedPosition->x;
            local.field_10 = x;
            local.field_14 = local.field_0;
            exe::GuiWidget_SetResolvedPosition(guiWidget_3C, &local.field_C);
            value3 = 1;
        }
        callVirtual(self->guiWidget_3C.get(), 13 /* SetVisible */, {value3});
        exe::GuiWidget_GetResolvedPosition(self->guiWidget_1C, &local.field_1C);
        auto* size = exe::GuiWidget_GetSize(self->guiWidget_1C);
        const float x_0 = size->field_0;
        local.field_10 = size->field_4;
        auto* guiWidget_20 = self->guiWidget_20.get();
        local.field_C = x_0;
        local.field_0 = local.field_1C + 0.001f;
        local.field_4 = local.field_20 + local.field_10;
        local.field_8 = local.field_24 + 0.0f;
        exe::GuiWidget_SetResolvedPosition(guiWidget_20, &local);
        auto* guiText_282 = self->guiText_28.get();
        local.field_0 = floatOf(s16(guiText_282->font->field_14));
        const s32 value_110 = guiText_282->field_110;
        local.field_0 = float(s32(bitsOf(local.field_0))) / 7.2e+02f;
        const float x_02 = local.field_0;
        float x2 = float(guiText_282->field_110);
        if (value_110 < 0) x2 += 4.2949673e+09f;
        const float x3 = x_02 * x2;
        auto* size2 = exe::GuiWidget_GetSize(self->guiWidget_20);
        const float x_03 = size2->field_0;
        auto* guiWidget_202 = self->guiWidget_20.get();
        local.field_4 = x3;
        local.field_0 = x_03;
        callVirtual(guiWidget_202, 22 /* SetSize */, {&local});
        const float x_10 = local.field_10;
        auto* guiWidget_24 = self->guiWidget_24.get();
        local.field_30 = bitsOf(x_10 + x_10 + x3);
        local.field_0 = local.field_1C + local.field_C;
        local.field_4 = floatOf(local.field_30) + local.field_20;
        local.field_8 = local.field_24 + 0.0f;
        exe::GuiWidget_SetResolvedPosition(guiWidget_24, &local);
        auto* guiText_283 = self->guiText_28.get();
        local.field_0 = local.field_1C + 0.02f;
        local.field_4 = local.field_20 + local.field_10;
        local.field_8 = local.field_24 - 1e+01f;
        exe::GuiWidget_SetResolvedPosition(guiText_283, &local);
    }
    u32 value5 = 0u;
    for (;;) {
        auto* child_542 = self->field_54.get();
        if (!child_542 || value5 >= u32(self->field_58 - s32(addressOf(child_542)) >> 2)) {
            callVirtual(self->field_14.get(), 13, {self->field_70});
            exe::GuiElement_ApplyHighlightPulse(self->guiWidget_3C, self->field_70, 0, 1, 1.0f);
            return;
        }
        checked::checkIndex<4>(advance(self, 80), value5);
        if (self->field_54.get()[s32(value5)]->field_1C == 1) {
            local.field_1C = 0.0f;
            local.field_20 = 0.45f;
            local.field_24 = 0.0f;
            local.field_28 = 1.0f;
            local.field_2C = local.field_1C;
            local.field_30 = bitsOf(local.field_20);
            local.field_34 = bitsOf(local.field_24);
            local.field_38 = bitsOf(local.field_28);
        }
        else if ((checked::checkIndex<4>(advance(self, 80), value5), self->field_54.get()[s32(value5)]->field_1C == 2)) {
            local.field_C = 0.75f;
            local.field_10 = 0.0f;
            local.field_14 = 0.0f;
            local.field_18 = 1.0f;
            local.field_2C = local.field_C;
            local.field_30 = bitsOf(local.field_10);
            local.field_34 = bitsOf(local.field_14);
            local.field_38 = bitsOf(local.field_18);
        }
        else {
            if (!(g_E1962C & 1)) {
                global<u32>(game::exe::var::data::data_E1962C) |= 1;
                g_E1961C = 1.0f;
                g_E19620 = 1.0f;
                g_E19624 = 1.0f;
                g_E19628 = 1.0f;
            }
            local.field_2C = floatOf(global<s32>(game::exe::var::data::data_E1961C));
            local.field_30 = global<s32>(game::exe::var::data::data_E19620);
            local.field_34 = global<s32>(game::exe::var::data::data_E19624);
            local.field_38 = global<s32>(game::exe::var::data::data_E19628);
        }
        checked::checkIndex<4>(advance(self, 64), value5);
        callVirtual(self->field_44.get()[s32(value5)].get(), 20 /* SetColor */, {&local.field_2C});
        ++value5;
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::HudObjectivesScreen_Update), "auto_menu", "HudObjectivesScreen_Update", GAME_MEMBER(HudObjectivesScreen_Update)},
};
const bool installed = install(rows);
}  // namespace
}
