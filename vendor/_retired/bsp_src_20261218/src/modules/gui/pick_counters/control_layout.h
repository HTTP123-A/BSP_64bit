// control_layout.h - control layout screen
#pragma once
#include "../gui_common.h"
#include "common.h"

namespace gui::pick_counters {

// ---------------------------------------------------------------- control layout screen
struct KeyedTextWidget : GuiWidget {
    uint8_t unknownE4[0x10];
    NativeString textKey;            // +F4
};
static_assert(sizeof(KeyedTextWidget) == 0xFC);
struct ControlLayoutScreen {
    uint32_t vtable;
    uint32_t unknown04;
    uint32_t vtable08, vtable0C;
    Ptr32<GuiWidget> page10, page14;
    uint32_t unknown18;
    Ptr32<GuiWidget> groups[3];      // +1C: plane, ship, submarine
};
static_assert(offsetof(ControlLayoutScreen, page14) == 0x14 && offsetof(ControlLayoutScreen, groups) == 0x1C);

inline void __fastcall destructControlLayout(ControlLayoutScreen* self, int /*edx*/) {
    self->vtable = game::kControlLayoutScreenVtableCECF48;
    self->vtable08 = game::kControlLayoutScreenVtableCECF34;
    self->vtable0C = game::kControlLayoutScreenVtable;
    removePage(&self->page10);
    removePage(&self->page14);
    self->vtable08 = game::kTacticalLibraryScreenVtable;
    game::frontEndScreenDestruct(self);
}

// finds the three groups and keeps the text keys of their stick labels
inline void __fastcall bindControlLayout(ControlLayoutScreen* self, int /*edx*/) {
    const auto findGroup = [self](int32_t index, const char* name) {
        const TempString nameString(name);
        self->groups[index] = findChild(self->page14, &nameString);
    };
    findGroup(0, "Plane_Group");
    findGroup(1, "Ship_Group");
    findGroup(2, "Submarine_Group");
    const Ptr32<const char>* const labelNames = ptr<const Ptr32<const char>>(game::kLabelNames);    // [stick][3]: "LeftStickVert_Text", ..Horz.., ..Click.., then Right
    NativeString* key = ptr<NativeString>(game::kRepeatKey);                                       // [stick][group][3]
    for (int32_t stick = 0; stick < 2; ++stick) {
        for (int32_t group = 0; group < 3; ++group) {
            for (int32_t label = 0; label < 3; ++label) {
                const TempString nameString(labelNames[3 * stick + label]);
                const GuiWidget* const text = findChild(self->groups[group], &nameString);
                assignString(key, &static_cast<const KeyedTextWidget*>(text)->textKey);
                ++key;
            }
        }
    }
}

}  // namespace gui::pick_counters
