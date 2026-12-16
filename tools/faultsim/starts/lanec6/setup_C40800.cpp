#include "setup.h"
// valid DynSap in ecx, axis 0..2 in edx, and box in eax with consistent shuffled endpoint array (minIdx < maxIdx < count) and tagged box pointers (C40804..C408F5)
SETUP(0xC40800) {
    const u32 sap = empty(0x40), axis = random(3), nBoxes = 1u + random(5), count = nBoxes * 2u;
    const u32 ep = empty(count * 8 + 8);
    u32 boxes[5], slots[10];
    for (u32 i = 0; i < nBoxes; ++i) boxes[i] = empty(0x40);
    for (u32 i = 0; i < count; ++i) slots[i] = i;
    for (u32 i = count; i > 1; --i) { const u32 j = random(i), t = slots[i - 1]; slots[i - 1] = slots[j]; slots[j] = t; }
    for (u32 k = 0; k < nBoxes; ++k) {
        u32 p = slots[2 * k], q = slots[2 * k + 1];
        if (p > q) { const u32 t = p; p = q; q = t; }
        set(ep + p * 8, random(1000)); set(ep + p * 8 + 4, boxes[k] | 1u);
        set(ep + q * 8, random(1000)); set(ep + q * 8 + 4, boxes[k]);
        setByte(boxes[k] + 0x20 + axis * 2, p);
        setByte(boxes[k] + 0x26 + axis * 2, q);
    }
    set(sap + axis * 12 + 4, ep); set(sap + axis * 12 + 8, count);
    c.ecx = sap; c.edx = axis; c.eax = boxes[0];
}
