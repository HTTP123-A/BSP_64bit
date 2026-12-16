// xships808cb0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships808cb0e_calls.h"

namespace game::xships808cb0e {
namespace {
// 808CB0
SensorClassTable* SensorClassTable_Construct(SensorClassTable* self) {
    self->nativeVtable00 = kTable_LogicalTextureBase;
    self->field_4 = 1;
    self->nativeVtable00 = kTable_SensorClassTable;
    exe::function_BF7CD1(&self->field_8, 96, 7, kFunction_SensorTableRow_Construct, kFunction_SensorTableRow_Destruct);
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::SensorClassTable_Construct), "auto_ships", "SensorClassTable_Construct", GAME_MEMBER(SensorClassTable_Construct)},
};
const bool installed = install(rows);
}  // namespace
}
