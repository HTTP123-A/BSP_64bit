// by hand: fix_network, 15.12.2026; the judge: proven
#include "h652ba0_calls.h"

namespace game::h652ba0 {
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
    {0x652BA0, "auto_menu", "Hud_UnitIconFrame", GAME_STDCALL(Hud_UnitIconFrame)},
};
const bool installed = install(rows);
}  // namespace
}
