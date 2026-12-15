// by hand: fix_menu, 15.12.2026; the judge: proven
#include "h4fd1d0_calls.h"

namespace game::h4fd1d0 {
namespace {
// 4FD1D0
// to polish: 2 places without a name
void TacticalLibraryEntry_Destruct(TacticalLibraryEntry* self) {
    self->field_64.destroy();
    self->field_5C.destroy();
    self->field_54.destroy();
    self->field_4C.destroy();
    self->field_38.destroy();
    self->field_30.destroy();
    self->name.destroy();
    auto* secondPicture = self->secondPicture.get();
    const s32 global_CE2220 = g_CE2220;
    if (secondPicture) {
        if (call<s32>(u32(global_CE2220), 0, {advance(secondPicture, 4)}) == 0) callVirtual(secondPicture, 0);
        self->secondPicture.address = 0;
    }
    auto* picture = self->picture.get();
    if (picture) {
        if (call<s32>(u32(global_CE2220), 0, {advance(picture, 4)}) == 0) callVirtual(picture, 0);
        self->picture.address = 0;
    }
}

x32::Rep rows[] = {
    {0x4FD1D0, "auto_menu", "TacticalLibraryEntry_Destruct", GAME_MEMBER(TacticalLibraryEntry_Destruct)},
};
const bool installed = install(rows);
}  // namespace
}
