// by hand: fix_ai, 15.12.2026; the judge: proven
#include "h843000_calls.h"

namespace game::h843000 {
namespace {
// 843000
void FormatString16(u32 to, u32 format) {
    u32& values = argumentObject<u32>(3);                                 // the caller has put any number of values behind the format
    exe::vsnprintf(to, 16, format, &values);
}

x32::Rep rows[] = {
    {0x843000, "auto_ships", "FormatString16", GAME_CDECL(FormatString16)},
};
const bool installed = install(rows);
}  // namespace
}
