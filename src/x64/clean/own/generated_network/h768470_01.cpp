// by hand: fix_network, 15.12.2026; the judge: proven
#include "h768470_calls.h"

namespace game::h768470 {
namespace {
// 768470
void SessionMessage_MNETTABLESYNCENTITY_SYNC_Destruct(SessionMessage* self) {
    self->vtable = kTable_SessionMessage;
    self->field_28.destroy();
    auto* child_4 = self->direction.field_4.get();
    auto* object = &self->direction;
    u32 local[2]{};
    exe::function_6EE960(object, local, object, *child_4, object, child_4);
    exe::free(object->field_4);
    object->field_4.address = 0;
    object->field_8 = 0;
    self->vtable = kTable_SessionMessageRoot;
}

x32::Rep rows[] = {
    {0x768470, "auto_network", "SessionMessage_MNETTABLESYNCENTITY_SYNC_Destruct", GAME_MEMBER(SessionMessage_MNETTABLESYNCENTITY_SYNC_Destruct)},
};
const bool installed = install(rows);
}  // namespace
}
