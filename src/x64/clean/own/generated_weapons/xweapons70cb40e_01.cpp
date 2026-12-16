// xweapons70cb40e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xweapons70cb40e_calls.h"

namespace game::xweapons70cb40e {
namespace {
// 70CB40
Bullet* function_70CB40(FlakProjectile* self, s32 extra, u32 arg1) {
    auto* bullet = as<Bullet>(advance(self, -368));
    bullet->field_0 = kTable_FlakProjectile;
    bullet->field_10 = kTable_FlakProjectile_;
    bullet->field_24 = kTable_FlakProjectile__;
    bullet->field_170 = kTable_FlakProjectile___;
    bullet->field_244 = kTable_FlakProjectile____;
    exe::Bullet_Destruct(bullet, extra);
    if (arg1 & 1) exe::free(bullet);
    return bullet;
}

// 70CB50
Bullet* function_70CB50(FlakProjectile* self, s32 extra, u32 arg1) {
    auto* bullet = as<Bullet>(advance(self, -36));
    bullet->field_0 = kTable_FlakProjectile;
    bullet->field_10 = kTable_FlakProjectile_;
    bullet->field_24 = kTable_FlakProjectile__;
    bullet->field_170 = kTable_FlakProjectile___;
    bullet->field_244 = kTable_FlakProjectile____;
    exe::Bullet_Destruct(bullet, extra);
    if (arg1 & 1) exe::free(bullet);
    return bullet;
}

// ---- functions whose arguments come in registers
void enter_70CB40(Cpu& c) { enterPrivate(c, 1, [&] { return function_70CB40(incoming<FlakProjectile*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<u32>(c, 0)); }); }
void enter_70CB50(Cpu& c) { enterPrivate(c, 1, [&] { return function_70CB50(incoming<FlakProjectile*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<u32>(c, 0)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::weapons::fn_70CB40), "auto_weapons", "function_70CB40", enter_70CB40},
    {s32(game::exe::fn::weapons::fn_70CB50), "auto_weapons", "function_70CB50", enter_70CB50},
};
const bool installed = install(rows);
}  // namespace
}
