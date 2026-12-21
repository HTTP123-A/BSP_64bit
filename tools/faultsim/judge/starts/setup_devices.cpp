#include "ship_parts.h"
// 21/12, B10.105b: the buttons of the menus did not react. The widgets read what the mouse has down (+C) and had down one tick before (+10C) from the old bytes of the mouse, while its 64-bit owner has them.
// Nobody saw it here: the made-up list of devices was empty, or its mouse ended after a few words. Here the manager has a whole keyboard and a whole mouse, with keys that have just changed.
namespace ori {
namespace devices {
struct Many { Many(std::initializer_list<u32> vas, Setup fn) { for (u32 v : vas) g_hand = new HandSetup{v, fn, g_hand}; } };
constexpr u32 kManager = 0xF8BBF4, kDeviceBytes = 0x310;                      // the keyboard is the longest
inline u32 device() {
    const u32 it = object(kDeviceBytes); set(it, VTAB); set(it + 4, 1u);
    for (u32 key = 0; key < 0x100; ++key) { setByte(it + 0xC + key, random(2)); setByte(it + 0x10C + key, random(2)); setByte(it + 0x20C + key, random(2)); }
    return it;
}
inline u32 manager() {                                                        // a list for each kind of device (0 keyboard, 1 mouse, 2 pad): +6C + 24h * kind = {allocator, first, last, room}
    const u32 it = object(0x400); set(kManager, it);
    for (u32 kind = 0; kind < 3; ++kind) set(list(it + 0x6C + 0x24 * kind, 1, 1, 4), device());
    return it;
}
static void anyKey(x32::Cpu& c, u32) { c.ecx = device(); arg(1) = random(3) ? random(8) : random(0x100); }
static void overWidget(x32::Cpu& c, u32 self) { manager(); c.ecx = longEnough(self, 0x200); set(c.ecx + 0xDC, object(0x80)); set(*(u32*)(uintptr_t)(c.ecx + 0xDC), VTAB); setByte(c.ecx + 0x79, random(5) == 0); }
static void withDevices(x32::Cpu&, u32) { manager(); }
static void widget(x32::Cpu& c, u32 self) {                                   // a widget with up to two children and three fades that listens; its time of the last press may lie shortly before
    overWidget(c, self); const u32 it = c.ecx, head = exe_new(12), children = random(3), entries = random(4); u32 last = head;
    for (u32 i = 0; i < children; ++i) {                                      // a child: its own fades decide whether a hidden one is told
        const u32 child = object(0x100), node = exe_new(12), count = random(3); const u32 list = empty(16); set(list + 4 * random(3), random(2) ? object(0x40) : 0u);
        set(child + 0x88, list); set(child + 0x8C, count); set(child + 0x90, 3u); set(node + 8, child); set(node + 4, last); set(last, node); last = node;
    }
    set(last, head); set(head + 4, last); set(head + 8, 0u); set(it + 0x68, head); set(it + 0x6C, children); set(it + 0x70, 0u);
    const u32 fades = empty(16); for (u32 i = 0; i < entries; ++i) set(fades + 4 * i, random(4) ? object(0x40) : 0u);                       // a fade that is over may have been taken away already
    set(it + 0x88, fades); set(it + 0x8C, entries); set(it + 0x90, 4u); setByte(it + 0x78, random(8) != 0); setByte(it + 0xD4, random(2)); if (random(10) == 0) set(it + 0xDC, 0u);
    const float clock = between(1.0f, 50.0f); set(it + 0x80, clock); set(it + 0x7C, random(2) ? clock - between(0.0f, 1.0f) : 0.0f);
    for (u32 at = 0x10; at < 0x28; at += 4) set(it + at, between(0.0f, 1.0f));
    arg(1) = fb(between(0.0f, 0.2f));
}
static Many d1({0x0067C170}, anyKey), d2({0x00AA7190}, overWidget), d3({0x00AA87B0}, widget), d4({0x0067C4F0, 0x0093FF10}, withDevices);
}
}
