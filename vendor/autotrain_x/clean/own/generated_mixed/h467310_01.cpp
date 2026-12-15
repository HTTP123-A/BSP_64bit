// by hand: fix_ai, 15.12.2026; the judge: proven
#include "h467310_calls.h"

namespace game::h467310 {
namespace {
// 467310
void FormatString32(u32 to, u32 format) {
    u32& values = argumentObject<u32>(3);                                 // the caller has put any number of values behind the format
    exe::vsnprintf(to, 32, format, &values);
}

x32::Rep rows[] = {
    {0x467310, "auto_mixed", "FormatString32", GAME_CDECL(FormatString32)},
};
const bool installed = install(rows);
}  // namespace
}
