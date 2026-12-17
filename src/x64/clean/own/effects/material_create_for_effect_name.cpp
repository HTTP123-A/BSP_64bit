// by hand: fix_network, 15.12.2026; the judge: proven
#include "material_create_for_effect_name_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::effects_material_create_for_effect_name {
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
    {EXE_ROW(fn::menu::createMaterial), "effects_material_create_for_effect_name", "Material_CreateForEffectName", GAME_MEMBER(Material_CreateForEffectName)},
};
extern "C" const x32::Fn k3a_00535320 = GAME_MEMBER(Material_CreateForEffectName); extern "C" void k3_00535320(x32::Cpu& c) { k3a_00535320(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
