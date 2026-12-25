// text_parts.h - a text on the screen (GuiText).
#pragma once
#include "widget_parts.h"

namespace menu {
enum TextAlignment : s32 { kAtStart, kCentred, kAtEnd };                  // left or top, middle, right or bottom
struct TextWidget : Widget {
    GAP(EC, F4);
    String source;                                                        // what was asked for: a key of the texts, or the text itself
    u8 hasOwnHeight, gapFD[3];
    s32 alignment, upAlignment;                                           // TextAlignment, across and upright
    Ref<void> font;
    GAP(10C, 114);
    float textWidth;                                                      // in pixels of a picture 960 wide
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
    u8 unknown1F0, gap1F1[3];                                             // ?
};
AT_OFFSET(TextWidget, source, 0xF4); AT_OFFSET(TextWidget, alignment, 0x100); AT_OFFSET(TextWidget, textWidth, 0x114); AT_OFFSET(TextWidget, font, 0x108); AT_OFFSET(TextWidget, stateColours, 0x11C); AT_OFFSET(TextWidget, hasShadow, 0x15C); AT_OFFSET(TextWidget, ownHeight, 0x178);
AT_OFFSET(TextWidget, shadow, 0x188); AT_OFFSET(TextWidget, shadowPreset, 0x1D0); AT_OFFSET(TextWidget, cache, 0x1EC); static_assert(sizeof(TextWidget) == 0x1F4);

struct ModelWidget : Widget { Ref<void> model; Counted<CountedObject> resource; Vec3 turn, place; String file, animation; };
AT_OFFSET(ModelWidget, file, 0x10C); static_assert(sizeof(ModelWidget) == 0x11C);
}  // namespace menu
