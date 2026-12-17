// by hand: fix_menu, 15.12.2026; the judge: proven
#include "hud_counter_layout_value_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::menu_hud_counter_layout_value {
namespace {
// 52A100
// to polish: 20 places without a name
void HudCounter_LayoutValue(HudCounter* self, s32 arg1, char* to, s32 arg3, char* to2, s32 arg5, s32 arg6) {
    String& string = argumentObject<String>(1);
    String& string2 = argumentObject<String>(3);
    self->mode = 1;
    exe::GuiWidget_SetVisibilityRecursive(self->root, 1);
    callVirtual(self->root.get(), 13 /* SetVisible */, {1});
    exe::GuiWidget_SetVisibilityRecursive(self->root, 0);
    callVirtual(self->barFrame.get(), 13, {0});
    callVirtual(self->barLight.get(), 13, {0});
    callVirtual(self->barDark.get(), 13, {0});
    auto* characters = string.characters.get();
    auto* string3 = &self->first;
    if (string3 != &string) {
        exe::NativeString_Resize(string3, string.length, 1);
        if (string.length != 0) std::memcpy(string3->characters.get(), characters, u32(string3->length));
    }
    callVirtual(self->field_10.get(), 34, {at<s32>(&string2, 8), 0, 1.0f});
    auto* firstText = self->firstText.get();
    struct { Object_3 part; u8 rest[8]; } local_{};
    Object_3& local = local_.part;
    local.field_0 = 0.5f;
    local.field_4 = 0.5f;
    callVirtual(firstText, 22 /* SetSizeAndRebuild */, {&local});
    self->firstText->alignment = 0;
    self->firstText->field_FC = 0;
    exe::GuiText_SetLocalisedSource(self->firstText, 0, string3, 1);
    auto* string4 = &self->second;
    string4->assign(string2);
    callVirtual(self->field_14.get(), 34, {at<s32>(&string2, 12), 0, 1.0f});
    auto* secondText = self->secondText.get();
    local.field_0 = 0.5f;
    local.field_4 = 0.5f;
    callVirtual(secondText, 22 /* SetSizeAndRebuild */, {&local});
    self->secondText->alignment = 0;
    self->secondText->field_FC = 0;
    exe::GuiText_SetLocalisedSource(self->secondText, 0, string4, 1);
    auto* firstText2 = self->firstText.get();
    at<float>(&string2, 12) = self->secondText->width / 9.6e+02f;
    at<float>(&string2, 8) = firstText2->width / 9.6e+02f;
    const float x = !(at<float>(&string2, 8) > at<float>(&string2, 12)) ? at<float>(&string2, 12) : at<float>(&string2, 8);
    at<float>(&string2, 8) = x;
    if (!(at<float>(&string2, 8) > 0.1f)) at<float>(&string2, 8) = 0.1f;
    auto* frame = self->frame.get();
    auto* p = &self->place;
    *p = self->margin + at<float>(&string2, 8);
    exe::GuiWidget_SetLocalPositionAndBounds(frame, p);
    exe::GuiWidget_SetLocalPositionAndBounds(self->edge, p);
    const float x2 = *p - self->origin;
    auto* background = self->background.get();
    local.field_C = 1.0f;
    local.field_8 = x2 / self->fullWidth;
    callVirtual(background, 18 /* SetScale */, {&local.field_8});
    exe::GuiWidget_GetResolvedPosition(self->edge, &local.field_1C);
    auto* background2 = self->background.get();
    local.field_0 = local.field_24;
    at<float>(&string2, 12) = local.field_20;
    auto* resolvedPosition = exe::GuiWidget_GetResolvedPosition(background2, &local.field_28);
    at<float>(&string2, 8) = *resolvedPosition;
    auto* edge = self->edge.get();
    local.field_14 = at<float>(&string2, 12);
    local.field_10 = at<float>(&string2, 8) - 0.02f;
    local.field_18 = local.field_0;
    exe::GuiWidget_SetResolvedPosition(edge, &local.field_10);
    auto* size = exe::GuiWidget_GetSize(self->edge);
    auto* background3 = self->background.get();
    at<float>(&string2, 12) = size->field_4;
    auto* size2 = exe::GuiWidget_GetSize(background3);
    at<float>(&string2, 8) = size2->field_0;
    auto* edge2 = self->edge.get();
    local.field_4 = at<float>(&string2, 12);
    local.field_0 = at<float>(&string2, 8) * local.field_8 + 0.035f;
    callVirtual(edge2, 22 /* SetSize */, {&local});
    callVirtual(self->frame.get(), 13 /* SetVisible */, {0});
    callVirtual(self->bar.get(), 13, {0});
    callVirtual(self->background.get(), 13 /* SetVisible */, {0});
    if (characters) {
        const s32 value = string.length + 1;
        exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(0), characters, value, 1);
    }
    string2.destroy();
}

x32::Rep rows[] = {
    {EXE_ROW(fn::hud::BSP_HudCounter_LayoutValue), "menu_hud_counter_layout_value", "HudCounter_LayoutValue", GAME_MEMBER(HudCounter_LayoutValue)},
};
extern "C" const x32::Fn k3a_0052A100 = GAME_MEMBER(HudCounter_LayoutValue); extern "C" void k3_0052A100(x32::Cpu& c) { k3a_0052A100(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
