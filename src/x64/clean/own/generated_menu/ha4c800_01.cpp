// by hand: fix_menu, 15.12.2026; the judge: proven
#include "ha4c800_calls.h"

namespace game::ha4c800 {
namespace {
// A4C800
// to polish: 6 places without a name
bool MovieDecoder_Open_VtordispThunk(MovieDecoder* self, s32 arg1, s32 arg2, s32 arg3) {
    return exe::MovieDecoder_Open(s32(addressOf(self)) - at<s32>(self, -4) - 8, arg1, arg2, arg3);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::MovieDecoder_Open_VtordispThunk), "auto_menu", "MovieDecoder_Open_VtordispThunk", GAME_MEMBER(MovieDecoder_Open_VtordispThunk)},
};
const bool installed = install(rows);
}  // namespace
}
