// by hand: fix_network, 15.12.2026; the judge: proven
#include "h535320_calls.h"

namespace game::h535320 {
namespace {
// 535320
s32 Material_CreateForEffectName(Material* self) {
    auto* result = callVirtual<Object_2*>(g_F8D394.get(), 18, {self});
    auto* allocateRawSlot = exe::Material_AllocateRawSlot();
    s32 constructWithEffect{};
    if (!allocateRawSlot) {
        constructWithEffect = 0;
    }
    else {
        constructWithEffect = exe::Material_ConstructWithEffect(allocateRawSlot, result);
    }
    letGo(result);
    return constructWithEffect;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::createMaterial), "auto_effects", "Material_CreateForEffectName", GAME_MEMBER(Material_CreateForEffectName)},
};
const bool installed = install(rows);
}  // namespace
}
