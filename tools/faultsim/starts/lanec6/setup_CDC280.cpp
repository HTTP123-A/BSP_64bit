#include "setup.h"
// a valid tree of 0..3 nodes (in order nodes[0..n-1]; red children under a black root), its head with "is the head" = 1
using namespace ori;
static u32 nodes_[4]; static u32 count_;
static u32 tree(u32 owner, u32 colour = 0x18) {                       // colour: offset of the colour byte, "is the head" behind it
    const u32 head = empty(0x20); setByte(head + colour, 1); setByte(head + colour + 1, 1);
    const u32 n = random(4); count_ = n;
    for (u32 i = 0; i < n; ++i) { nodes_[i] = empty(0x20); set(nodes_[i], head); set(nodes_[i] + 4, head); set(nodes_[i] + 8, head); setByte(nodes_[i] + colour, 0); set(nodes_[i] + 0x0C, 0x100 * (i + 1)); }
    u32 root = head, left = head, right = head;
    if (n == 1) { root = left = right = nodes_[0]; }
    if (n == 2) { root = left = nodes_[0]; right = nodes_[1]; set(root + 8, right); set(right + 4, root); }
    if (n == 3) { root = nodes_[1]; left = nodes_[0]; right = nodes_[2]; set(root, left); set(root + 8, right); set(left + 4, root); set(right + 4, root); }
    if (n) { setByte(root + colour, 1); set(root + 4, head); }
    set(head, left); set(head + 4, root); set(head + 8, right);
    set(owner + 4, head); set(owner + 8, n);
    nodes_[n] = head;                                                       // end()
    return head;
}

SETUP(0xCDC280) { set(0xE19974, random(1000)); tree(0xE19974, 0x18); }
