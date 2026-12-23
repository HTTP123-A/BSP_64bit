// attack_ctl_level.h - attack_ctl, the bomb choice (docs/proposals/attack_ctl.md "Bomb choice"): which way a squadron bombs, by its plane class.
// Pure logic, no game calls (tools: E:/.../trainrow_1222/check_kate.py compiles it against the exe's 7EE8F0 run in Unicorn).
//
// The exe (7EE8F0 BSP_Unit_AttackCommandApplies, under the order choice 7EEC50: the first of E08F28 level bomb, E08F30 drop kamikaze,
// E08F20 dive bomb, E08F18 torpedo, ... that applies) decides by the kind of the squadron's first plane (+3D0, IsKindOf 10h at 7EE95A /
// 7EE9E2) alone: kind 10h (the planes of Type "LevelBomber", vtable D06638, IsKindOf 7D77F0) may bomb level (E08F28 -> task 9B9030), every
// other plane with bombs dives (E08F20 -> 9C8C70 -> the dive task 9C7710). So a B5N Kate (Type "TorpedoBomber", kind 11h) with bombs got the
// dive task: flight B20.53, Kates assigned the dive, 0 of 9 released. Ours: a class in kLevelClasses (attack_ctl_table.h, from
// tools/attack_ctl/level.tsv) answers E08F28 as a kind-10h plane does (7EE946..7EE9C3) and E08F20 never; every other order and class,
// and attack_ctl=0, the exe's answer (the row beside ours).
#pragma once
#include "attack_ctl_table.h"
#ifndef ATTACK_CTL_TEST_ORDERS                           // check_kate.py's driver gives the exe's names of the orders itself (no game headers there)
#include "own/shared/game.h"
#endif

namespace attack_ctl {
enum : unsigned {
    kOrderLevelBomb = ::game::exe::var::ai::cmdBombDive,  // E08F28, the exe's level-bomb order (exe.tsv's name is swapped; script Order::LevelBomb)
    kOrderDiveBomb = ::game::exe::var::ai::cmdBomb,       // E08F20, the dive-bomb order (script Order::DiveBomb)
    kOrderAttackMove = ::game::exe::var::attackMoveOrder, // 7EE938: the exe answers 1 for it once the common head (target, plane, sides) passes
};
inline constexpr unsigned kKindDropTarget = 28;          // 7EE980 (1Ch): with men aboard a level bomber drops them only on such a target
inline constexpr unsigned kKindNoBombs = 14;             // 7EE9B2 / 7EEA07 (0Eh): neither level nor dive bombs go at such a target

constexpr bool bombsLevel(unsigned cls) {
    for (unsigned c : kLevelClasses)
        if (c == cls) return true;
    return false;
}

// Our answer of 7EE8F0 for `order` of a squadron whose first plane has class `cls`. on = attack_ctl switched on; weapons = the exe's third
// argument (low byte: may it use its weapons, the chooser passes the target's surface test). Env (what the exe asks, the same way):
//   bool beside(unsigned order)  the row beside ours (aiplanner's port of 7EE8F0, else the translation) with the same other arguments
//   bool men(), bombs()          7ED830 / 7ED7E0 of the squadron with the loadout argument (paratroopers / bombs aboard)
//   bool targetIs(unsigned kind) the target's IsKindOf
template <class Env> bool bombChoice(Env& env, bool on, unsigned cls, unsigned order, unsigned weapons) {
    if (!on || !bombsLevel(cls) || (order != kOrderLevelBomb && order != kOrderDiveBomb)) return env.beside(order);
    if (order == kOrderDiveBomb) return false;                        // never the dive task
    if (!env.beside(kOrderAttackMove)) return false;                  // 7EE8F0..7EE943: no target, no plane, a friend
    const bool asked = (weapons & 0xFF) != 0;
    if (env.men()) return asked && env.targetIs(kKindDropTarget);     // 7EE967..7EE993, as for a kind-10h plane
    return asked && env.bombs() && !env.targetIs(kKindNoBombs);       // 7EE996..7EE9C3
}
}  // namespace attack_ctl
