// xscenecc2ef8_lc2_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscenecc2ef8_lc2_calls.h"

namespace game::xscenecc2ef8_lc2 {
namespace {
// CC2EF8
void MeshResource_Support(Object_1* object) {
    exe::free(object->field_4);
}

// ---- functions whose arguments come in registers
void enter_CC2EF8(Cpu& c) { enterPrivate(c, 0, [&] { return MeshResource_Support(incoming<Object_1*>(c.ebp)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::models::BSP_MeshResource_Support_00cc2ef8), "lanec_scene", "MeshResource_Support", enter_CC2EF8},
};
const bool installed = install(rows);
}  // namespace
}
