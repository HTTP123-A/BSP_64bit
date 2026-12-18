// credits.h - credits
#pragma once
#include "../gui_common.h"

namespace gui::menu_parts {

// ---------------------------------------------------------------- credits

// a text with the focus is half transparent
inline void __stdcall dimFocusedCredit(const GuiWidget* widget, uint8_t focused) {
    if (widgetKind(widget) == kKindText) {
        setAlpha(widget, focused == 0 ? 1.0f : 0.5f);
        return;
    }
    widgetKind(widget);
}

struct CreditsItemStyle {
    int32_t type;                    // +00
    NativeString text;               // +04
    Colour colour;                   // +0C
    float offset;                    // +1C
    int32_t align;                   // +20
};
static_assert(offsetof(CreditsItemStyle, colour) == 0xC && offsetof(CreditsItemStyle, offset) == 0x1C && offsetof(CreditsItemStyle, align) == 0x20);

enum PropertyType : int32_t { kPropertyText = 0, kPropertyInt = 1, kPropertyFloat = 2, kPropertyColour = 8 };   // names from use

// reads property `name` of a configuration node when it is there
inline void readProperty(const void* node, const char* name, PropertyType type, void* value) {
    if (vcall<bool, 0x14>(node, 0, name)) vcall<void, 0x10>(node, 0, name, static_cast<int32_t>(type), value);
}

// the values without a property, then the properties that are there
inline void __fastcall readItemStyle(CreditsItemStyle* style, int /*edx*/, const void* node) {
    uint32_t& whiteMade = global<uint32_t>(game::kWhiteMade);
    Colour& white = global<Colour>(game::kWhite);                            // static local of the game
    const bool firstUse = (whiteMade & 1) == 0;
    style->type = 1;
    if (firstUse) {
        whiteMade |= 1;
        white = {1.0f, 1.0f, 1.0f, 1.0f};
    }
    style->colour = white;
    style->align = 2;
    style->offset = 0.0f;
    readProperty(node, "Type", kPropertyInt, &style->type);
    readProperty(node, "Text", kPropertyText, &style->text);
    readProperty(node, "Offset", kPropertyFloat, &style->offset);
    readProperty(node, "Color", kPropertyColour, &style->colour);
    readProperty(node, "Align", kPropertyInt, &style->align);
}

}  // namespace gui::menu_parts
