// xships6f9c40e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships6f9c40e_calls.h"

namespace game::xships6f9c40e {
namespace {
// 6F9C40
void ConvexHullArrays_Destruct(ConvexHullArrays* self) {
    const s32 value_10 = self->field_10;
    self->field_0 = kTable_ConvexHullArrays;
    if (value_10 != 0) exe::free(value_10);
    const s32 value_14 = self->field_14;
    if (value_14 != 0) exe::free(value_14);
    const s32 value_18 = self->field_18;
    if (value_18 != 0) exe::free(value_18);
}

// 6F9C80
ConvexHullArrays2* ConvexHullArrays2_Construct(ConvexHullArrays2* self) {
    self->field_0 = kTable_ConvexHullArrays2;
    self->field_14 = 0;
    self->field_18 = 0;
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::BSP_ConvexHullArrays_Destruct), "auto_ships", "ConvexHullArrays_Destruct", GAME_MEMBER(ConvexHullArrays_Destruct)},
    {EXE_ROW(fn::ships::BSP_ConvexHullArrays2_Construct), "auto_ships", "ConvexHullArrays2_Construct", GAME_MEMBER(ConvexHullArrays2_Construct)},
};
const bool installed = install(rows);
}  // namespace
}
