#pragma once
#include "tmpl_rec_2c_destroy_range_types.h"

namespace game::menu_tmpl_rec_2c_destroy_range {

namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
}
}
