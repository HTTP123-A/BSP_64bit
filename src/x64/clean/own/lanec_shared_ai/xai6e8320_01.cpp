// xai6e8320_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai6e8320_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xlayout6e8320 {
namespace {
// 9D3E40
void BotTaskTorpedo_SetState(BotTaskTorpedo* self, Object_21* object) {
    auto* child_310 = self->field_310.get();
    if (object != child_310) {
        if (child_310) callVirtual(child_310, 2);
        self->field_310.address = addressOf(object);
        callVirtual(object, 1);
    }
}


x32::Rep rows[] = {
    {EXE_ROW(fn::network::BotTaskTorpedo_SetState), "lanec_shared_ai", "BotTaskTorpedo_SetState", GAME_MEMBER(BotTaskTorpedo_SetState)},
};
const bool installed = install(rows);
}  // namespace
}
