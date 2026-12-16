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
    static void copy(String& to, const String& from) { to.construct(from.view()); }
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
        if (to) _InterlockedIncrement(reinterpret_cast<long*>(&to->users));
        this->address = addressOf(to);
        if (before && _InterlockedDecrement(reinterpret_cast<long*>(&before->users)) == 0) callVirtual(before, 0);
    }
};
template <class T> struct Element<Counted<T>> {
    static void begin(Counted<T>& item) { item.address = 0; }
    static void copy(Counted<T>& to, const Counted<T>& from) { to.address = 0; to.set(from.get()); }
    static void end(Counted<T>& item) { item.set(nullptr); }
    static void assign(Counted<T>& to, const Counted<T>& from) { to.set(from.get()); }
};

// ---- growing array of the game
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
    T* place(s32 i) const {                                               // where a new element goes, a 32-bit address as the game computes it (it wraps past 4 GB);
        Ref<T> to; to.address = items.address + static_cast<u32>(i) * static_cast<u32>(sizeof(T));   // the game's placement new skips a null place
        return to.address != 0 ? to.get() : nullptr;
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
        for (s32 i = count; i < wanted; ++i) Element<T>::begin(items[i]);
        while (count > wanted) Element<T>::end(items[--count]);
        count = wanted;
    }
    T& append(const T& item) {
        const T* from = &item;
        const s32 inside = items && from >= begin() && from < end() ? static_cast<s32>(from - begin()) : -1;            // an element of this array (none without a block)
        if (count == capacity) reserve(2 * capacity);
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
    T& append(const T& item) {
        const s32 count = size(), room = capacity();
        const s32 inside = first && &item >= begin() && &item < end() ? static_cast<s32>(&item - begin()) : -1;
        if (count == room) reserve(std::max(count + 1, room + room / 2));                                              // grows by half, as the library does
        Element<T>::copy(*last.get(), inside >= 0 ? (*this)[inside] : item);
        last.address += sizeof(T);
        return *(last.get() - 1);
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
    // the element that is equal to the new one, or the new one; isNew says which
    template <class LESS> Node* insert(const T& item, LESS less, bool* isNew = nullptr) {
        Node* above = head.get();
        bool toLeft = true;
        if (isNew) *isNew = false;
        for (Node* node = head->parent.get(); !node->isEnd;) {
            above = node;
            toLeft = !less(node->value, item);
            if (toLeft && !less(item, node->value)) return node;
            node = toLeft ? node->left.get() : node->right.get();
        }
        if (isNew) *isNew = true;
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
