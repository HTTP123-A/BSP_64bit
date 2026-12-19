// wrg_bigblock.h (DX11 proposal PROPOSED_wrg_big_from_blocks.md, applied by L 11/12): a solid exact-white block that is big
// (area >= 2% of the frame, or both sides >= 64 px) is a BIG white event, whatever the frame-wide bbox says. Before this, one
// white HUD glyph elsewhere made the frame bbox sparse (fill < 0.8) and a 764x188 panel was logged as SMALL (not in COMP bad):
// game_hrB 11/12 frame 4950, user picture 180_trn_white_during_hrb. Pure function: test\wrg_bigblock_test.cpp.
#pragma once
#include <cstddef>
#include <cstdint>

namespace wrg {
struct Box { uint32_t x0, y0, x1, y1; };   // frame pixels, inclusive
// index of the biggest block that counts as big, -1 if none
inline int BigBlockIndex(const Box* b, size_t n, uint32_t frameW, uint32_t frameH) {
    const double framePx = double(frameW) * double(frameH);
    int best = -1; double bestA = 0;
    for (size_t k = 0; k < n; k++) {
        const double bw = double(b[k].x1 - b[k].x0 + 1), bh = double(b[k].y1 - b[k].y0 + 1), a = bw * bh;
        if ((a >= 0.02 * framePx || (bw >= 64 && bh >= 64)) && a > bestA) { best = int(k); bestA = a; }
    }
    return best;
}
}  // namespace wrg
