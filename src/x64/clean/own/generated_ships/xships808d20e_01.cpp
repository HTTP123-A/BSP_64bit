// xships808d20e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships808d20e_calls.h"

namespace game::xships808d20e {
namespace {
// 808D20
void SensorClassTable_Destruct(SensorClassTable* self) {
    exe::destroyArray(&self->field_8, 96, 7, kFunction_SensorTableRow_Destruct);
    exe::RefCounted_DestroyBase(self);
}

// 808E40
void SensorClassRegistry_Destruct(SensorClassRegistry* self) {
    auto* p = &self->count;
    exe::TMPL_RefPtrArray_Resize(p, 0);
    exe::free(*p);
    g_F874E4 = 0;
    self->data = kText_A;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::SensorClassTable_Destruct), "auto_ships", "SensorClassTable_Destruct", GAME_MEMBER(SensorClassTable_Destruct)},
    {EXE_ROW(fn::ships::SensorClassRegistry_Destruct), "auto_ships", "SensorClassRegistry_Destruct", GAME_MEMBER(SensorClassRegistry_Destruct)},
};
const bool installed = install(rows);
}  // namespace
}
