// xeffectsc95fd3_lc2_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xeffectsc95fd3_lc2_calls.h"

namespace game::xeffectsc95fd3_lc2 {
namespace {
// C95FD3
// to polish: 3 places without a name
void GameplayEffectDefinition_UnwindName(Object_1* object) {
    exe::NativeString_DestroyStorage(at<s32>(object, -24) + 28);
}

// ---- functions whose arguments come in registers
void enter_C95FD3(Cpu& c) { enterPrivate(c, 0, [&] { return GameplayEffectDefinition_UnwindName(incoming<Object_1*>(c.ebp)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::app::BSP_GameplayEffectDefinition_UnwindName), "lanec_effects", "GameplayEffectDefinition_UnwindName", enter_C95FD3},
};
const bool installed = install(rows);
}  // namespace
}
