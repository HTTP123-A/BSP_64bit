// maps.h - maps with a number as key, maps inside of maps, and copies of them.
#pragma once
#include "../shared/containers.h"

namespace mission {
using game::Ref; using game::setRef; using game::u8; using game::u32; using game::s32;

// ---- a copy keeps the shape and the colours of the tree
template <class T> typename game::Tree<T>::Node* copyBranch(game::Tree<T>& to, const typename game::Tree<T>::Node* from, typename game::Tree<T>::Node* above) {
    if (from->isEnd) return to.endNode();
    auto* node = static_cast<typename game::Tree<T>::Node*>(game::allocate(sizeof(*from)));
    game::Element<T>::copy(node->value, from->value);
    node->black = from->black;
    node->isEnd = 0;
    setRef(node->parent, above);
    setRef(node->left, copyBranch(to, from->left.get(), node));
    setRef(node->right, copyBranch(to, from->right.get(), node));
    return node;
}
template <class T> void copyTree(game::Tree<T>& to, const game::Tree<T>& from) {                                    // to = raw memory
    to.construct();
    auto* head = to.endNode();
    auto* root = copyBranch(to, from.head->parent.get(), head);
    to.count = from.count;
    setRef(head->parent, root);
    if (root->isEnd) return;
    auto *first = root, *last = root;
    while (!first->left->isEnd) first = first->left.get();
    while (!last->right->isEnd) last = last->right.get();
    setRef(head->left, first);
    setRef(head->right, last);
}

// element of a map with a number as key; a map in a map is a Keyed with a Tree as value
template <class V, class K = s32> struct Keyed { K key; V value; };

struct KeyOrder {
    template <class V, class K> static K key(const Keyed<V, K>& item) { return item.key; }
    static s32 key(s32 key) { return key; }
    template <class A, class B> bool operator()(const A& a, const B& b) const { return key(a) < key(b); }
};
// the value of a key; a new one is zero or an empty map
template <class V, class K> V& valueOf(game::Tree<Keyed<V, K>>& map, s32 key) {
    auto* node = map.find(key, KeyOrder());
    if (node != map.endNode()) return node->value.value;
    Keyed<V, K> item;
    game::Element<V>::begin(item.value);
    item.key = static_cast<K>(key);
    V& value = map.insert(item, KeyOrder())->value.value;
    game::Element<V>::end(item.value);
    return value;
}
}  // namespace mission

namespace game {
template <class T> struct Element<Tree<T>> {
    static void begin(Tree<T>& tree) { tree.construct(); }
    static void copy(Tree<T>& to, const Tree<T>& from) { mission::copyTree(to, from); }
    static void end(Tree<T>& tree) { tree.destroy(); }
};
template <class V, class K> struct Element<mission::Keyed<V, K>> {
    static void copy(mission::Keyed<V, K>& to, const mission::Keyed<V, K>& from) { to.key = from.key; Element<V>::copy(to.value, from.value); }
    static void end(mission::Keyed<V, K>& item) { Element<V>::end(item.value); }
};
}  // namespace game
