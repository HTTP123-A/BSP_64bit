// library_trees.h - std::map / std::set of the exe. The compiler wrote every function of them out again for each kind of element; here is one body for all.
// The rows (which address is which function for which element) are in library_trees.inc, made by fn_tools/lib/mklib.py from the machine code.
// New code does not need this file: use Tree<T> of containers.h.
#pragma once
#include "containers.h"

namespace game::library {
// The checked iterators of the exe: an iterator whose owner is not this tree (or has none) stops the game in _invalid_parameter_noinfo (00BF6713) before
// anything is changed. MSVC 2008 _SECURE_SCL: every std::map / std::set function of the exe has them (all 90 insert(hint) rows: 2 owner tests each; every
// ++ / -- row: owner test + end test).
inline void checkedIteratorFailed() { call(::game::exe::fn::crt::invalidParameter, 0); }
inline bool ownedBy(const TreeObject* owner, const TreeObject* tree) { return owner && owner == tree; }
// -- of the checked iterator (_Dec, e.g. 47DD10, 448EE0): no owner, or -- of end() of an empty tree, stops the game; the walk is previousOf's
template <int COLOUR> TreeNode* previousOfChecked(const TreeObject* owner, TreeNode* node) {
    if (!owner) checkedIteratorFailed();
    if (isEnd<COLOUR>(node)) {                                            // end() - 1 = the last element (the end node's right)
        TreeNode* const last = node->right.get();
        if (isEnd<COLOUR>(last)) checkedIteratorFailed();                 // the tree is empty
        return last;
    }
    if (!isEnd<COLOUR>(node->left.get())) return rightmost<COLOUR>(node->left.get());
    TreeNode* above = node->parent.get();
    while (!isEnd<COLOUR>(above) && node == above->left.get()) {
        node = above;
        above = above->parent.get();
    }
    if (isEnd<COLOUR>(node)) checkedIteratorFailed();
    return above;                                                         // before the first element: the end
}
// ++ of the checked iterator (_Inc, e.g. 47D750, 449000, B20DC0): no owner, or ++ of end(), stops the game (the node stays where it is)
template <int COLOUR> TreeNode* nextOfChecked(const TreeObject* owner, TreeNode* node) {
    if (!owner) checkedIteratorFailed();
    if (isEnd<COLOUR>(node)) { checkedIteratorFailed(); return node; }
    return nextOf<COLOUR>(node);
}
template <int COLOUR> void stepForward(TreeSpot* spot) { setRef(spot->node, nextOfChecked<COLOUR>(spot->tree.get(), spot->node.get())); }
template <int COLOUR> void stepBack(TreeSpot* spot) { setRef(spot->node, previousOfChecked<COLOUR>(spot->tree.get(), spot->node.get())); }
// ---- adding. MAKE_NODE and LINK are functions of the game for this kind of element; they are called by address, so a replacement there is used
template <int COLOUR, u32 MAKE_NODE> TreeSpot* linkNew(TreeObject* tree, TreeSpot* out, bool toLeft, TreeNode* parent, const void* element) {
    TreeNode* end = tree->end.get();
    auto* node = call<TreeNode*>(MAKE_NODE, tree, {end, parent, end, element, 0});
    link<COLOUR>(tree, node, parent, toLeft);
    return answer(out, tree, node);
}
template <class KEY> struct Less { static bool is(const KEY& a, const KEY& b) { return a < b; } };
template <> struct Less<String> { static bool is(const String& a, const String& b) { return compareNames(a, b) < 0; } };
template <class KEY> struct Key { const KEY& of(TreeNode* node) const { return *elementOf<KEY>(node); } };

template <int COLOUR, class KEY> TreeNode* lowerBoundOf(TreeObject* tree, const KEY& key) {                                // first element that is not below key
    TreeNode* best = tree->end.get();
    for (TreeNode* node = best->parent.get(); !isEnd<COLOUR>(node);) {
        const bool below = Less<KEY>::is(*elementOf<KEY>(node), key);
        if (!below) best = node;
        node = below ? node->right.get() : node->left.get();
    }
    return best;
}
template <int COLOUR, class KEY> TreeNode* lowerBound(TreeObject* tree, const KEY* key) { return lowerBoundOf<COLOUR>(tree, *key); }
template <int COLOUR, class KEY, u32 LINK> Inserted* insertUnique(TreeObject* tree, Inserted* out, const KEY* element) {
    TreeNode* parent = tree->end.get();
    bool toLeft = true;
    for (TreeNode* node = parent->parent.get(); !isEnd<COLOUR>(node);) {
        parent = node;
        toLeft = Less<KEY>::is(*element, *elementOf<KEY>(node));
        node = toLeft ? node->left.get() : node->right.get();
    }
    TreeNode* before = parent;                                            // the element that must be smaller than the new one
    if (toLeft) before = parent == tree->end->left.get() ? nullptr : previousOfChecked<COLOUR>(tree, parent);   // the exe's checked -- (49F5E0 -> 47DD10)
    if (before && !Less<KEY>::is(*elementOf<KEY>(before), *element)) {    // already there
        answer(&out->spot, tree, before);
        out->isNew = 0;
        return out;
    }
    TreeSpot spot;
    out->spot = *call<TreeSpot*>(LINK, tree, {&spot, toLeft, parent, element});
    out->isNew = 1;
    return out;
}
// insert(hint, element) as the exe (std::_Tree::insert(where, value) of MSVC 2008, e.g. 572B00): an empty tree, or a hint the new element fits
// next to, links it there at once without comparing with the rest; anything else is the plain insertUnique. With a sound tree both give the same
// place; the exe's way is kept because the game also calls it on a tree whose count says 0 or with a hint that is off (fault sim B10.58).
template <int COLOUR, class KEY, u32 LINK> TreeSpot* insertHint(TreeObject* tree, TreeSpot* out, TreeObject* owner, TreeNode* hint, const KEY* element) {
    const auto linkAt = [&](bool toLeft, TreeNode* parent) { TreeSpot spot; *out = *call<TreeSpot*>(LINK, tree, {&spot, toLeft, parent, element}); return out; };
    TreeNode* const end = tree->end.get();
    if (tree->count == 0) return linkAt(true, end);
    if (!ownedBy(owner, tree)) checkedIteratorFailed();                  // where == begin() (4A49E8): the hint must belong to this tree
    if (hint == end->left.get()) {                                        // at the first element: the new one goes before it
        if (Less<KEY>::is(*element, *elementOf<KEY>(hint))) return linkAt(true, hint);
    } else {
        if (!ownedBy(owner, tree)) checkedIteratorFailed();              // where == end() (4A4A29): the same test once more
        if (hint == end) {                                                // at the end: the new one goes behind the last
            TreeNode* const last = end->right.get();
            if (Less<KEY>::is(*elementOf<KEY>(last), *element)) return linkAt(false, last);
        } else if (Less<KEY>::is(*element, *elementOf<KEY>(hint))) {      // between the one before the hint and the hint
            TreeNode* const before = previousOfChecked<COLOUR>(owner, hint);
            if (Less<KEY>::is(*elementOf<KEY>(before), *element)) return isEnd<COLOUR>(before->right.get()) ? linkAt(false, before) : linkAt(true, hint);
        } else if (Less<KEY>::is(*elementOf<KEY>(hint), *element)) {      // between the hint and the one after it
            TreeNode* const after = nextOfChecked<COLOUR>(owner, hint);
            if (after == end || Less<KEY>::is(*element, *elementOf<KEY>(after))) return isEnd<COLOUR>(hint->right.get()) ? linkAt(false, hint) : linkAt(true, after);
        }
    }
    Inserted inserted;
    *out = insertUnique<COLOUR, KEY, LINK>(tree, &inserted, element)->spot;
    return out;
}
// operator[] of a map from names to one word: a new name gets 0
template <u32 LOWER_BOUND, u32 INSERT> u32* valueOfName(TreeObject* tree, const String* name) {
    TreeNode* node = call<TreeNode*>(LOWER_BOUND, tree, {name});
    if (!tree) checkedIteratorFailed();                                   // the checked iterator of lower_bound (8CFB47)
    TreeObject* owner = tree;
    if (node == tree->end.get() || compareNames(*name, *elementOf<String>(node)) < 0) {
        struct { OwnedString name; u32 value = 0; } element;
        element.name.assign(name->view());
        TreeSpot spot;
        const TreeSpot* const at = call<TreeSpot*>(INSERT, tree, {&spot, tree, node, &element});
        owner = at->tree.get();
        node = at->node.get();
    }
    if (!owner || node == owner->end.get()) checkedIteratorFailed();      // *where: no owner, or end() (8CFBE4, 8CFBED)
    return elementOf<u32>(node) + 2;
}

// ---- removing
struct EndNothing { static void run(TreeNode*) {} };
template <int AT> struct EndString { static void run(TreeNode* node) { reinterpret_cast<String*>(reinterpret_cast<u8*>(node) + AT)->destroy(); } };
template <u32 DESTROY> struct EndByCall { static void run(TreeNode* node) { call(DESTROY, reinterpret_cast<u8*>(node) + kElement); } };
template <int AT, u32 ERASE_RANGE> struct EndTree {                       // the element holds a tree of its own
    static void run(TreeNode* node) {
        auto* inner = reinterpret_cast<TreeObject*>(reinterpret_cast<u8*>(node) + AT);
        TreeSpot spot;
        call(ERASE_RANGE, inner, {&spot, inner, inner->end->left, inner, inner->end});
        release(inner->end.get());
        inner->end.address = 0;
        inner->count = 0;
    }
};
template <int COLOUR, class END> TreeSpot* eraseOne(TreeObject* tree, TreeSpot* out, TreeObject* owner, TreeNode* node) {  // out = the element behind it
    if (isEnd<COLOUR>(node)) return answer(out, owner, node);             // the game stopped with an exception
    TreeNode* next = nextOf<COLOUR>(node);
    unlink<COLOUR>(tree, node, next);
    END::run(node);
    release(node);
    if (tree->count > 0) --tree->count;
    return answer(out, owner, next);
}
template <int COLOUR, class END> void eraseBranch(TreeObject* tree, TreeNode* node) {
    while (!isEnd<COLOUR>(node)) {
        eraseBranch<COLOUR, END>(tree, node->right.get());
        TreeNode* left = node->left.get();
        END::run(node);
        release(node);
        node = left;
    }
}
// (checkedIteratorFailed / ownedBy: top of this file.) The checked iterators of the exe: an iterator whose owner is not this tree (or has none) stops the game in _invalid_parameter_noinfo (00BF6713) before anything is erased.
template <u32 ERASE_BRANCH, u32 STEP, u32 ERASE_ONE> TreeSpot* eraseRange(TreeObject* tree, TreeSpot* out, TreeObject* owner, TreeNode* from, TreeObject* ownerOfTo, TreeNode* to) {
    TreeNode* end = tree->end.get();
    TreeNode* begin = end->left.get();
    if (!ownedBy(owner, tree)) checkedIteratorFailed();
    if (from == begin) {
        if (!ownedBy(ownerOfTo, tree)) checkedIteratorFailed();
        if (to == end) {
            call(ERASE_BRANCH, tree, {end->parent});
            end->left = end->parent = end->right = tree->end;
            tree->count = 0;
            return answer(out, tree, end);
        }
    }
    for (;;) {                                                            // the iterators are compared again before every step
        if (!owner || owner != ownerOfTo) checkedIteratorFailed();
        if (from == to) break;
        TreeSpot next, ignored;
        answer(&next, owner, from);
        call(STEP, &next);
        call(ERASE_ONE, tree, {&ignored, owner, from});
        from = next.node.get();
    }
    return answer(out, owner, to);
}
template <u32 ERASE_RANGE> void destroyTree(TreeObject* tree) {
    EndTree<0, ERASE_RANGE>::run(reinterpret_cast<TreeNode*>(tree));
}

// ---- nodes and copies
template <int COLOUR> TreeNode* makeEndNode(TreeObject*) {
    auto* node = static_cast<TreeNode*>(allocate(nodeBytes<COLOUR>));
    node->left.address = node->parent.address = node->right.address = 0;
    isBlack<COLOUR>(node) = 1;
    reinterpret_cast<u8*>(node)[COLOUR + 1] = 0;
    return node;
}
struct CopyPlain { static void run(u8* to, const void* from, size_t bytes) { std::memcpy(to, from, bytes); } };
template <u32 COPY> struct CopyByCall { static void run(u8* to, const void* from, size_t) { call(COPY, to, {from}); } };
template <int COLOUR, class COPY> TreeNode* makeNode(TreeObject*, TreeNode* left, TreeNode* parent, TreeNode* right, const void* element, u8 colour) {
    auto* node = static_cast<TreeNode*>(allocate(nodeBytes<COLOUR>));
    setRef(node->left, left);
    setRef(node->parent, parent);
    setRef(node->right, right);
    COPY::run(elementOf<u8>(node), element, COLOUR - kElement);
    isBlack<COLOUR>(node) = colour;
    reinterpret_cast<u8*>(node)[COLOUR + 1] = 0;
    return node;
}
// the library's _Copy (4962C0): the answer starts as the end node and becomes the first new node only while the end node is marked as end
template <int COLOUR, u32 MAKE_NODE> TreeNode* copyBranch(TreeObject* tree, TreeNode* from, TreeNode* parent) {
    TreeNode* end = tree->end.get();
    TreeNode* root = end;
    if (isEnd<COLOUR>(from)) return root;
    auto* node = call<TreeNode*>(MAKE_NODE, tree, {end, parent, end, elementOf<u8>(from), isBlack<COLOUR>(from)});
    if (isEnd<COLOUR>(root)) root = node;
    setRef(node->left, copyBranch<COLOUR, MAKE_NODE>(tree, from->left.get(), node));
    setRef(node->right, copyBranch<COLOUR, MAKE_NODE>(tree, from->right.get(), node));
    return root;
}
template <int COLOUR, u32 COPY_BRANCH> void copyInto(TreeObject* tree, const TreeObject* from) {                           // tree is empty
    TreeNode* end = tree->end.get();
    setRef(end->parent, call<TreeNode*>(COPY_BRANCH, tree, {from->end->parent, end}));
    tree->count = from->count;
    const bool isEmpty = isEnd<COLOUR>(end->parent.get());
    setRef(end->left, isEmpty ? end : leftmost<COLOUR>(end->parent.get()));
    setRef(end->right, isEmpty ? end : rightmost<COLOUR>(end->parent.get()));
}
template <int COLOUR, u32 MAKE_END, u32 COPY_INTO> TreeObject* copyTree(TreeObject* tree, const TreeObject* from) {
    auto* end = call<TreeNode*>(MAKE_END, tree);
    reinterpret_cast<u8*>(end)[COLOUR + 1] = 1;
    end->left.address = end->parent.address = end->right.address = addressOf(end);
    setRef(tree->end, end);
    tree->count = 0;
    call(COPY_INTO, tree, {from});
    return tree;
}
}  // namespace game::library
