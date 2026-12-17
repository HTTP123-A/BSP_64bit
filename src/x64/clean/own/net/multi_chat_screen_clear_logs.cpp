// by hand: fix_network, 15.12.2026; the judge: proven
#include "multi_chat_screen_clear_logs_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::net_multi_chat_screen_clear_logs {
namespace {
template <class F> void clear(NodeList& list, F&& destroyValue) {
    Node* node = list.head->next.get();
    list.head->next = list.head;
    list.head->before = list.head;
    list.count = 0;
    while (node != list.head.get()) {
        Node* const next = node->next.get();
        destroyValue(node->value);
        exe::free(node);
        node = next;
    }
}

// 5CFB80
void MultiChatScreen_ClearLogs(MultiChatScreen* self) {
    for (const u32 widget : self->widgets) exe::deleteLooseChildren(widget);
    clear(self->overlay, [](u8* value) { exe::STL_ChatOverlayList_DestroyNodeValue(value); });
    clear(self->history, [](u8* value) { exe::STL_ChatHistoryList_DestroyNodeValue(value); });
    clear(self->all, [](u8* value) { exe::STL_ChatHistoryList_DestroyNodeValue(value); });
    self->field_8D = 1;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_MultiChatScreen_ClearLogs), "net_multi_chat_screen_clear_logs", "MultiChatScreen_ClearLogs", GAME_MEMBER(MultiChatScreen_ClearLogs)},
};
extern "C" const x32::Fn k3a_005CFB80 = GAME_MEMBER(MultiChatScreen_ClearLogs); extern "C" void k3_005CFB80(x32::Cpu& c) { k3a_005CFB80(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
