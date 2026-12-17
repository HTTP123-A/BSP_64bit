// by hand: fix_scene, 15.12.2026; the judge: proven
#include "movie_texture_base_scalar_delete_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::menu_movie_texture_base_scalar_delete {
namespace {
// A4D2F0
// to polish: 10 places without a name
Object_2* MovieTextureBase_ScalarDelete(MovieTextureBase* self, u32 arg1) {
    auto* object = as<Object_2>(advance(self, -12));
    auto* movieDecoder = as<MovieDecoder>(object->items_C);
    at<s32>(movieDecoder, object->field_0->field_4 + -12) = game::exe::var::rdata::rdata_D24ED8;
    const s32 value = at<s32>(pointer<u8>(at<s32>(movieDecoder, -12)), 4);
    at<s32>(movieDecoder, value + -16) = value - 12;
    Object_5* object2 = pointer<Object_5>(at<s32>(movieDecoder, -8));
    if (object2) {
        letGo(object2);
        at<s32>(movieDecoder, -8) = 0;
    }
    exe::MovieDecoder_DestructState(movieDecoder);
    if (arg1 & 1) exe::free(object);
    return object;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::BSP_MovieTextureBase_ScalarDelete), "menu_movie_texture_base_scalar_delete", "MovieTextureBase_ScalarDelete", GAME_MEMBER(MovieTextureBase_ScalarDelete)},
};
extern "C" const x32::Fn k3a_00A4D2F0 = GAME_MEMBER(MovieTextureBase_ScalarDelete); extern "C" void k3_00A4D2F0(x32::Cpu& c) { k3a_00A4D2F0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
