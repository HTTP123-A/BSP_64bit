// by hand: fix_ai, 15.12.2026; the judge: proven
#include "format_string_32_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::shared_format_string_32 {
namespace {
// 467310
void FormatString32(u32 to, u32 format) {
    u32& values = argumentObject<u32>(3);                                 // the caller has put any number of values behind the format
    exe::vsnprintf(to, 32, format, &values);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_FormatToBuffer32), "shared_format_string_32", "FormatString32", GAME_CDECL(FormatString32)},
};
extern "C" const x32::Fn k3a_00467310 = GAME_CDECL(FormatString32); extern "C" void k3_00467310(x32::Cpu& c) { k3a_00467310(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
