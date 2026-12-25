// xscenebdda10e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscenebdda10e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscenebdda10e {
namespace {
// BE0750
bool UnmountNativeVfsName(BSP* self, Object_13* object, s32 arg2) {
    Path path{};
    exe::Path_CanonicalizeMountName(&path, arg2);
    exe::NativeString_TrimRightSet(&path, s32(game::exe::var::rdata::rdata_CE7898));
    auto* vfsMountTree = &self->field_3C;
    auto* child_0 = self->field_3C.field_4->field_0.get();
    VFS vfs{};
    vfs.field_4.address = addressOf(child_0);
    vfs.vfsMountTree_0.address = addressOf(vfsMountTree);
    auto* vfsMountTree_0 = vfsMountTree;
    bool leave = false;
    for (;;) {
        auto* child_4 = vfsMountTree->field_4.get();
        if (addressOf(vfsMountTree_0) == 0 || addressOf(vfsMountTree_0) != addressOf(vfsMountTree)) call(::game::exe::fn::crt::invalidParameter, 0);
        if (child_0 == child_4) {
            leave = true;
            break;
        }
        if (addressOf(vfsMountTree_0) == 0) call(::game::exe::fn::crt::invalidParameter, 0);
        if (addressOf(child_0) == at<u32>(addressOf(vfsMountTree_0), 4)) call(::game::exe::fn::crt::invalidParameter, 0);
        auto* child_18 = child_0->field_18.get();
        const s32 value_0 = child_18->field_8.field_0;
        const s32 value_02 = object->field_0;
        auto* object2 = &child_18->field_8;
        if (value_0 == value_02) {
            s32 stricmp{};
            if (value_0 == 0) {
                stricmp = value_02 != 0 ? -1 : 0;
            }
            else if (value_02 == 0) {
                stricmp = value_02 + 1;
            }
            else {
                stricmp = exe::stricmp(object2->field_4, object->field_4);
            }
            if (stricmp == 0) {
                if (addressOf(child_0) == addressOf(vfsMountTree_0->field_4.get())) call(::game::exe::fn::crt::invalidParameter, 0);
                const s32 value_10 = child_0->field_10;
                const s32 value = path.at;
                if (value_10 == value) {
                    s32 stricmp2{};
                    if (value_10 == 0) {
                        stricmp2 = value != 0 ? -1 : 0;
                    }
                    else if (value == 0) {
                        stricmp2 = 1;
                    }
                    else {
                        stricmp2 = exe::stricmp(child_0->field_14, path.choice);
                    }
                    if (stricmp2 == 0) break;
                }
            }
        }
        exe::VFS_AdvanceMountIterator(&vfs);
        child_0 = vfs.field_4.get();
        vfsMountTree_0 = vfs.vfsMountTree_0.get();
    }
    if (leave) {
        as<String>(&path)->destroy();
        return false;
    }
    if (addressOf(child_0) == addressOf(vfsMountTree_0->field_4.get())) call(::game::exe::fn::crt::invalidParameter, 0);
    auto* child_182 = child_0->field_18.get();
    letGo(child_182);
    exe::VfsMountTree_EraseIterator(vfsMountTree, &vfs, vfsMountTree_0, child_0);
    as<String>(&path)->destroy();
    return true;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::files::BSP_UnmountNativeVfsName), "auto_scene", "UnmountNativeVfsName", GAME_MEMBER(UnmountNativeVfsName)},
};
extern "C" const x32::Fn k3a_00BE0750 = GAME_MEMBER(UnmountNativeVfsName); extern "C" void k3_00BE0750(x32::Cpu& c) { k3a_00BE0750(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
