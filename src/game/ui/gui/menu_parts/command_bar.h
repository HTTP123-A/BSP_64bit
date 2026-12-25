// command_bar.h - the line of commands at the bottom of a menu
#pragma once
#include "../gui_common.h"
#include "common.h"
#include "credits.h"

namespace gui::menu_parts {

// ---------------------------------------------------------------- command bar and lists

struct CommandBarButton {
    Ptr32<GuiWidget> widget;
    uint8_t active;                  // +4: 0 = greyed out (guess)
    uint8_t unknown05[3];
};
struct CommandBar {
    uint32_t unknown00;
    Vector<CommandBarButton> buttons;   // +04
    uint32_t selected;               // +14
};
static_assert(sizeof(CommandBarButton) == 8 && offsetof(CommandBar, selected) == 0x14);

// look of one button: 0 = plain, 1 = selected, 2 = not active
inline void __fastcall paintCommandBarButton(CommandBar* self, int /*edx*/, uint32_t index) {
    const CommandBarButton* const button = self->buttons.first + index;
    const int32_t look = button->active == 0 ? 2 : index == self->selected ? 1 : 0;
    vcall<void, 0x88>(button->widget, look, 0, 1.0f);
}

inline int32_t multiplied(int32_t a, int32_t b) { return static_cast<int32_t>(static_cast<uint32_t>(a) * static_cast<uint32_t>(b)); }
// the place of a widget, `pixels` lines of a 768 line screen further down
inline Vec3 placeBelow(const GuiWidget* widget, int32_t pixels) {
    const float down = static_cast<float>(static_cast<double>(pixels) / 768.0);
    const Vec3* const at = localPosition(widget);
    return {at->x + 0.0f, at->y + down, at->z + 0.0f};
}

struct MainMenuListLayout {
    uint32_t unknown00;
    int32_t count;                   // +04
    int32_t spacing;                 // +08: in lines of a 768 line screen
    uint8_t unknown0C[0xC];
    Ptr32<GuiWidget> parent;         // +18
    Ptr32<GuiWidget> rowTemplate;    // +1C
    Ptr32<Ptr32<GuiWidget>> rows;    // +20: `count` copies of the template
    uint32_t value24, value28;       // set to 0 (meaning not proven)
    uint8_t flag2C;
    uint8_t unknown2D[3];
    uint32_t options[8];             // +30: the last 8 arguments (meaning not proven)
};
static_assert(offsetof(MainMenuListLayout, parent) == 0x18 && offsetof(MainMenuListLayout, rows) == 0x20 && offsetof(MainMenuListLayout, options) == 0x30);

// `count` copies of the child `name` below each other
inline void __fastcall initializeListLayout(MainMenuListLayout* self, int /*edx*/, GuiWidget* parent, const NativeString* name, int32_t count, int32_t spacing,
                                            uint32_t option0, uint32_t option1, uint32_t option2, uint32_t option3, uint32_t option4, uint32_t option5,
                                                uint32_t option6, uint32_t option7) {
    self->parent = parent;
    self->rowTemplate = findChild(parent, name);
    self->spacing = spacing;
    self->count = count;
    const uint64_t bytes = static_cast<uint64_t>(static_cast<uint32_t>(count)) * 4;
    self->rows = game::allocateArray<Ptr32<GuiWidget>*>(bytes > 0xFFFFFFFFu ? 0xFFFFFFFFu : static_cast<uint32_t>(bytes));      // new GuiWidget*[count]
    for (int32_t i = 0; i < self->count; ++i) {
        GuiWidget* const row = cloneWidget(self->rowTemplate);
        self->rows[i] = row;
        const Vec3 place = placeBelow(self->rowTemplate, multiplied(self->spacing, i));
        setLocalPosition(self->rows[i], &place);
        setVisible(self->rows[i], 1);
    }
    const uint32_t options[8] = {option0, option1, option2, option3, option4, option5, option6, option7};
    for (int32_t k = 0; k < 8; ++k) self->options[k] = options[k];
    self->flag2C = 1;
    self->value28 = 0;
    self->value24 = 0;
}

struct DebugTextList {
    uint32_t unknown00;
    int32_t shownRows;               // +04
    uint32_t unknown08;
    Ptr32<void> lines;               // +0C: array of lines
    int32_t lineCount;               // +10
    uint8_t unknown14[0x10];
    int32_t firstShown;              // +24
    int32_t selected;                // +28
};
static_assert(offsetof(DebugTextList, lines) == 0xC && offsetof(DebugTextList, firstShown) == 0x24);
inline void renderDebugList(DebugTextList* list) { game::debugTextListRender(list); }

// selects a line (around the ends) and scrolls it into view
inline void __fastcall setDebugSelection(DebugTextList* self, int /*edx*/, int32_t line) {
    const int32_t count = self->lineCount;
    self->selected = line;
    if (count > 0) {
        if (line < 0) self->selected = multiplied(1 - line / count, count) + line;
        const int32_t selected = self->selected % count;
        self->selected = selected;
        if (selected < self->firstShown) self->firstShown = selected;
        if (selected - self->firstShown > self->shownRows - 3) self->firstShown = selected - self->shownRows + 3;
    }
    renderDebugList(self);
}

inline void __fastcall pollDebugUpDown(void* self) {
    constexpr int32_t kActionUp = 0x46, kActionDown = 0x47;
    const bool down = game::frontEndActionEdgeOrRepeat(theGame(), kActionDown);                                 // pressed or repeating
    const bool up = game::frontEndActionEdgeOrRepeat(theGame(), kActionUp);
    if (up) game::debugTextListPreviousEnabled(self);
    else if (down) game::debugTextListNextEnabled(self);
}

inline void __fastcall setDebugLines(DebugTextList* self, int /*edx*/, const void* lines, uint8_t toStart) {
    game::nativeStringVectorCopyContents(&self->lines, lines);
    if (toStart != 0) {
        self->selected = 0;
        self->firstShown = 0;
    }
    renderDebugList(self);
}

struct StdString {                   // std::string of the game's library
    uint32_t unknown00;
    char shortText[16];
    uint32_t length, capacity;
};
static_assert(sizeof(StdString) == 0x1C);
struct DebugRow {
    uint8_t enabled;
    uint8_t unknown01[3];
    StdString text;                  // +04
    Ptr32<GuiWidget> widget;         // +20
};
static_assert(sizeof(DebugRow) == 0x24);
struct DebugRowList {
    uint32_t unknown00;
    int32_t spacing;                 // +04: in lines of a 768 line screen
    uint32_t unknown08;
    Ptr32<GuiWidget> rowTemplate;    // +0C
    Vector<DebugRow> rows;           // +10
    int32_t selected;                // +20
};
static_assert(offsetof(DebugRowList, rows) == 0x10 && offsetof(DebugRowList, selected) == 0x20);

// one row with a widget of its own per text
inline void __fastcall setDebugRows(DebugRowList* self, int /*edx*/, const Vector<StdString>* texts, uint8_t toStart) {
    game::debugTextListClear(self);
    Vector<DebugRow>* const rows = &self->rows;
    DebugRow emptyRow = {};
    emptyRow.text.capacity = 15;
    game::tmplByteSboPairVectorResize(rows, texts->size(), emptyRow);
    for (uint32_t i = 0; i < rows->size(); ++i) {
        rows->first[i].enabled = 1;
        game::legacySboStringAssignSubstring(&rows->first[i].text, texts->first + i, 0, -1);                        // assign the whole text
        DebugRow* const row = rows->first + i;
        row->widget = cloneWidget(self->rowTemplate);
        const int32_t down = multiplied(self->spacing, static_cast<int32_t>(i));
        const Vec3 place = placeBelow(rows->first[i].widget, down);
        setLocalPosition(rows->first[i].widget, &place);
        setVisible(rows->first[i].widget, 1);
    }
    if (toStart != 0) self->selected = 0;
    game::debugTextListDeleteRows(self);                                                                     // draws the rows (the table calls it DeleteRows)
}

struct MainMenuCommandBar : Screen {
    uint8_t unknown08[0x18];
    uint8_t helpLineBelow;           // +20 (guess): which of the two help lines is shown
    uint8_t unknown21[0xB];
    Ptr32<GuiWidget> helpLines[2];   // +2C
    Ptr32<GuiWidget> commandTexts[5];   // +34
    Ptr32<GuiWidget> glyphs[5];      // +48
    NativeString commandSources[5];  // +5C
};
static_assert(offsetof(MainMenuCommandBar, helpLineBelow) == 0x20 && offsetof(MainMenuCommandBar, helpLines) == 0x2C && offsetof(MainMenuCommandBar, commandTexts) == 0x34);
static_assert(offsetof(MainMenuCommandBar, glyphs) == 0x48 && offsetof(MainMenuCommandBar, commandSources) == 0x5C);

// keeps the centre; the markers follow it unless the game says no (+19C4)
struct ViewScreen {
    uint8_t unknown00[0x48];
    Vec3 centre;
};
inline void __fastcall setViewCentre(ViewScreen* self, int /*edx*/, float x, float y, float z) {
    self->centre = {x, y, z};
    if (theGame()->flag19C4 == 0) game::hudMarkersScreenSetViewCentre(inGame()->markers, x, y);
}

inline void __fastcall hideGlyphWidgets(MainMenuCommandBar* self) {
    for (int32_t k = 0; k < 5; ++k) {
        setVisible(self->commandTexts[k], 0);
        setVisible(self->glyphs[k], 0);
    }
}

// 25.12: the briefing's list of objectives (menu state 0Ch) has a help line of its own, objective_helpline_Text of fe_helpline.lua: as wide as the
// list and below its last row. In the narrow usual one a hint of four lines grew upwards over the rows. A layout without it: the usual line
constexpr int32_t kObjectivePage = 0xC;
inline GuiWidget* objectiveHelpLine(const MainMenuCommandBar* self) {
    if (self->helpLines[0] == nullptr) return nullptr;
    Ptr32<GuiWidget> line;
    findChild(&line, self->helpLines[0]->parent, "objective_helpline_Text");
    return line;
}

// empty help lines; command texts white with a shadow or (game flag 61Fh off) black without
inline void __fastcall enterCommandBar(MainMenuCommandBar* self) {
    game::guiTextSetLocalisedCString(self->helpLines[0], "", 0);
    game::guiTextSetLocalisedCString(self->helpLines[1], "", 0);
    if (GuiWidget* const line = objectiveHelpLine(self)) game::guiTextSetLocalisedCString(line, "", 0);
    for (int32_t k = 0; k < 5; ++k) {
        const float shade = theGame()->hudOff != 0 ? 1.0f : 0.0f;
        const Colour colour = {shade, shade, shade, 1.0f};
        setColour(self->commandTexts[k], &colour);
        const uint8_t shadow = theGame()->hudOff;
        const Colour shadowColour = {0.0f, 0.0f, 0.0f, shadow != 0 ? 1.0f : 0.0f};
        game::guiTextConfigureShadow(self->commandTexts[k], static_cast<uint32_t>(shadow), 0, 0.05f, &shadowColour);
        setText(self->commandTexts[k], &self->commandSources[k]);
    }
}

inline void __fastcall setHelpLine(MainMenuCommandBar* self, int /*edx*/, const NativeString* text) {
    if (self->shown == 0) showScreen(self);
    setText(self->helpLines[0], text);
    setText(self->helpLines[1], text);
    const uint8_t below = self->helpLineBelow;
    GuiWidget* const line = objectiveHelpLine(self);
    const bool onObjectives = line != nullptr && below == 0 && global<int32_t>(game::kMenuState) == kObjectivePage;
    if (line != nullptr) {
        setText(line, text);
        setVisible(line, onObjectives);
    }
    setVisible(self->helpLines[0], below == 0 && !onObjectives);
    setVisible(self->helpLines[1], below);
    self->helpLineBelow = below;
}

}  // namespace gui::menu_parts
