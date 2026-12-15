// by hand: fix_menu, 15.12.2026; the judge: weak
#include "ha82c00_calls.h"

namespace game::ha82c00 {
namespace {
// A82C00
void SoundSampleCache_ClearAndResetWord(SoundSampleCache* self) {
    auto* object = &self->field_4;
    Object_3 local{};
    for (;;) {
        auto* child_0 = object->field_4->field_0.get();
        auto* child_4 = object->field_4.get();
        local.field_0.address = addressOf(object);
        local.field_4.address = addressOf(child_0);
        if (local.field_4.get() == child_4) {
            g_F8BBE4 = 0;
            return;
        }
        callVirtual(self, 2, {&local});
    }
}

x32::Rep rows[] = {
    {0xA82C00, "auto_sound", "SoundSampleCache_ClearAndResetWord", GAME_MEMBER(SoundSampleCache_ClearAndResetWord)},
};
const bool installed = install(rows);
}  // namespace
}
