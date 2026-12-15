// imp_live.cpp without a device: made-up Raw Input records in, DirectInput state out. No window, no listener. Prints only deviations.
#include "t.h"
#if defined(_WIN64)
#include "../../imports/live.h"
#define CK(c) do { if (!(c)) OUT("line %d: %s", __LINE__, #c); } while (0)
using namespace x32::input;
static unsigned char K[256]; struct Ms { int x, y, z; unsigned char b[8]; } M;
static void key(int make, int flags, int vk = 0x41, bool front = true) { RAWINPUT r{}; r.header.dwType = RIM_TYPEKEYBOARD; r.data.keyboard.MakeCode = (USHORT)make; r.data.keyboard.Flags = (USHORT)flags; r.data.keyboard.VKey = (USHORT)vk; feed(&r, front); }
static void mouse(int x, int y, int buttons = 0, int wheel = 0) { RAWINPUT r{}; r.header.dwType = RIM_TYPEMOUSE; r.data.mouse.lLastX = x; r.data.mouse.lLastY = y; r.data.mouse.usButtonFlags = (USHORT)buttons; r.data.mouse.usButtonData = (USHORT)wheel; feed(&r, true); }
static int down() { take(0, K, 256, true); int n = 0; for (unsigned char k : K) n += k != 0; return n; }
static void ms(bool f = true) { take(1, &M, 20, f); }
#endif
void cases() {
#if defined(_WIN64)
    key(0x11, 0); CK(down() == 1 && K[0x11] == 0x80); CK(down() == 1); key(0x11, 1); CK(down() == 0);                       // W
    key(0x1E, 0); key(0x1E, 1); CK(down() == 1 && K[0x1E]); CK(down() == 0);                                                 // a tap between two polls: once down
    key(0x48, 2, VK_UP); CK(down() == 1 && K[0xC8]); key(0x48, 3, VK_UP); CK(down() == 0); key(0x1D, 2, VK_RCONTROL); CK(down() == 1 && K[0x9D]); key(0x1D, 3, VK_RCONTROL); down();
    key(0x2A, 2, 0xFF); CK(down() == 0); key(0x1D, 4, VK_PAUSE); key(0x45, 0, 0xFF); CK(down() == 1 && K[0xC5]); key(0x1D, 5, VK_PAUSE); key(0x45, 1, 0xFF); CK(down() == 0); key(0x45, 0, VK_NUMLOCK); CK(down() == 1 && K[0x45]); key(0x45, 1, VK_NUMLOCK); CK(down() == 0);
    mouse(5, -3); mouse(2, 1); mouse(0, 0, RI_MOUSE_LEFT_BUTTON_DOWN); mouse(0, 0, RI_MOUSE_WHEEL, -120); ms(); CK(M.x == 7 && M.y == -2 && M.z == -120 && M.b[0] == 0x80 && !M.b[1]); ms(); CK(!M.x && !M.y && !M.z && M.b[0] == 0x80);
    mouse(0, 0, RI_MOUSE_LEFT_BUTTON_UP); mouse(0, 0, RI_MOUSE_BUTTON_5_DOWN); ms(); CK(!M.b[0] && M.b[4] == 0x80); mouse(0, 0, RI_MOUSE_BUTTON_5_UP); ms(); CK(!M.b[4]);
    key(0x11, 0); CK(down() == 1); take(0, K, 256, false); CK(!K[0x11]); CK(down() == 0); mouse(9, 9); ms(false); CK(!M.x); ms(); CK(!M.x); key(0x11, 0, 0x57, false); CK(down() == 0);   // window away: all up, nothing heard
    CK(call("xinput1_3.dll", "#2", {0, mem(16)}) == 1167); CK(call("xinput1_3.dll", "#3", {0, mem(16)}) == 1167); call("xinput1_3.dll", "#5", {1}); CK(g_pop == 1);                         // pad=0
#endif
}
