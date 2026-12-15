// by hand: fix_ai, 15.12.2026; the judge: weak
#include "hb83d90_calls.h"

namespace game::hb83d90 {
namespace {
// B83D90
// a place in the list is a pair {list, node}; the result is the place behind the erased ones
ListPlace* SceneRegistry_EraseRange(SceneRegistry* self, ListPlace* result, List* list, ListNode* node, List*, ListNode* last) {
    List* own = &self->list;
    if (node == own->end->next.get() && last == own->end.get()) {
        exe::SceneRegistry_ClearAndReset(self);
        result->list.address = addressOf(own);
        result->node = own->end->next;
        return result;
    }
    while (node != last) {
        ListNode* next = node->next.get();
        ListPlace behind{};
        exe::SceneRegistry_EraseListEntry(self, &behind, list, node);
        node = next;
    }
    result->list.address = addressOf(list);
    result->node.address = addressOf(node);
    return result;
}

x32::Rep rows[] = {
    {0xB83D90, "auto_scene", "SceneRegistry_EraseRange", GAME_MEMBER(SceneRegistry_EraseRange)},
};
const bool installed = install(rows);
}  // namespace
}
