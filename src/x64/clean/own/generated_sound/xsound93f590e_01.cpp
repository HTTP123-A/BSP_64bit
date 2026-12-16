// xsound93f590e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsound93f590e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xsound93f590e {
namespace {
// 93F590
// to polish: 6 places without a name
void array12_reserve(Object_1* self, s32 arg1) {
    if (arg1 < 1) arg1 = 1;
    if (self->field_8 >= arg1) return;
    auto* new_ = exe::operator_new(arg1 * 12);
    auto* object = new_;
    const s32 value = 0;
    for (s32 i = 0; i < self->field_4; ++i) {
        if (object) {
            auto* child_0 = self->field_0.get();
            auto* object2 = as<Object_4>(advance(child_0, i * 12));
            at<float>(object, i * 12) = at<float>(child_0, i * 12);
            at<float>(object, i * 12 + 4) = object2->field_4;
            at<s32>(object, i * 12 + 8) = object2->field_8;
        }
    }
    exe::free(self->field_0);
    self->field_0.address = addressOf(new_);
    self->field_8 = arg1;
}

// 93F6E0
// to polish: 7 places without a name
void SoundSampleParameters_Reserve(SoundSampleParameters* self, s32 arg1) {
    if (arg1 < 1) arg1 = 1;
    if (self->field_8 >= arg1) return;
    auto* new_ = as<Object_6>(exe::operator_new(arg1 * 16));
    auto* object = new_;
    const s32 value = 0;
    for (s32 i = 0; i < self->field_4; ++i) {
        if (object) {
            auto* child_0 = self->field_0.get();
            auto* object2 = as<Object_7>(advance(child_0, i * 16));
            at<s32>(object, i * 16) = at<s32>(child_0, i * 16);
            at<s32>(object, i * 16 + 4) = object2->field_4;
            at<s32>(object, i * 16 + 8) = object2->field_8;
            at<s32>(object, i * 16 + 12) = object2->field_C;
        }
    }
    exe::free(self->field_0);
    self->field_0.address = addressOf(new_);
    self->field_8 = arg1;
}

// 93F840
void array12_resize(Object_1* self, s32 n) {
    if (n > self->field_8) exe::array12_reserve(self, n);
    const s32 value_4 = self->field_4;
    if (value_4 < n) {
        s32 value = value_4 * 12;
        s32 value2 = n - value_4;
        for (;;) {
            auto* object = as<Object_3>(&self->field_0->items_0[value]);
            if (object) object->field_8 = 0;
            value += 12;
            const s32 value3 = value2 - 1;
            if (value2 == 1) break;
            value2 = value3;
        }
    }
    while (n < self->field_4) --self->field_4;
    self->field_4 = n;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::array12_reserve_0093f590), "auto_sound", "array12_reserve", GAME_MEMBER(array12_reserve)},
    {EXE_ROW(fn::sound::BSP_SoundSampleParameters_Reserve), "auto_sound", "SoundSampleParameters_Reserve", GAME_MEMBER(SoundSampleParameters_Reserve)},
    {EXE_ROW(fn::other::array12_resize_0093f840), "auto_sound", "array12_resize", GAME_MEMBER(array12_resize)},
};
extern "C" const x32::Fn k3a_0093F590 = GAME_MEMBER(array12_reserve); extern "C" void k3_0093F590(x32::Cpu& c) { k3a_0093F590(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0093F6E0 = GAME_MEMBER(SoundSampleParameters_Reserve); extern "C" void k3_0093F6E0(x32::Cpu& c) { k3a_0093F6E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0093F840 = GAME_MEMBER(array12_resize); extern "C" void k3_0093F840(x32::Cpu& c) { k3a_0093F840(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
