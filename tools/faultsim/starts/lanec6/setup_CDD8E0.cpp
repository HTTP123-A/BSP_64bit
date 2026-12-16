#include "setup.h"
// the global list F87194 {allocator, head, count}: 0..3 nodes in a ring {next, previous, value}
SETUP(0xCDD8E0) {
    const u32 list = 0xF87194, head = empty(0x10), n = random(4); u32 last = head;
    for (u32 i = 0; i < n; ++i) { const u32 node = empty(0x10); set(last, node); set(node + 4, last); set(node + 8, 0x10 * (i + 1)); last = node; }
    set(last, head); set(head + 4, last);
    set(list, 0u); set(list + 4, head); set(list + 8, n);
}
