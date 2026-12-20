#include "setup.h"
// crit5_1219: NativeParticleEmission_InitializeState (00B0CA40, hot row, 1/12 branches): the made-up callee behind [owner + 18] (the owner's virtual 'make the state object') writes
// nothing, so [this + 60] stays 0 and the function ends at B0CAE6 in every case. Here that callee gives [this + 60] a state object (fill) in 4 of 5 cases; the emitter (arg 3) has a
// node (+8) with a fresh world matrix, a flag byte at +1B0 and a size float at +8C of the owner.
// Stack: arg1 owner, arg3 emitter, arg4 / arg5 vec3, arg6 struct with three floats at +24.
SETUP(0x00B0CA40) {
    const u32 owner = object(0x100), emitter = empty(0x100), node = empty(0x300), v1 = empty(12), v2 = empty(12), s6 = empty(0x40);
    set(node + 0x5C, 2u); setByte(node + 0x1B0, random(2)); set(node + 0xA4, empty(0x40)); for (u32 i = 0; i < 3; ++i) { set(node + 0x120 + 4 * i, 0.5f * random(100)); set(v1 + 4 * i, 0.5f * random(100)); set(v2 + 4 * i, 0.5f * random(100)); set(s6 + 0x24 + 4 * i, 0.5f * random(100)); }
    set(owner, VTAB); set(node + 0x30, 0u); set(emitter + 8, node); set(owner + 0x8C, random(2) ? 0.0f : 0.1f * random(100));
    fill(slot(0x18), 1, 0x60, random(5) ? empty(0x400) : 0u);
    arg(1) = owner; arg(3) = emitter; arg(4) = v1; arg(5) = v2; arg(6) = s6;
}
