#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h98c9c0_types.h"

namespace game::h98c9c0 {
constexpr u32 kLocalMachine = 0x80000002;   // HKEY_LOCAL_MACHINE
constexpr u32 kImport_GetVersionExA = game::exe::var::import::kernel32_GetVersionExA;   // import
constexpr u32 kImport_lstrcmpiA = game::exe::var::import::kernel32_lstrcmpiA;   // import
constexpr u32 kImport_RegOpenKeyExA = game::exe::var::mission::importRegOpenKeyExA;   // import
constexpr u32 kImport_RegCloseKey = game::exe::var::mission::closeKey;   // import
constexpr u32 kImport_RegQueryValueExA = game::exe::var::mission::importRegQueryValueExA;   // import
constexpr u32 kText_Higher_than_Microsoft_Windows_Vista = game::exe::var::text::Higher_than_Microsoft_Windows_Vista;   // "Higher than Microsoft Windows Vista "
constexpr u32 kText_LANMANNT = game::exe::var::text::LANMANNT;   // "LANMANNT"
constexpr u32 kText_Microsoft_Windows_Millennium_Edition = game::exe::var::text::Microsoft_Windows_Millennium_Edition;   // "Microsoft Windows Millennium Edition"
constexpr u32 kText_Microsoft_Windows_Server_2003 = game::exe::var::text::Microsoft_Windows_Server_2003;   // "Microsoft Windows Server 2003, "
constexpr u32 kText_Microsoft_Windows_Vista = game::exe::var::text::Microsoft_Windows_Vista;   // "Microsoft Windows Vista "
constexpr u32 kText_ProductType = game::exe::var::text::ProductType;   // "ProductType"
constexpr u32 kText_SERVERNT = game::exe::var::text::SERVERNT;   // "SERVERNT"
constexpr u32 kText_SOFTWARE_Microsoft_Windows_NT_CurrentVer = game::exe::var::text::SOFTWARE_Microsoft_Windows_NT_CurrentVer;   // "SOFTWARE\Microsoft\Windows NT\CurrentVersion\Hotfix\Q246009"
constexpr u32 kText_SYSTEM_CurrentControlSet_Control_Product = game::exe::var::text::SYSTEM_CurrentControlSet_Control_Product;   // "SYSTEM\CurrentControlSet\Control\ProductOptions"
constexpr u32 kText_Server_4_0_Enterprise_Edition = game::exe::var::text::Server_4_0_Enterprise_Edition;   // "Server 4.0, Enterprise Edition "
constexpr u32 kText_Service_Pack_6 = game::exe::var::text::Service_Pack_6;   // "Service Pack 6"
constexpr u32 kText_Service_Pack_6a_Build_d = game::exe::var::text::Service_Pack_6a_Build_d;   // "Service Pack 6a (Build %d)"
constexpr u32 kText_WINNT = game::exe::var::text::WINNT;   // "WINNT"
constexpr u32 kText_d_d = game::exe::var::text::d_d;   // "%d.%d "
constexpr u32 kText_s_Build_d = game::exe::var::text::s_Build_d;   // "%s (Build %d)"
namespace exe {
template <class... A> s32 sprintf(A... a) { return callVia<s32>(k3_00BF7A6A, game::exe::fn::other::sprintf, 0, {Word(a)...}); }
}
}
