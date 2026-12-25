// direct_calls.cpp - our headers call some functions of the game without a look into its table of functions (k3_direct.h). In a test they go out like every other call, so that the case answers them.
#include "own/shared/k3_direct.h"
#define ASKED(VA) extern "C" { void k3_00##VA(x32::Cpu& c) { x32::call(c, 0x##VA); } const x32::Fn k3a_00##VA = k3_00##VA; }
ASKED(BD5680)
ASKED(4B7EF0) ASKED(4C0890)                                               // of screen_base.cpp
