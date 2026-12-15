// text_parts.h - a text on the screen (GuiText).
#pragma once
#include "widget_parts.h"

namespace menu {
struct TextWidget : Widget {
    GAP(EC, FC);
    u8 hasOwnHeight, gapFD[0xB];
    Ref<void> font;
    GAP(10C, 118);
    u8 coloursSet, gap119[3];
    Colour stateColours[4];                                               // 0 normal, 1 chosen, 3 out of use
    u8 hasShadow, gap15D[3];
    u32 shadowKind;
    float shadowDistance;
    Colour shadowColour;
    float ownHeight;
    s32 cursorMode;
    u32 cursorPlace;
    Ref<void> cursor, shadow;                                             // nodes
    GAP(18C, 1C0);
    String shader, fontName;
    s32 shadowPreset;
    float fontScale;
    GAP(1D8, 1EC);
    Counted<CountedObject> cache;
    GAP(1F0, 1F4);
};
AT_OFFSET(TextWidget, font, 0x108); AT_OFFSET(TextWidget, stateColours, 0x11C); AT_OFFSET(TextWidget, hasShadow, 0x15C); AT_OFFSET(TextWidget, ownHeight, 0x178);
AT_OFFSET(TextWidget, shadow, 0x188); AT_OFFSET(TextWidget, shadowPreset, 0x1D0); AT_OFFSET(TextWidget, cache, 0x1EC); static_assert(sizeof(TextWidget) == 0x1F4);

struct ModelWidget : Widget { Ref<void> model; Counted<CountedObject> resource; Vec3 turn, place; String file, animation; };
AT_OFFSET(ModelWidget, file, 0x10C); static_assert(sizeof(ModelWidget) == 0x11C);
}  // namespace menu
