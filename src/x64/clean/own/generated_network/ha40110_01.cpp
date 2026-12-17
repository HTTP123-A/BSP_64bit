// by hand: fix_menu, 15.12.2026; the judge: weak
#include "ha40110_calls.h"
#include "../auto/plain_support.h"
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
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (B10.64 U3); moved to tools/_retired/laneF_gen
void enter_A40110(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    bool carry = false, zero = false;
    push(c, ebp);
    ebp = esp;
    esp &= 0xFFFFFFF8u;
    push(c, 0xFFFFFFFFu);
    push(c, game::exe::fn::eh::BSP_XenonSystemManager_DrainNotifications);
    eax = memory<u32>(x32::g_fs);
    push(c, eax);
    memory<u32>(x32::g_fs) = esp;
    esp -= 0x7Cu;
    push(c, ebx);
    push(c, ebp);
    push(c, esi);
    esi = ecx;
    ebx = 0;
    { const u32 left = memory<u32>(esi + 0x1C), right = 0xFFFFFFFFu, result = u32(left - right); zero = result == 0; }
    push(c, edi);
    memory<u32>(esp + 0x18) = esi;
    if (!zero) goto atA4014B;
    push(c, ebx);
    push(c, 0x2Fu);
    enter(c, esp, game::exe::fn::other::XNotifyCreateListener, game::exe::fn::other::BSP_XenonSystemManager_DrainNotifications + 0x38);  // XNotifyCreateListener
    memory<u32>(esi + 0x1C) = eax;
atA4014B:
    ecx = esi;
    enter(c, esp, game::exe::fn::network::BSP_XLiveManager_PollSigninDebounce_Provisional, game::exe::fn::other::BSP_XenonSystemManager_DrainNotifications + 0x42);  // XLiveManager_PollSigninDebounce_Provisional
    edx = memory<u32>(esi + 0x1C);
    eax = esp + 0x14;
    push(c, eax);
    ecx = esp + 0x20;
    push(c, ecx);
    push(c, ebx);
    push(c, edx);
    enter(c, esp, game::exe::fn::other::XNotifyGetNext, game::exe::fn::other::BSP_XenonSystemManager_DrainNotifications + 0x56);  // XNotifyGetNext
    if (eax == 0) goto atA402E2;
    edi = edi;
atA40170:
    eax = memory<u32>(esp + 0x14);
    ecx = memory<u32>(esp + 0x1C);
    push(c, eax);
    push(c, ecx);
    push(c, game::exe::var::text::NotifyGet_x_x);  // " ...   NotifyGet %x %x"
    enter(c, esp, game::exe::fn::planes::complain, game::exe::fn::other::BSP_XenonSystemManager_DrainNotifications + 0x74);
    eax = memory<u32>(esp + 0x28);
    esp += 0xCu;
    { const u32 left = eax, right = 0x15u, result = u32(left - right); carry = left < right; zero = result == 0; }
    if (!carry && !zero) goto atA402F8;
    if (zero) goto atA401FE;
    eax += 0xFFFFFFF7u;
    if (eax > 5) goto atA402C6;
    switch (eax) {
    case 0: goto atA401A9;
    case 1: goto atA401CD;
    case 2: goto atA401EA;
    case 3: case 4: goto atA402C6;
    case 5: goto atA401D9;
    default: x32::trap(c, game::exe::fn::other::BSP_XenonSystemManager_DrainNotifications + 0x92); return;
    }
atA401A9:
    eax = memory<u32>(game::exe::var::data::data_F8ABEC);
    if (eax == ebx) goto atA401BB;
    setLow(ecx, (memory<u32>(esp + 0x14) != ebx) ? 1 : 0);
    enter(c, esp, eax, game::exe::fn::other::BSP_XenonSystemManager_DrainNotifications + 0xAB);
atA401BB:
    setLow(edx, (memory<u32>(esp + 0x14) != ebx) ? 1 : 0);
    memory<u8>(esi + 0x3E8) = u8(u8(edx));
    goto atA402C6;
atA401CD:
    ecx = esi;
    enter(c, esp, game::exe::fn::network::BSP_XLiveManager_ToggleSigninDebounce_Provisiona, game::exe::fn::other::BSP_XenonSystemManager_DrainNotifications + 0xC4);  // XLiveManager_ToggleSigninDebounce_Provisional
    goto atA402C6;
atA401D9:
    eax = memory<u32>(esp + 0x14);
    push(c, eax);
    ecx = esi;
    enter(c, esp, game::exe::fn::network::BSP_XLiveManager_RefreshProfileName_Provisional, game::exe::fn::other::BSP_XenonSystemManager_DrainNotifications + 0xD5);  // XLiveManager_RefreshProfileName_Provisional
    goto atA402C6;
atA401EA:
    eax = memory<u32>(game::exe::var::data::data_F8ABF0);
    if (eax == ebx) goto atA402C6;
    enter(c, esp, eax, game::exe::fn::other::BSP_XenonSystemManager_DrainNotifications + 0xE9);
    goto atA402C6;
atA401FE:
    memory<u32>(esp + 0x20) = ebx;
    memory<u32>(esp + 0x24) = ebx;
    ecx = esp + 0x20;
    push(c, ecx);
    ecx = esi;
    memory<u32>(esp + 0x98) = 1;
    enter(c, esp, game::exe::fn::network::BSP_XLiveSystem_GetTitleUpdatePath, game::exe::fn::other::BSP_XenonSystemManager_DrainNotifications + 0x10D);  // XLiveSystem_GetTitleUpdatePath
    push(c, 1);
    push(c, ebx);
    ecx = esp + 0x30;
    memory<u32>(esp + 0x30) = ebx;
    memory<u32>(esp + 0x34) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::other::BSP_XenonSystemManager_DrainNotifications + 0x121);  // NativeString_Resize
    esi = memory<u32>(esp + 0x2C);
    { const u32 left = esi, right = ebx, result = u32(left - right); zero = result == 0; }
    ebp = memory<u32>(esp + 0x28);
    if (zero) goto atA4024F;
    edx = ebp + 1;
    push(c, edx);
    push(c, game::exe::var::strings::empty);
    push(c, esi);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::other::BSP_XenonSystemManager_DrainNotifications + 0x13C);  // _memcpy
    esp += 0xCu;
atA4024F:
    { const u32 left = memory<u32>(esp + 0x20), right = ebx, result = u32(left - right); zero = result == 0; }
    edi = memory<u32>(esp + 0x24);
    if (!zero) goto atA40261;
    eax = ebp;
    { const u32 old = eax, result = u32(0 - old); eax = result; carry = old != 0; }
    eax = carry ? 0xFFFFFFFFu : 0;
    goto atA40276;
atA40261:
    if (ebp != ebx) goto atA4026C;
    eax = 1;
    goto atA40276;
atA4026C:
    push(c, esi);
    push(c, edi);
    enter(c, esp, game::exe::fn::other::stricmp, game::exe::fn::other::BSP_XenonSystemManager_DrainNotifications + 0x163);  // __stricmp
    esp += 8;
atA40276:
    setLow(ebx, (eax != ebx) ? 1 : 0);
    if (esi == 0) goto atA40292;
    push(c, 1);
    eax = ebp + 1;
    push(c, eax);
    push(c, esi);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_XenonSystemManager_DrainNotifications + 0x17B);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_XenonSystemManager_DrainNotifications + 0x182);  // SizedStoragePool_ReturnBlock
atA40292:
    if (u8(ebx) != 0) goto atA40416;
    { const u32 result = u32(edi); zero = result == 0; }
    memory<u32>(esp + 0x94) = 0xFFFFFFFFu;
    if (zero) goto atA402C0;
    eax = memory<u32>(esp + 0x20);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, edi);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_XenonSystemManager_DrainNotifications + 0x1A9);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_XenonSystemManager_DrainNotifications + 0x1B0);  // SizedStoragePool_ReturnBlock
atA402C0:
    esi = memory<u32>(esp + 0x18);
    ebx = 0;
atA402C6:
    eax = memory<u32>(esi + 0x1C);
    ecx = esp + 0x14;
    push(c, ecx);
    edx = esp + 0x20;
    push(c, edx);
    push(c, ebx);
    push(c, eax);
    enter(c, esp, game::exe::fn::other::XNotifyGetNext, game::exe::fn::other::BSP_XenonSystemManager_DrainNotifications + 0x1CA);  // XNotifyGetNext
    if (eax != 0) goto atA40170;
atA402E2:
    ecx = memory<u32>(esp + 0x8C);
    edi = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 4; return;
atA402F8:
    { const u32 left = eax, right = 0x2000003u, result = u32(left - right); carry = left < right; zero = result == 0; }
    if (!carry && !zero) goto atA403CF;
    if (zero) goto atA403BD;
    eax -= 0x16u;
    if (eax == 0) goto atA404A9;
    eax -= 0x1FFFFEBu;
    if (eax == 0) goto atA40353;
    eax -= 1;
    if (eax != 0) goto atA402C6;
    edx = memory<u32>(esp + 0x14);
    ecx = esp + 0x30;
    push(c, ecx);
    push(c, edx);
    enter(c, esp, game::exe::fn::other::XInviteGetAcceptedInfo, game::exe::fn::other::BSP_XenonSystemManager_DrainNotifications + 0x21D);  // XInviteGetAcceptedInfo
    if (memory<u8>(esi + 0x119) == 0) goto atA4033C;
    eax = memory<u32>(esi + 0x11C);
atA4033C:
    memory<u8>(esi + 0x31) = u8(1);
    edi = esi + 0x32;
    ecx = 0x15u;
    esi = esp + 0x30;
    for (; ecx; --ecx) { memory<u32>(edi) = memory<u32>(esi); edi += 4; esi += 4; }
    goto atA402C0;
atA40353:
    push(c, game::exe::var::text::XN_LIVE_CONNECTIONCHANGED);  // "XN_LIVE_CONNECTIONCHANGED"
    enter(c, esp, game::exe::fn::planes::complain, game::exe::fn::other::BSP_XenonSystemManager_DrainNotifications + 0x24D);
    eax = memory<u32>(esp + 0x18);
    esp += 4;
    { const u32 left = eax, right = 0x80151003u, result = u32(left - right); carry = left < right; zero = result == 0; }
    if (!carry && !zero) goto atA4039B;
    if (zero) goto atA402C6;
    { const u32 left = eax, right = 0x80151001u, result = u32(left - right); carry = left < right; zero = result == 0; }
    if (!carry && !zero) goto atA402C6;
    if (zero) goto atA402C6;
    if (eax != 0x1510F0u) goto atA402C6;
    push(c, 1);
    ecx = esi;
    enter(c, esp, game::exe::fn::network::BSP_XLiveSystem_PumpAchievements, game::exe::fn::other::BSP_XenonSystemManager_DrainNotifications + 0x286);  // XLiveSystem_PumpAchievements
    goto atA402C6;
atA4039B:
    if (eax == 0x80151004u) goto atA402C6;
    if (eax != 0x80151005u) goto atA402C6;
    memory<u8>(esi + 0x128) = u8(1);
    goto atA402C6;
atA403BD:
    push(c, game::exe::var::text::ONLINE_XN_LIVE_LINK_STATE_CHANGED);  // "__ONLINE__ XN_LIVE_LINK_STATE_CHANGED"
    enter(c, esp, game::exe::fn::planes::complain, game::exe::fn::other::BSP_XenonSystemManager_DrainNotifications + 0x2B7);
    esp += 4;
    goto atA402C6;
atA403CF:
    eax -= 0x2000007u;
    if (eax == 0) goto atA40400;
    eax -= 0x1FFFFFBu;
    if (eax == 0) goto atA403E6;
    eax -= 1;
    if (eax != 0) goto atA402C6;
atA403E6:
    ecx = memory<u32>(game::exe::var::networkSession);
    if (ecx == ebx) goto atA402C6;
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x28);
    enter(c, esp, eax, game::exe::fn::other::BSP_XenonSystemManager_DrainNotifications + 0x2EB);
    goto atA402C6;
atA40400:
    push(c, game::exe::var::text::DLC_downloaded_content_installed);  // "DLC: downloaded content installed"
    memory<u8>(esi + 0x30) = u8(1);
    enter(c, esp, game::exe::fn::planes::complain, game::exe::fn::other::BSP_XenonSystemManager_DrainNotifications + 0x2FE);
    esp += 4;
    goto atA402C6;
atA40416:
    push(c, game::exe::var::text::setup_exe);
    ecx = esp + 0x2C;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::other::BSP_XenonSystemManager_DrainNotifications + 0x314);  // NativeString_Assign
    esi = memory<u32>(esp + 0x28);
    { const u32 result = u32(esi); zero = result == 0; }
    ebp = memory<u32>(esp + 0x2C);
    memory<u8>(esp + 0x94) = u8(2);
    if (zero) goto atA40460;
    edi = memory<u32>(esp + 0x20);
    push(c, 1);
    ecx = esi + edi;
    push(c, ecx);
    ecx = esp + 0x28;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::other::BSP_XenonSystemManager_DrainNotifications + 0x33B);  // NativeString_Resize
    edx = memory<u32>(esp + 0x24);
    push(c, esi);
    edx += edi;
    push(c, ebp);
    push(c, edx);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::other::BSP_XenonSystemManager_DrainNotifications + 0x349);  // _memcpy
    edi = memory<u32>(esp + 0x30);
    esp += 0xCu;
atA40460:
    { const u32 result = u32(ebp); zero = result == 0; }
    memory<u8>(esp + 0x94) = u8(1);
    if (zero) goto atA4047F;
    push(c, 1);
    esi += 1;
    push(c, esi);
    push(c, ebp);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_XenonSystemManager_DrainNotifications + 0x368);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_XenonSystemManager_DrainNotifications + 0x36F);  // SizedStoragePool_ReturnBlock
atA4047F:
    if (edi != 0) goto atA40488;
    edi = game::exe::var::data::data_F8ABF4;
atA40488:
    ecx = memory<u32>(esp + 0x18);
    push(c, edi);
    push(c, game::exe::var::text::update_exe);  // "update.exe"
    enter(c, esp, game::exe::fn::network::BSP_XLiveSystem_LaunchUpdate, game::exe::fn::other::BSP_XenonSystemManager_DrainNotifications + 0x387);  // XLiveSystem_LaunchUpdate
    push(c, 0xC8u);
    enter(c, esp, memory<u32>(game::exe::var::import::kernel32_Sleep), game::exe::fn::other::BSP_XenonSystemManager_DrainNotifications + 0x392);
    push(c, 0);
    enter(c, esp, game::exe::fn::other::fn_BFBDBB, game::exe::fn::other::BSP_XenonSystemManager_DrainNotifications + 0x399);
atA404A9:
    memory<u32>(esp + 0x28) = ebx;
    memory<u32>(esp + 0x2C) = ebx;
    eax = esp + 0x28;
    push(c, eax);
    ecx = esi;
    memory<u32>(esp + 0x98) = ebx;
    enter(c, esp, game::exe::fn::network::BSP_XLiveSystem_GetSystemUpdatePath, game::exe::fn::other::BSP_XenonSystemManager_DrainNotifications + 0x3B4);  // XLiveSystem_GetSystemUpdatePath
    eax = memory<u32>(esp + 0x2C);
    if (eax != ebx) goto atA404D1;
    eax = game::exe::var::data::data_F8ABF4;
atA404D1:
    push(c, eax);
    ecx = esp + 0x24;
    enter(c, esp, game::exe::fn::other::BSP_WideString_ConstructFromCString, game::exe::fn::other::BSP_XenonSystemManager_DrainNotifications + 0x3CB);  // WideString_ConstructFromCString
    eax = memory<u32>(esp + 0x24);
    if (eax != ebx) goto atA404E8;
    eax = game::exe::var::data::data_F8ABF8;
atA404E8:
    push(c, eax);
    enter(c, esp, game::exe::fn::network::XLiveUpdateSystem, game::exe::fn::other::BSP_XenonSystemManager_DrainNotifications + 0x3DE);  // XLiveUpdateSystem
    push(c, ebx);
    enter(c, esp, game::exe::fn::other::fn_BFBDBB, game::exe::fn::other::BSP_XenonSystemManager_DrainNotifications + 0x3E4);
    memory<u32>(eax + eax + game::exe::fn::other::BSP_XenonSystemManager_DrainNotifications + 0xDA) += esp;
    memory<u8>(edx) = u8(0xA4u);
    setHigh(edx, high(edx) + u8(eax));
    setHigh(eax, high(eax) + memory<u8>(eax + eax + game::exe::fn::other::BSP_XenonSystemManager_DrainNotifications + 0xC9));
    x32::trap(c, game::exe::fn::other::BSP_XenonSystemManager_DrainNotifications + 0x3FC); return;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_XenonSystemManager_DrainNotifications), "auto_network", "XenonSystemManager_DrainNotifications", enter_A40110},
};
extern "C" const x32::Fn k3a_00A40110 = enter_A40110; extern "C" void k3_00A40110(x32::Cpu& c) { k3a_00A40110(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
