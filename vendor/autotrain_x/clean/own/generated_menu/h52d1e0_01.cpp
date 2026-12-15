// by hand: fix_ai, 15.12.2026; the judge: proven
#include "h52d1e0_calls.h"

namespace game::h52d1e0 {
namespace {
// 52D1E0
void FormatWide(u32 to, u32 format) {
    u32& values = argumentObject<u32>(3);                                 // the caller has put any number of values behind the format
    exe::vswprintf(to, format, &values);
}

x32::Rep rows[] = {
    {0x52D1E0, "auto_menu", "FormatWide", GAME_CDECL(FormatWide)},
};
const bool installed = install(rows);
}  // namespace
}
