// xphysicsc35160_lc2_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xphysicsc35160_lc2_calls.h"

namespace game::xphysicsc35160_lc2 {
namespace {
// C35160
void Dyn_LCPSolver2_SizeManifoldRowBlock(Object_1* object) {
    const s32 value = object->field_EA68->field_4 + 3;
    const s32 value2 = (value + s32((value >> 31) & 3) >> 2) * 4;
    const s32 value3 = value2 * 916;
    if (object->field_EA78 < value3) {
        const s32 value_EA74 = object->field_EA74;
        object->field_EA78 = value3;
        if (value_EA74 != 0) exe::free(value_EA74);
        object->field_EA74 = exe::operator_new(value3);
    }
    const s32 value_EA742 = object->field_EA74;
    object->field_EA80 = value_EA742;
    const s32 value4 = value2 * 192;
    const s32 value5 = value_EA742 + value4;
    object->field_EA84 = value5;
    const s32 value6 = value5 + value4;
    object->field_EA9C = value6;
    const s32 value7 = value6 + value4;
    object->field_EAA0 = value7;
    const s32 value8 = value7 + value4;
    object->field_EA8C = value8;
    const s32 value9 = value2 * 16;
    const s32 value10 = value8 + value9;
    object->field_EAA8 = value10;
    const s32 value11 = value10 + value9;
    object->field_EA90 = value11;
    const s32 value12 = value11 + value9;
    object->field_EA94 = value12;
    const s32 value13 = value12 + value9;
    object->field_EAAC = value13;
    const s32 value14 = value13 + value9;
    object->field_EA88 = value14;
    const s32 value15 = value14 + value2 * 4;
    object->field_EAA4 = value15;
    const s32 value16 = value15 + value2 * 4;
    object->field_EA7C = value16;
    const s32 value17 = value16 + value2 * 4;
    object->field_EA98 = value17;
    const s32 value18 = value17 + value2 * 4;
    object->field_EAB0 = value18;
    const s32 value19 = value18 + value2 * 4;
    object->field_EAB4 = value19;
    const s32 value20 = value19 + value9;
    object->field_EAB8 = value20;
    object->field_EABC = value20 + value9;
}

// ---- functions whose arguments come in registers
void enter_C35160(Cpu& c) { enterPrivate(c, 0, [&] { return Dyn_LCPSolver2_SizeManifoldRowBlock(incoming<Object_1*>(c.esi)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::other::Dyn_LCPSolver2_SizeManifoldRowBlock), "lanec_physics", "Dyn_LCPSolver2_SizeManifoldRowBlock", enter_C35160},
};
const bool installed = install(rows);
}  // namespace
}
