// by hand: fix_rest, 15.12.2026; the judge: proven
#include "function_94e300_calls.h"

namespace game::shared_function_94e300 {
namespace {
// 94E300
void function_94E300(TOrderedMap_PBDVZString_iostdnet* self, s32 arg1, s32 arg2) {
    struct { TOrderedMapElement_PBDVZString_iostdnet part; u8 rest[8]; } tOrderedMapElement_PBDVZString_iostdnet_{};
    TOrderedMapElement_PBDVZString_iostdnet& tOrderedMapElement_PBDVZString_iostdnet = tOrderedMapElement_PBDVZString_iostdnet_.part;
    exe::function_94DC40(self, exe::function_94CB50(&tOrderedMapElement_PBDVZString_iostdnet, arg1, arg2));
    tOrderedMapElement_PBDVZString_iostdnet.field_0 = game::exe::var::rdata::rdata_D25198;
    exe::function_A53210(&tOrderedMapElement_PBDVZString_iostdnet.field_8);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::mixed::function_94E300), "shared_function_94e300", "function_94E300", GAME_MEMBER(function_94E300)},
};
const bool installed = install(rows);
}  // namespace
}
