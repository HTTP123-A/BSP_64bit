// clean.h - hand-written C++ that replaces one function of game_core (the translated exe).
//   REPLACE(0x00A6A1D0, lua, l_alloc) { ... c.eax = ...; c.esp += 4; }      module "lua"; the body answers like the machine code: result in eax / st0, pops the return address + its arguments
// One address, several owners: REPLACE() bodies first, then the newest row; the first one that is switched on counts.
// Switches, clean/replace.ini:   00A6A1D0=0/1 (one function), then lua=0/1 (module), then all=0/1; 0 = the translation runs
#pragma once
#include "../runtime/guest.h"
#include "win_long.h"
namespace x32 {
struct Rep { u32 va; const char* module; const char* name; Fn fn; Rep* next; Rep(u32 v, const char* m, const char* n, Fn f); };
Rep* rep_list(); bool rep_has(u32 va); bool rep_own(Rep* r);   // rep_own: a REPLACE() body goes before every row of the module tables and hooks
bool rep_on(const char* module, u32 va = 0);      // switch in replace.ini: address, module, all; can be asked at any time
void rep_came_from(u32 va, const char* module);   // the row at va moved from this module of BSP_Source: rep_on falls back to its switch
void replace_install();                            // after load_image; logs what is on and off
#define REPLACE(va, module, name) static void r_##module##_##name(x32::Cpu& c); static x32::Rep q_##module##_##name(va, #module, #name, r_##module##_##name); static const bool o_##module##_##name = x32::rep_own(&q_##module##_##name); static void r_##module##_##name(x32::Cpu& c)
}
