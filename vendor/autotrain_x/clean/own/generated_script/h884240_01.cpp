// by hand: fix_ai, 15.12.2026; the judge: proven
#include "h884240_calls.h"

namespace game::h884240 {
namespace {
// 884240
void FormatSelfKey(u32 to, u32 format) {
    u32& values = argumentObject<u32>(3);                                 // the caller has put any number of values behind the format
    exe::vsnprintf(to, 8, format, &values);
}

x32::Rep rows[] = {
    {0x884240, "auto_script", "FormatSelfKey", GAME_CDECL(FormatSelfKey)},
};
const bool installed = install(rows);
}  // namespace
}
