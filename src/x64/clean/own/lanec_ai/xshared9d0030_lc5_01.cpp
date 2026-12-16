// xshared9d0030_lc5_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared9d0030_lc5_calls.h"
#include "../auto/plain_support.h"

namespace game::xshared9d0030_lc5 {
namespace {
// 9D3420
// to be polished: plain form, because: plain form asked for
void enter_9D3420(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1];
    const Fpu fpu{c};
    bool carry = false, zero = false, less = false;
    push(c, ebp);
    ebp = esp;
    esp &= 0xFFFFFFF8u;
    esp -= 0x8Cu;
    push(c, ebx);
    push(c, esi);
    esi = ecx;
    ecx = memory<u32>(esi + 0xC);
    { const u8 left = memory<u8>(ecx + 0x3AD), right = 0, result = u8(left - right); zero = result == 0; }
    push(c, edi);
    if (!zero) goto at9D3445;
    x0 = {};
    memory<u32>(esi + 0x78) = x0.u[0];
at9D3445:
    fpu.push(memory<float>(esi + 0x80));
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(ecx + 0x39C));
    fpu.push(memory<float>(esp + 0x10));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at9D3487;
    fpu[0] = fpu.div(memory<float>(esi + 0x7C), fpu[0]);
    memory<float>(esi + 0x7C) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x7C));
    { const u32 bits = memory<u32>(ecx + 0x39C); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x10) = x0.u[0];
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x10));
    memory<u32>(esi + 0x80) = x0.u[0];
    memory<float>(esi + 0x7C) = float(fpu.pop());
    goto at9D3489;
at9D3487:
     fpu.drop();
at9D3489:
    fpu.push(memory<float>(ecx + 0x398));
    memory<float>(esp + 0x2C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x2C));
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A220));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9D34AE;
    { const u32 bits = memory<u32>(esp + 0x2C); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x74) = x0.u[0];
at9D34AE:
    fpu.push(memory<float>(ebp + 8));
    push(c, ecx);
    ecx = esi + 0xB4;
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::ai::BSP_BotApproachTargetRef_Update, game::exe::fn::weapons::BSP_BotApproachTorpedo_Update + 0xA0);  // BotApproachTargetRef_Update
    ecx = memory<u32>(esi + 4);
    push(c, 0);
    enter(c, esp, game::exe::fn::armedPlane::carriesTorpedo, game::exe::fn::weapons::BSP_BotApproachTorpedo_Update + 0xAA);  // WeaponController_HasTorpedoOrdnance
    edi = memory<u32>(esi + 4);
    memory<u8>(esi + 0x132) = u8(u8(eax));
    if (memory<u8>(edi + 0xC8) != 0) goto at9D34E3;
    ecx = edi;
    enter(c, esp, game::exe::fn::entity::refreshWorld, game::exe::fn::weapons::BSP_BotApproachTorpedo_Update + 0xC3);  // EntityPose_RefreshWorld
at9D34E3:
    { const u32 left = memory<u32>(esi + 0xCC), right = 0, result = u32(left - right); zero = result == 0; }
    { const u32 bits = memory<u32>(edi + 0xFC); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x48) = x0.u[0];
    { const u32 bits = memory<u32>(edi + 0x104); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x50) = x0.u[0];
    if (zero) goto at9D3E21;
    eax = memory<u32>(esi);
    edx = memory<u32>(eax);
    ecx = esp + 0x54;
    push(c, ecx);
    ecx = esi;
    enter(c, esp, edx, game::exe::fn::weapons::BSP_BotApproachTorpedo_Update + 0xF9);
    fpu.push(memory<float>(eax));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x48));
    memory<float>(esp + 0x30) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x50));
    memory<float>(esp + 0x38) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x30));
    fpu.push(memory<float>(esp + 0x38));
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE3820));
    fpu.push(memory<float>(esp + 0x10));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at9D3565;
    fpu[0] = fpu.root(fpu[0]);  // sqrt
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    memory<float>(esp + 0x20) = float(fpu.pop());
    goto at9D3570;
at9D3565:
    x0 = {};
     fpu.drop();
    memory<u32>(esp + 0x20) = x0.u[0];
at9D3570:
    fpu.push(memory<float>(esp + 0x38));
    { const u32 bits = memory<u32>(esp + 0x20); x0 = {}; x0.u[0] = bits; }
    fpu.push(memory<float>(esp + 0x30));
    memory<u32>(esi + 0x90) = x0.u[0];
    fpu[1] = arcTangent(fpu[1], fpu[0]); fpu.drop();  // atan2
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    fpu[0] = fpu.sub(memory<double>(game::exe::var::rdata::rdata_CE3830), fpu[0]);
    memory<float>(esp + 0x1C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x1C));
    fpu.push(0.0);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (carry || zero) goto at9D35B3;
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3828));
    memory<float>(esp + 0x1C) = float(fpu.pop());
    goto at9D35B5;
at9D35B3:
     fpu.drop();
at9D35B5:
    ecx = memory<u32>(esi + 0xC);
    { const u32 result = u32(ecx); zero = result == 0; }
    { const u32 bits = memory<u32>(esp + 0x1C); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x94) = x0.u[0];
    if (zero) goto at9D35D2;
    ebx = memory<u32>(ecx + 0x34C);
    goto at9D35D4;
at9D35D2:
    ebx = 0;
at9D35D4:
    { const u8 left = memory<u8>(esi + 0x131), right = 0, result = u8(left - right); zero = result == 0; }
    memory<u32>(esp + 0x68) = ebx;
    if (zero) goto at9D3770;
    if (memory<u8>(ecx + 0x369) == 0) goto at9D35FB;
    if (memory<u8>(game::exe::var::ai::squadronsStayValue) != 0) goto at9D3784;
at9D35FB:
    fpu.push(memory<float>(esp + 0x20));
    fpu.push(memory<float>(esi + 0x8C));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3DF0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto at9D3784;
at9D3615:
    eax = 0;
at9D3617:
    { const u8 left = memory<u8>(esi + 0x132), right = 0, result = u8(left - right); zero = result == 0; }
    memory<u8>(esi + 0x131) = u8(u8(eax));
    if (zero) goto at9D3D72;
    edi = memory<u32>(esi + 0xCC);
    if (memory<u8>(edi + 0xC8) != 0) goto at9D3640;
    ecx = edi;
    enter(c, esp, game::exe::fn::entity::refreshWorld, game::exe::fn::weapons::BSP_BotApproachTorpedo_Update + 0x220);  // EntityPose_RefreshWorld
at9D3640:
    fpu.push(memory<float>(esi + 0x12C));
    { const u32 bits = memory<u32>(edi + 0xFC); x0 = {}; x0.u[0] = bits; }
    memory<float>(esp + 0x10) = float(fpu.pop());
    memory<u32>(esp + 0x54) = x0.u[0];
    fpu.push(memory<float>(esp + 0x10));
    { const u32 bits = memory<u32>(edi + 0x104); x0 = {}; x0.u[0] = bits; }
    fpu.push(memory<float>(ebp + 8));
    memory<u32>(esp + 0x5C) = x0.u[0];
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); }
    if (carry) goto at9D378E;
    fpu[0] = fpu.sub(memory<float>(esi + 0x128), fpu[0]);
    memory<u8>(esp + 0x17) = u8(1);
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esi + 0x12C) = float(fpu.pop());
    if (memory<u8>(esi + 0xA8) == 0) goto at9D36F9;
    if (ebx == 0) goto at9D36C3;
    fpu.push(memory<float>(esp + 0x50));
    esp -= 8;
    memory<float>(esp + 4) = float(fpu.pop());
    ecx = ebx;
    fpu.push(memory<float>(esp + 0x50));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::planes::groundForPilots, game::exe::fn::weapons::BSP_BotApproachTorpedo_Update + 0x28E);  // AvoidZoneLayer_SampleBilinear
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE38B8));
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9D36C3;
    memory<u8>(esi + 0xA9) = u8(1);
at9D36C3:
    edi = memory<u32>(esi + 4);
    if (edi == 0) goto at9D36F9;
    if (memory<u32>(edi + 0xC50) == 0) goto at9D36F9;
    eax = memory<u32>(esi);
    edx = memory<u32>(eax);
    ebx = memory<u32>(esi + 0xCC);
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = esi;
    enter(c, esp, edx, game::exe::fn::weapons::BSP_BotApproachTorpedo_Update + 0x2C6);
    ecx = memory<u32>(edi + 0xC50);
    push(c, eax);
    push(c, ebx);
    enter(c, esp, game::exe::fn::planes::BSP_PlaneNeighbours_LineOfSightClear, game::exe::fn::weapons::BSP_BotApproachTorpedo_Update + 0x2D3);  // PlaneNeighbours_LineOfSightClear
    memory<u8>(esi + 0xA9) = u8(u8(eax));
at9D36F9:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D2143C); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x20) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CF0A2C); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x2C) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D1FBBC); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x10) = x0.u[0];
at9D3723:
    { const u8 left = memory<u8>(esp + 0x17), right = 0, result = u8(left - right); zero = result == 0; }
    fpu.push(memory<float>(esp + 0x5C));
    fpu.push(memory<float>(esp + 0x54));
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x0 = {}; x0.u[0] = bits; }
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D1F3F8));
    if (zero) goto at9D3C8D;
    ecx = memory<u32>(esp + 0x68);
    edx = 0;
    if (ecx == edx) goto at9D3AE9;
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[0] = fpu.sub(fpu[0], memory<float>(esi + 0xAC));
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(0.0);
    fpu.push(memory<float>(esp + 0x18));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (carry || zero) goto at9D37A0;
    { const u32 bits = memory<u32>(esp + 0x18); x1 = {}; x1.u[0] = bits; }
    goto at9D37A9;
at9D3770:
    fpu.push(memory<float>(esp + 0x20));
    fpu.push(memory<float>(esi + 0x8C));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9D3615;
at9D3784:
    eax = 1;
    goto at9D3617;
at9D378E:
    fpu[1] = fpu.sub(fpu[1], fpu[0]); fpu.drop();
    memory<u8>(esp + 0x17) = u8(0);
    memory<float>(esi + 0x12C) = float(fpu.pop());
    goto at9D36F9;
at9D37A0:
    x1 = x0;
    x1.f[0] -= memory<float>(esp + 0x18);
at9D37A9:
    memory<u32>(esp + 0x7C) = x1.u[0];
    fpu.push(memory<float>(esp + 0x7C));
    { const double left = fpu[0], right = fpu[2]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (!carry && !zero) goto at9D37F8;
    { const double copy = fpu[3]; fpu.push(copy); }
    fpu[0] = fpu.sub(fpu[0], memory<float>(esi + 0xB0));
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9D37D5;
    { const u32 bits = memory<u32>(esp + 0x18); x0 = {}; x0.u[0] = bits; }
    goto at9D37DB;
at9D37D5:
    x0.f[0] -= memory<float>(esp + 0x18);
at9D37DB:
    memory<u32>(esp + 0x8C) = x0.u[0];
    fpu.push(memory<float>(esp + 0x8C));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto at9D37FC;
    fpu[1] = fpu[0]; fpu.drop();
    goto at9D3AED;
at9D37F8:
     fpu.drop();
     fpu.drop();
at9D37FC:
    fpu.push(memory<float>(esi + 0x88));
    { const u32 bits = memory<u32>(esp + 0x54); x0 = {}; x0.u[0] = bits; }
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CEC160));
    memory<u32>(esi + 0x58) = edx;
    memory<u32>(esp + 0x30) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x5C); x0 = {}; x0.u[0] = bits; }
    memory<float>(esp + 0x24) = float(fpu.pop());
    memory<u32>(esp + 0x38) = x0.u[0];
    fpu.push(memory<float>(esi + 0x8C));
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    memory<float>(esp + 0x18) = float(fpu.pop());
    memory<u32>(esp + 0x34) = x0.u[0];
    fpu.push(memory<float>(esp + 0x18));
    fpu.push(memory<float>(esp + 0x24));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9D3855;
    { const u32 bits = memory<u32>(esp + 0x18); x0 = {}; x0.u[0] = bits; }
    goto at9D385B;
at9D3855:
    { const u32 bits = memory<u32>(esp + 0x24); x0 = {}; x0.u[0] = bits; }
at9D385B:
    esp -= 8;
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 4) = float(fpu.pop());
    memory<u32>(esp + 0x78) = x0.u[0];
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::planes::groundForPilots, game::exe::fn::weapons::BSP_BotApproachTorpedo_Update + 0x452);  // AvoidZoneLayer_SampleBilinear
    memory<float>(esp + 0x24) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x24));
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE3D88));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9D3890;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3930); x0 = {}; x0.u[0] = bits; }
    goto at9D3896;
at9D3890:
    { const u32 bits = memory<u32>(esp + 0x24); x0 = {}; x0.u[0] = bits; }
at9D3896:
    fpu.push(memory<float>(esp + 0x70));
    ebx = u32(-48);
    memory<double>(esp + 0x80) = fpu.pop();
    memory<u32>(esp + 0x74) = x0.u[0];
    edi = esi + 0x30;
    ebx -= esi;
at9D38B1:
    eax = ebx + edi;
    memory<u32>(esp + 0x24) = eax;
    fpu.push(memory<s32>(esp + 0x24));
    memory<u8>(edi) = u8(1);
    memory<u32>(esi + 0x58) += 1;
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3D28));
    fpu[0] = fpu.div(fpu[0], memory<double>(game::exe::var::rdata::rdata_CEE930));
    memory<float>(esp + 0x24) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x24));
    fpu[0] = fpu.sub(memory<double>(game::exe::var::rdata::rdata_CE3830), fpu[0]);
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    fpu.push(0.0);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (carry || zero) goto at9D38F7;
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3828));
    memory<float>(esp + 0x18) = float(fpu.pop());
    goto at9D38F9;
at9D38F7:
     fpu.drop();
at9D38F9:
    fpu.push(memory<float>(esp + 0x18));
    x32::x87_cos(&fpu[0]);
    memory<float>(esp + 0x1C) = float(fpu.pop());
    { const u32 bits = memory<u32>(esp + 0x1C); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x90) = x0.u[0];
    fpu.push(memory<float>(esp + 0x18));
    x32::x87_sin(&fpu[0]);
    memory<float>(esp + 0x78) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x20));
    { const u32 bits = memory<u32>(esp + 0x20); x0 = {}; x0.u[0] = bits; }
    fpu.push(memory<double>(esp + 0x80));
    memory<u32>(esp + 0x3C) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x2C); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x6C) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x10); x0 = {}; x0.u[0] = bits; }
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    memory<u32>(esp + 0x28) = x0.u[0];
    if (carry || zero) goto at9D39E7;
    fpu.push(memory<float>(esp + 0x3C));
at9D3959:
    fpu.push(memory<float>(esp + 0x90));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    memory<float>(esp + 0x60) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x78));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    memory<float>(esp + 0x64) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x60));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x54));
    memory<float>(esp + 0x40) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x64));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x5C));
    memory<float>(esp + 0x44) = float(fpu.pop());
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D1F4C0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9D3A2C;
    { const u32 bits = memory<u32>(esp + 0x40); x0 = {}; x0.u[0] = bits; }
    eax = memory<u32>(game::exe::var::theGame);
    memory<u32>(esp + 0x48) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x4C) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x44); x0 = {}; x0.u[0] = bits; }
    ecx = esp + 0x48;
    push(c, ecx);
    edx = esp + 0x34;
    memory<u32>(esp + 0x54) = x0.u[0];
    ecx = memory<u32>(eax + 0x19CC);
    push(c, edx);
    enter(c, esp, game::exe::fn::planes::groundBetween, game::exe::fn::weapons::BSP_BotApproachTorpedo_Update + 0x5B8);  // World_SegmentBlockedByGround
    if (u8(eax) == 0) goto at9D3A67;
at9D39E0:
    memory<u8>(edi) = u8(0);
    memory<u32>(esi + 0x58) += 0xFFFFFFFFu;
at9D39E7:
    edi += 1;
    ecx = ebx + edi;
    if (s32(ecx) < 36) goto at9D38B1;
    { const u32 left = memory<u32>(esi + 0x58), right = 0, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    setLow(edx, memory<u8>(esi + 0x30));
    memory<u8>(esi + 0x54) = u8(u8(edx));
    if (less || zero) goto at9D3AA7;
    { const u32 bits = memory<u32>(esp + 0x54); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0xAC) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x5C); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0xB0) = x0.u[0];
    memory<u8>(esp + 0x17) = u8(0);
    goto at9D3AD1;
at9D3A2C:
    fpu.push(memory<float>(esp + 0x44));
    ecx = memory<u32>(esp + 0x68);
    esp -= 8;
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x48));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::planes::groundForPilots, game::exe::fn::weapons::BSP_BotApproachTorpedo_Update + 0x627);  // AvoidZoneLayer_SampleBilinear
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x74));
    fpu.push(memory<float>(esp + 0x3C));
    fpu[0] = fpu.sub(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3D90));
    fpu[1] = fpu.div(fpu[1], fpu[0]); fpu.drop();
    fpu.push(memory<float>(esp + 0x6C));
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto at9D39E0;
at9D3A67:
    fpu.push(memory<float>(esp + 0x3C));
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_D1F3F8));
    memory<float>(esp + 0x3C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x28));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x6C));
    memory<float>(esp + 0x6C) = float(fpu.pop());
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A2F8));
    memory<float>(esp + 0x28) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x3C));
    fpu.push(memory<double>(esp + 0x80));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (!carry && !zero) goto at9D3959;
     fpu.drop();
    goto at9D39E7;
at9D3AA7:
    fpu.push(memory<float>(esp + 0x20));
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D21438); x0 = {}; x0.u[0] = bits; }
    fpu[0] = fpu.sub(fpu[0], memory<double>(game::exe::var::rdata::rdata_CF1440));
    memory<u32>(esp + 0x10) = x0.u[0];
    memory<float>(esp + 0x20) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x2C));
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A2F8));
    memory<float>(esp + 0x2C) = float(fpu.pop());
at9D3AD1:
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE3938));
    fpu.push(memory<float>(esp + 0x20));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto at9D3723;
    edx = 0;
    goto at9D3AEF;
at9D3AE9:
    fpu[2] = fpu[0]; fpu.drop();
     fpu.drop();
at9D3AED:
     fpu.drop();
at9D3AEF:
    if (memory<u8>(esp + 0x17) == 0) goto at9D3C93;
    eax = memory<u32>(esi + 0x58);
    if (eax == 0x24u) goto at9D3C76;
    if (eax == edx) goto at9D3C76;
    ebx = memory<u32>(esi + 0xCC);
    if (memory<u8>(ebx + 0xC8) != 0) goto at9D3B24;
    ecx = ebx;
    enter(c, esp, game::exe::fn::entity::refreshWorld, game::exe::fn::weapons::BSP_BotApproachTorpedo_Update + 0x704);  // EntityPose_RefreshWorld
at9D3B24:
    edi = memory<u32>(esi + 4);
    if (memory<u8>(edi + 0xC8) != 0) goto at9D3B37;
    ecx = edi;
    enter(c, esp, game::exe::fn::entity::refreshWorld, game::exe::fn::weapons::BSP_BotApproachTorpedo_Update + 0x717);  // EntityPose_RefreshWorld
at9D3B37:
    fpu.push(memory<float>(edi + 0xFC));
    fpu[0] = fpu.sub(fpu[0], memory<float>(ebx + 0xFC));
    memory<float>(esp + 0x30) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x104));
    fpu[0] = fpu.sub(fpu[0], memory<float>(ebx + 0x104));
    memory<float>(esp + 0x38) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x38));
    fpu.push(memory<float>(esp + 0x30));
    fpu[1] = arcTangent(fpu[1], fpu[0]); fpu.drop();  // atan2
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    fpu[0] = fpu.sub(memory<double>(game::exe::var::rdata::rdata_CE3830), fpu[0]);
    memory<float>(esp + 0x1C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x1C));
    fpu.push(0.0);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE3828));
    if (carry || zero) goto at9D3B94;
    fpu[1] = fpu.add(fpu[1], fpu[0]);
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x1C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x1C));
    goto at9D3B96;
at9D3B94:
    std::swap(fpu[0], fpu[1]);
at9D3B96:
    { const u32 bits = memory<u32>(esp + 0x1C); x0 = {}; x0.u[0] = bits; }
    x1 = {};
    { const double left = x1.f[0], right = x0.f[0]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    memory<u32>(esp + 0x10) = x0.u[0];
    if (carry || zero) goto at9D3BB2;
    fpu[0] = fpu.add(fpu[0], fpu[1]);
    memory<float>(esp + 0x10) = float(fpu.pop());
    goto at9D3BB4;
at9D3BB2:
     fpu.drop();
at9D3BB4:
    fpu.push(memory<float>(esp + 0x10));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D1FBC8));
    fpu[1] = fpu.div(fpu[0], fpu[1]); fpu.drop();
    eax = truncated(fpu.pop());  // to a whole number
    { const u32 left = eax, right = 0x23u, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    memory<u32>(esi + 0x64) = eax;
    if (less || zero) goto at9D3BD2;
    eax = 0x23u;
at9D3BD2:
    edi = 0;
    edx = 0;
    { const u32 left = eax, right = 0x23u, result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    memory<u32>(esp + 0x28) = edi;
    memory<u32>(esp + 0x10) = edx;
    if (less) goto at9D3BE7;
    ecx = 0;
    goto at9D3BEA;
at9D3BE7:
    ecx = eax + 1;
at9D3BEA:
    if (memory<u8>(ecx + esi + 0x30) != 0) goto at9D3C09;
at9D3BF1:
    ecx += 1;
    edx += 1;
    if (s32(ecx) <= 35) goto at9D3BFE;
    ecx = 0;
at9D3BFE:
    if (memory<u8>(esi + ecx + 0x30) == 0) goto at9D3BF1;
    memory<u32>(esp + 0x10) = edx;
at9D3C09:
    if (memory<u8>(eax + esi + 0x30) != 0) goto at9D3C28;
at9D3C10:
    edi += 1;
    eax -= 1;
    if (s32(eax) >= 0) goto at9D3C1D;
    eax = 0x23u;
at9D3C1D:
    if (memory<u8>(esi + eax + 0x30) == 0) goto at9D3C10;
    memory<u32>(esp + 0x28) = edi;
at9D3C28:
    if (s32(edx) >= s32(edi)) goto at9D3C3E;
    fpu.push(memory<s32>(esp + 0x10));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3D28));
    fpu[0] = fpu.div(fpu[0], memory<double>(game::exe::var::rdata::rdata_D21430));
    goto at9D3C4E;
at9D3C3E:
    fpu.push(memory<s32>(esp + 0x28));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3D28));
    fpu[0] = fpu.div(fpu[0], memory<double>(game::exe::var::rdata::rdata_CEE930));
at9D3C4E:
    { const u32 result = u32(edx); zero = result == 0; }
    memory<float>(esi + 0x5C) = float(fpu.pop());
    memory<u32>(esi + 0x68) = edx;
    memory<u32>(esi + 0x6C) = edi;
    if (!zero) goto at9D3C6C;
    if (edi != 0) goto at9D3C6C;
    eax = 1;
    memory<u8>(esi + 0xAA) = u8(u8(eax));
    goto at9D3C93;
at9D3C6C:
    eax = 0;
    memory<u8>(esi + 0xAA) = u8(u8(eax));
    goto at9D3C93;
at9D3C76:
    x0 = {};
    memory<u32>(esi + 0x5C) = x0.u[0];
    memory<u8>(esi + 0xAA) = u8(1);
    memory<u32>(esi + 0x6C) = edx;
    memory<u32>(esi + 0x68) = edx;
    goto at9D3C93;
at9D3C8D:
    fpu[2] = fpu[0]; fpu.drop();
     fpu.drop();
     fpu.drop();
at9D3C93:
    fpu.push(memory<float>(esi + 0x134));
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CF3F20));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9D3CAF;
    { const u32 bits = memory<u32>(esi + 0x80); x0 = {}; x0.u[0] = bits; }
    goto at9D3CB4;
at9D3CAF:
    { const u32 bits = memory<u32>(esi + 0x7C); x0 = {}; x0.u[0] = bits; }
at9D3CB4:
    fpu.push(memory<float>(esi + 0x90));
    memory<u32>(esp + 0x10) = x0.u[0];
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x10));
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    fpu.push(0.0);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9D3CD9;
    x0 = {};
    goto at9D3CDF;
at9D3CD9:
    { const u32 bits = memory<u32>(esp + 0x10); x0 = {}; x0.u[0] = bits; }
at9D3CDF:
    fpu.push(memory<float>(esi + 0x70));
    ecx = memory<u32>(esi + 4);
    eax = memory<u32>(ecx);
    memory<float>(esp + 0x28) = float(fpu.pop());
    edx = memory<u32>(eax + 0x38);
    memory<u32>(esp + 0x10) = x0.u[0];
    fpu.push(memory<float>(esp + 0x10));
    fpu[0] = fpu.add(fpu[0], fpu[0]);
    memory<double>(esp + 0x90) = fpu.pop();
    enter(c, esp, edx, game::exe::fn::weapons::BSP_BotApproachTorpedo_Update + 0x8E3);
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x28));
    fpu[0] = fpu.div(memory<double>(esp + 0x90), fpu[0]);
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x98));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x10));
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    fpu.push(0.0);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (carry || zero) goto at9D3D3C;
    x0 = {};
     fpu.drop();
    memory<u32>(esi + 0xF8) = x0.u[0];
    goto at9D3E28;
at9D3D3C:
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE7630));
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9D3D5F;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE38C8); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0xF8) = x0.u[0];
    goto at9D3E28;
at9D3D5F:
    { const u32 bits = memory<u32>(esp + 0x10); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0xF8) = x0.u[0];
    goto at9D3E28;
at9D3D72:
    if (memory<u8>(ecx + 0x369) == 0) goto at9D3D88;
    if (memory<u8>(game::exe::var::ai::squadronsStayValue) != 0) goto at9D3E28;
at9D3D88:
    edi = memory<u32>(ecx + 0x3D0);
    { const u32 left = edi, right = memory<u32>(esi + 4), result = u32(left - right); zero = result == 0; }
    setLow(eax, 1);
    if (zero) goto at9D3E19;
    if (memory<u8>(edi + 0xC8) != 0) goto at9D3DA9;
    ecx = edi;
    enter(c, esp, game::exe::fn::entity::refreshWorld, game::exe::fn::weapons::BSP_BotApproachTorpedo_Update + 0x989);  // EntityPose_RefreshWorld
at9D3DA9:
    fpu.push(memory<float>(edi + 0xFC));
    eax = memory<u32>(esi);
    edx = memory<u32>(eax);
    memory<float>(esp + 0x40) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x104));
    ecx = esp + 0x30;
    push(c, ecx);
    memory<float>(esp + 0x48) = float(fpu.pop());
    ecx = esi;
    enter(c, esp, edx, game::exe::fn::weapons::BSP_BotApproachTorpedo_Update + 0x9AA);
    fpu.push(memory<float>(eax));
    memory<float>(esp + 0x60) = float(fpu.pop());
    ecx = esp + 0x80;
    fpu.push(memory<float>(eax + 8));
    memory<float>(esp + 0x64) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x60));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x40));
    memory<float>(esp + 0x80) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x64));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x44));
    memory<float>(esp + 0x84) = float(fpu.pop());
    enter(c, esp, game::exe::fn::other::BSP_Vector2f_LengthWithCutoff, game::exe::fn::weapons::BSP_BotApproachTorpedo_Update + 0x9E1);  // Vector2f_LengthWithCutoff
    fpu.push(memory<float>(esi + 0x8C));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9D3E17;
    setLow(eax, 1);
    memory<u8>(esi + 0x131) = u8(memory<u8>(esi + 0x131) & u8(eax));
    goto at9D3E28;
at9D3E17:
    setLow(eax, 0);
at9D3E19:
    memory<u8>(esi + 0x131) = u8(memory<u8>(esi + 0x131) & u8(eax));
    goto at9D3E28;
at9D3E21:
    memory<u8>(esi + 0x131) = u8(0);
at9D3E28:
    fpu.push(memory<float>(esi + 0x134));
    edi = pop(c);
    fpu[0] = fpu.add(fpu[0], memory<float>(ebp + 8));
    memory<float>(esi + 0x134) = float(fpu.pop());
    esi = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 8; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::weapons::BSP_BotApproachTorpedo_Update), "lanec_ai", "BotApproachTorpedo_Update", enter_9D3420},
};
const bool installed = install(rows);
}  // namespace
}
