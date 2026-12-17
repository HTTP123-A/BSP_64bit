// by hand: fix_ai, 15.12.2026; the judge: proven
#include "format_string_4_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::planes_format_string_4 {
namespace {
// 9F6F40
void FormatString4(u32 to, u32 format) {
    u32& values = argumentObject<u32>(3);                                 // the caller has put any number of values behind the format
    exe::vsnprintf(to, 4, format, &values);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_FormatString4), "planes_format_string_4", "FormatString4", GAME_CDECL(FormatString4)},
};
extern "C" const x32::Fn k3a_009F6F40 = GAME_CDECL(FormatString4); extern "C" void k3_009F6F40(x32::Cpu& c) { k3a_009F6F40(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
