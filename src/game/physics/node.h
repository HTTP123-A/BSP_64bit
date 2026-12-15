// node.h - a thing's place in the tree by which shots and sights find it.
#pragma once
#include "physics.h"
#include "../shared/containers.h"

namespace game::physics {
struct Node {
    u32 table;
    u8 unused[0x50 - 4];
    Matrix world, toLocal;
    Ref<void> parts[10];
    s32 partCount;
    Array<u32> cells;                                                     // of the tree
    u32 isFarOut;
    Box local;                                                            // in the axes of the thing
    u8 unused2[0x13C - 0x124];
    Box box;                                                              // in the world
    u32 lastSearch;
    u8 isInTree, unused3[3];
};
static_assert(offsetof(Node, parts) == 0xD0 && offsetof(Node, local) == 0x10C && offsetof(Node, box) == 0x13C && sizeof(Node) == 0x15C);
}  // namespace game::physics
