#include "setup.h"
// crit5_1219: GuiIcon_Update (00AB1150, hot row, 0/6 branches): its base update AA87B0 walks the child list {head [this+68], count [this+6C]} with the checked iterator
// (a made-up count walks made-up nodes: 25 of 26 cases 'runs too long at AA87D5', the rest end in BF6713) and the child vector this+88 {data, count, capacity}.
// Here: a real ring of 0..2 children (node {next, prev, child}, child = made-up object whose +88/+8C array is empty), an empty vector, normal timer floats, and a normal dt.
SETUP(0x00AB1150) {
    const u32 n = random(3), head = empty(16); set(self + 0x68, head); set(self + 0x6C, n);
    u32 prev = head;
    for (u32 i = 0; i < n; ++i) { const u32 node = empty(16), child = object(0x100); set(child + 0x8C, 0u); set(child + 0x88, 0u); set(node + 8, child); set(node + 4, prev); set(prev, node); prev = node; }
    set(prev, head); set(head + 4, prev);
    set(self + 0x88, 0u); set(self + 0x8C, 0u); set(self + 0x90, 0u);
    set(self + 0x80, 0.5f * random(8)); set(self + 0x128, random(3) ? 0.01f * random(300) : 0.0f); set(self + 0x130, random(2) ? 0.0f : 0.01f * random(300));
    arg(1) = fb(0.001f * (1 + random(60)));
}
