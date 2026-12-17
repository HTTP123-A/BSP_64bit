// by hand: fix_menu, 15.12.2026; the judge: proven
#include "hud_counter_layout_countdown_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::menu_hud_counter_layout_countdown {
namespace {
// 52A860
void HudCounter_LayoutCountdown(HudCounter* self, s32 arg1, char* to, s32 arg3) {
    String& string = argumentObject<String>(1);
    exe::GuiWidget_SetVisibilityRecursive(self->root, 1);
    callVirtual(self->root.get(), 13 /* SetVisible */, {1});
    exe::GuiWidget_SetVisibilityRecursive(self->root, 0);
    self->mode = 2;
    callVirtual(self->barFrame.get(), 13, {0});
    callVirtual(self->barLight.get(), 13, {0});
    callVirtual(self->barDark.get(), 13, {0});
    callVirtual(self->field_10.get(), 13, {0});
    callVirtual(self->field_14.get(), 13, {0});
    auto* firstText = self->firstText.get();
    struct { Object_2 part; u8 rest[8]; } local_{};
    Object_2& local = local_.part;
    local.field_0 = 0.5f;
    local.field_4 = 0.5f;
    callVirtual(firstText, 22 /* SetSizeAndRebuild */, {&local});
    self->firstText->alignment = 0;
    exe::GuiText_SetLocalisedSource(self->firstText, 0, &string, 1);
    float x = self->firstText->width / 960.0f;
    if (!(x > 0.04f)) x = 0.04f;
    self->secondText->secondPair = 0;
    auto* size = exe::GuiWidget_GetSize(self->secondText);
    auto* secondText = self->secondText.get();
    local.field_8 = size->field_0;
    local.field_C = size->field_4;
    local.field_8 = x;
    callVirtual(secondText, 22 /* SetSize */, {&local.field_8});
    auto* frame = self->frame.get();
    const float margin = self->margin;
    auto* p = &self->place;
    *p = float((double(margin) - self->origin) + (double(margin) + x));
    exe::GuiWidget_SetLocalPositionAndBounds(frame, p);
    exe::GuiWidget_SetLocalPositionAndBounds(self->edge, p);
    callVirtual(self->edge.get(), 13 /* SetVisible */, {1});
    auto* background = self->background.get();
    local.field_14 = 1.0f;
    local.field_10 = float((double(*p) - self->origin) / self->fullWidth);
    callVirtual(background, 18 /* SetScale */, {&local.field_10});
    exe::GuiWidget_GetResolvedPosition(self->edge, &local.field_24);
    local.field_0 = local.field_2C;
    const float x_28 = local.field_28;
    auto* resolvedPosition = exe::GuiWidget_GetResolvedPosition(self->background, &local.field_30);
    auto* edge = self->edge.get();
    const float x3 = float(*resolvedPosition + double(0.013f));
    local.field_1C = x_28;
    local.field_18 = x3;
    local.field_20 = local.field_0;
    exe::GuiWidget_SetResolvedPosition(edge, &local.field_18);
    auto* size2 = exe::GuiWidget_GetSize(self->edge);
    const float x_4 = size2->field_4;
    local.field_0 = float(x + double(0.035f));
    auto* edge2 = self->edge.get();
    local.field_4 = x_4;
    callVirtual(edge2, 22 /* SetSize */, {&local});
    callVirtual(self->frame.get(), 13 /* SetVisible */, {0});
    callVirtual(self->bar.get(), 13, {0});
    callVirtual(self->background.get(), 13 /* SetVisible */, {0});
    const float seconds = argumentObject<float>(3);
    self->field_98 = seconds;
    self->field_A0 = seconds >= 3600.0f ? 0 : seconds >= 60.0f ? 1 : 2;
    string.destroy();
}

x32::Rep rows[] = {
    {EXE_ROW(fn::hud::BSP_HudCounter_LayoutCountdown), "menu_hud_counter_layout_countdown", "HudCounter_LayoutCountdown", GAME_MEMBER(HudCounter_LayoutCountdown)},
};
extern "C" const x32::Fn k3a_0052A860 = GAME_MEMBER(HudCounter_LayoutCountdown); extern "C" void k3_0052A860(x32::Cpu& c) { k3a_0052A860(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
