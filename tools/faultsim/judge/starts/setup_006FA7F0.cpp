#include "setup.h"
// DIFFS1219: ConvexPayloadArrays_Read (006FA7F0): reads a list of convex faces from a stream. The stream's own functions (+34 whole number, +44 float) tell in their out argument how
// many bytes they took, and BF0280 / BF02C0 subtract that from the node's rest counter (+20). A made-up callee leaves the out argument alone: BF02C0 then subtracts a word of its
// own stack nobody wrote (`sub esp,8` .. `mov ecx,[esp]`), which is not the same on the two sides ('made-up object +20' diff). Here the callees write 4, as the game's do.
SETUP(0x006FA7F0) {
    const u32 node = empty(0x100), stream = empty(0x10), source = object(0x40);
    set(source, VTAB); set(stream, source); set(node + 8, stream); set(node + 0x20, 0x10000u + random(0x10000)); set(self, node);
    fill(slot(0x34), 1, 0, 4u); fill(slot(0x44), 1, 0, 4u);
    answer(slot(0x34), random(6));                                                     // the number of faces, and of the words in each of their three lists
    c.edx = empty(0x10); arg(1) = empty(0x10);
}
