// by hand: fix_menu, 15.12.2026; the judge: proven
#include "hardware_info_describe_os_version_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::menu_hardware_info_describe_os_version {
namespace {
constexpr u32 kWebEditionFlag = 0x400;                                   // VER_SUITE_BLADE
// 98C9C0
void append(char* text, const char* more) { std::memcpy(text + std::strlen(text), more, std::strlen(more) + 1); }

// after the example of the Windows SDK
bool HardwareInfo_DescribeOsVersion(HardwareInfo* self) {
    char* text = self->osVersion;
    self->atLeastWindows2000 = 0;
    text[0] = 0;
    OsVersionInfo version{};
    version.size = sizeof(OsVersionInfo);
    const bool extended = call<s32>(imported(game::exe::var::import::kernel32_GetVersionExA), 0, {&version}) != 0;
    if (!extended) {
        version.size = 148;                                               // the old structure, without suite and product
        if (call<s32>(imported(game::exe::var::import::kernel32_GetVersionExA), 0, {&version}) == 0) return false;
    }
    if (version.major >= 5u) self->atLeastWindows2000 = 1;
    if (version.platform == 0) append(text, "Microsoft Win32s");
    if (version.platform == 1 && version.major == 4u) {
        if (version.minor == 0) {
            append(text, "Microsoft Windows 95 ");
            if (version.servicePack[1] == 'C' || version.servicePack[1] == 'B') append(text, "OSR2 ");
        }
        else if (version.minor == 10) {
            append(text, "Microsoft Windows 98 ");
            if (version.servicePack[1] == 'A') append(text, "SE ");
        }
        else if (version.minor == 90) {
            append(text, "Microsoft Windows Millennium Edition");
        }
    }
    if (version.platform != 2) return true;

    if (version.major > 6u) append(text, "Higher than Microsoft Windows Vista ");
    if (version.major == 6) append(text, "Microsoft Windows Vista ");
    else if (version.major == 5 && version.minor == 2) append(text, "Microsoft Windows Server 2003, ");
    else if (version.major == 5 && version.minor == 1) append(text, "Microsoft Windows XP ");
    else if (version.major == 5 && version.minor == 0) append(text, "Microsoft Windows 2000 ");
    else if (version.major <= 4u) append(text, "Microsoft Windows NT ");

    u32 key{};
    char words[0x800];
    if (extended) {
        if (version.product == 1) {                                        // a workstation
            if (version.major == 4) append(text, "Workstation 4.0 ");
            else if (version.suite & 0x200) append(text, "Home Edition ");
            else append(text, "Professional ");
        }
        else if (version.product == 3 || version.product == 2) {           // a server or a domain controller
            if (version.major == 5 && version.minor == 2) {
                if (version.suite & 0x80) append(text, "Datacenter Edition ");
                else if (version.suite & 2) append(text, "Enterprise Edition ");
                else if (version.suite == kWebEditionFlag) append(text, "Web Edition ");
                else append(text, "Standard Edition ");
            }
            else if (version.major == 5 && version.minor == 0) {
                if (version.suite & 0x80) append(text, "Datacenter Server ");
                else if (version.suite & 2) append(text, "Advanced Server ");
                else append(text, "Server ");
            }
            else if (version.suite & 2) append(text, "Server 4.0, Enterprise Edition ");
            else append(text, "Server 4.0 ");
        }
    }
    else {
        char product[80];
        u32 size = sizeof(product);
        if (call<s32>(imported(game::exe::var::mission::importRegOpenKeyExA), 0, {kLocalMachine, game::exe::var::text::SYSTEM_CurrentControlSet_Control_Product, 0, 1, &key}) != 0) return false;
        if (call<s32>(imported(game::exe::var::mission::importRegQueryValueExA), 0, {key, game::exe::var::text::ProductType, 0, 0, product, &size}) != 0 || size > sizeof(product)) return false;
        call(imported(game::exe::var::mission::closeKey), 0, {key});
        if (call<s32>(imported(game::exe::var::import::kernel32_lstrcmpiA), 0, {game::exe::var::text::WINNT, product}) == 0) append(text, "Workstation ");
        if (call<s32>(imported(game::exe::var::import::kernel32_lstrcmpiA), 0, {game::exe::var::text::LANMANNT, product}) == 0) append(text, "Server ");
        if (call<s32>(imported(game::exe::var::import::kernel32_lstrcmpiA), 0, {game::exe::var::text::SERVERNT, product}) == 0) append(text, "Advanced Server ");
        exe::sprintf(words, game::exe::var::text::d_d, version.major, version.minor);
        append(text, words);
    }

    const u32 build = version.build & 0xFFFF;
    if (version.major == 4 && call<s32>(imported(game::exe::var::import::kernel32_lstrcmpiA), 0, {version.servicePack, game::exe::var::text::Service_Pack_6}) == 0) {
        if (call<s32>(imported(game::exe::var::mission::importRegOpenKeyExA), 0, {kLocalMachine, game::exe::var::text::SOFTWARE_Microsoft_Windows_NT_CurrentVer, 0, 1, &key}) == 0) {
            exe::sprintf(words, game::exe::var::text::Service_Pack_6a_Build_d, build);
        }
        else {
            exe::sprintf(words, game::exe::var::text::s_Build_d, version.servicePack, build);
        }
        append(text, words);
        call(imported(game::exe::var::mission::closeKey), 0, {key});
    }
    else {
        exe::sprintf(words, game::exe::var::text::s_Build_d, version.servicePack, build);
        append(text, words);
    }
    return true;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_HardwareInfo_DescribeOsVersion), "menu_hardware_info_describe_os_version", "HardwareInfo_DescribeOsVersion", GAME_MEMBER(HardwareInfo_DescribeOsVersion)},
};
extern "C" const x32::Fn k3a_0098C9C0 = GAME_MEMBER(HardwareInfo_DescribeOsVersion); extern "C" void k3_0098C9C0(x32::Cpu& c) { k3a_0098C9C0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
