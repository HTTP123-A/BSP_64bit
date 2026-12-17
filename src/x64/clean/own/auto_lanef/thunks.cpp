// own/auto_lanef/thunks.cpp - lane F 17.12: this-adjusting deleting destructors (sub ecx, N; jmp to the MSVC scalar deleting destructor template),
// plain form (autocpp/plain.py). Proven by template (MOD/agents/sub/laneF/plain/p4 + the regex check in laneF INVENTORY): adjust ecx, push esi, call the
// class destructor, free when bit 0 of the argument is set, return this, ret 4. The judge cannot build these objects (exe faults on made-up ones).
#include "own/auto/plain_support.h"

namespace game::lanef_plain_thunks {
namespace {
using x32::Cpu;
// 4E6630 function_4E6630
void enter_4E6630(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    ecx -= 0x10u;
    goto at4E6A40;
at4E6A40:
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, 0x9287B0u, 0x4E6A48u);  // GameEntity_Destruct
    if ((part<u8>(arg1, 0) & 1) == 0) goto at4E6A58;
    word8 = esi;
    enter(c, entry - 8, 0xBF6989u, 0x4E6A55u);  // _free_00bf6989
at4E6A58:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

// 4E6680 function_4E6680
void enter_4E6680(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    ecx -= 0x24u;
    goto at4E69A0;
at4E69A0:
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, 0x9287B0u, 0x4E69A8u);  // GameEntity_Destruct
    if ((part<u8>(arg1, 0) & 1) == 0) goto at4E69B8;
    word8 = esi;
    enter(c, entry - 8, 0xBF6989u, 0x4E69B5u);  // _free_00bf6989
at4E69B8:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

// 4E6690 function_4E6690
void enter_4E6690(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    ecx -= 0x24u;
    goto at4E6A40;
at4E6A40:
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, 0x9287B0u, 0x4E6A48u);  // GameEntity_Destruct
    if ((part<u8>(arg1, 0) & 1) == 0) goto at4E6A58;
    word8 = esi;
    enter(c, entry - 8, 0xBF6989u, 0x4E6A55u);  // _free_00bf6989
at4E6A58:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

// 4E66B0 function_4E66B0
void enter_4E66B0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    ecx -= 0x10u;
    goto at4E69F0;
at4E69F0:
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, 0x9287B0u, 0x4E69F8u);  // GameEntity_Destruct
    if ((part<u8>(arg1, 0) & 1) == 0) goto at4E6A08;
    word8 = esi;
    enter(c, entry - 8, 0xBF6989u, 0x4E6A05u);  // _free_00bf6989
at4E6A08:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

// 6E4380 function_6E4380
void enter_6E4380(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    ecx -= 0x310u;
    goto at6E43F0;
at6E43F0:
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, 0x72D950u, 0x6E43F8u);  // Gun_Destruct
    if ((part<u8>(arg1, 0) & 1) == 0) goto at6E4408;
    word8 = esi;
    enter(c, entry - 8, 0xBF6989u, 0x6E4405u);  // _free_00bf6989
at6E4408:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

// 6E4390 function_6E4390
void enter_6E4390(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    ecx -= 0x10u;
    goto at6E43F0;
at6E43F0:
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, 0x72D950u, 0x6E43F8u);  // Gun_Destruct
    if ((part<u8>(arg1, 0) & 1) == 0) goto at6E4408;
    word8 = esi;
    enter(c, entry - 8, 0xBF6989u, 0x6E4405u);  // _free_00bf6989
at6E4408:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

// 6FDE90 function_6FDE90
void enter_6FDE90(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    ecx -= 0x310u;
    goto at6FDEB0;
at6FDEB0:
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, 0x72D950u, 0x6FDEB8u);  // Gun_Destruct
    if ((part<u8>(arg1, 0) & 1) == 0) goto at6FDEC8;
    word8 = esi;
    enter(c, entry - 8, 0xBF6989u, 0x6FDEC5u);  // _free_00bf6989
at6FDEC8:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

// 6FDEA0 function_6FDEA0
void enter_6FDEA0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    ecx -= 0x10u;
    goto at6FDEB0;
at6FDEB0:
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, 0x72D950u, 0x6FDEB8u);  // Gun_Destruct
    if ((part<u8>(arg1, 0) & 1) == 0) goto at6FDEC8;
    word8 = esi;
    enter(c, entry - 8, 0xBF6989u, 0x6FDEC5u);  // _free_00bf6989
at6FDEC8:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

// 7ABA10 function_7ABA10
void enter_7ABA10(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    ecx -= 0x3E4u;
    goto at7ABA90;
at7ABA90:
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, 0x6E2A20u, 0x7ABA98u);  // BombProjectile_Destruct
    if ((part<u8>(arg1, 0) & 1) == 0) goto at7ABAA8;
    word8 = esi;
    enter(c, entry - 8, 0xBF6989u, 0x7ABAA5u);  // _free_00bf6989
at7ABAA8:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

// 7ABA20 function_7ABA20
void enter_7ABA20(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    ecx -= 0x24u;
    goto at7ABA90;
at7ABA90:
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, 0x6E2A20u, 0x7ABA98u);  // BombProjectile_Destruct
    if ((part<u8>(arg1, 0) & 1) == 0) goto at7ABAA8;
    word8 = esi;
    enter(c, entry - 8, 0xBF6989u, 0x7ABAA5u);  // _free_00bf6989
at7ABAA8:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

// 7ABA30 function_7ABA30
void enter_7ABA30(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    ecx -= 0x310u;
    goto at7ABA90;
at7ABA90:
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, 0x6E2A20u, 0x7ABA98u);  // BombProjectile_Destruct
    if ((part<u8>(arg1, 0) & 1) == 0) goto at7ABAA8;
    word8 = esi;
    enter(c, entry - 8, 0xBF6989u, 0x7ABAA5u);  // _free_00bf6989
at7ABAA8:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

// 7ABA40 function_7ABA40
void enter_7ABA40(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    ecx -= 0x10u;
    goto at7ABA90;
at7ABA90:
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, 0x6E2A20u, 0x7ABA98u);  // BombProjectile_Destruct
    if ((part<u8>(arg1, 0) & 1) == 0) goto at7ABAA8;
    word8 = esi;
    enter(c, entry - 8, 0xBF6989u, 0x7ABAA5u);  // _free_00bf6989
at7ABAA8:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

// 7D0370 function_7D0370
void enter_7D0370(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    ecx -= 0x24u;
    goto at7D1D10;
at7D1D10:
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, 0x7D03A0u, 0x7D1D18u);  // PlaneUnitInstance_Destruct
    if ((part<u8>(arg1, 0) & 1) == 0) goto at7D1D28;
    word8 = esi;
    enter(c, entry - 8, 0xBF6989u, 0x7D1D25u);  // _free_00bf6989
at7D1D28:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

// 7D0390 function_7D0390
void enter_7D0390(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    ecx -= 0x310u;
    goto at7D1D10;
at7D1D10:
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, 0x7D03A0u, 0x7D1D18u);  // PlaneUnitInstance_Destruct
    if ((part<u8>(arg1, 0) & 1) == 0) goto at7D1D28;
    word8 = esi;
    enter(c, entry - 8, 0xBF6989u, 0x7D1D25u);  // _free_00bf6989
at7D1D28:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

// 7D77D0 function_7D77D0
void enter_7D77D0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    ecx -= 0x310u;
    goto at7D7830;
at7D7830:
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, 0x7D03A0u, 0x7D7838u);  // PlaneUnitInstance_Destruct
    if ((part<u8>(arg1, 0) & 1) == 0) goto at7D7848;
    word8 = esi;
    enter(c, entry - 8, 0xBF6989u, 0x7D7845u);  // _free_00bf6989
at7D7848:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

// 7DDA60 function_7DDA60
void enter_7DDA60(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    ecx -= 0x310u;
    goto at7DDAC0;
at7DDAC0:
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, 0x7D03A0u, 0x7DDAC8u);  // PlaneUnitInstance_Destruct
    if ((part<u8>(arg1, 0) & 1) == 0) goto at7DDAD8;
    word8 = esi;
    enter(c, entry - 8, 0xBF6989u, 0x7DDAD5u);  // _free_00bf6989
at7DDAD8:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

// 84C9D0 function_84C9D0
void enter_84C9D0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    ecx -= 0x310u;
    goto at84CA30;
at84CA30:
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, 0x7D03A0u, 0x84CA38u);  // PlaneUnitInstance_Destruct
    if ((part<u8>(arg1, 0) & 1) == 0) goto at84CA48;
    word8 = esi;
    enter(c, entry - 8, 0xBF6989u, 0x84CA45u);  // _free_00bf6989
at84CA48:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

// 953050 function_953050
void enter_953050(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    ecx -= 0x310u;
    goto at953600;
at953600:
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, 0x7D03A0u, 0x953608u);  // PlaneUnitInstance_Destruct
    if ((part<u8>(arg1, 0) & 1) == 0) goto at953618;
    word8 = esi;
    enter(c, entry - 8, 0xBF6989u, 0x953615u);  // _free_00bf6989
at953618:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

// 953090 function_953090
void enter_953090(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    ecx -= 0x310u;
    goto at953570;
at953570:
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, 0x7D03A0u, 0x953578u);  // PlaneUnitInstance_Destruct
    if ((part<u8>(arg1, 0) & 1) == 0) goto at953588;
    word8 = esi;
    enter(c, entry - 8, 0xBF6989u, 0x953585u);  // _free_00bf6989
at953588:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

// 9530C0 function_9530C0
void enter_9530C0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    ecx -= 0x310u;
    goto at9534E0;
at9534E0:
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, 0x7D03A0u, 0x9534E8u);  // PlaneUnitInstance_Destruct
    if ((part<u8>(arg1, 0) & 1) == 0) goto at9534F8;
    word8 = esi;
    enter(c, entry - 8, 0xBF6989u, 0x9534F5u);  // _free_00bf6989
at9534F8:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

x32::Rep rows[] = {
    {0x004E6630, "lanef_plain", "function_4E6630", enter_4E6630},
    {0x004E6680, "lanef_plain", "function_4E6680", enter_4E6680},
    {0x004E6690, "lanef_plain", "function_4E6690", enter_4E6690},
    {0x004E66B0, "lanef_plain", "function_4E66B0", enter_4E66B0},
    {0x006E4380, "lanef_plain", "function_6E4380", enter_6E4380},
    {0x006E4390, "lanef_plain", "function_6E4390", enter_6E4390},
    {0x006FDE90, "lanef_plain", "function_6FDE90", enter_6FDE90},
    {0x006FDEA0, "lanef_plain", "function_6FDEA0", enter_6FDEA0},
    {0x007ABA10, "lanef_plain", "function_7ABA10", enter_7ABA10},
    {0x007ABA20, "lanef_plain", "function_7ABA20", enter_7ABA20},
    {0x007ABA30, "lanef_plain", "function_7ABA30", enter_7ABA30},
    {0x007ABA40, "lanef_plain", "function_7ABA40", enter_7ABA40},
    {0x007D0370, "lanef_plain", "function_7D0370", enter_7D0370},
    {0x007D0390, "lanef_plain", "function_7D0390", enter_7D0390},
    {0x007D77D0, "lanef_plain", "function_7D77D0", enter_7D77D0},
    {0x007DDA60, "lanef_plain", "function_7DDA60", enter_7DDA60},
    {0x0084C9D0, "lanef_plain", "function_84C9D0", enter_84C9D0},
    {0x00953050, "lanef_plain", "function_953050", enter_953050},
    {0x00953090, "lanef_plain", "function_953090", enter_953090},
    {0x009530C0, "lanef_plain", "function_9530C0", enter_9530C0},
};
const bool installed = install(rows);
}  // namespace
}  // namespace game::lanef_plain_thunks
