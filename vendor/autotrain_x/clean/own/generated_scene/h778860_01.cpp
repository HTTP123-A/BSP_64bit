// by hand: fix_network, 15.12.2026; the judge: proven
#include "h778860_calls.h"

namespace game::h778860 {
namespace {
// 778860
s32 Unit_DirectorPathObject0(Unit* self) {
    auto* result = callVirtual<WeaponDirector*>(self, 69);
    if (!result) return 0;
    return exe::WeaponDirector_SlotPathObject(result, 0);
}

x32::Rep rows[] = {
    {0x778860, "auto_scene", "Unit_DirectorPathObject0", GAME_MEMBER(Unit_DirectorPathObject0)},
};
const bool installed = install(rows);
}  // namespace
}
