#include "setup.h"
// copy ctor of {u32, NativeString}: valid source arg(1) with empty/short/long String or self-alias (5FDD08, 5FDD11, 5FDD2B, 5FDD30, 5FDD40)
SETUP(0x5FDD00) {
    if (random(8) == 0) { arg(1) = self; return; }
    static const char* names[] = {"", "a", "Yamato", "torpedo_launcher_mk2"};
    const u32 src = empty(0x10);
    set(src, random(0x10000));
    string(src + 4, names[random(4)]);
    arg(1) = src;
}
