// copied by L from MOD\migrate\ai\a4_coord (bit-exact harness there); edit there, not here.
// A4 AI coordinator core (08/12, session L). Written from the exe disassembly; x87 runs at PC24, so each x87 operation is one
// float operation with a single rounding. Branches follow FCOMI/COMISS: jbe/jb are taken on unordered (NaN).
#include "coord_core.h"

void coord_engage(CoordEngageIo* io) {
    io->called = 0; io->result = 0;
    io->mid[0] = io->mid[1] = io->mid[2] = 0.0f; io->flag = 0;
    if (io->side >= 2) return;                           // cmp [5638h],2; jl
    const float r2 = io->tune1F0 * io->tune1F0;          // fmul st0,st0; fstp float
    const float dx = io->lead[0] - io->target[0];
    const float dz = io->lead[2] - io->target[2];
    const float d2 = dz * dz + dx * dx;                  // faddp: dz*dz + dx*dx
    if (r2 > d2) return;                                 // fcompi r2, d2; ja -> false
    const float* p = io->lead;                           // 0xA10C20 again: same lead vector
    const float sx = io->target[0] + p[0], sy = p[1] + io->target[1], sz = p[2] + io->target[2];
    io->mid[0] = sx * 0.5f; io->mid[1] = sy * 0.5f; io->mid[2] = sz * 0.5f;
    io->flag = io->side == 0;
    io->called = 1;
    io->result = !(0.0f >= io->balance);                 // fldz; fcompi 0, balance; jb (0 < bal or NaN) -> true
}

void coord_attack(CoordAttackIo* io) {
    io->choice = 0; io->evalEngage = 0; io->rolled = 0;
    if (!io->hasMembers) return;
    if (io->curKind6 && io->curSameTarget) return;
    io->choice = 2;                                      // MOVETOATTACK unless the engage roll says cautious
    if (io->firstKind6) return;
    io->evalEngage = 1;
    if (!io->engage) return;
    io->rolled = 1;
    if (io->roll > io->threshold) io->choice = 1;        // fld thr; fxch; fcompi roll, thr; jbe -> moveto
}

uint8_t coord_party_gate(uint8_t flag61C, uint32_t mode, uint32_t slot, uint32_t flag1FE4, uint8_t partyFn, uint8_t* calledFn) {
    *calledFn = 0;
    if (flag61C) {
        if (mode > 3) return 1;
        return (slot == 0 || slot == 4) ? 1 : 0;
    }
    if (flag1FE4 == 0) return slot != 0;
    if (slot > 7) return 0;
    *calledFn = 1;
    return partyFn;
}
