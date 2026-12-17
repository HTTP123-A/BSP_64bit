// by hand: fix_ai, 15.12.2026; the judge: proven
#include "format_string_42_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::script_format_string_42 {
namespace {
// 43EE60
void FormatString42(u32 to, u32 format) {
    u32& values = argumentObject<u32>(3);                                 // the caller has put any number of values behind the format
    exe::vsnprintf(to, 42, format, &values);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_String_FormatBuffer2A), "script_format_string_42", "FormatString42", GAME_CDECL(FormatString42)},
};
extern "C" const x32::Fn k3a_0043EE60 = GAME_CDECL(FormatString42); extern "C" void k3_0043EE60(x32::Cpu& c) { k3a_0043EE60(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
