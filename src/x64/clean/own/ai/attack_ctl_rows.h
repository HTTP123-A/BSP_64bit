// attack_ctl_rows.h - attack_ctl (docs/proposals/attack_ctl.md): our rows that stand round a function of the game whose own row (a port of
// another module, or the translation) keeps running for everything that is not ours. The row of ours is taken first (install(); the
// dispatcher runs it); the one it stands round is the newest other row at that address that replace.ini switches on, else the translation.
#pragma once
#include <cstring>
#include <initializer_list>
#include "own/shared/game.h"

namespace attack_ctl {
// the row that runs at va when ours (the rows of module ours) stands aside
inline x32::Fn rowBeside(x32::u32 va, const char* ours) {
    for (x32::Rep* r = x32::rep_list(); r; r = r->next)
        if (r->va == va && std::strcmp(r->module, ours) != 0 && x32::rep_on(r->module, va)) return r->fn;
    return x32::core_fn(va);
}
// a thiscall of that row: self in ecx, the words on the stack below a return address, as game::call does, without the dispatcher
inline void callRow(x32::Fn row, game::Word self, std::initializer_list<game::Word> words) {
    constexpr x32::u32 kReturnMark = 49374;                  // what game::call writes as the return address
    game::Cpu& c = game::cpu();
    const x32::u32 stack = c.esp;
    c.esp -= 4 + 4 * static_cast<x32::u32>(words.size());
    x32::m32(c.esp) = kReturnMark;
    x32::u32 at = c.esp;
    for (const game::Word& w : words) x32::m32(at += 4) = w.value;
    c.ecx = self;
    row(c);
    c.esp = stack;
}
}  // namespace attack_ctl
