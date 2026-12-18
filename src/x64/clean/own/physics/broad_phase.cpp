// broad_phase.cpp - which boxes overlap? Along each axis the ends of all boxes stand in one sorted list. From step to step a box moves past few neighbours:
// where a lower end passes an upper end, two boxes begin or cease to overlap on this axis.
#include "physics.h"
#include "physics_entry.h"
#include <vector>

namespace game::physics {
namespace {
constexpr u32 kManyAdded = 50;                                            // then sorting everything at once is faster

bool overlapOn(const Proxy& a, const Proxy& b, int axis) { return a.low[axis]->value <= b.high[axis]->value && b.low[axis]->value <= a.high[axis]->value; }
bool mayPair(const Proxy& a, const Proxy& b) { return !(a.isFixed && b.isFixed) && &a != &b; }

Pair* findPair(const Proxy& a, const Proxy& b) {
    const bool isFewer = a.pairs.count < b.pairs.count;
    const Proxy &searched = isFewer ? a : b, &partner = isFewer ? b : a;
    for (const Ref<Pair>& pair : searched.pairs) if (pair->a.get() == &partner || pair->b.get() == &partner) return pair.get();
    return nullptr;
}
void addPair(BroadPhase& list, Proxy* a, Proxy* b) {
    if (findPair(*a, *b)) return;
    Pair* pair = list.pairs.take();
    setRef(pair->a, std::min(a, b));                                      // the order decides which body is A of the contact
    setRef(pair->b, std::max(a, b));
    Ref<Pair> reference;
    setRef(reference, pair);
    appendPacked(a->pairs, reference);
    appendPacked(b->pairs, reference);
}
void removePair(BroadPhase& list, Pair* pair) {
    removeItem(pair->a->pairs, pair);
    removeItem(pair->b->pairs, pair);
    list.pairs.giveBack(pair);
}
bool moveBehind(Bound* bound, Bound* place) {
    if (bound == place || place->next.get() == bound) return false;
    bound->next->previous = bound->previous;
    bound->previous->next = bound->next;
    setRef(bound->previous, place);
    bound->next = place->next;
    setRef(place->next->previous, bound);
    setRef(place->next, bound);
    return true;
}

// Bound goes to its place in the sorted list of this axis, pairs begin and end on the way
class Sorter {
public:
    Sorter(BroadPhase& list, Proxy* proxy, int axis) : list_(list), bounds_(list.bounds[axis]), proxy_(proxy), axis_(axis) {}
    bool up(Bound* bound) {                                               // true: it moved
        Bound* at = bound->next.get();
        for (; at != &bounds_.tail && at->value < bound->value; at = at->next.get()) passed(at, bound->isLow() ? kEnds : kBegins, !bound->isLow());
        return moveBehind(bound, at->previous.get());
    }
    void down(Bound* bound) {
        Bound* at = bound->previous.get();
        for (; at != &bounds_.head && at->value > bound->value; at = at->previous.get()) passed(at, bound->isLow() ? kBegins : kEnds, !bound->isLow());
        moveBehind(bound, at);
    }
    void insert(Bound* bound) {                                           // a new end goes down to its place, no pairs (C36E20)
        Bound* at = bound->previous.get();
        while (at != &bounds_.head && at->value > bound->value) at = at->previous.get();
        moveBehind(bound, at);
    }
private:
    enum Effect { kBegins, kEnds };
    void passed(Bound* other, Effect effect, bool countsLow) {
        Proxy* partner = other->proxy();
        if (other->isLow() != countsLow || !mayPair(*proxy_, *partner)) return;
        if (!overlapOn(*proxy_, *partner, (axis_ + 1) % 3) || !overlapOn(*proxy_, *partner, (axis_ + 2) % 3)) return;
        if (effect == kBegins) return addPair(list_, proxy_, partner);
        if (Pair* pair = findPair(*proxy_, *partner)) removePair(list_, pair);
    }
    BroadPhase& list_;
    Pool<Bound>& bounds_;
    Proxy* proxy_;
    int axis_;
};

void moveOnAxis(BroadPhase& list, Proxy* proxy, int axis) {
    Bound *low = proxy->low[axis].get(), *high = proxy->high[axis].get();
    low->value = axisOf(proxy->box.low, axis);
    high->value = axisOf(proxy->box.high, axis);
    Sorter sorter(list, proxy, axis);
    for (Bound* bound : {low, high})                                      // as the exe C4BE10: the lower end first; up, and down only when it did not go up
        if (!sorter.up(bound)) sorter.down(bound);
}
void takeBounds(BroadPhase& list, Proxy* proxy) {
    for (int axis = 0; axis < 3; ++axis) {
        Bound *low = list.bounds[axis].take(), *high = list.bounds[axis].take();
        low->owner = addressOf(proxy) | Bound::kLow;
        high->owner = addressOf(proxy);
        low->value = axisOf(proxy->box.low, axis);
        high->value = axisOf(proxy->box.high, axis);
        setRef(proxy->low[axis], low);
        setRef(proxy->high[axis], high);
    }
    proxy->isSorted = 1;
}
void sortAxis(Pool<Bound>& bounds) {
    std::vector<Bound*> all;
    for (Bound& bound : bounds) all.push_back(&bound);
    std::stable_sort(all.begin(), all.end(), [](const Bound* a, const Bound* b) { return a->value < b->value; });
    Bound* before = &bounds.head;
    all.push_back(&bounds.tail);
    for (Bound* bound : all) {
        setRef(before->next, bound);
        setRef(bound->previous, before);
        before = bound;
    }
}
void sortEverything(BroadPhase& list) {
    for (const Ref<Proxy>& proxy : list.added) takeBounds(list, proxy.get());
    for (Pool<Proxy>* proxies : {&list.movable, &list.fixed})
        for (Proxy& proxy : *proxies) {
            proxy.pairs.count = 0;
            for (int axis = 0; axis < 3; ++axis) {
                proxy.low[axis]->value = axisOf(proxy.box.low, axis);
                proxy.high[axis]->value = axisOf(proxy.box.high, axis);
            }
        }
    while (list.pairs.count > 0) list.pairs.giveBack(list.pairs.head.next.get());
    for (Pool<Bound>& bounds : list.bounds) sortAxis(bounds);
    for (Bound& bound : list.bounds[0]) {                                 // every box against those that begin before it ends
        if (!bound.isLow()) continue;
        Proxy* proxy = bound.proxy();
        for (Bound* at = bound.next.get(); at != &list.bounds[0].tail && at->value <= proxy->box.high.x; at = at->next.get())
            if (at->isLow() && mayPair(*proxy, *at->proxy()) && proxy->box.touches(at->proxy()->box)) addPair(list, proxy, at->proxy());
    }
}
}  // namespace

Proxy* addProxy(BroadPhase& list, Body* body, const Box& box, u8 isFixed) {   // any byte but 0 means fixed, and the byte is stored as it came
    Proxy* proxy = (isFixed ? list.fixed : list.movable).take();
    setRef(proxy->body, body);
    proxy->isFixed = isFixed;
    proxy->box.low.x = box.low.x;                                         // one number after the other: the box may lie in the proxy's memory
    proxy->box.low.y = box.low.y;
    proxy->box.low.z = box.low.z;
    proxy->box.high.x = box.high.x;
    proxy->box.high.y = box.high.y;
    proxy->box.high.z = box.high.z;
    proxy->isSorted = 0;
    proxy->pairs = {};
    proxy->pairs.reserve(10);
    Ref<Proxy> reference;
    setRef(reference, proxy);
    appendPacked(list.added, reference);
    return proxy;
}
void removeProxy(BroadPhase& list, Proxy* proxy) {
    if (!proxy) return;
    if (proxy->isSorted) {
        while (proxy->pairs.count > 0) removePair(list, proxy->pairs[proxy->pairs.count - 1].get());
        for (int axis = 0; axis < 3; ++axis) {
            list.bounds[axis].giveBack(proxy->low[axis].get());
            list.bounds[axis].giveBack(proxy->high[axis].get());
        }
    } else {
        s32 i = indexOf(list.added, proxy);                               // the others keep their order
        if (i >= 0) for (--list.added.count; i < list.added.count; ++i) list.added[i] = list.added[i + 1];
    }
    release(proxy->pairs.items.get());
    (proxy->isFixed ? list.fixed : list.movable).giveBack(proxy);
}
void moveProxy(BroadPhase& list, Proxy* proxy) {
    if (!proxy->isSorted) return;
    for (int axis = 0; axis < 3; ++axis) moveOnAxis(list, proxy, axis);
}
void sortProxies(BroadPhase& list) {
    if (static_cast<u32>(list.added.count) > kManyAdded) {
        sortEverything(list);
        list.added.count = 0;
        return;
    }
    // as the exe C4C320 / C4C2A0: first the new ones (their ends on axes 0 and 1 put in place without pairs, axis 2 moved with its pairs), then every movable box on all axes
    for (const Ref<Proxy>& proxy : list.added) {
        takeBounds(list, proxy.get());
        for (int axis = 0; axis < 2; ++axis)
            for (Bound* bound : {proxy->low[axis].get(), proxy->high[axis].get()}) Sorter(list, proxy.get(), axis).insert(bound);
        moveOnAxis(list, proxy.get(), 2);
    }
    list.added.count = 0;
    for (Proxy& proxy : list.movable)
        for (int axis = 0; axis < 3; ++axis) moveOnAxis(list, &proxy, axis);
}

// ---- the table of the list
static Proxy* addEntry(BroadPhase* list, Body* body, const Box* box, u8 isFixed) { return addProxy(*list, body, *box, isFixed); }
static void removeEntry(BroadPhase* list, Proxy* proxy) { removeProxy(*list, proxy); }
static void moveEntry(BroadPhase* list, Proxy* proxy) { moveProxy(*list, proxy); }
static void sortEntry(BroadPhase* list) { sortProxies(*list); }
static s32 countEntry(BroadPhase* list) { return list->pairs.count; }
static Pair* firstEntry(BroadPhase* list) { return list->pairs.count ? list->pairs.head.next.get() : nullptr; }
static Pair* nextEntry(BroadPhase* list, Pair* pair) { return pair->next.get() == &list->pairs.tail ? nullptr : pair->next.get(); }

static x32::Rep rows[] = {
    {0xC54AA0, "physics", "add_proxy", GAME_MEMBER(addEntry)},
    {0xC4C380, "physics", "remove_proxy", GAME_MEMBER(removeEntry)},
    {0xC4C270, "physics", "move_proxy", GAME_MEMBER(moveEntry)},
    {0xC4C320, "physics", "sort_proxies", GAME_MEMBER(sortEntry)},
    {0xC32B30, "physics", "count_pairs", GAME_MEMBER(countEntry)},
    {0xC32B10, "physics", "first_pair", GAME_MEMBER(firstEntry)},
    {0xC32AF0, "physics", "next_pair", GAME_MEMBER(nextEntry)},
};
static const bool registered = install(rows);
extern "C" int x64_keep_physics_broad_phase() { return registered; }
}  // namespace game::physics
