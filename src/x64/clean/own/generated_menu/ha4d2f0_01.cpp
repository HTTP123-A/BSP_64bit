// by hand: fix_scene, 15.12.2026; the judge: proven
#include "ha4d2f0_calls.h"

namespace game::ha4d2f0 {
namespace {
// A4D2F0
// to polish: 10 places without a name
Object_2* MovieTextureBase_ScalarDelete(MovieTextureBase* self, u32 arg1) {
    auto* object = as<Object_2>(advance(self, -12));
    auto* movieDecoder = as<MovieDecoder>(object->items_C);
    at<s32>(movieDecoder, object->field_0->field_4 + -12) = kTable_MovieTextureBase;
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
    {0xA4D2F0, "auto_menu", "MovieTextureBase_ScalarDelete", GAME_MEMBER(MovieTextureBase_ScalarDelete)},
};
const bool installed = install(rows);
}  // namespace
}
