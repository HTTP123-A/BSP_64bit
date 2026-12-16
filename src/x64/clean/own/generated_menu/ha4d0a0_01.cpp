// by hand: read line by line against the exe, the judge cannot show it (15.12.2026)
#include "ha4d0a0_calls.h"

namespace game::ha4d0a0 {
namespace {
// A4D0A0
// to polish: 2 places without a name
s32 MovieTextureBase_ScalarDelete_VtordispThunk(MovieTextureBase* self, s32 arg1) {
    return exe::MovieTextureBase_ScalarDelete(s32(addressOf(self)) - at<s32>(self, -4), arg1);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::MovieTextureBase_ScalarDelete_VtordispThunk), "auto_menu", "MovieTextureBase_ScalarDelete_VtordispThunk", GAME_MEMBER(MovieTextureBase_ScalarDelete_VtordispThunk)},
};
const bool installed = install(rows);
}  // namespace
}
