#include "setup.h"
// valid AiGroup (0x5700B): non-empty member list +5640 with named leader +154 (A301DD-A301F9), optional objective +5654 (A2FA35), out String arg(1) (A2F9EA), stub external callees
SETUP(0xA2F6F0) {
    static const char* names[] = {"Yamato", "Fletcher", "Zero", ""};
    const u32 g = empty(0x5700);
    c.ecx = g;
    set(g + 0x5634, (int)random(8));
    set(g + 0x5638, (int)random(4));
    const u32 head = empty(0x10), node = empty(0x10), leader = object(0x200);
    string(leader + 0x154, names[random(4)]);
    set(head, node); set(head + 4, node);
    set(node, head); set(node + 4, head); set(node + 8, leader);
    set(g + 0x5640, head);
    set(g + 0x5644, 1u);
    setByte(g + 0x5648, random(2));
    set(g + 0x564C, object(0x80));
    set(g + 0x5654, random(2) ? object(0x40) : 0u);
    arg(1) = empty(0x10);
    answer(0xA2DEF0, 0);
    answer(0xA2E1E0, 0);
    const u32 objStr = empty(8); string(objStr, "Obj");
    fill(slot(0x2C), 1, 0, 0); fill(slot(0x2C), 1, 4, 0); answer(slot(0x2C), objStr);
    const u32 cmdStr = empty(8); string(cmdStr, "Move");
    fill(0xA137D0, 1, 0, 0); fill(0xA137D0, 1, 4, 0); answer(0xA137D0, cmdStr);
    answer(0xA2C3D0, 0);
    answer(slot(0x114), 0);
}
