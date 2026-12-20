// xweapons70cb60e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xweapons70cb60e_calls.h"
#include "../auto/plain_support.h"

namespace game::xweapons70cb60e {
namespace {
// 70CB60
Bullet* function_70CB60(FlakProjectile* self, s32 extra, u32 arg1) {
    auto* bullet = as<Bullet>(advance(self, -16));
    bullet->field_0 = kTable_FlakProjectile;
    bullet->field_10 = kTable_FlakProjectile_;
    bullet->field_24 = kTable_FlakProjectile__;
    bullet->field_170 = kTable_FlakProjectile___;
    bullet->field_244 = kTable_FlakProjectile____;
    exe::Bullet_Destruct(bullet, extra);
    if (arg1 & 1) exe::free(bullet);
    return bullet;
}

// 70CB70
Bullet* function_70CB70(FlakProjectile* self, s32 extra, u32 arg1) {
    auto* bullet = as<Bullet>(advance(self, -580));
    bullet->field_0 = kTable_FlakProjectile;
    bullet->field_10 = kTable_FlakProjectile_;
    bullet->field_24 = kTable_FlakProjectile__;
    bullet->field_170 = kTable_FlakProjectile___;
    bullet->field_244 = kTable_FlakProjectile____;
    exe::Bullet_Destruct(bullet, extra);
    if (arg1 & 1) exe::free(bullet);
    return bullet;
}

// 71C1A0
// to be polished: plain form, because: jump at the end, arguments unknown
void enter_71C1A0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax + 8);
    { leaveTo(c, entry, eax); return; }
}

// 71C470
void Director_AttachTickSubnode(LuaTrigger* self, TickSubnode* tickSubnode) {
    exe::TickSubnode_Reparent(tickSubnode, self);
}

// 71D5F0
CommandControllerBase* function_71D5F0(CommandControllerBase* self, u32 arg1) {
    auto* commandControllerBase = advance(self, -28);
    exe::CommandControllerBase_Destruct(commandControllerBase);
    if (arg1 & 1) exe::free_BF65AC(commandControllerBase);
    return commandControllerBase;
}

// 728180
s32 function_728180(Object_6* self, s32 arg1) {
    checked::checkIndex<20>(self, arg1);
    return self->field_4 + arg1 * 20;
}

// ---- functions whose arguments come in registers
void enter_70CB60(Cpu& c) { enterPrivate(c, 1, [&] { return function_70CB60(incoming<FlakProjectile*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<u32>(c, 0)); }); }
void enter_70CB70(Cpu& c) { enterPrivate(c, 1, [&] { return function_70CB70(incoming<FlakProjectile*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<u32>(c, 0)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::weapons::fn_70CB60), "auto_weapons", "function_70CB60", enter_70CB60},
    {s32(game::exe::fn::weapons::fn_70CB70), "auto_weapons", "function_70CB70", enter_70CB70},
    {s32(game::exe::fn::weapons::BSP_WeaponDirectorObserver_ForwardSlot8), "auto_weapons", "WeaponDirectorObserver_ForwardSlot8", enter_71C1A0},
    {EXE_ROW(fn::weapons::Director_AttachTickSubnode), "auto_weapons", "Director_AttachTickSubnode", GAME_MEMBER(Director_AttachTickSubnode)},
    {EXE_ROW(fn::weapons::function_71D5F0), "auto_weapons", "function_71D5F0", GAME_MEMBER(function_71D5F0)},
    {EXE_ROW(fn::weapons::function_728180), "auto_weapons", "function_728180", GAME_MEMBER(function_728180)},
};
const bool installed = install(rows);
}  // namespace
}
