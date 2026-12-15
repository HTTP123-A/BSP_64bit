// by hand: fix_rest, 15.12.2026; the judge: proven
#include "h6e6b10_calls.h"

namespace game::h6e6b10 {
namespace {
// 6E6B10
// to polish: 4 places without a name
void SaveReader_ReadUnitHandle(SaveReader* self, Object_2* reader) {
    u32 handle{};
    callVirtual(reader, 4, {0, kText_id, 1, &handle});
    const s32 id = u16(handle);
    self->field_18 = id;
    if (id == 0) return;
    Observer* unit = id >= g_F89A10 ? pointer<Observer>(at<s32>(g_F89AA8, (id - g_F89A60) * 16 + 12))
                                    : pointer<Observer>(at<s32>(g_F89A54, (id - g_F89A0C) * 16 + 12));
    auto* before = self->observer_14.get();
    if (before == unit) return;
    if (before) exe::Observer_UnregisterPair(before, self);
    setRef(self->observer_14, unit);
    if (unit) exe::Observer_RegisterPair(unit, self);
}

x32::Rep rows[] = {
    {0x6E6B10, "auto_weapons", "SaveReader_ReadUnitHandle", GAME_MEMBER(SaveReader_ReadUnitHandle)},
};
const bool installed = install(rows);
}  // namespace
}
