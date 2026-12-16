// xships6f9c20e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships6f9c20e_calls.h"

namespace game::xships6f9c20e {
namespace {
// 6F9C20
ConvexHullArrays* ConvexHullArrays_Construct(ConvexHullArrays* self) {
    self->field_0 = kTable_ConvexHullArrays;
    self->field_10 = 0;
    self->field_14 = 0;
    self->field_18 = 0;
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::BSP_ConvexHullArrays_Construct), "auto_ships", "ConvexHullArrays_Construct", GAME_MEMBER(ConvexHullArrays_Construct)},
};
const bool installed = install(rows);
}  // namespace
}
