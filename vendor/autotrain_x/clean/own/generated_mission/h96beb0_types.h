#pragma once
#include "../auto/auto_support.h"

namespace game::h96beb0 {
#pragma pack(push, 1)
struct TreeNode;
struct Tree;
struct TreeIterator;
struct TreeNode {
    Ref<TreeNode> left, parent, right;
    u8 unknown_C[0x11];
    u8 isEnd;
};
struct Tree {
    u8 unknown_0[4];
    Ref<TreeNode> end;
};
struct TreeIterator {
    Ref<Tree> tree;
    Ref<TreeNode> node;
};
static_assert(sizeof(TreeIterator) == 8);
#pragma pack(pop)
}
