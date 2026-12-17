// by hand: fix_network, 15.12.2026; the judge: proven
#include "application_mount_packages_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::shared_application_mount_packages {
namespace {
constexpr s32 kOrdinary = 1000;

// "patch3.mpkg" comes before "patch2.mpkg", and both before every other package
s32 priorityOf(const String& package, const String& patch) {
    if (!package.characters || !patch.characters) return kOrdinary;
    for (u32 at = 0; s32(at) <= package.length - patch.length; ++at) {
        if (exe::strnicmp(package.characters.get() + at, patch.characters, patch.length) != 0) continue;
        if (at != 0) return kOrdinary;
        OwnedString rest;
        const String* const number = exe::NativeString_Substring(&package, &rest, patch.length, 0x7fffffff);
        return kOrdinary + exe::atoi(number->characters ? number->characters.address : game::exe::var::data::data_E1AE9C);
    }
    return kOrdinary;
}

// 73CB10
void Application_MountPackages() {
    PooledStringList packages{};
    packages.head = exe::PooledStringList_AllocateSentinel();
    {
        const OwnedString ending{"mpkg"};
        const OwnedString folder{"."};
        exe::VFS_EnumerateResources(g_109CEEC, &folder, &ending, 0, &packages);
    }
    while (packages.count != 0) {
        const OwnedString patch{"patch"};
        OwnedString package;
        exe::PooledStringList_PopFront(&packages, &package);
        const s32 priority = priorityOf(package, patch);
        if (exe::VFS_FindMountedSystemName(g_109CEEC, &package) == 0) {
            const OwnedString folder{"."};
            exe::VFS_MountSystemPath(g_109CEEC, &package, &folder, priority, 0, -1);
        }
    }
    exe::PooledStringList_ClearStorage(&packages);
    exe::free(packages.head);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::app::BSP_Application_MountPackages), "shared_application_mount_packages", "Application_MountPackages", GAME_STDCALL(Application_MountPackages)},
};
const bool installed = install(rows);
}  // namespace
}
