// xweapons700150e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xweapons700150e_calls.h"

namespace game::xweapons700150e {
namespace {
// 700150
s32 DummyTargetBulletClass_ResolveLinkedClass(DummyTargetClass* self, s32 extra) {
    exe::BulletClass_ResolveLinkedClass(self, extra);
    callVirtual(self->field_E0.get(), 4, {0});
    return callVirtual<s32>(self->field_E0.get(), 5);
}

// ---- functions whose arguments come in registers
void enter_700150(Cpu& c) { enterPrivate(c, 0, [&] { return DummyTargetBulletClass_ResolveLinkedClass(incoming<DummyTargetClass*>(c.ecx), incoming<s32>(c.ebx)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::weapons::BSP_DummyTargetBulletClass_ResolveLinkedClass), "auto_weapons", "DummyTargetBulletClass_ResolveLinkedClass", enter_700150},
};
const bool installed = install(rows);
}  // namespace
}
