// by hand: fix_menu, 15.12.2026; the judge: weak
#include "ha40110_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::ha40110 {
namespace {
struct WideString {
    s32 length;
    u32 characters;
};

// what the notices of Games for Windows Live mean
enum Notice : u32 {
    SystemUi = 9, SignInChanged = 0xA, StorageChanged = 0xB, ProfileChanged = 0xE, TitleUpdate = 0x15, SystemUpdate = 0x16,
    ConnectionChanged = 0x2000001, InviteAccepted = 0x2000002, LinkStateChanged = 0x2000003, ContentInstalled = 0x2000007,
    FriendAdded = 0x4000002, FriendRemoved = 0x4000003
};
enum Connection : u32 { LoggedOn = 0x001510F0, LoggedOnElsewhere = 0x80151005 };

bool differ(const String& a, const String& b) {
    if (a.length == 0) return b.length != 0;
    return b.length == 0 || exe::stricmp(a.characters, b.characters) != 0;
}

// starts the update and ends the game
void updateTitle(XenonSystemManager* self) {
    String path{};
    exe::XLiveSystem_GetTitleUpdatePath(self, &path);
    String nothing{};
    nothing.construct("");
    const bool found = differ(path, nothing);
    nothing.destroy();
    if (found) {
        String setup{};
        exe::NativeString_Assign(&setup, kText_setup_exe);
        if (setup.length != 0) {
            const s32 before = path.length;
            exe::NativeString_Resize(&path, setup.length + before, 1);
            std::memcpy(path.characters.get() + before, setup.characters.get(), setup.length);
        }
        setup.destroy();
        exe::XLiveSystem_LaunchUpdate(self, kText_update_exe, path.characters.get() ? path.characters.address : kEmptyText);
        exe::Sleep(200);
        exe::exit(0);
    }
    path.destroy();
}

void updateSystem(XenonSystemManager* self) {
    String path{};
    exe::XLiveSystem_GetSystemUpdatePath(self, &path);
    WideString widePath{};
    exe::WideString_ConstructFromCString(&widePath, path.characters.get() ? path.characters.address : kEmptyText);
    exe::XLiveUpdateSystem(widePath.characters ? widePath.characters : kEmptyWideText);
    exe::exit(0);
}

void handle(XenonSystemManager* self, u32 notice, u32 value) {
    switch (notice) {
    case SystemUi:
        if (g_onSystemUi) call(g_onSystemUi, value != 0);
        self->uiIsOpen = value != 0;
        break;
    case SignInChanged:
        exe::XLiveManager_ToggleSigninDebounce_Provisional(self);
        break;
    case StorageChanged:
        if (g_onStorageChange) call(g_onStorageChange, 0);
        break;
    case ProfileChanged:
        exe::XLiveManager_RefreshProfileName_Provisional(self, value);
        break;
    case TitleUpdate:
        updateTitle(self);
        break;
    case SystemUpdate:
        updateSystem(self);
        break;
    case ConnectionChanged:
        exe::log(kText_ConnectionChanged);
        if (value == LoggedOn) exe::XLiveSystem_PumpAchievements(self, 1);
        else if (value == LoggedOnElsewhere) self->loggedOnElsewhere = 1;
        break;
    case InviteAccepted: {
        InviteInfo info{};
        exe::XInviteGetAcceptedInfo(value, &info);
        self->inviteAccepted = 1;
        self->invite = info;
        break;
    }
    case LinkStateChanged:
        exe::log(kText_LinkStateChanged);
        break;
    case ContentInstalled:
        self->contentInstalled = 1;
        exe::log(kText_ContentInstalled);
        break;
    case FriendAdded:
    case FriendRemoved:
        if (auto* friends = g_F8A2FC.get()) callVirtual(friends, 10);
        break;
    }
}

// A40110
void XenonSystemManager_DrainNotifications(XenonSystemManager* self) {
    if (self->listener == 0xFFFFFFFF) self->listener = exe::XNotifyCreateListener(0x2F, 0);
    exe::XLiveManager_PollSigninDebounce_Provisional(self);
    u32 notice{}, value{};
    while (exe::XNotifyGetNext(self->listener, 0, &notice, &value)) {
        exe::log(kText_NotifyGet, notice, value);
        handle(self, notice, value);
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_XenonSystemManager_DrainNotifications), "auto_network", "XenonSystemManager_DrainNotifications", GAME_MEMBER(XenonSystemManager_DrainNotifications)},
};
extern "C" const x32::Fn k3a_00A40110 = GAME_MEMBER(XenonSystemManager_DrainNotifications); extern "C" void k3_00A40110(x32::Cpu& c) { k3a_00A40110(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
