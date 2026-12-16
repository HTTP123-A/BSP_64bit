// tick_order.cpp - the tree of things that are called every frame: children stand in the order of their number, equal ones in the order of their coming.
#include "memory.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../exe/addresses.h"

namespace game {
namespace {
struct LockOwner { Ref<u32> table; Ref<Lock> lock; };
struct Node {
    Ref<u32> table;
    Ref<Node> parent, previous, next;
    u32 unused[2];
    s32 order;
    Ref<Node> first, last;
    s32 count;
};
static_assert(offsetof(Node, order) == 0x18 && offsetof(Node, count) == 0x24);

Lock* lockOfTree() { return call<LockOwner*>(::game::exe::fn::shared::lockOfTree, 0)->lock.get(); }
void takeOut(Node& parent, Node* child) {
    (child->previous ? child->previous->next : parent.first) = child->next;
    (child->next ? child->next->previous : parent.last) = child->previous;
    child->parent.address = child->previous.address = child->next.address = 0;
    --parent.count;
}
void putIn(Node& parent, Node* child) {
    Node* behind = parent.first.get();
    while (behind && behind->order <= child->order) behind = behind->next.get();
    setRef(child->parent, &parent);
    setRef(child->next, behind);
    child->previous = behind ? behind->previous : parent.last;
    setRef(child->previous ? child->previous->next : parent.first, child);
    setRef(behind ? behind->previous : parent.last, child);
    ++parent.count;
}
void moveUnder(Node* parent, Node* child) {
    const Guard guard(lockOfTree());
    if (child->parent.get() == parent) return;
    if (child->parent) takeOut(*child->parent.get(), child);
    putIn(*parent, child);
}
void remove(Node* parent, Node* child) {
    const Guard guard(lockOfTree());
    takeOut(*parent, child);
}
}  // namespace

static x32::Rep rows[] = {
    {EXE_ROW(fn::step::move), "shared_tick_order", "move_under", GAME_MEMBER(moveUnder)},
    {EXE_ROW(fn::other::BSP_TickSubList_UnlinkFromReceiver), "shared_tick_order", "remove", GAME_MEMBER(remove)},
};
static const bool registered = install(rows);
extern "C" int x64_keep_shared_tick_order() { return registered; }
}  // namespace game
