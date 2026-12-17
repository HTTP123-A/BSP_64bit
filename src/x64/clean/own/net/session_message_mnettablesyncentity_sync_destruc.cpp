// by hand: fix_network, 15.12.2026; the judge: proven
#include "session_message_mnettablesyncentity_sync_destruc_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::net_session_message_mnettablesyncentity_sync_destruc {
namespace {
// 768470
void SessionMessage_MNETTABLESYNCENTITY_SYNC_Destruct(SessionMessage* self) {
    self->vtable = game::exe::var::rdata::rdata_D03824;
    self->field_28.destroy();
    auto* child_4 = self->direction.field_4.get();
    auto* object = &self->direction;
    u32 local[2]{};
    exe::function_6EE960(object, local, object, *child_4, object, child_4);
    exe::free(object->field_4);
    object->field_4.address = 0;
    object->field_8 = 0;
    self->vtable = game::exe::vtable::Message;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::BSP_SessionMessage_MNETTABLESYNCENTITY_SYNC_Dest), "net_session_message_mnettablesyncentity_sync_destruc", "SessionMessage_MNETTABLESYNCENTITY_SYNC_Destruct", GAME_MEMBER(SessionMessage_MNETTABLESYNCENTITY_SYNC_Destruct)},
};
extern "C" const x32::Fn k3a_00768470 = GAME_MEMBER(SessionMessage_MNETTABLESYNCENTITY_SYNC_Destruct); extern "C" void k3_00768470(x32::Cpu& c) { k3a_00768470(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
