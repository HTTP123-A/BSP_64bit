#include "setup.h"
// MultiMenu_LeaveToMainInterface (00688C70): the screen on top (+20) and the screens below it (+5C first, +60 last, +64 room). With screen 20 on top, none of 15 .. 18 and 25 below it and no pause the
// game opens screen 15, the online main page. It went with the network code (98e286f93, MOD_CHANGES 00688C70), there ours opens 16. That one way is left out (there the game is paused), all others stay.
SETUP(0x00688C70) {
    static const u32 kScreens[] = {15, 16, 17, 18, 20, 25, 3};
    const u32 below = random(5), list = empty(4 * 16); for (u32 i = 0; i < below; ++i) set(list + 4 * i, kScreens[random(7)]);
    set(self + 0x20, kScreens[random(7)]); set(self + 0x5C, list); set(self + 0x60, list + 4 * below); set(self + 0x64, list + 4 * 16); setByte(self + 0x2C, 0);
    const u32 game = object(0x2400); setByte(game + 0x218C, 1); set(0xE188A8, game); setByte(0xE19894, 0);
}
