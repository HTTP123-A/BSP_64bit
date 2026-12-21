// xmath412010e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmath412010e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xlayout412010e {
namespace {
// 412010
void Grid_StepDirection8(Grid* self, s32* y, s32 direction) {
    switch (direction) {
    case 0: {
        --*y;
        return;
    }
    case 1: {
        ++self->field_0;
        --*y;
        return;
    }
    case 2: {
        ++self->field_0;
        return;
    }
    case 3: {
        ++self->field_0;
        break;
    }
    case 4:
        break;
    case 5: {
        --self->field_0;
        ++*y;
        return;
    }
    case 6: {
        --self->field_0;
        return;
    }
    case 7: {
        --self->field_0;
        --*y;
        return;
    }
    default: {
        return;
    }
    }
    ++*y;
}


x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_Grid_StepDirection8), "auto_shared_math", "Grid_StepDirection8", GAME_REGISTERS(Grid_StepDirection8)},
};
extern "C" const x32::Fn k3a_00412010 = GAME_REGISTERS(Grid_StepDirection8); extern "C" void k3_00412010(x32::Cpu& c) { k3a_00412010(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
