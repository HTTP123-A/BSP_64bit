// xunits42ed80_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xunits42ed80_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xlayout42ed80 {
namespace {
// 7E1E20
PlaneNeighbours* PlaneNeighbours_Construct(PlaneNeighbours* self, s32 arg1) {
    auto* tickSubnode = arg1 == 0 ? nullptr : pointer<TickSubnode>(arg1 + 784);
    self->field_0 = kTable_CommandControllerBase;
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_10 = 0;
    self->field_11 = 1;
    self->field_14 = 0;
    self->field_18 = 2;
    exe::TickSubnode_Reparent(tickSubnode, self);
    self->field_0 = kTable_PlaneNeighbours;
    self->field_20 = 0;
    self->field_24 = 0;
    self->field_28 = 0;
    self->field_2C = 0;
    self->field_30 = 0;
    self->field_34 = 0;
    self->field_38 = 0;
    self->field_1C = kTable_PlaneNeighbours_;
    self->field_40 = 0;
    self->field_44 = 0;
    self->field_48 = 0;
    self->field_4C = 0;
    self->field_50 = 0;
    self->field_54 = 0;
    self->field_58 = 0;
    self->field_3C = kTable_PlaneNeighbours_;
    self->field_60 = 0;
    self->field_64 = 0;
    self->field_68 = 0;
    self->field_6C = 0;
    self->field_70 = 0;
    self->field_74 = 0;
    self->field_78 = 0;
    self->field_5C = kTable_PlaneNeighbours_;
    self->field_88 = 3.0f;
    self->field_8C = 2.0f;
    self->field_90 = 1.0f;
    self->field_94 = 4e+02f;
    self->field_98 = exe::Math_TangentX87Float(s32(floatBits(0.08726647f)));
    self->field_A0 = 0;
    self->field_A4 = 0;
    self->field_A8 = 0;
    self->field_B0 = 0;
    self->field_AC = 1;
    self->field_9C = kTable_MotherShipSite;
    self->field_B8 = 0.0f;
    self->field_BC = 0.0f;
    self->field_C0 = 0.0f;
    self->field_C4 = 0.0f;
    self->field_C8 = 0;
    const float uniformFloatRange = exe::Random_UniformFloatRange(1, 0, self->field_88);
    self->field_7C = uniformFloatRange + self->field_88;
    const float uniformFloatRange2 = exe::Random_UniformFloatRange(1, 0, self->field_8C);
    self->field_84 = uniformFloatRange2 + self->field_8C;
    const float uniformFloatRange3 = exe::Random_UniformFloatRange(1, 0, self->field_90);
    self->field_80 = uniformFloatRange3 + self->field_90;
    return self;
}


x32::Rep rows[] = {
    {EXE_ROW(fn::planes::BSP_PlaneNeighbours_Construct), "lanec_shared_units", "PlaneNeighbours_Construct", GAME_MEMBER(PlaneNeighbours_Construct)},
};
const bool installed = install(rows);
}  // namespace
}
