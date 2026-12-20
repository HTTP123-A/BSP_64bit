// by hand: fix_ai, 15.12.2026; the judge: weak
#include "own/auto/checked_iterators.h"
#include "hb83d90_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::hb83d90 {
namespace {
// B83D90
// a place in the list is a pair {list, node}; the result is the place behind the erased ones
ListPlace* SceneRegistry_EraseRange(SceneRegistry* self, ListPlace* result, List* list, ListNode* node, List* lastList, ListNode* last) {
    List* own = &self->list;
    auto* first = own->end->next.get();
    ::game::checked::checkIteratorOwner(addressOf(list), addressOf(own));
    auto* end = node == first ? own->end.get() : nullptr;
    if (node == first) ::game::checked::checkIteratorOwner(addressOf(lastList), addressOf(own));
    if (node == first && last == end) {
        exe::SceneRegistry_ClearAndReset(self);
        result->list.address = addressOf(own);
        result->node = own->end->next;
        return result;
    }
    for (;;) {
        ::game::checked::checkIteratorOwner(addressOf(list), addressOf(lastList));
        if (node == last) break;
        ::game::checked::checkIteratorNode(addressOf(list), addressOf(node));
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
    {EXE_ROW(fn::other::BSP_SceneRegistry_EraseRange), "auto_scene", "SceneRegistry_EraseRange", GAME_MEMBER(SceneRegistry_EraseRange)},
};
extern "C" const x32::Fn k3a_00B83D90 = GAME_MEMBER(SceneRegistry_EraseRange); extern "C" void k3_00B83D90(x32::Cpu& c) { k3a_00B83D90(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
