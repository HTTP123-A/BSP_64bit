// by hand: fix_menu, 15.12.2026; the judge: proven
#include "h6395e0_calls.h"
#include "../auto/plain_support.h"

namespace game::h6395e0 {
namespace {
// 6395E0
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list), kept below: still called in this file
void enter_6395E0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1], &x2 = c.x[2], &x3 = c.x[3], &x4 = c.x[4];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    esp -= 0x98u;
    push(c, ebx);
    push(c, ebp);
    ebp = memory<u32>(esp + 0xB0);
    eax = memory<u32>(ebp);
    edx = memory<u32>(eax + 0x18);
    push(c, esi);
    push(c, edi);
    ecx = ebp;
    enter(c, esp, edx, game::exe::fn::menu::InGameHudMarkers_ProjectPartBounds + 0x1B);
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x4C);
    ecx = esp + 0x24;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, edx, game::exe::fn::menu::InGameHudMarkers_ProjectPartBounds + 0x29);
    { const u32 bits = memory<u32>(esp + 0x24); x0 = {}; x0.u[0] = bits; }
    eax = memory<u32>(esp + 0xBC);
    ebx = memory<u32>(esp + 0xC0);
    { const u32 bits = memory<u32>(esp + 0x28); x1 = {}; x1.u[0] = bits; }
    { const u32 bits = memory<u32>(esp + 0x2C); x2 = {}; x2.u[0] = bits; }
    { const u32 bits = memory<u32>(esp + 0x38); x3 = {}; x3.u[0] = bits; }
    { const u32 bits = memory<u32>(esp + 0x34); x4 = {}; x4.u[0] = bits; }
    ecx = memory<u32>(esp + 0xC4);
    edx = memory<u32>(esp + 0xC8);
    memory<u32>(esp + 0x3C) = x0.u[0];
    memory<u32>(esp + 0x48) = x0.u[0];
    memory<u32>(esp + 0x54) = x0.u[0];
    memory<u32>(esp + 0x60) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x30); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x6C) = x0.u[0];
    memory<u32>(esp + 0x78) = x0.u[0];
    memory<u32>(esp + 0x84) = x0.u[0];
    memory<u32>(esp + 0x90) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A248); x0 = {}; x0.u[0] = bits; }
    memory<u32>(eax) = x0.u[0];
    memory<u32>(ebx) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A244); x0 = {}; x0.u[0] = bits; }
    memory<u32>(ecx) = x0.u[0];
    memory<u32>(esp + 0x40) = x1.u[0];
    memory<u32>(esp + 0x44) = x2.u[0];
    memory<u32>(esp + 0x4C) = x1.u[0];
    memory<u32>(esp + 0x50) = x3.u[0];
    memory<u32>(esp + 0x58) = x4.u[0];
    memory<u32>(esp + 0x5C) = x2.u[0];
    memory<u32>(esp + 0x64) = x4.u[0];
    memory<u32>(esp + 0x68) = x3.u[0];
    memory<u32>(esp + 0x70) = x1.u[0];
    memory<u32>(esp + 0x74) = x2.u[0];
    memory<u32>(esp + 0x7C) = x1.u[0];
    memory<u32>(esp + 0x80) = x3.u[0];
    memory<u32>(esp + 0x88) = x4.u[0];
    memory<u32>(esp + 0x8C) = x2.u[0];
    memory<u32>(esp + 0x94) = x4.u[0];
    memory<u32>(esp + 0x98) = x3.u[0];
    memory<u32>(edx) = x0.u[0];
    edi = esp + 0x3C;
    memory<u32>(esp + 0x14) = 7;
    ebx = ebx;
at639720:
    eax = memory<u32>(ebp);
    edx = memory<u32>(eax + 0x18);
    ecx = ebp;
    enter(c, esp, edx, game::exe::fn::menu::InGameHudMarkers_ProjectPartBounds + 0x14A);
    esi = eax;
    if ((memory<u8>(esi + 0x5C) & 2) != 0) goto at639739;
    ecx = esi;
    enter(c, esp, game::exe::fn::node::refreshWorld, game::exe::fn::menu::InGameHudMarkers_ProjectPartBounds + 0x159);  // Transform_RefreshWorldMatrix
at639739:
    esi += 0xF0u;
    push(c, esi);
    eax = esp + 0xA0;
    push(c, eax);
    ecx = edi;
    enter(c, esp, game::exe::fn::ship::showImpact, game::exe::fn::menu::InGameHudMarkers_ProjectPartBounds + 0x16F);  // Vector3f_TransformAffinePoint
    edx = esp + 0x18;
    ecx = eax;
    enter(c, esp, game::exe::fn::hud::project, game::exe::fn::menu::InGameHudMarkers_ProjectPartBounds + 0x17A);  // HudMarker_ProjectAndClip
    ecx = memory<u32>(esp + 0xC4);
    fpu.push(memory<float>(ecx));
    { const u32 bits = memory<u32>(esp + 0x18); x1 = {}; x1.u[0] = bits; }
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    fpu.push(memory<float>(esp + 0x10));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (carry || zero) goto at639781;
    { const u32 bits = memory<u32>(esp + 0x10); x0 = {}; x0.u[0] = bits; }
    goto at639784;
at639781:
    x0 = x1;
at639784:
    memory<u32>(ecx) = x0.u[0];
    ecx = memory<u32>(esp + 0xC8);
    fpu.push(memory<float>(ecx));
    { const u32 bits = memory<u32>(esp + 0x1C); x0 = {}; x0.u[0] = bits; }
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x1C));
    fpu.push(memory<float>(esp + 0x10));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (carry || zero) goto at6397AF;
    { const u32 bits = memory<u32>(esp + 0x10); x2 = {}; x2.u[0] = bits; }
    goto at6397B2;
at6397AF:
    x2 = x0;
at6397B2:
    memory<u32>(ecx) = x2.u[0];
    ecx = memory<u32>(esp + 0xBC);
    fpu.push(memory<float>(ecx));
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    std::swap(fpu[0], fpu[2]);
    { const double left = fpu[0], right = fpu[2]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at6397D5;
    { const u32 bits = memory<u32>(esp + 0x10); x1 = {}; x1.u[0] = bits; }
at6397D5:
    memory<u32>(ecx) = x1.u[0];
    fpu.push(memory<float>(ebx));
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at6397F1;
    { const u32 bits = memory<u32>(esp + 0x10); x0 = {}; x0.u[0] = bits; }
at6397F1:
    edi += 0xCu;
    { const u32 left = memory<u32>(esp + 0x14), right = 1, result = u32(left - right); memory<u32>(esp + 0x14) = result; zero = result == 0; }
    memory<u32>(ebx) = x0.u[0];
    if (!zero) goto at639720;
    edi = pop(c);
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    esp += 0x98u;
    c.esp = esp + 0x24; return;
}


x32::Rep rows[] = {
    {EXE_ROW(fn::menu::InGameHudMarkers_ProjectPartBounds), "auto_menu", "InGameHudMarkers_ProjectPartBounds", enter_6395E0},
};
const bool installed = install(rows);
}  // namespace
}
