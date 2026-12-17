// by hand: fix_network, 15.12.2026; the judge: proven
#include "hud_unit_icon_frame_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::menu_hud_unit_icon_frame {
namespace {
// 652BA0
s32 Hud_UnitIconFrame(Object_1* object) {
    if (object->field_4 == 0) return 0;
    if (!callVirtual<bool>(object->field_8.get(), 6, {22})) {
        if (callVirtual<bool>(object->field_8.get(), 6, {14})) return 13;
        if (!callVirtual<bool>(object->field_8.get(), 6, {21})) {
            if (callVirtual<bool>(object->field_8.get(), 6, {7})) return 4;
            if (callVirtual<bool>(object->field_8.get(), 6, {8})) return 5;
            if (callVirtual<bool>(object->field_8.get(), 6, {13})) {
                const s32 value = (object->field_8->field_808 != 0 ? 9 : 0) + 12;
                return value;
            }
            if (!callVirtual<bool>(object->field_8.get(), 6, {10})) return 14;
            return (object->field_8->field_808 != 0) + 7;
        }
    }
    return 16;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::hud::BSP_Hud_UnitIconFrame_00652BA0), "menu_hud_unit_icon_frame", "Hud_UnitIconFrame", GAME_STDCALL(Hud_UnitIconFrame)},
};
extern "C" const x32::Fn k3a_00652BA0 = GAME_STDCALL(Hud_UnitIconFrame); extern "C" void k3_00652BA0(x32::Cpu& c) { k3a_00652BA0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
