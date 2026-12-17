// by hand: fix_network, 15.12.2026; the judge: proven
#include "x_live_system_startup_calls.h"

namespace game::net_x_live_system_startup {
namespace {
// A44490
bool XLiveSystem_Startup(XLiveSystem* self, s32 session) {
    exe::XLiveSystem_ClearFriendsList(self);
    self->field_2210 = session;
    self->field_1BD5 = 0;
    std::memset(self->field_9C, 0, sizeof(self->field_9C));
    self->field_2060 = 0;
    self->field_205C = 0;
    for (NodeList& list : self->lists) {
        Node* node = list.head->next.get();
        list.head->next = list.head;
        list.head->before = list.head;
        list.count = 0;
        while (node != list.head.get()) {
            Node* const next = node->next.get();
            exe::free(node);
            node = next;
        }
    }
    self->field_EC = 1;
    return true;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::XLiveSystem_Startup), "net_x_live_system_startup", "XLiveSystem_Startup", GAME_MEMBER(XLiveSystem_Startup)},
};
const bool installed = install(rows);
}  // namespace
}
