#pragma once
#include "../auto/auto_support.h"

namespace game::hbddaa0 {
#pragma pack(push, 1)
struct IndexNode {
    u8 unknown_0[0xC];
    String extension;
    String prefix;
};
struct ExtensionIndex {
    u8 unknown_0[0x4];
    Ref<IndexNode> end;
    s32 count;
};
struct IndexIterator {
    Ref<ExtensionIndex> index;
    Ref<IndexNode> node;
};
struct VFS {
    u8 unknown_0[0x54];
    ExtensionIndex extensions;
};
#pragma pack(pop)
}
