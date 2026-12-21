// xsound468cd0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsound468cd0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xlayout468cd0 {
namespace {
// 5B7790
s32 VoiceLineQueue_Append(VoiceLineQueue* self, s32 arg1) {
    auto* allocate2 = as<Object_3>(allocate(12u));
    if (!allocate2) {
        allocate2 = nullptr;
    }
    else {
        allocate2->field_0.address = 0;
        allocate2->field_4.address = 0;
        allocate2->field_8 = 0;
    }
    allocate2->field_8 = arg1;
    allocate2->field_0.address = self->field_8.address;
    if (self->count00 == 0) {
        self->field_4.address = addressOf(allocate2);
        self->field_8.address = addressOf(allocate2);
        allocate2->field_4.address = 0;
        ++self->count00;
        return arg1;
    }
    self->field_8->field_4.address = addressOf(allocate2);
    self->field_8.address = addressOf(allocate2);
    allocate2->field_4.address = 0;
    ++self->count00;
    return arg1;
}


x32::Rep rows[] = {
    {EXE_ROW(fn::network::VoiceLineQueue_Append), "lanec_shared_sound", "VoiceLineQueue_Append", GAME_MEMBER(VoiceLineQueue_Append)},
};
const bool installed = install(rows);
}  // namespace
}
