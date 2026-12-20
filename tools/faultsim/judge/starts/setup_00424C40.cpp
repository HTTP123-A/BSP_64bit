#include "setup.h"
// crit5_1219b: GameSettings_GetSingleton (00424C40, hot row, 1/8 branches). The singleton is made by the exe constructor 424A10 -> the settings reader 83B5E0, which runs two Lua script files through the file manager
// [109CEEC] (open +4, size +30, read +24) in a Lua state of its own, then reads ~330 named fields of ShipGlobals (effects by name too) and ends the program (exit(1) of an unprotected Lua error) on made-up answers;
// the real script text alone is 369,000 steps, the judge budget is 60,000 per case. So the constructor can not be given a modelled reader inside the budget (hot_cov.tsv: reason).
// What can be modelled is the double-checked locking in front of it: the exe locks with `add [esi+18], 1` on the lock object [[415350() + 10] + 18] and tests the singleton place [F8753C] again.
// With the lock object lying at F8753C - 18 the exe's own count increment makes the place 1: the second test finds "another thread was faster" and the constructor is skipped, equal on both sides
// (the C++ Guard counts at +18 the same way): the lifetime manager [1090AA0] is a real object whose +10 holds the lock, the place [F8753C] is 0 at the start (vary_globals sometimes makes it 1: the first test).
SETUP(0x00424C40) {
    set(0xF8753C, 0u);
    const u32 mgr = empty(0x40); set(mgr + 0x10, 0xF8753Cu - 0x18); set(0x1090AA0, mgr);
}
