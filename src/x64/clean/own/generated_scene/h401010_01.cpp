// by hand: fix_network, 15.12.2026; the judge: weak
#include "h401010_calls.h"

namespace game::h401010 {
namespace {
// 401010
void freea(s32 arg1) {
    if (arg1 != 0) {
        s32* p = pointer<s32>(arg1 - 8);
        if (*p == 56797) release(p);
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::freea), "auto_scene", "freea", GAME_CDECL(freea)},
};
const bool installed = install(rows);
}  // namespace
}
