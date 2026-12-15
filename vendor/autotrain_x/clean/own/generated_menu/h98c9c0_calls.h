#pragma once
#include "h98c9c0_types.h"

namespace game::h98c9c0 {
constexpr u32 kLocalMachine = 0x80000002;   // HKEY_LOCAL_MACHINE
constexpr u32 kImport_GetVersionExA = 0xCE2298;   // import
constexpr u32 kImport_lstrcmpiA = 0xCE2294;   // import
constexpr u32 kImport_RegOpenKeyExA = 0xCE2010;   // import
constexpr u32 kImport_RegCloseKey = 0xCE2008;   // import
constexpr u32 kImport_RegQueryValueExA = 0xCE200C;   // import
constexpr u32 kText_Higher_than_Microsoft_Windows_Vista = 0xD1D1CC;   // "Higher than Microsoft Windows Vista "
constexpr u32 kText_LANMANNT = 0xD1CFFC;   // "LANMANNT"
constexpr u32 kText_Microsoft_Windows_Millennium_Edition = 0xD1CF1C;   // "Microsoft Windows Millennium Edition"
constexpr u32 kText_Microsoft_Windows_Server_2003 = 0xD1D190;   // "Microsoft Windows Server 2003, "
constexpr u32 kText_Microsoft_Windows_Vista = 0xD1D1B0;   // "Microsoft Windows Vista "
constexpr u32 kText_ProductType = 0xD1D020;   // "ProductType"
constexpr u32 kText_SERVERNT = 0xD1CFF0;   // "SERVERNT"
constexpr u32 kText_SOFTWARE_Microsoft_Windows_NT_CurrentVer = 0xD1CF9C;   // "SOFTWARE\Microsoft\Windows NT\CurrentVersion\Hotfix\Q246009"
constexpr u32 kText_SYSTEM_CurrentControlSet_Control_Product = 0xD1D02C;   // "SYSTEM\CurrentControlSet\Control\ProductOptions"
constexpr u32 kText_Server_4_0_Enterprise_Edition = 0xD1D068;   // "Server 4.0, Enterprise Edition "
constexpr u32 kText_Service_Pack_6 = 0xD1CFD8;   // "Service Pack 6"
constexpr u32 kText_Service_Pack_6a_Build_d = 0xD1CF80;   // "Service Pack 6a (Build %d)"
constexpr u32 kText_WINNT = 0xD1D018;   // "WINNT"
constexpr u32 kText_d_d = 0xD1CFE8;   // "%d.%d "
constexpr u32 kText_s_Build_d = 0xD1D0F0;   // "%s (Build %d)"
namespace exe {
template <class... A> s32 sprintf(A... a) { return call<s32>(0xBF7A6A, 0, {Word(a)...}); }
}
}
