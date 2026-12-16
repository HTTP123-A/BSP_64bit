#include "setup.h"
// valid 0x2000-byte ShipUnit with non-null hull-shape object at +0x1018 and callees 0x92bd30/0x818970/0x95d400 answered (819883..819898)
SETUP(0x819880) {
    const u32 s = empty(0x2000);
    set(s + 0x1018, empty(0x200));
    c.ecx = s;
    answer(0x92bd30, 0);
    answer(0x818970, 0);
    answer(0x95d400, random(100));
}
