// by hand: read line by line against the exe, the judge cannot show it (15.12.2026)
#include "ha4c830_calls.h"

namespace game::ha4c830 {
namespace {
// A4C830
// to polish: 2 places without a name
s32 MovieDecoder_PrepareFrame_VtordispThunk(MovieDecoder* self) {
    return exe::MovieDecoder_PrepareFrame(s32(addressOf(self)) - at<s32>(self, -4));
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::MovieDecoder_PrepareFrame_VtordispThunk), "auto_menu", "MovieDecoder_PrepareFrame_VtordispThunk", GAME_MEMBER(MovieDecoder_PrepareFrame_VtordispThunk)},
};
const bool installed = install(rows);
}  // namespace
}
