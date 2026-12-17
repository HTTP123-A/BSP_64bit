// xshared85e4fel_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared85e4fel_calls.h"
#include "../auto/plain_support.h"

namespace game::xshared85e4fel {
namespace {
// 85E4FE
// to be polished: plain form, because: plain form asked for
void enter_85E4FE(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1], &x2 = c.x[2], &x3 = c.x[3], &x4 = c.x[4], &x5 = c.x[5], &x6 = c.x[6], &x7 = c.x[7];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    std::swap(fpu[0], fpu[1]);
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE3820));
    fpu.push(memory<float>(esp + 0x10));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at85E530;
    fpu[0] = fpu.root(fpu[0]);  // sqrt
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    x0 = {};
    memory<float>(esp + 0x18) = float(fpu.pop());
    goto at85E538;
at85E530:
     fpu.drop();
    memory<u32>(esp + 0x18) = x0.u[0];
at85E538:
    fpu.push(memory<float>(esp + 0x18));
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A350));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (!carry && !zero) goto at85E871;
    fpu.push(memory<float>(esp + 0x1E0));
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x1 = {}; x1.u[0] = bits; }
    fpu[0] = fpu.div(fpu[0], fpu[1]);
    x6 = x0;
    x5 = x0;
    memory<float>(esp + 0x1E0) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x1E4));
    fpu[0] = fpu.div(fpu[0], fpu[1]);
    { const u32 bits = memory<u32>(esp + 0x1E0); x3 = {}; x3.u[0] = bits; }
    memory<float>(esp + 0x1E4) = float(fpu.pop());
    fpu[0] = fpu.div(memory<float>(esp + 0x1E8), fpu[0]);
    memory<float>(esp + 0x1E8) = float(fpu.pop());
    fpu.push(0.0);
    fpu.push(memory<float>(esp + 0x1E0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at85E5A6;
    memory<u32>(esp + 0x14) = x3.u[0];
    goto at85E5B3;
at85E5A6:
    x2 = x1;
    x2.f[0] -= x3.f[0];
    memory<u32>(esp + 0x14) = x2.u[0];
at85E5B3:
    { const u32 bits = memory<u32>(esp + 0x1E4); x2 = {}; x2.u[0] = bits; }
    if (!(x2.f[0] > x0.f[0])) goto at85E5C9;
    memory<u32>(esp + 0x10) = x2.u[0];
    goto at85E5D6;
at85E5C9:
    x4 = x1;
    x4.f[0] -= x2.f[0];
    memory<u32>(esp + 0x10) = x4.u[0];
at85E5D6:
    fpu.push(memory<float>(esp + 0x10));
    { const u32 bits = memory<u32>(esp + 0x1E8); x4 = {}; x4.u[0] = bits; }
    fpu.push(memory<float>(esp + 0x14));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at85E63C;
    if (!(x3.f[0] > x0.f[0])) goto at85E5FA;
    memory<u32>(esp + 0x10) = x3.u[0];
    goto at85E607;
at85E5FA:
    x7 = x1;
    x7.f[0] -= x3.f[0];
    memory<u32>(esp + 0x10) = x7.u[0];
at85E607:
    if (!(x4.f[0] > x0.f[0])) goto at85E614;
    memory<u32>(esp + 0x14) = x4.u[0];
    goto at85E621;
at85E614:
    x7 = x1;
    x7.f[0] -= x4.f[0];
    memory<u32>(esp + 0x14) = x7.u[0];
at85E621:
    fpu.push(memory<float>(esp + 0x14));
    fpu.push(memory<float>(esp + 0x10));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at85E63C;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x6 = {}; x6.u[0] = bits; }
    goto at85E6CF;
at85E63C:
    if (!(x2.f[0] > x0.f[0])) goto at85E649;
    memory<u32>(esp + 0x10) = x2.u[0];
    goto at85E656;
at85E649:
    x7 = x1;
    x7.f[0] -= x2.f[0];
    memory<u32>(esp + 0x10) = x7.u[0];
at85E656:
    if (!(x3.f[0] > x0.f[0])) goto at85E663;
    memory<u32>(esp + 0x14) = x3.u[0];
    goto at85E670;
at85E663:
    x7 = x1;
    x7.f[0] -= x3.f[0];
    memory<u32>(esp + 0x14) = x7.u[0];
at85E670:
    fpu.push(memory<float>(esp + 0x14));
    fpu.push(memory<float>(esp + 0x10));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at85E6C7;
    if (!(x2.f[0] > x0.f[0])) goto at85E68B;
    memory<u32>(esp + 0x10) = x2.u[0];
    goto at85E698;
at85E68B:
    x3 = x1;
    x3.f[0] -= x2.f[0];
    memory<u32>(esp + 0x10) = x3.u[0];
at85E698:
    if (!(x4.f[0] > x0.f[0])) goto at85E6A5;
    memory<u32>(esp + 0x14) = x4.u[0];
    goto at85E6AF;
at85E6A5:
    x1.f[0] -= x4.f[0];
    memory<u32>(esp + 0x14) = x1.u[0];
at85E6AF:
    fpu.push(memory<float>(esp + 0x14));
    fpu.push(memory<float>(esp + 0x10));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at85E6C7;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x5 = {}; x5.u[0] = bits; }
    goto at85E6CF;
at85E6C7:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
at85E6CF:
    esp -= 0xCu;
    eax = esp;
    memory<u32>(eax) = x0.u[0];
    memory<u32>(eax + 4) = x6.u[0];
    memory<u32>(eax + 8) = x5.u[0];
    eax = esp + 0x1EC;
    push(c, eax);
    edx = game::exe::var::nowhere;
    ecx = esp + 0xEC;
    enter(c, esp, game::exe::fn::cameraInput::lookAt, game::exe::fn::shared::fn_85E4FE + 0x1FD);  // Matrix_BuildLookAt
    push(c, eax);
    ecx = esp + 0xA0;
    enter(c, esp, game::exe::fn::other::BSP_Matrix_Copy4x4X87, game::exe::fn::shared::fn_85E4FE + 0x20A);  // Matrix_Copy4x4X87
    ecx = esp + 0x9C;
    push(c, ecx);
    ecx = esp + 0x20;
    enter(c, esp, game::exe::fn::other::BSP_Matrix_Copy4x4X87, game::exe::fn::shared::fn_85E4FE + 0x21B);  // Matrix_Copy4x4X87
    fpu.push(memory<float>(esp + 0x18));
    { const u32 bits = memory<u32>(esp + 0x20); x0 = {}; x0.u[0] = bits; }
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x1EC));
    { const u32 bits = memory<u32>(esp + 0x2C); x1 = {}; x1.u[0] = bits; }
    memory<u32>(esp + 0x20) = x1.u[0];
    { const u32 bits = memory<u32>(esp + 0x3C); x1 = {}; x1.u[0] = bits; }
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    memory<u32>(esp + 0x2C) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x24); x0 = {}; x0.u[0] = bits; }
    fpu[0] = -fpu[0];
    memory<u32>(esp + 0x24) = x1.u[0];
    memory<float>(esp + 0x10) = float(fpu.pop());
    { const u32 bits = memory<u32>(esp + 0x4C); x1 = {}; x1.u[0] = bits; }
    memory<u32>(esp + 0x3C) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x28); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x28) = x1.u[0];
    { const u32 bits = memory<u32>(esp + 0x40); x1 = {}; x1.u[0] = bits; }
    memory<u32>(esp + 0x4C) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x34); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x34) = x1.u[0];
    { const u32 bits = memory<u32>(esp + 0x50); x1 = {}; x1.u[0] = bits; }
    memory<u32>(esp + 0x40) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x38); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x38) = x1.u[0];
    { const u32 bits = memory<u32>(esp + 0x54); x1 = {}; x1.u[0] = bits; }
    memory<u32>(esp + 0x50) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x48); x0 = {}; x0.u[0] = bits; }
    edx = esp + 0x10;
    ecx = esp + 0x5C;
    memory<u32>(esp + 0x48) = x1.u[0];
    memory<u32>(esp + 0x54) = x0.u[0];
    enter(c, esp, game::exe::fn::matrix::buildRotationZ, game::exe::fn::shared::fn_85E4FE + 0x2D1);  // Matrix_BuildRotationZ
    push(c, eax);
    ecx = esp + 0xE0;
    enter(c, esp, game::exe::fn::other::BSP_Matrix_Copy4x4X87, game::exe::fn::shared::fn_85E4FE + 0x2DE);  // Matrix_Copy4x4X87
    edx = esp + 0x1C;
    push(c, edx);
    ecx = 0x10u;
    esi = ebp;
    edi = esp + 0x60;
    for (; ecx; --ecx) { memory<u32>(edi) = memory<u32>(esi); edi += 4; esi += 4; }
    eax = esp + 0x120;
    push(c, eax);
    ecx = esp + 0xE4;
    push(c, ecx);
    edx = esp + 0x168;
    push(c, edx);
    eax = esp + 0xAC;
    push(c, eax);
    ecx = esp + 0x1B0;
    push(c, ecx);
    ecx = ebp;
    enter(c, esp, game::exe::fn::ship::multiplied, game::exe::fn::shared::fn_85E4FE + 0x31F);  // Matrix_Multiply4x4
    ecx = eax;
    enter(c, esp, game::exe::fn::ship::multiplied, game::exe::fn::shared::fn_85E4FE + 0x326);  // Matrix_Multiply4x4
    ecx = eax;
    enter(c, esp, game::exe::fn::ship::multiplied, game::exe::fn::shared::fn_85E4FE + 0x32D);  // Matrix_Multiply4x4
    push(c, eax);
    ecx = ebx;
    enter(c, esp, game::exe::fn::other::BSP_Matrix_Copy4x4X87, game::exe::fn::shared::fn_85E4FE + 0x335);  // Matrix_Copy4x4X87
    { const u32 bits = memory<u32>(esp + 0x8C); x0 = {}; x0.u[0] = bits; }
    memory<u32>(ebx + 0x30) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x90); x0 = {}; x0.u[0] = bits; }
    memory<u32>(ebx + 0x34) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x94); x0 = {}; x0.u[0] = bits; }
    ecx = ebx;
    memory<u32>(ebx + 0x38) = x0.u[0];
    enter(c, esp, game::exe::fn::other::BSP_Matrix_OrthonormalizeFromRowX, game::exe::fn::shared::fn_85E4FE + 0x366);  // Matrix_OrthonormalizeFromRowX
    edi = pop(c);
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    esp += 0x1CCu;
    c.esp = esp + 0x14; return;
at85E871:
    edi = pop(c);
     fpu.drop();
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    esp += 0x1CCu;
    c.esp = esp + 0x14; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_85E4FE), "auto_mixed", "sub_85E4FE", enter_85E4FE},
};
const bool installed = install(rows);
}  // namespace
}
