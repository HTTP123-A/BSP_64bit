// orders_score.h - orders and score
#pragma once
#include "../gui_common.h"
#include "options_menu.h"

namespace gui::pause_options {

// ---- orders and score ------------------------------------------------------------------------------------------------------------------------

struct HudOrderScreen {
    uint32_t vtable, unknown04;
    Ptr32<GuiWidget> page;           // +08
    uint8_t unknown0C[0x50];
    uint8_t flag5C, flag5D, flag5E, unknown5F;
    float value60, value64;
    uint8_t unknown68[8];
    float value70;
    uint8_t unknown74[0xD];
    uint8_t flag81, flag82, flag83;
    uint32_t value84;                // +84: 128h at the start
    uint32_t value88;
    uint8_t flag8C;
};
static_assert(offsetof(HudOrderScreen, flag5C) == 0x5C && offsetof(HudOrderScreen, value70) == 0x70 && offsetof(HudOrderScreen, flag81) == 0x81);
static_assert(offsetof(HudOrderScreen, value84) == 0x84 && offsetof(HudOrderScreen, flag8C) == 0x8C);

// loads the page and sets the start values
inline void __fastcall registerOrderScreen(HudOrderScreen* self) {
    registerScreen(self);
    {
        const TempString pageName("GUI_order");
        self->page = loadPage(&pageName);
    }
    vcall<void, 0x14>(self);
    self->value88 = 0;
    self->flag8C = 0;
    self->flag5D = 0;
    self->flag5E = 0;
    self->flag5C = 0;
    self->flag81 = 0;
    self->flag82 = 0;
    self->value84 = 0x128;
    self->flag83 = 1;
    self->value60 = 0.0f;
    self->value64 = 0.0f;
    self->value70 = 0.0f;
}

struct HudScoreRow {
    NativeString name, shownName;
    uint32_t value10;
    uint8_t flag14, unknown15[3];
    uint32_t values18[3];
};
static_assert(sizeof(HudScoreRow) == 0x24 && offsetof(HudScoreRow, values18) == 0x18);

inline HudScoreRow* __fastcall assignScoreRow(HudScoreRow* self, int /*edx*/, const HudScoreRow* other) {
    assignString(&self->name, &other->name);
    assignString(&self->shownName, &other->shownName);
    self->value10 = other->value10;
    self->flag14 = other->flag14;
    self->values18[0] = other->values18[0];
    self->values18[1] = other->values18[1];
    self->values18[2] = other->values18[2];
    return self;
}

// hides "ping_1_Icon" ... "ping_5_Icon" of one row
inline void __stdcall hidePingIcons(const GuiWidget* row) {
    const Ptr32<const char>* const iconNames = ptr<const Ptr32<const char>>(game::kIconNames);
    for (int32_t i = 0; i < 5; ++i) {
        const TempString iconName(iconNames[i]);
        setVisible(findChild(row, &iconName), 0);
    }
}

}  // namespace gui::pause_options
