// by hand: fix_menu, 15.12.2026; the judge: proven
#include "tactical_library_entry_destruct_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::menu_tactical_library_entry_destruct {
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
    {EXE_ROW(fn::other::BSP_TacticalLibraryEntry_Destruct), "menu_tactical_library_entry_destruct", "TacticalLibraryEntry_Destruct", GAME_MEMBER(TacticalLibraryEntry_Destruct)},
};
extern "C" const x32::Fn k3a_004FD1D0 = GAME_MEMBER(TacticalLibraryEntry_Destruct); extern "C" void k3_004FD1D0(x32::Cpu& c) { k3a_004FD1D0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
