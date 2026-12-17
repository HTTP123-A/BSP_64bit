// by hand: fix_menu, 15.12.2026; the judge: proven
#include "movie_file_base_scalar_delete_vtordisp_thunk_calls.h"

namespace game::menu_movie_file_base_scalar_delete_vtordisp_thunk {
namespace {
// A4C940
// to polish: 2 places without a name
s32 MovieFileBase_ScalarDelete_VtordispThunk(MovieFileBase* self, s32 arg1) {
    return exe::MovieFileBase_ScalarDelete(s32(addressOf(self)) - at<s32>(self, -4), arg1);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::MovieFileBase_ScalarDelete_VtordispThunk), "menu_movie_file_base_scalar_delete_vtordisp_thunk", "MovieFileBase_ScalarDelete_VtordispThunk", GAME_MEMBER(MovieFileBase_ScalarDelete_VtordispThunk)},
};
const bool installed = install(rows);
}  // namespace
}
