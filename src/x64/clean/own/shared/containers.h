// containers.h - the containers inside game objects, each with the layout the game uses. All are plain memory: no constructor or destructor runs by itself.
//
//   Array<T>    items, count, capacity                 the game's own growing array (12 bytes)
//   Vector<T>   allocator, first, last, end            std::vector of its library (16 bytes)
//   List<T>     allocator, head, count                 std::list: a ring of nodes through head (12 bytes)
//   Tree<T>     allocator, head, count                 std::map / std::set: T = key and value (12 bytes)
//   Observed<T>, Counted<T>                            see below
// All of them can be used in  for (T& item : container).  Elements must not be added or removed while such a loop runs.
//
// What happens to the elements is said by Element<T>: plain data is copied, String and Counted know how to copy and end themselves.
#pragma once
#include "strings.h"
#include "tree_core.h"
#include "../exe/addresses.h"
#include <intrin.h>
#include <bit>

namespace game {
// ---- life of an element
template <class T> struct Element {
    static void begin(T& item) { std::memset(&item, 0, sizeof(T)); }
    static void copy(T& to, const T& from) { to = from; }                 // to = raw memory
    static void end(T&) {}
    static void assign(T& to, const T& from) { to = from; }
};
template <> struct Element<String> {
    static void begin(String& item) { item.construct(); }
    static void copy(String& to, const String& from) { to.construct(from); }
    static void end(String& item) { item.destroy(); }
    static void assign(String& to, const String& from) { to.assign(from.view()); }
};

// ---- a larger block for the elements, as the game does it (Array 8D59C0, std::vector _Umove): first a copy of every element, then the end of every old one.
// Never as bytes: an element may own memory or point into itself, and the copies take their blocks in the game's order.
template <class T> void moveElements(T* to, T* from, s32 count) {
    for (s32 i = 0; i < count; ++i) if (addressOf(&to[i]) != 0) Element<T>::copy(to[i], from[i]);                  // the game's placement new skips a null place
    for (s32 i = 0; i < count; ++i) Element<T>::end(from[i]);
}

// ---- object with a count of its users; its table's function 0 deletes it when the last one lets go
struct CountedObject { u32 table; s32 users; };
template <class T> struct Counted : Ref<T> {
    void set(T* to) {
        T* before = this->get();
        if (to == before) return;                                         // the users may be 0: up and down again would delete it
        if (to) _InterlockedIncrement(reinterpret_cast<WinLong*>(&to->users));
        this->address = addressOf(to);
        if (before && _InterlockedDecrement(reinterpret_cast<WinLong*>(&before->users)) == 0) callVirtual(before, 0);
    }
};
template <class T> struct Element<Counted<T>> {
    static void begin(Counted<T>& item) { item.address = 0; }
    static void copy(Counted<T>& to, const Counted<T>& from) { to.address = 0; to.set(from.get()); }
    static void end(Counted<T>& item) { item.set(nullptr); }
    static void assign(Counted<T>& to, const Counted<T>& from) { to.set(from.get()); }
};

// ---- growing array of the game
// A game array can wrap past the end of the address space.
template <class T> T* elementAt(Ref<T> base, s32 index) {
    base.address += static_cast<u32>(index) * static_cast<u32>(sizeof(T));
    return base.get();
}
template <class T> struct Array {
    Ref<T> items;
    s32 count, capacity;

    T* begin() const { return items.get(); }
    T* end() const { return items.get() + reach(); }
    T& operator[](s32 i) const { return items.get()[i]; }
    s32 reach() const {                                                   // the elements a loop of the game sees: it runs from items while below items + count, 32-bit addresses
        const u32 from = items.address, to = from + static_cast<u32>(count) * static_cast<u32>(sizeof(T));
        return to > from ? static_cast<s32>((to - from) / static_cast<u32>(sizeof(T))) : 0;
    }
    bool isEmpty() const { return count == 0; }
    // the game's search  for (p = items; p != items + count; ++p)  in 32-bit addresses: a count below 0 walks on past the block
    template <class F> T* findWalking(F matches) const {
        const u32 end = items.address + static_cast<u32>(count) * static_cast<u32>(sizeof(T));
        for (Ref<T> at = items; at.address != end; at.address += sizeof(T))
            if (matches(*at.get())) return at.get();
        return nullptr;
    }
    T* place(s32 i) const {                                               // where a new element goes, a 32-bit address as the game computes it (it wraps past 4 GB);
        return elementAt(items, i);
    }

    void reserve(s32 wanted) {
        wanted = std::max(wanted, 1);
        if (wanted <= capacity) return;
        T* larger = allocateArray<T>(wanted);
        moveElements(larger, items.get(), count);
        release(items.get());
        setRef(items, larger);
        capacity = wanted;
    }
    void resize(s32 wanted) {
        wanted = std::max(wanted, 0);
        if (wanted > capacity) reserve(wanted);
        for (s32 i = count; i < wanted; ++i) if (T* to = place(i)) Element<T>::begin(*to);   // 32-bit places as the game (59FCE0): a count below 0 wraps, a null place is skipped
        while (count > wanted) Element<T>::end(items[--count]);
        count = wanted;
    }
    // a full array grows to twice its room (the renderer's arrays) or to twice plus two (6BF739 joinQueue, 72F784 the sight's memory)
    enum class Growth { kTwice, kTwicePlusTwo };
    T& append(const T& item, Growth growth = Growth::kTwice) {
        const T* from = &item;
        const s32 inside = items && from >= begin() && from < end() ? static_cast<s32>(from - begin()) : -1;            // an element of this array (none without a block)
        if (count == capacity) reserve(static_cast<s32>(2u * static_cast<u32>(capacity) + (growth == Growth::kTwicePlusTwo ? 2u : 0u)));
        if (T* to = place(count)) Element<T>::copy(*to, inside >= 0 ? items[inside] : item);
        return items[count++];
    }
    void removeUnordered(s32 i) {                                         // the last element takes the place
        Element<T>::end(items[i]);
        if (--count != i) std::memcpy(static_cast<void*>(&items[i]), &items[count], sizeof(T));
    }
    void destroy() {                                                      // like the game: the fields are left as they are
        resize(0);
        release(items.get());
    }
};
static_assert(sizeof(Array<int>) == 12);

// ---- std::vector
template <class T> struct Vector {
    u32 allocator;
    Ref<T> first, last, limit;

    T* begin() const { return first.get(); }
    T* end() const { return first.get() + std::max(size(), 0); }        // the elements that size() counts, as the game's loops  for (i = 0; i < size(); ++i)
    // the game's  for (it = v.begin(); it != v.end(); ++it)  of the checked library: it complains (invalid parameter: the game ends) when
    // first lies behind last or a step reaches past last; last is read again at every step, as the iterator does
    template <class F> void walkChecked(F each) {
        const auto complain = [] { call(::game::exe::fn::crt::invalidParameter, 0); };
        if (first.address > last.address) complain();
        for (u32 at = first.address; at != last.address; at += sizeof(T)) {
            if (at >= last.address) complain();
            Ref<T> item; item.address = at;
            if constexpr (std::is_same_v<decltype(each(*item.get())), bool>) { if (each(*item.get())) return; }   // a bool answer true = found, stop
            else each(*item.get());
        }
    }
    T& operator[](s32 i) const { return first.get()[i]; }
    s32 size() const { return first ? elementsBetween(first, last) : 0; }
    s32 capacity() const { return first ? elementsBetween(first, limit) : 0; }
    static s32 elementsBetween(Ref<T> from, Ref<T> to) { return static_cast<s32>(to.address - from.address) / static_cast<s32>(sizeof(T)); }   // the library's signed division of the bytes
    // some functions of the game count by an exact division instead (the bytes shifted right by the power of 2 in the size, times the
    // inverse of its odd part): a distance that is no whole number of elements gives another number there (B76510)
    static s32 exactlyBetween(Ref<T> from, Ref<T> to) {
        constexpr int shift = std::countr_zero(static_cast<u32>(sizeof(T)));
        constexpr u32 odd = static_cast<u32>(sizeof(T)) >> shift;
        constexpr u32 inverse = [] { u32 x = odd; for (int i = 0; i < 5; ++i) x *= 2 - odd * x; return x; }();
        return static_cast<s32>(static_cast<u32>(static_cast<s32>(to.address - from.address) >> shift) * inverse);
    }
    s32 exactSize() const { return first ? exactlyBetween(first, last) : 0; }
    s32 exactCapacity() const { return first ? exactlyBetween(first, limit) : 0; }
    static constexpr u32 kMaxSize = 0xFFFFFFFFu / sizeof(T);              // max_size() of the library
    bool isEmpty() const { return size() == 0; }

    void construct() { first.address = last.address = limit.address = 0; }
    void clear() {
        for (T& item : *this) Element<T>::end(item);
        last = first;
    }
    void destroy() {
        clear();
        release(first.get());
        construct();
    }
    void reserve(s32 wanted) {
        if (wanted <= capacity()) return;
        const s32 count = size();
        T* larger = allocateArray<T>(wanted);
        moveElements(larger, begin(), count);
        release(first.get());
        setRef(first, larger);
        setRef(last, larger + count);
        setRef(limit, larger + wanted);
    }
    // push_back of the library (B88D50): with room left the item is copied behind the last one, else it is inserted at the end (_Insert_n)
    T& append(const T& item) {
        if (first && static_cast<u32>(exactSize()) < static_cast<u32>(exactCapacity())) {   // push_back counts by exact division
            if (last) Element<T>::copy(*last.get(), item);                  // the library's placement new skips a null place
            last.address += sizeof(T);
        } else {
            if (first.address > last.address) call(::game::exe::fn::crt::invalidParameter, 0);   // the checked iterator end()
            insertAtEnd(item);
        }
        return *(last.get() - 1);
    }
    // _Insert_n of the library (B888B0) for one item at the end: a copy of the item first (it may lie in this very list), the check of
    // max_size, then a block larger by half (at least one more) when the room is too small: the old elements are copied, the new one
    // behind them, then the old ones end and their block is freed
    void insertAtEnd(const T& item) {
        alignas(T) unsigned char raw[sizeof(T)];
        T& copy = *reinterpret_cast<T*>(raw);
        Element<T>::copy(copy, item);
        const u32 room = static_cast<u32>(exactCapacity()), count = static_cast<u32>(exactSize());
        if (kMaxSize - count < 1) call(::game::exe::fn::scene::fn_B886B0, 0);   // the library's length_error "vector<T> too long" (one copy of it serves all)
        if (room < count + 1) {
            u32 wanted = kMaxSize - room / 2 < room ? 0 : room + room / 2;
            if (wanted < count + 1) wanted = count + 1;
            T* larger = allocateArray<T>(static_cast<s32>(wanted));
            for (u32 i = 0; i < count; ++i) Element<T>::copy(larger[i], first.get()[i]);
            Element<T>::copy(larger[count], copy);
            if (first) {
                for (u32 i = 0; i < count; ++i) Element<T>::end(first.get()[i]);
                release(first.get());
            }
            setRef(limit, larger + wanted);
            setRef(last, larger + count + 1);
            setRef(first, larger);
        } else {
            if (last) Element<T>::copy(*last.get(), copy);
            last.address += sizeof(T);
        }
        Element<T>::end(copy);
    }
    void assign(const Vector& from) {
        if (this == &from) return;
        const s32 wanted = from.size();
        if (wanted > capacity()) {
            destroy();
            reserve(wanted);
        }
        const s32 common = std::min(size(), wanted);
        for (s32 i = 0; i < common; ++i) Element<T>::assign((*this)[i], from[i]);
        for (s32 i = common; i < wanted; ++i) Element<T>::copy((*this)[i], from[i]);
        for (T* item = begin() + wanted; item < end(); ++item) Element<T>::end(*item);
        setRef(last, begin() + wanted);
    }
};
static_assert(sizeof(Vector<int>) == 16);

// ---- std::list
template <class T> struct List {
    static_assert(alignof(T) <= 4);                                       // else the value would stand elsewhere than in the game: use two u32 for a u64
    struct Node { Ref<Node> next, previous; T value; };
    struct Iterator {
        Node* node;
        T& operator*() const { return node->value; }
        Iterator& operator++() { node = node->next.get(); return *this; }
        bool operator!=(const Iterator& other) const { return node != other.node; }
    };
    u32 allocator;
    Ref<Node> head;                                                       // not an element: next = first, previous = last
    s32 count;

    Iterator begin() const { return {head ? head->next.get() : nullptr}; }
    Iterator end() const { return {head.get()}; }
    bool isEmpty() const { return count == 0; }

    void construct() {
        auto* ring = static_cast<Node*>(allocate(sizeof(Node)));
        setRef(ring->next, ring);
        setRef(ring->previous, ring);
        setRef(head, ring);
        count = 0;
    }
    T& insert(Node* before, const T& item) {
        auto* node = static_cast<Node*>(allocate(sizeof(Node)));
        Node* previous = before->previous.get();
        setRef(node->next, before);
        setRef(node->previous, previous);
        Element<T>::copy(node->value, item);
        setRef(previous->next, node);
        setRef(before->previous, node);
        ++count;
        return node->value;
    }
    T& append(const T& item) { return insert(head.get(), item); }
    Node* erase(Node* node) {                                             // answers the node behind it
        Node* next = node->next.get();
        if (node == head.get()) return next;
        node->previous->next = node->next;
        next->previous = node->previous;
        Element<T>::end(node->value);
        release(node);
        --count;
        return next;
    }
    void clear() {
        if (!head) return;
        Node* node = head->next.get();                                    // as the library (7F7070, 487110): the ring is closed and the count is 0 first,
        head->next = head->previous = head;                               // then the old nodes are walked until the head comes again
        count = 0;
        while (node != head.get()) {
            Node* next = node->next.get();
            Element<T>::end(node->value);
            release(node);
            node = next;
        }
    }
    void destroy() {
        clear();
        release(head.get());
        head.address = 0;
    }
};
static_assert(sizeof(List<int>) == 12);

// ---- std::map, std::set. T begins with the key; the order is the caller's: less(const T&, key) and less(key, const T&), for insert less(const T&, const T&)
template <class T> struct Tree {
    static_assert(alignof(T) <= 4);                                       // else the value would stand elsewhere than in the game: use two u32 for a u64
    struct Node {
        Ref<Node> left, parent, right;
        T value;
        u8 black, isEnd;                                                  // right behind the value, so T must be as long as in the game
    };
    u32 allocator;
    Ref<Node> head;                                                       // not an element: left = first, parent = root, right = last
    s32 count;

    struct Iterator {
        Node* node;
        T& operator*() const { return node->value; }
        Iterator& operator++() { node = next(node); return *this; }
        bool operator!=(const Iterator& other) const { return node != other.node; }
    };
    Iterator begin() const { return {head->left.get()}; }                 // for (T& item : tree)
    Iterator end() const { return {head.get()}; }
    Node* endNode() const { return head.get(); }                          // what find and lowerBound answer for "none"
    Node* first() const { return head->left.get(); }
    bool isEmpty() const { return count == 0; }
    static Node* next(Node* node) { return own(library::nextOf<kColour>(core(node))); }
    static Node* previous(Node* node) { return own(library::previousOf<kColour>(core(node))); }
    template <class KEY, class LESS> Node* lowerBound(const KEY& key, LESS less) const {                                  // first element that is not below key
        Node* best = head.get();
        for (Node* node = head->parent.get(); !node->isEnd;) {
            const bool below = less(node->value, key);
            if (!below) best = node;
            node = below ? node->right.get() : node->left.get();
        }
        return best;
    }
    template <class KEY, class LESS> Node* find(const KEY& key, LESS less) const {                                        // endNode() = not there
        Node* node = lowerBound(key, less);
        return node == head.get() || less(key, node->value) ? head.get() : node;
    }
    static void eraseBranch(Node* node) {
        while (!node->isEnd) {
            eraseBranch(node->right.get());
            Node* left = node->left.get();
            Element<T>::end(node->value);
            release(node);
            node = left;
        }
    }
    void clear() {
        eraseBranch(head->parent.get());
        head->left = head->parent = head->right = head;
        count = 0;
    }
    void construct() {
        auto* node = static_cast<Node*>(allocate(sizeof(Node)));
        node->black = node->isEnd = 1;
        setRef(head, node);
        node->left = node->parent = node->right = head;
        count = 0;
    }
    void destroy() {
        if (!head) return;
        clear();
        release(head.get());
        head.address = 0;
    }
    // insert(value) of VC8 (7FB3D0): the element that is equal to the new one, or the new one; isNew says which. Down to a leaf without
    // stopping on an equal one, then the element before the place decides (an early stop differs on broken trees: fault sim 7FC2C0 case 1207)
    template <class LESS> Node* insert(const T& item, LESS less, bool* isNew = nullptr) {
        if (isNew) *isNew = false;
        Node* above = head.get();
        bool toLeft = true;
        for (Node* node = head->parent.get(); !node->isEnd;) {
            above = node;
            toLeft = less(item, node->value);
            node = toLeft ? node->left.get() : node->right.get();
        }
        Node* before = above;
        if (toLeft) {
            if (above == head->left.get()) { if (isNew) *isNew = true; return linkNew(above, true, item); }
            before = previous(above);
        }
        if (!less(before->value, item)) return before;
        if (isNew) *isNew = true;
        return linkNew(above, toLeft, item);
    }
    // insert(value) of a multiset / multimap of VC8 (e.g. 90D9D0): always a new node, at the leaf the descent ends on
    template <class LESS> Node* insertEqual(const T& item, LESS less) {
        Node* above = head.get();
        bool toLeft = true;
        for (Node* node = head->parent.get(); !node->isEnd;) {
            above = node;
            toLeft = less(item, node->value);
            node = toLeft ? node->left.get() : node->right.get();
        }
        return linkNew(above, toLeft, item);
    }
    // map[key] of the game (VC8 xtree, e.g. 7FBED0): lower_bound; a key that is not there gets make() put in with that place as the hint
    // (insertNear), and make()'s value is ended after, as the game's temporary pair
    template <class KEY, class LESS, class MAKE> Node* findOrInsert(const KEY& key, LESS less, MAKE make) {
        Node* where = lowerBound(key, less);
        if (where != head.get() && !less(key, where->value)) return where;
        T item = make();
        Node* node = insertNear(where, item, less);
        Element<T>::end(item);
        return node;
    }
    // insert(hint, value) of VC8 (7FBBA0, as library::insertHint): next to a hint it fits at, else insert(value)
    template <class LESS> Node* insertNear(Node* hint, const T& item, LESS less) {
        Node* const end = head.get();
        if (count == 0) return linkNew(end, true, item);
        if (hint == end->left.get()) {
            if (less(item, hint->value)) return linkNew(hint, true, item);
        } else if (hint == end) {
            Node* const last = end->right.get();
            if (less(last->value, item)) return linkNew(last, false, item);
        } else if (less(item, hint->value)) {
            Node* const before = previous(hint);
            if (less(before->value, item)) return before->right->isEnd ? linkNew(before, false, item) : linkNew(hint, true, item);
        } else if (less(hint->value, item)) {
            Node* const after = next(hint);
            if (after == end || less(item, after->value)) return hint->right->isEnd ? linkNew(hint, false, item) : linkNew(after, true, item);
        }
        return insert(item, less);
    }
    Node* linkNew(Node* above, bool toLeft, const T& item) {             // _Insert of VC8 (7FABD0): a new node under above
        auto* node = static_cast<Node*>(allocate(sizeof(Node)));
        node->left = node->right = head;
        setRef(node->parent, above);
        Element<T>::copy(node->value, item);
        node->black = node->isEnd = 0;
        library::link<kColour>(object(), core(node), core(above), toLeft);
        return node;
    }
    Node* erase(Node* node) {                                             // answers the node behind it
        if (node->isEnd) return node;
        Node* behind = next(node);
        library::unlink<kColour>(object(), core(node), core(behind));
        Element<T>::end(node->value);
        release(node);
        --count;
        return behind;
    }

private:
    static constexpr int kColour = library::kElement + sizeof(T);
    static library::TreeNode* core(Node* node) { return reinterpret_cast<library::TreeNode*>(node); }
    static Node* own(library::TreeNode* node) { return reinterpret_cast<Node*>(node); }
    library::TreeObject* object() { return reinterpret_cast<library::TreeObject*>(this); }
};
static_assert(sizeof(Tree<int>) == 12);
template <class T> struct TreePlace { Ref<Tree<T>> tree; Ref<typename Tree<T>::Node> node; };                             // an iterator as the game passes it
}  // namespace game
