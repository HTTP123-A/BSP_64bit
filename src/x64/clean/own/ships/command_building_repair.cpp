// by hand: fix_rest, 15.12.2026; the judge: proven
#include "command_building_repair_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::ships_command_building_repair {
namespace {
// 6F47F0
// to polish: 2 places without a name
// health after a repair by this part of the full health
float repaired(const UnitInstance* unit, float part) {
    const float full = unit->field_36C, health = full * part + unit->field_370;
    return full > health ? health : full;
}

void CommandBuilding_Repair(CommandBuilding* self, UnitInstance* unit, float time, float duration) {
    auto* settings = exe::GameSingleton_00e19a64_GetOrCreate(self);
    const float part = float(double(at<float>(settings, self->field_770 * 4 + 44)) * time / duration);
    if (part > 0.0f && unit->field_36C > unit->field_370) exe::UnitInstance_SetHealth(unit, repaired(unit, part));

    settings = exe::GameSingleton_00e19a64_GetOrCreate(0);
    const float childPart = float(double(at<float>(settings, self->field_770 * 4 + 44)) * time / exe::GameSingleton_00e19a64_GetOrCreate(0)->field_40);
    if (!(childPart > 0.0f)) return;
    for (auto* child = unit->unitInstance_48.get(); child; child = child->unitInstance_44.get()) {
        if (!callVirtual<bool>(child, 23 /* IsKindOf */, {4})) continue;
        exe::UnitInstance_SetHealth(child, repaired(child, childPart));
        if (child->field_370 >= child->field_36C && child->field_5D != 0) {
            OwnedString key;
            exe::NativeString_Assign(&key, game::exe::var::text::destroyed);
            callVirtual(child, 103, {&key, 0});
        }
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_CommandBuilding_Repair), "ships_command_building_repair", "CommandBuilding_Repair", GAME_MEMBER(CommandBuilding_Repair)},
};
extern "C" const x32::Fn k3a_006F47F0 = GAME_MEMBER(CommandBuilding_Repair); extern "C" void k3_006F47F0(x32::Cpu& c) { k3a_006F47F0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
