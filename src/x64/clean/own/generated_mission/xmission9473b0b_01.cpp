// xmission9473b0b_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmission9473b0b_calls.h"
#include "../auto/plain_support.h"

namespace game::xmission9473b0b {
namespace {
// 9473B0
// to be polished: plain form, because: plain form asked for
void enter_9473B0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    u32 &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    u32 &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28);
    word14 = ebx;
    word18 = ebp;
    ebp = arg1;
    word1C = esi;
    word20 = edi;
    edi = edx;
    eax = ebp;
    eax -= edi;
    eax = u32(s32(eax) >> 4);
    edx = u32(s32(eax) >> 31);
    eax -= edx;
    ebx = eax;
    eax = arg2;
    ebx = u32(s32(ebx) >> 1);
    word4 = ecx;
    ebx = ebx << 4;
    word24 = eax;
    ecx = ebp - 0x10;
    ebx += edi;
    word28 = ecx;
    edx = ebx;
    ecx = edi;
    wordC = edi;
    enter(c, entry - 0x28, game::exe::fn::other::spawn_member_median_00946dd0, game::exe::fn::other::spawn_member_unguarded_partition_009473b0 + 0x3A);  // spawn_member_median_00946dd0
    { const u32 left = edi, right = ebx, result = u32(left - right); carry = left < right; }
    esi = ebx + 0x10;
    if (!carry) goto at94742B;
at9473F1:
    edx = memory<u32>(ebx - 0x10);
    fpu.push(memory<float>(edx + 0xB0));
    eax = memory<u32>(ebx);
    part<float>(word10, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0xB0));
    part<float>(arg2, 0) = float(fpu.pop());
    fpu.push(part<float>(arg2, 0));
    fpu.push(part<float>(word10, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    if (!carry && !zero) goto at947427;
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto at94742B;
    ebx += u32(-16);
    if (edi < ebx) goto at9473F1;
    goto at94742B;
at947427:
     fpu.drop();
     fpu.drop();
at94742B:
    eax = ebp;
    eax -= esi;
    eax += 0xFu;
    edx = u32(s32(eax) >> 31);
    edx &= 0xFu;
    eax += edx;
    eax = u32(s32(eax) >> 4);
    if (s32(eax) < 4) goto at9474EB;
    ecx = memory<u32>(ebx);
    { const u32 bits = memory<u32>(ecx + 0xB0); x0 = {}; x0.u[0] = bits; }
    arg2 = x0.u[0];
    fpu.push(part<float>(arg2, 0));
at947458:
    edx = memory<u32>(esi);
    fpu.push(memory<float>(edx + 0xB0));
    part<float>(word10, 0) = float(fpu.pop());
    fpu.push(part<float>(word10, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    if (!carry && !zero) goto at94753D;
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (!carry && !zero) goto at947543;
    eax = memory<u32>(esi + 0x10);
    fpu.push(memory<float>(eax + 0xB0));
    part<float>(word10, 0) = float(fpu.pop());
    fpu.push(part<float>(word10, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    if (!carry && !zero) goto at947528;
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (!carry && !zero) goto at94752A;
    ecx = memory<u32>(esi + 0x20);
    fpu.push(memory<float>(ecx + 0xB0));
    part<float>(word10, 0) = float(fpu.pop());
    fpu.push(part<float>(word10, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    if (!carry && !zero) goto at94752F;
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (!carry && !zero) goto at947531;
    edx = memory<u32>(esi + 0x30);
    fpu.push(memory<float>(edx + 0xB0));
    part<float>(word10, 0) = float(fpu.pop());
    fpu.push(part<float>(word10, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    if (!carry && !zero) goto at947536;
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (!carry && !zero) goto at947538;
    esi += 0x40u;
    eax = ebp - 0x30;
    if (s32(esi) < s32(eax)) goto at947458;
     fpu.drop();
at9474EB:
    if (esi >= ebp) goto at947545;
    ecx = memory<u32>(ebx);
    { const u32 bits = memory<u32>(ecx + 0xB0); x0 = {}; x0.u[0] = bits; }
    arg2 = x0.u[0];
    fpu.push(part<float>(arg2, 0));
at947503:
    edx = memory<u32>(esi);
    fpu.push(memory<float>(edx + 0xB0));
    part<float>(word10, 0) = float(fpu.pop());
    fpu.push(part<float>(word10, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    if (!carry && !zero) goto at947541;
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (!carry && !zero) goto at947543;
    esi += 0x10u;
    if (esi >= ebp) goto at947543;
    goto at947503;
at947528:
    fpu[1] = fpu[0]; fpu.drop();
at94752A:
    esi += 0x10u;
    goto at947543;
at94752F:
    fpu[1] = fpu[0]; fpu.drop();
at947531:
    esi += 0x20u;
    goto at947543;
at947536:
    fpu[1] = fpu[0]; fpu.drop();
at947538:
    esi += 0x30u;
    goto at947543;
at94753D:
    fpu[1] = fpu[0]; fpu.drop();
    goto at947543;
at947541:
     fpu.drop();
at947543:
     fpu.drop();
at947545:
    edi = esi;
    word10 = ebx;
    goto at947550;
at947550:
    if (edi >= ebp) goto at947599;
at947554:
    eax = memory<u32>(ebx);
    fpu.push(memory<float>(eax + 0xB0));
    ecx = memory<u32>(edi);
    part<float>(arg2, 0) = float(fpu.pop());
    fpu.push(memory<float>(ecx + 0xB0));
    part<float>(word8, 0) = float(fpu.pop());
    fpu.push(part<float>(word8, 0));
    fpu.push(part<float>(arg2, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    if (!carry && !zero) goto at94758E;
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto at947599;
    ecx = esi;
    edx = edi;
    esi += 0x10u;
    enter(c, entry - 0x20, game::exe::fn::other::record_swap_00945e00, game::exe::fn::other::spawn_member_unguarded_partition_009473b0 + 0x1DC);  // record_swap_00945e00
    goto at947592;
at94758E:
     fpu.drop();
     fpu.drop();
at947592:
    edi += 0x10u;
    if (edi < ebp) goto at947554;
at947599:
    edx = wordC;
    if (edx >= word10) goto at9475F7;
at9475A3:
    ebp = word10;
    eax = memory<u32>(ebp - 0x10);
    fpu.push(memory<float>(eax + 0xB0));
    ecx = memory<u32>(ebx);
    ebp += u32(-16);
    part<float>(word8, 0) = float(fpu.pop());
    fpu.push(memory<float>(ecx + 0xB0));
    part<float>(arg2, 0) = float(fpu.pop());
    fpu.push(part<float>(arg2, 0));
    fpu.push(part<float>(word8, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    if (!carry && !zero) goto at9475E5;
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto at9475F3;
    ebx -= 0x10u;
    edx = ebp;
    ecx = ebx;
    enter(c, entry - 0x20, game::exe::fn::other::record_swap_00945e00, game::exe::fn::other::spawn_member_unguarded_partition_009473b0 + 0x233);  // record_swap_00945e00
    goto at9475E9;
at9475E5:
     fpu.drop();
     fpu.drop();
at9475E9:
    { const u32 left = wordC, right = ebp, result = u32(left - right); carry = left < right; }
    word10 = ebp;
    if (carry) goto at9475A3;
at9475F3:
    ebp = arg1;
at9475F7:
    ecx = word10;
    if (ecx != wordC) goto at947629;
    if (edi == ebp) goto at947664;
    if (esi == edi) goto at947612;
    edx = esi;
    ecx = ebx;
    enter(c, entry - 0x20, game::exe::fn::other::record_swap_00945e00, game::exe::fn::other::spawn_member_unguarded_partition_009473b0 + 0x262);  // record_swap_00945e00
at947612:
    edx = edi;
    ecx = ebx;
    esi += 0x10u;
    ebx += 0x10u;
    edi += 0x10u;
    enter(c, entry - 0x20, game::exe::fn::other::record_swap_00945e00, game::exe::fn::other::spawn_member_unguarded_partition_009473b0 + 0x274);  // record_swap_00945e00
    goto at947550;
at947629:
    ecx -= 0x10u;
    { const u32 left = edi, right = ebp, result = u32(left - right); zero = result == 0; }
    word10 = ecx;
    if (!zero) goto at947653;
    ebx -= 0x10u;
    if (ecx == ebx) goto at947642;
    edx = ebx;
    enter(c, entry - 0x20, game::exe::fn::other::record_swap_00945e00, game::exe::fn::other::spawn_member_unguarded_partition_009473b0 + 0x292);  // record_swap_00945e00
at947642:
    esi -= 0x10u;
    edx = esi;
    ecx = ebx;
    enter(c, entry - 0x20, game::exe::fn::other::record_swap_00945e00, game::exe::fn::other::spawn_member_unguarded_partition_009473b0 + 0x29E);  // record_swap_00945e00
    goto at947550;
at947653:
    edx = ecx;
    ecx = edi;
    enter(c, entry - 0x20, game::exe::fn::other::record_swap_00945e00, game::exe::fn::other::spawn_member_unguarded_partition_009473b0 + 0x2AC);  // record_swap_00945e00
    edi += 0x10u;
    goto at947550;
at947664:
    eax = word4;
    edi = word20;
    memory<u32>(eax + 4) = esi;
    esi = word1C;
    ebp = word18;
    memory<u32>(eax) = ebx;
    ebx = word14;
    c.esp = entry + 0xC; return;
}

// 951F80
// to be polished: plain form, because: plain form asked for
void enter_951F80(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = memory<u32>(ecx + 0x48);
    if (esi == 0) goto at951FAA;
at951F88:
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x5C);
    word8 = 0x20u;
    ecx = esi;
    enter(c, entry - 8, edx, game::exe::fn::planes::makeUnitDevices + 0x13);
    if (u8(eax) == 0) goto at951FA3;
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x1EC);
    ecx = esi;
    enter(c, entry - 4, edx, game::exe::fn::planes::makeUnitDevices + 0x23);
at951FA3:
    esi = memory<u32>(esi + 0x44);
    if (esi != 0) goto at951F88;
at951FAA:
    esi = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::other::spawn_member_unguarded_partition_009473b0), "auto_mission", "spawn_member_unguarded_partition", enter_9473B0},
    {s32(game::exe::fn::planes::makeUnitDevices), "auto_mission", "devices_kind20_call_1ec", enter_951F80},
};
const bool installed = install(rows);
}  // namespace
}
