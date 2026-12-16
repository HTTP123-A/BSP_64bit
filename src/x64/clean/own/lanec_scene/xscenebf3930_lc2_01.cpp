// xscenebf3930_lc2_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscenebf3930_lc2_calls.h"

namespace game::xscenebf3930_lc2 {
namespace {
// BF3930
void PhysicalStreamPool_DestroySlots(PhysicalStreamPool* self) {
    for (s32 i = 0; i < self->pool0109dc28; ++i) exe::free(self->physical.get()[i]);
    exe::PhysicalStreamPool_ResizeSlots(self, 0);
    exe::free_BF6989(self->physical);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::files::BSP_PhysicalStreamPool_DestroySlots), "lanec_scene", "PhysicalStreamPool_DestroySlots", GAME_MEMBER(PhysicalStreamPool_DestroySlots)},
};
const bool installed = install(rows);
}  // namespace
}
