// by hand: fix_ai, 15.12.2026; the judge: proven
#include "h9f6f40_calls.h"

namespace game::h9f6f40 {
namespace {
// 9F6F40
void FormatString4(u32 to, u32 format) {
    u32& values = argumentObject<u32>(3);                                 // the caller has put any number of values behind the format
    exe::vsnprintf(to, 4, format, &values);
}

x32::Rep rows[] = {
    {0x9F6F40, "auto_planes", "FormatString4", GAME_CDECL(FormatString4)},
};
const bool installed = install(rows);
}  // namespace
}
