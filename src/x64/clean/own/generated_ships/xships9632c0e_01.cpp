// xships9632c0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships9632c0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xships9632c0e {
namespace {
// 9632C0
void function_9632C0(Object_1* self) {
    auto* shipIdleRecord_4 = self->shipIdleRecord_4.get();
    if (shipIdleRecord_4) {
        auto* shipIdleRecord_8 = self->shipIdleRecord_8.get();
        for (; shipIdleRecord_4 != shipIdleRecord_8; shipIdleRecord_4 += 7) exe::ShipIdleRecord_Destruct(shipIdleRecord_4);
        exe::free(self->shipIdleRecord_4);
    }
    self->shipIdleRecord_4.address = 0;
    self->shipIdleRecord_8.address = 0;
    self->field_C = 0;
}

// 963310
void thunk_STL_inst(Object_3* self) {
    auto* shipIdleRecord_4 = self->shipIdleRecord_4.get();
    if (shipIdleRecord_4) {
        auto* shipIdleRecord_8 = self->shipIdleRecord_8.get();
        for (; shipIdleRecord_4 != shipIdleRecord_8; shipIdleRecord_4 += 7) exe::ShipIdleRecord_Destruct(shipIdleRecord_4);
        exe::free(self->shipIdleRecord_4);
    }
    self->shipIdleRecord_4.address = 0;
    self->shipIdleRecord_8.address = 0;
    self->field_C = 0;
}

// 963320
void function_963320(Object_4* self) {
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
    {EXE_ROW(fn::ships::fn_9632C0), "auto_ships", "function_9632C0", GAME_MEMBER(function_9632C0)},
    {EXE_ROW(fn::ships::thunk_STL_inst), "auto_ships", "thunk_STL_inst", GAME_MEMBER(thunk_STL_inst)},
    {EXE_ROW(fn::ships::fn_963320), "auto_ships", "function_963320", GAME_MEMBER(function_963320)},
};
extern "C" const x32::Fn k3a_009632C0 = GAME_MEMBER(function_9632C0); extern "C" void k3_009632C0(x32::Cpu& c) { k3a_009632C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00963320 = GAME_MEMBER(function_963320); extern "C" void k3_00963320(x32::Cpu& c) { k3a_00963320(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
