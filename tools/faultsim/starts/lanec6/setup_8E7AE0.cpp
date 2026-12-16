#include "setup.h"
// valid destination and source pair<String, PowerupClass> with short or empty String (and occasional self-alias) so 0x41dd40/memcpy run cleanly, with 0x8e79d0 answered (8E7AFE..8E7B44)
SETUP(0x8E7AE0) {
    static const char* names[] = {"speed", "armor", "repair", ""};
    const u32 dst = empty(0x400);
    const u32 src = empty(0x400);
    string(src, names[random(4)]);
    c.ecx = dst;
    arg(1) = random(8) == 0 ? dst : src;
    answer(0x8e79d0, dst + 8);
}
