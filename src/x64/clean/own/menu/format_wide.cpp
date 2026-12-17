// by hand: fix_ai, 15.12.2026; the judge: proven
#include "format_wide_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::menu_format_wide {
namespace {
// 52D1E0
void FormatWide(u32 to, u32 format) {
    u32& values = argumentObject<u32>(3);                                 // the caller has put any number of values behind the format
    exe::vswprintf(to, format, &values);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_CreditsScreen_FormatWide), "menu_format_wide", "FormatWide", GAME_CDECL(FormatWide)},
};
extern "C" const x32::Fn k3a_0052D1E0 = GAME_CDECL(FormatWide); extern "C" void k3_0052D1E0(x32::Cpu& c) { k3a_0052D1E0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
