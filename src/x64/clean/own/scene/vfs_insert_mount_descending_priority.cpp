// by hand: fix_network, 15.12.2026; the judge: proven
#include "vfs_insert_mount_descending_priority_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::scene_vfs_insert_mount_descending_priority {
namespace {
// BE1330
Object_2* VFS_InsertMountDescendingPriority(VFS* self, Object_2* object, s32* to) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    const s32 value_21 = child_42->field_21;
    struct { Object_3 part; u8 rest[7]; } local_{};
    Object_3& local = local_.part;
    local.field_0 = 1;
    if (value_21 == 0) {
        const s32 to2 = *to;
        for (;;) {
            const bool yes = to2 > child_42->field_C;
            local.field_0 = yes;
            auto* object2 = !yes ? child_42->field_8.get() : child_42->field_0.get();
            if (object2->field_21 != 0) break;
            child_42 = object2;
        }
    }
    else {
        child_42 = child_4;
    }
    auto* linkAndRebalance = exe::VfsMountTree_LinkAndRebalance(self, &local, at<s32>(&local, 0), child_42, to);
    const s32 value_4 = linkAndRebalance->field_4;
    object->field_0 = linkAndRebalance->field_0;
    object->field_4 = value_4;
    object->field_8 = 1;
    return object;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::files::BSP_VFS_InsertMountDescendingPriority), "scene_vfs_insert_mount_descending_priority", "VFS_InsertMountDescendingPriority", GAME_MEMBER(VFS_InsertMountDescendingPriority)},
};
extern "C" const x32::Fn k3a_00BE1330 = GAME_MEMBER(VFS_InsertMountDescendingPriority); extern "C" void k3_00BE1330(x32::Cpu& c) { k3a_00BE1330(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
