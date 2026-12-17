// by hand: fix_network, 15.12.2026; the judge: proven
#include "vfs_extension_prefix_tree_insert_equal_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::scene_vfs_extension_prefix_tree_insert_equal {
namespace {
// BE0B90
Object_2* VfsExtensionPrefixTree_InsertEqual(VfsExtensionPrefixTree* self, Object_2* object, Object_3* object2) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    const s32 value_1D = child_42->field_1D;
    struct { Object_4 part; u8 rest[7]; } local_{};
    Object_4& local = local_.part;
    local.field_0 = 1;
    if (value_1D == 0) {
        for (;;) {
            s32 stricmp{};
            if (object2->field_0 == 0) {
                stricmp = child_42->field_C != 0 ? -1 : 0;
            }
            else if (child_42->field_C == 0) {
                stricmp = 1;
            }
            else {
                stricmp = exe::stricmp(object2->field_4, child_42->field_10);
            }
            const bool yes = stricmp < 0;
            local.field_0 = yes;
            auto* object3 = !yes ? child_42->field_8.get() : child_42->field_0.get();
            if (object3->field_1D != 0) break;
            child_42 = object3;
        }
    }
    else {
        child_42 = child_4;
    }
    auto* linkNewNode = exe::VfsExtensionPrefixTree_LinkNewNode(self, &local, at<s32>(&local, 0), child_42, object2);
    const s32 value_4 = linkNewNode->field_4;
    object->field_0 = linkNewNode->field_0;
    object->field_4 = value_4;
    object->field_8 = 1;
    return object;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::files::BSP_VfsExtensionPrefixTree_InsertEqual), "scene_vfs_extension_prefix_tree_insert_equal", "VfsExtensionPrefixTree_InsertEqual", GAME_MEMBER(VfsExtensionPrefixTree_InsertEqual)},
};
extern "C" const x32::Fn k3a_00BE0B90 = GAME_MEMBER(VfsExtensionPrefixTree_InsertEqual); extern "C" void k3_00BE0B90(x32::Cpu& c) { k3a_00BE0B90(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
