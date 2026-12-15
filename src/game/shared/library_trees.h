// library_trees.h - std::map / std::set of the exe. The compiler wrote every function of them out again for each kind of element; here is one body for all.
// The rows (which address is which function for which element) are in library_trees.inc, made by fn_tools/lib/mklib.py from the machine code.
// New code does not need this file: use Tree<T> of containers.h.
#pragma once
#include "containers.h"

namespace game::library {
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
    if (toLeft) before = parent == tree->end->left.get() ? nullptr : previousOf<COLOUR>(parent);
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
// The place given as a hint only saved time: there is one place for a new element, so the search from the root finds the same.
template <int COLOUR, class KEY, u32 LINK> TreeSpot* insertHint(TreeObject* tree, TreeSpot* out, TreeObject*, TreeNode*, const KEY* element) {
    Inserted inserted;
    *out = insertUnique<COLOUR, KEY, LINK>(tree, &inserted, element)->spot;
    return out;
}
// operator[] of a map from names to one word: a new name gets 0
template <u32 LOWER_BOUND, u32 INSERT> u32* valueOfName(TreeObject* tree, const String* name) {
    TreeNode* node = call<TreeNode*>(LOWER_BOUND, tree, {name});
    if (node == tree->end.get() || compareNames(*name, *elementOf<String>(node)) < 0) {
        struct { OwnedString name; u32 value = 0; } element;
        element.name.assign(name->view());
        TreeSpot spot;
        node = call<TreeSpot*>(INSERT, tree, {&spot, tree, node, &element})->node.get();
    }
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
template <u32 ERASE_BRANCH, u32 STEP, u32 ERASE_ONE> TreeSpot* eraseRange(TreeObject* tree, TreeSpot* out, TreeObject* owner, TreeNode* from, TreeObject*, TreeNode* to) {
    TreeNode* end = tree->end.get();
    if (from == end->left.get() && to == end) {
        call(ERASE_BRANCH, tree, {end->parent});
        end->left = end->parent = end->right = tree->end;
        tree->count = 0;
        return answer(out, tree, end);
    }
    while (from != to) {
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
template <int COLOUR, u32 MAKE_NODE> TreeNode* copyBranch(TreeObject* tree, TreeNode* from, TreeNode* parent) {
    TreeNode* end = tree->end.get();
    if (isEnd<COLOUR>(from)) return end;
    auto* node = call<TreeNode*>(MAKE_NODE, tree, {end, parent, end, elementOf<u8>(from), isBlack<COLOUR>(from)});
    setRef(node->left, copyBranch<COLOUR, MAKE_NODE>(tree, from->left.get(), node));
    setRef(node->right, copyBranch<COLOUR, MAKE_NODE>(tree, from->right.get(), node));
    return node;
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
