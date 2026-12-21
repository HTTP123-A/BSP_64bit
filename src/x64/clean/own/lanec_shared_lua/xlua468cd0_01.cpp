// xlua468cd0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xlua468cd0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xlayout468cd0 {
namespace {
// A6CF60
void luaC_fullgc(Object_34* self, s32 extra) {
    auto* child_10 = self->field_10.get();
    if (child_10->field_15 <= 1) {
        child_10->field_18 = 0;
        child_10->field_20.address = addressOf(&child_10->field_1C);
        child_10->field_24 = 0;
        child_10->field_28 = 0;
        child_10->field_2C = 0;
        child_10->field_15 = 2;
    }
    while (child_10->field_15 != 4) exe::singlestep(self);
    exe::markroot(extra, self);
    while (child_10->field_15 != 0) exe::singlestep(self);
    const s32 value = s32(highProductUnsigned(0x51EB851Fu, u32(child_10->field_48)) >> 5) * child_10->field_50;
    child_10->field_40 = value;
}

void enter_A6CF60(Cpu& c) { enterPrivate(c, 0, [&] { return luaC_fullgc(incoming<Object_34*>(c.ecx), incoming<s32>(c.ebx)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::script::luaC_fullgc), "lanec_shared_lua", "luaC_fullgc", enter_A6CF60},
};
const bool installed = install(rows);
}  // namespace
}
