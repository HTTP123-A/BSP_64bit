// by hand: fix_scene, 15.12.2026; the judge: proven
#include "hbdbc00_calls.h"

namespace game::hbdbc00 {
namespace {
// BDBC00
s32 VfsNameProbeVisitor_ReadProvider(VFS* self, Object_3* object, String* string) {
    auto* string2 = &self->field_8;
    string2->assign(*string);
    const s32 result = callVirtual<s32>(object->field_8.get(), 6, {string2});
    self->field_4 = u8(result);
    return result;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::VfsNameProbeVisitor_ReadProvider), "auto_scene", "VfsNameProbeVisitor_ReadProvider", GAME_MEMBER(VfsNameProbeVisitor_ReadProvider)},
};
const bool installed = install(rows);
}  // namespace
}
