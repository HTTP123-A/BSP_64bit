// by hand: fix_ai, 15.12.2026; the judge: proven
#include "format_string_16_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::ships_format_string_16 {
namespace {
// 843000
void FormatString16(u32 to, u32 format) {
    u32& values = argumentObject<u32>(3);                                 // the caller has put any number of values behind the format
    exe::vsnprintf(to, 16, format, &values);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_FormatToBuffer16), "ships_format_string_16", "FormatString16", GAME_CDECL(FormatString16)},
};
extern "C" const x32::Fn k3a_00843000 = GAME_CDECL(FormatString16); extern "C" void k3_00843000(x32::Cpu& c) { k3a_00843000(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
