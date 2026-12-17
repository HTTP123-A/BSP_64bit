// tree_core.h - the red-black tree under std::map / std::set of the game: walking, hanging a node in, taking one out. It knows nothing of the elements.
// Used by Tree<T> (containers.h) and by the replaced library functions (library_trees.h); colours and shape are those of the game's library.
// COLOUR = place of the colour byte in a node, that is the length of a node without its last two bytes; the byte behind it marks the end node.
#pragma once
#include "memory.h"

namespace game::library {
struct TreeNode { Ref<TreeNode> left, parent, right; };                   // then the element, the colour and the end mark
struct TreeObject { u32 allocator; Ref<TreeNode> end; s32 count; };
struct TreeSpot { Ref<TreeObject> tree; Ref<TreeNode> node; };
struct Inserted { TreeSpot spot; u8 isNew; };
constexpr int kElement = 0xC;
template <int COLOUR> constexpr u32 nodeBytes = static_cast<u32>(COLOUR + 5) & ~3u;

template <int COLOUR> u8& isBlack(TreeNode* node) { return reinterpret_cast<u8*>(node)[COLOUR]; }
template <int COLOUR> bool isEnd(TreeNode* node) { return reinterpret_cast<u8*>(node)[COLOUR + 1] != 0; }
template <class T> T* elementOf(TreeNode* node) { return reinterpret_cast<T*>(reinterpret_cast<u8*>(node) + kElement); }
inline TreeSpot* answer(TreeSpot* out, TreeObject* tree, TreeNode* node) {
    setRef(out->tree, tree);
    setRef(out->node, node);
    return out;
}

// ---- walking
template <int COLOUR> TreeNode* leftmost(TreeNode* node) {
    while (!isEnd<COLOUR>(node->left.get())) node = node->left.get();
    return node;
}
template <int COLOUR> TreeNode* rightmost(TreeNode* node) {
    while (!isEnd<COLOUR>(node->right.get())) node = node->right.get();
    return node;
}
template <int COLOUR> TreeNode* nextOf(TreeNode* node) {
    if (isEnd<COLOUR>(node)) return node;
    if (!isEnd<COLOUR>(node->right.get())) return leftmost<COLOUR>(node->right.get());
    TreeNode* above = node->parent.get();
    while (!isEnd<COLOUR>(above) && node == above->right.get()) {
        node = above;
        above = above->parent.get();
    }
    return above;
}
template <int COLOUR> TreeNode* previousOf(TreeNode* node) {
    if (isEnd<COLOUR>(node)) return node->right.get();                    // before the end: the last element
    if (!isEnd<COLOUR>(node->left.get())) return rightmost<COLOUR>(node->left.get());
    TreeNode* above = node->parent.get();
    while (!isEnd<COLOUR>(above) && node == above->left.get()) {
        node = above;
        above = above->parent.get();
    }
    return above;                                                         // before the first element: the end
}
template <int COLOUR> void stepForward(TreeSpot* spot) {                 // ++ of the exe's checked iterator (B20DC0): at the end it stays (invalid-parameter path)
    if (isEnd<COLOUR>(spot->node.get())) return;
    setRef(spot->node, nextOf<COLOUR>(spot->node.get()));
}
template <int COLOUR> void stepBack(TreeSpot* spot) { setRef(spot->node, previousOf<COLOUR>(spot->node.get())); }
inline bool isSameSpot(TreeSpot* a, const TreeSpot* b) { return a->node.address == b->node.address; }

// ---- balance
template <int COLOUR> void rotateLeft(TreeObject* tree, TreeNode* node) {
    TreeNode* up = node->right.get();
    node->right = up->left;
    if (!isEnd<COLOUR>(up->left.get())) setRef(up->left->parent, node);
    up->parent = node->parent;
    if (node == tree->end->parent.get()) setRef(tree->end->parent, up);
    else if (node == node->parent->left.get()) setRef(node->parent->left, up);
    else setRef(node->parent->right, up);
    setRef(up->left, node);
    setRef(node->parent, up);
}
template <int COLOUR> void rotateRight(TreeObject* tree, TreeNode* node) {
    TreeNode* up = node->left.get();
    node->left = up->right;
    if (!isEnd<COLOUR>(up->right.get())) setRef(up->right->parent, node);
    up->parent = node->parent;
    if (node == tree->end->parent.get()) setRef(tree->end->parent, up);
    else if (node == node->parent->right.get()) setRef(node->parent->right, up);
    else setRef(node->parent->left, up);
    setRef(up->right, node);
    setRef(node->parent, up);
}
template <int COLOUR> void balanceAfterInsert(TreeObject* tree, TreeNode* node) {
    while (!isBlack<COLOUR>(node->parent.get())) {
        TreeNode* parent = node->parent.get();
        TreeNode* above = parent->parent.get();
        const bool isLeft = parent == above->left.get();
        TreeNode* uncle = isLeft ? above->right.get() : above->left.get();
        if (!isBlack<COLOUR>(uncle)) {
            isBlack<COLOUR>(parent) = isBlack<COLOUR>(uncle) = 1;
            isBlack<COLOUR>(above) = 0;
            node = above;
            continue;
        }
        if (node == (isLeft ? parent->right.get() : parent->left.get())) {
            node = parent;
            isLeft ? rotateLeft<COLOUR>(tree, node) : rotateRight<COLOUR>(tree, node);
        }
        isBlack<COLOUR>(node->parent.get()) = 1;
        above = node->parent->parent.get();
        isBlack<COLOUR>(above) = 0;
        isLeft ? rotateRight<COLOUR>(tree, above) : rotateLeft<COLOUR>(tree, above);
    }
    isBlack<COLOUR>(tree->end->parent.get()) = 1;
}
// node = what moved to the place of the erased black node (may be the end node), parent = the node above that place
// as the exe (863BF0): black is a colour byte of exactly 1, red exactly 0 (each test asks one of the two)
template <int COLOUR> void balanceAfterErase(TreeObject* tree, TreeNode* node, TreeNode* parent) {
    const auto black = [](TreeNode* n) { return isBlack<COLOUR>(n) == 1; };
    for (; node != tree->end->parent.get() && black(node); parent = node->parent.get()) {
        const bool isLeft = node == parent->left.get();
        const auto rotateTo = [&](bool left, TreeNode* at) { left ? rotateLeft<COLOUR>(tree, at) : rotateRight<COLOUR>(tree, at); };
        const auto far = [&](TreeNode* of) { return isLeft ? of->right.get() : of->left.get(); };
        const auto near = [&](TreeNode* of) { return isLeft ? of->left.get() : of->right.get(); };
        TreeNode* sibling = far(parent);
        if (isBlack<COLOUR>(sibling) == 0) {
            isBlack<COLOUR>(sibling) = 1;
            isBlack<COLOUR>(parent) = 0;
            rotateTo(isLeft, parent);
            sibling = far(parent);
        }
        if (!isEnd<COLOUR>(sibling)) {
            if (!black(near(sibling)) || !black(far(sibling))) {
                if (black(far(sibling))) {
                    isBlack<COLOUR>(near(sibling)) = 1;
                    isBlack<COLOUR>(sibling) = 0;
                    rotateTo(!isLeft, sibling);
                    sibling = far(parent);
                }
                isBlack<COLOUR>(sibling) = isBlack<COLOUR>(parent);
                isBlack<COLOUR>(parent) = 1;
                isBlack<COLOUR>(far(sibling)) = 1;
                rotateTo(isLeft, parent);
                break;
            }
            isBlack<COLOUR>(sibling) = 0;
        }
        node = parent;
    }
    isBlack<COLOUR>(node) = 1;
}

// hangs a new red node under parent (the end node when the tree is empty)
template <int COLOUR> void link(TreeObject* tree, TreeNode* node, TreeNode* parent, bool toLeft) {
    TreeNode* end = tree->end.get();
    ++tree->count;
    if (parent == end) {
        setRef(end->parent, node);
        setRef(end->left, node);
        setRef(end->right, node);
    } else if (toLeft) {
        setRef(parent->left, node);
        if (parent == end->left.get()) setRef(end->left, node);
    } else {
        setRef(parent->right, node);
        if (parent == end->right.get()) setRef(end->right, node);
    }
    balanceAfterInsert<COLOUR>(tree, node);
}
// takes node out; next = the element behind it. The node itself stays as it is, its owner ends and frees it
template <int COLOUR> void unlink(TreeObject* tree, TreeNode* node, TreeNode* next) {
    TreeNode* end = tree->end.get();
    TreeNode* left = node->left.get();
    TreeNode* right = node->right.get();
    TreeNode* moved = isEnd<COLOUR>(left) ? right : isEnd<COLOUR>(right) ? left : next->right.get();
    TreeNode* parent;
    const auto hang = [&](TreeNode* instead) {                            // into the place of node
        if (end->parent.get() == node) setRef(end->parent, instead);
        else if (node->parent->left.get() == node) setRef(node->parent->left, instead);
        else setRef(node->parent->right, instead);
    };
    if (isEnd<COLOUR>(left) || isEnd<COLOUR>(right)) {
        parent = node->parent.get();
        if (!isEnd<COLOUR>(moved)) setRef(moved->parent, parent);
        hang(moved);
        if (end->left.get() == node) setRef(end->left, isEnd<COLOUR>(moved) ? parent : leftmost<COLOUR>(moved));
        if (end->right.get() == node) setRef(end->right, isEnd<COLOUR>(moved) ? parent : rightmost<COLOUR>(moved));
    } else {                                                              // two branches: the next element takes the place
        setRef(left->parent, next);
        setRef(next->left, left);
        if (next == right) {
            parent = next;
        } else {
            parent = next->parent.get();
            if (!isEnd<COLOUR>(moved)) setRef(moved->parent, parent);
            setRef(parent->left, moved);
            setRef(next->right, right);
            setRef(right->parent, next);
        }
        hang(next);
        next->parent = node->parent;
        std::swap(isBlack<COLOUR>(next), isBlack<COLOUR>(node));
    }
    if (isBlack<COLOUR>(node) == 1) balanceAfterErase<COLOUR>(tree, moved, parent);
}
}  // namespace game::library
