// by hand: fix_menu, 15.12.2026; the judge: weak
#include "h45dca0_calls.h"

namespace game::h45dca0 {
namespace {
// 45DCA0
MovieTrack* EngineMovie_FindCameraTrack(EngineMovie* self) {
    u32 value = 0u;
    String string{};
    for (;;) {
        auto* child_68 = self->field_68.get();
        if (!child_68 || value >= u32(self->field_6C - s32(addressOf(child_68)) >> 2)) return nullptr;
        auto* copyName = exe::MovieTrack_CopyName(self->field_68.get()[s32(value)], &string);
        const s32 value_4 = copyName->field_4;
        bool yes{};
        if (value_4 == 0) {
            yes = false;
        }
        else {
            yes = exe::stricmp(value_4, kText_CameraPosition_01) == 0;
        }
        string.destroy();
        if (yes) return self->field_68.get()[s32(value)].get();
        ++value;
    }
}

x32::Rep rows[] = {
    {0x45DCA0, "auto_menu", "EngineMovie_FindCameraTrack", GAME_MEMBER(EngineMovie_FindCameraTrack)},
};
const bool installed = install(rows);
}  // namespace
}
