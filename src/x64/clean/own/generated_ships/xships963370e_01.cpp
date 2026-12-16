// xships963370e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships963370e_calls.h"

namespace game::xships963370e {
namespace {
// 963370
void thunk_STL_inst(Object_1* self) {
    auto* trafficRecord_4 = self->trafficRecord_4.get();
    if (trafficRecord_4) {
        auto* trafficRecord_8 = self->trafficRecord_8.get();
        for (; trafficRecord_4 != trafficRecord_8; trafficRecord_4 += 20) exe::TrafficRecord_Destruct(trafficRecord_4);
        exe::free(self->trafficRecord_4);
    }
    self->trafficRecord_4.address = 0;
    self->trafficRecord_8.address = 0;
    self->field_C = 0;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::thunk_STL_inst_963370), "auto_ships", "thunk_STL_inst", GAME_MEMBER(thunk_STL_inst)},
};
const bool installed = install(rows);
}  // namespace
}
