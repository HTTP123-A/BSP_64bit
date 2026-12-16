#include "setup.h"
// full 0x765000-byte NetworkPacketStatistics with valid timer global 0x1090AB0, non-zero window/divisor at +0x762958..+0x762968, and bounded bitstream reads/messages (78786D..787A7E)
SETUP(0x787850) {
    const u32 s = empty(0x765000);
    c.ecx = s;
    set(0x1090AB0, object(0x40));
    const u32 k = random(10);
    const u32 delta = k == 0 ? random(10) : k < 8 ? 10 + random(1000) : 1010 + random(50);
    const u32 t = empty(16);
    set(t, (100u + delta) * 1000u);
    set(t + 8, 1000u);
    answer(slot(0x20), t);
    set(s + 0x762958, 10u);
    set(s + 0x76295C, 1010u);
    set(s + 0x762964, 1.0f);
    set(s + 0x762968, 100u);
    set(s + 0x764998, 500u);
    const u32 dir = random(2);
    const u32 bucketOff = ((dir == 0 ? 1u : 0u) + (delta % 1000u) * 2u) * 0xEF4u;
    set(s + bucketOff + 0xEF4u, 0x0000FFFFu);
    const u32 pkt = empty(64);
    const u32 hdr = 10u + random(500);
    set(pkt, hdr);
    arg(1) = pkt;
    arg(2) = random(5) ? 8u : 3u;
    arg(3) = 0u;
    arg(4) = dir;
    fill(0x428cb0, 1, 0, hdr, 0);
    fill(0x428cb0, 0, 8, pkt + 2u, 0);
    answer(0x428cb0, 1u, 0);
    fill(0x428cb0, 1, 0, random(8), 1);
    fill(0x428cb0, 0, 0xC, 3u, 1);
    answer(0x428cb0, 1u, 1);
    const u32 m0 = random(4) ? empty(0x20) : 0u;
    if (m0) { const u32 ty = random(16); setByte(m0 + 0x10, ty); set(s + bucketOff + 4 + ty * 16 + 0xC, 0x00007FFFu); }
    const u32 m1 = random(4) ? empty(0x20) : 0u;
    if (m1) setByte(m1 + 0x10, random(16));
    fill(0x768530, 0, 0xC, pkt + 5u, 0);
    answer(0x768530, m0, 0);
    fill(0x768530, 0, 0xC, pkt + 8u, 1);
    answer(0x768530, m1, 1);
}
