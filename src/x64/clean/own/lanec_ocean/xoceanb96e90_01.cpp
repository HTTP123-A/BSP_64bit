// xoceanb96e90_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xoceanb96e90_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xoceanb96e90 {
namespace {
// B96E90
void ocean_default_slot7() {

}

// B974B0
// to polish: 8 places without a name
void Vector14_Reserve(Vector14* self, s32 n) {
    if (n < 1) n = 1;
    if (self->field_8 >= n) return;
    auto* new_ = exe::operator_new(n * 20);
    auto* object = new_;
    const s32 value = 0;
    for (s32 i = 0; i < self->field_4; ++i) {
        if (object) {
            auto* child_0 = self->field_0.get();
            auto* object2 = as<Object_3>(advance(child_0, i * 20));
            at<s32>(object, i * 20) = at<s32>(child_0, i * 20);
            at<s32>(object, i * 20 + 4) = object2->field_4;
            at<s32>(object, i * 20 + 8) = object2->field_8;
            at<s32>(object, i * 20 + 12) = object2->field_C;
            at<s32>(object, i * 20 + 16) = object2->field_10;
        }
    }
    exe::free(self->field_0);
    self->field_0.address = addressOf(new_);
    self->field_8 = n;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ocean::ocean_default_slot7), "lanec_ocean", "ocean_default_slot7", GAME_STDCALL(ocean_default_slot7)},
    {EXE_ROW(fn::other::BSP_Vector14_Reserve), "lanec_ocean", "Vector14_Reserve", GAME_MEMBER(Vector14_Reserve)},
};
extern "C" const x32::Fn k3a_00B974B0 = GAME_MEMBER(Vector14_Reserve); extern "C" void k3_00B974B0(x32::Cpu& c) { k3a_00B974B0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
