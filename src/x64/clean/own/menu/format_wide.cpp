// by hand: fix_ai, 15.12.2026; the judge: proven
#include "format_wide_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::menu_format_wide {
namespace {
// 52D1E0
// memreview: the format is a line of Credits.lua, so it is no format to trust: only %c (the one value the caller has, a letter) and %% are put in, all else
// is text; the caller's place holds 1026 letters
void FormatWide(u32 to, u32 format) {
    const u32 letter = argumentObject<u32>(3);
    constexpr u32 kRoom = 1026;
    u32 n = 0;
    for (u32 from = format; n + 1 < kRoom; from += 2, ++n) {
        const auto at = [from](u32 i) { return *pointer<const u16>(from + i * 2); };
        u16 c = at(0);
        if (c == 0) break;
        if (c == '%' && (at(1) == 'c' || at(1) == '%')) { c = at(1) == 'c' ? u16(letter) : u16('%'); from += 2; }
        *pointer<u16>(to + n * 2) = c;
    }
    *pointer<u16>(to + n * 2) = 0;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_CreditsScreen_FormatWide), "menu_format_wide", "FormatWide", GAME_CDECL(FormatWide)},
};
extern "C" const x32::Fn k3a_0052D1E0 = GAME_CDECL(FormatWide); extern "C" void k3_0052D1E0(x32::Cpu& c) { k3a_0052D1E0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
