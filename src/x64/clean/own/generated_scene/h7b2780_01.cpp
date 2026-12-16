// by hand: fix_scene, 15.12.2026; the judge: proven
#include "h7b2780_calls.h"

namespace game::h7b2780 {
namespace {
// 7B2780
void point3_vector_load_from_archive(Point3Vector* self, Object_2* archive) {
    for (s32 i = 0; callVirtual<bool>(archive, 5 /* has entry i */, {1, i}); ++i) {
        exe::STL_CheckedVector12_Resize(self, i + 1, 0, 0, 0);            // the exe hands over a point that nobody has set
        callVirtual(archive, 4 /* read */, {1, i, 5, self->points.get() + i});
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::point3_vector_load_from_archive), "auto_scene", "point3_vector_load_from_archive", GAME_MEMBER(point3_vector_load_from_archive)},
};
const bool installed = install(rows);
}  // namespace
}
