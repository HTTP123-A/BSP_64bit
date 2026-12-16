// by hand: fix_rest, 15.12.2026; the judge: proven
#include "h6e6b10_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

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
    {EXE_ROW(fn::other::BSP_SaveReader_ReadUnitHandle), "auto_weapons", "SaveReader_ReadUnitHandle", GAME_MEMBER(SaveReader_ReadUnitHandle)},
};
extern "C" const x32::Fn k3a_006E6B10 = GAME_MEMBER(SaveReader_ReadUnitHandle); extern "C" void k3_006E6B10(x32::Cpu& c) { k3a_006E6B10(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
