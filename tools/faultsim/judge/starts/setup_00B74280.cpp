#include "setup.h"
// crit5_1219: MeshObject_ScalarDeletingDestructor (00B74280, hot row, 0/2 branches): the destructor releases the references of [this+60] and of the child array this+64 .. this+64+4*[this+7C]
// (B73EC0: Interlocked decrement, a virtual release at 0). The made-up count made the loop run for ever in 999 of 1000 cases ('runs too long at B73EC0').
// Here: 0..6 children (0 or an object with a reference count of 1..3: both the decrement-only and the release call), and delete flag bit 0 set or clear.
namespace ori {
static u32 ref_object() { const u32 o = empty(0x40); set(o, VTAB); set(o + 4, 1u + random(3)); return o; }
}
SETUP(0x00B74280) {
    set(self + 0x60, random(3) ? ref_object() : 0u);
    const u32 n = random(7); set(self + 0x7C, n);
    for (u32 i = 0; i < n; ++i) set(self + 0x64 + 4 * i, random(4) ? ref_object() : 0u);
    // the two vectors the destructor empties: this+B0 {data, count, capacity} of 8 byte elements {?, reference}, this+54 of 4 byte references
    const u32 k8 = random(4), d8 = empty(8 * 4 + 8); for (u32 i = 0; i < k8; ++i) set(d8 + 8 * i + 4, random(3) ? ref_object() : 0u);
    set(self + 0xB0, d8); set(self + 0xB4, k8); set(self + 0xB8, k8 + random(2));
    const u32 k4 = random(4), d4 = empty(4 * 4 + 8); for (u32 i = 0; i < k4; ++i) set(d4 + 4 * i, ref_object());   // B73C10 releases every element without a null test
    set(self + 0x54, d4); set(self + 0x58, k4); set(self + 0x5C, k4 + random(2));
    // the mesh pool (global 108FFF8) that a deleting destructor gives the object back to: pages array at +28, the page of [this+BC] with its free count at +1840
    const u32 pages = empty(16), page = empty(0x1900); set(pages, page); set(0x108FFF8 + 0x28, pages); set(self + 0xBC, 0u); set(0x108FFF8 + 0x34, random(4)); set(page + 0x1840, random(50));
    arg(1) = random(2);
}
