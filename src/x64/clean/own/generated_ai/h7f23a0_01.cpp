// by hand: fix_ai, 15.12.2026; the judge: proven
#include "h7f23a0_calls.h"
#include "../auto/plain_support.h"

namespace game::h7f23a0 {
namespace {
// 7F23A0
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list); moved to tools/_retired/laneF_gen
void enter_7F23A0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    esp -= 0xB0u;
    push(c, ebx);
    ebx = memory<u32>(esp + 0xB8);
    { const u32 result = u32(ebx); zero = result == 0; }
    push(c, esi);
    esi = ecx;
    if (zero) goto at7F28F5;
    ecx = memory<u32>(esi + 0x3D0);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x50);
    push(c, ebp);
    push(c, edi);
    enter(c, esp, edx, game::exe::fn::planes::placeInFormation + 0x28);
    ebp = memory<u32>(esp + 0xC8);
    memory<float>(ebp + 0xC) = float(fpu.pop());
    eax = memory<u32>(esi + 0x3D0);
    fpu.push(memory<float>(eax + 0xC70));
    push(c, 0x10u);
    memory<float>(ebp + 0x10) = float(fpu.pop());
    ecx = memory<u32>(esi + 0x3D0);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    enter(c, esp, eax, game::exe::fn::planes::placeInFormation + 0x50);
    if (u8(eax) != 0) goto at7F2460;
    ecx = memory<u32>(esi + 0x3D0);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 0x14u);
    enter(c, esp, eax, game::exe::fn::planes::placeInFormation + 0x63);
    if (u8(eax) != 0) goto at7F2460;
    enter(c, esp, game::exe::fn::settings::tuning, game::exe::fn::planes::placeInFormation + 0x6C);  // GameTuning_GetSingleton
    { const u32 bits = memory<u32>(eax + 0x3D0); x0 = {}; x0.u[0] = bits; }
    edi = memory<u32>(esi + 0x3D0);
    eax += 0x3D0u;
    { const u8 left = memory<u8>(edi + 0xC8), right = 0, result = u8(left - right); zero = result == 0; }
    memory<u32>(esp + 0x34) = x0.u[0];
    { const u32 bits = memory<u32>(eax + 4); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x38) = x0.u[0];
    { const u32 bits = memory<u32>(eax + 8); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x3C) = x0.u[0];
    if (!zero) goto at7F244B;
    ecx = edi;
    enter(c, esp, game::exe::fn::entity::refreshWorld, game::exe::fn::planes::placeInFormation + 0xAB);  // EntityPose_RefreshWorld
at7F244B:
    edi += 0xCCu;
    push(c, edi);
    ecx = esp + 0x44;
    enter(c, esp, game::exe::fn::other::BSP_Matrix_Copy4x4X87, game::exe::fn::planes::placeInFormation + 0xBB);  // Matrix_Copy4x4X87
    goto at7F250E;
at7F2460:
    enter(c, esp, game::exe::fn::settings::tuning, game::exe::fn::planes::placeInFormation + 0xC5);  // GameTuning_GetSingleton
    { const u32 bits = memory<u32>(eax + 0x3DC); x0 = {}; x0.u[0] = bits; }
    ecx = memory<u32>(esi + 0x3D0);
    edx = memory<u32>(ecx);
    eax += 0x3DCu;
    memory<u32>(esp + 0x34) = x0.u[0];
    { const u32 bits = memory<u32>(eax + 4); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x38) = x0.u[0];
    { const u32 bits = memory<u32>(eax + 8); x0 = {}; x0.u[0] = bits; }
    eax = memory<u32>(edx + 0x50);
    memory<u32>(esp + 0x3C) = x0.u[0];
    enter(c, esp, eax, game::exe::fn::planes::placeInFormation + 0xFB);
    fpu[0] = -fpu[0];
    fpu[0] = -fpu[0];
    edx = esp + 0x14;
    ecx = esp + 0x40;
    memory<float>(esp + 0x14) = float(fpu.pop());
    enter(c, esp, game::exe::fn::matrix::buildRotationY, game::exe::fn::planes::placeInFormation + 0x110);  // Matrix_BuildRotationY
    push(c, eax);
    ecx = esp + 0x84;
    enter(c, esp, game::exe::fn::other::BSP_Matrix_Copy4x4X87, game::exe::fn::planes::placeInFormation + 0x11D);  // Matrix_Copy4x4X87
    ecx = esp + 0x80;
    push(c, ecx);
    ecx = esp + 0x44;
    enter(c, esp, game::exe::fn::other::BSP_Matrix_Copy4x4X87, game::exe::fn::planes::placeInFormation + 0x12E);  // Matrix_Copy4x4X87
    edi = memory<u32>(esi + 0x3D0);
    if (memory<u8>(edi + 0xC8) != 0) goto at7F24E4;
    ecx = edi;
    enter(c, esp, game::exe::fn::entity::refreshWorld, game::exe::fn::planes::placeInFormation + 0x144);  // EntityPose_RefreshWorld
at7F24E4:
    { const u32 bits = memory<u32>(edi + 0xFC); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x70) = x0.u[0];
    { const u32 bits = memory<u32>(edi + 0x100); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x74) = x0.u[0];
    { const u32 bits = memory<u32>(edi + 0x104); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x78) = x0.u[0];
at7F250E:
    edx = memory<u32>(esi + 0x35C);
    fpu.push(memory<float>(edx + 0xA4));
    { const u32 bits = memory<u32>(esp + 0x34); x0 = {}; x0.u[0] = bits; }
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D049A8));
    memory<u32>(esp + 0x30) = x0.u[0];
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x14));
    fpu.push(memory<float>(esp + 0x34));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto at7F254A;
    { const u32 bits = memory<u32>(esp + 0x14); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x30) = x0.u[0];
at7F254A:
    eax = ebx + 1;
    edx = u32(s32(eax) >> 31);
    eax -= edx;
    eax = u32(s32(eax) >> 1);
    memory<u32>(esp + 0x14) = eax;
    eax = memory<u32>(esi + 0x3E4);
    eax += 0xFFFFFFFFu;
    setLow(ebx, 0);
    { const u32 left = eax, right = 4, result = u32(left - right); carry = left < right; zero = result == 0; }
    memory<u8>(esp + 0x1B) = u8(0);
    if (!carry && !zero) goto at7F2853;
    switch (eax) {
    case 0: goto at7F2576;
    case 1: goto at7F25BD;
    case 2: goto at7F2739;
    case 3: goto at7F26AD;
    case 4: goto at7F2838;
    default: x32::trap(c, game::exe::fn::planes::placeInFormation + 0x1CF); return;
    }
at7F2576:
    fpu.push(memory<s32>(esp + 0x14));
    memory<float>(esp + 0x20) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x3E8));
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x20));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x3C));
    fpu.push(memory<float>(esp + 0x14));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x2C) = float(fpu.pop());
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x30));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    memory<float>(esp + 0x24) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x38));
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu[1] = fpu.mul(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x28) = float(fpu.pop());
    goto at7F2853;
at7F25BD:
    fpu.push(memory<s32>(esp + 0x14));
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    esi += 0x3E8u;
    edx = esi;
    ecx = esp + 0x1C;
    memory<float>(esp + 0x20) = float(fpu.pop());
    memory<u32>(esp + 0x1C) = x0.u[0];
    enter(c, esp, game::exe::fn::other::BSP_Math_MaxFloatByRef, game::exe::fn::planes::placeInFormation + 0x244);  // Math_MaxFloatByRef
    fpu.push(1.0);
    { const double copy = fpu[0]; fpu.push(copy); }
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE74F8); x0 = {}; x0.u[0] = bits; }
    fpu[2] = fpu.div(fpu[0], fpu[2]); fpu.drop();
    edx = esp + 0x1C;
    ecx = esp + 0x10;
    memory<u32>(esp + 0x10) = x0.u[0];
    fpu.push(memory<float>(esp + 0x20));
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x3C));
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x2C) = float(fpu.pop());
    fpu.push(memory<float>(esi));
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x14));
    fpu[0] = fpu.sub(fpu[0], fpu[1]);
    fpu[0] = fpu.add(fpu[0], fpu[0]);
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x1C) = float(fpu.pop());
    enter(c, esp, game::exe::fn::other::BSP_Math_MaxFloatByRef, game::exe::fn::planes::placeInFormation + 0x289);  // Math_MaxFloatByRef
    fpu.push(memory<float>(esp + 0x20));
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x30));
    fpu[1] = fpu.mul(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x24) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x14));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CEC160));
    fpu[0] = fpu.sub(memory<double>(game::exe::var::rdata::rdata_D05AC8), fpu[0]);
at7F2647:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    memory<float>(esp + 0x10) = float(fpu.pop());
    edx = esp + 0x10;
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = x0.u[0];
    enter(c, esp, game::exe::fn::other::BSP_Math_MinFloatByRef, game::exe::fn::planes::placeInFormation + 0x2C6);  // Math_MinFloatByRef
    memory<float>(esp + 0x10) = float(fpu.pop());
    x0 = {};
    edx = esp + 0x10;
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = x0.u[0];
    enter(c, esp, game::exe::fn::other::BSP_Math_MaxFloatByRef, game::exe::fn::planes::placeInFormation + 0x2E0);  // Math_MaxFloatByRef
    fpu.push(memory<float>(esp + 0x20));
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x38));
    fpu[1] = fpu.mul(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x28) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x14));
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE3D10));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at7F2853;
    setLow(ebx, 1);
    memory<u8>(esp + 0x1B) = u8(u8(ebx));
    goto at7F2853;
at7F26AD:
    fpu.push(memory<float>(esi + 0x3E8));
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE7804); x0 = {}; x0.u[0] = bits; }
    memory<float>(esp + 0x10) = float(fpu.pop());
    edx = esp + 0x10;
    fpu.push(memory<s32>(esp + 0x14));
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = x0.u[0];
    memory<float>(esp + 0x20) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE3D40));
    fpu[1] = fpu.mul(fpu[1], fpu[0]);
    std::swap(fpu[0], fpu[1]);
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3D10));
    fpu.push(memory<float>(esp + 0x20));
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x3C));
    fpu[1] = fpu.mul(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x2C) = float(fpu.pop());
    fpu.push(1.0);
    fpu[2] = fpu.sub(fpu[2], fpu[0]);
    std::swap(fpu[0], fpu[2]);
    fpu[1] = fpu.mul(fpu[1], fpu[0]); fpu.drop();
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x10) = float(fpu.pop());
    enter(c, esp, game::exe::fn::other::BSP_Math_MaxFloatByRef, game::exe::fn::planes::placeInFormation + 0x36C);  // Math_MaxFloatByRef
    fpu.push(memory<float>(esp + 0x20));
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x30));
    fpu[1] = fpu.mul(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x24) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x3E8));
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x14));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D045F0));
    fpu[0] = fpu.sub(memory<double>(game::exe::var::rdata::rdata_D08B20), fpu[0]);
    goto at7F2647;
at7F2739:
    enter(c, esp, game::exe::fn::settings::tuning, game::exe::fn::planes::placeInFormation + 0x39E);  // GameTuning_GetSingleton
    fpu.push(memory<float>(esi + 0x3E8));
    if (memory<u8>(eax + 0x3E8) == 0) goto at7F27DE;
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu.push(1.0);
    fpu[1] = fpu.sub(fpu[0], fpu[1]); fpu.drop();
    fpu.push(memory<s32>(esp + 0xC4));
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<s32>(esp + 0x14));
    memory<float>(esp + 0x20) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu.push(memory<float>(esp + 0x30));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE6618));
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    fpu[0] = fpu.mul(fpu[0], fpu[3]);
    fpu.push(memory<float>(esp + 0x20));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[2]);
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    fpu[0] = fpu.mul(fpu[0], fpu[5]);
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x24) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x3C));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[2]);
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3D40));
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    goto at7F2824;
at7F27DE:
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<s32>(esp + 0x14));
    memory<float>(esp + 0x20) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CEFFA0));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3DC8));
    fpu.push(memory<float>(esp + 0x20));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x30));
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x24) = float(fpu.pop());
    std::swap(fpu[0], fpu[1]);
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A348));
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CEC9D8));
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x3C));
    fpu[1] = fpu.mul(fpu[1], fpu[0]); fpu.drop();
at7F2824:
    memory<float>(esp + 0x2C) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x38));
    fpu[0] = fpu.mul(fpu[0], memory<float>(esi + 0x3E8));
    memory<float>(esp + 0x28) = float(fpu.pop());
    goto at7F2853;
at7F2838:
    fpu.push(memory<s32>(esp + 0x14));
    x0 = {};
    memory<u32>(esp + 0x2C) = x0.u[0];
    memory<u32>(esp + 0x28) = x0.u[0];
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x30));
    memory<float>(esp + 0x24) = float(fpu.pop());
at7F2853:
    if ((memory<u8>(esp + 0xC4) & 1) == 0) goto at7F28BF;
    { const u8 result = u8(u8(ebx)); zero = result == 0; }
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x0 = {}; x0.u[0] = bits; }
    x0.f[0] -= memory<float>(esp + 0x24);
    memory<u32>(esp + 0x24) = x0.u[0];
    if (!zero) goto at7F2896;
    enter(c, esp, game::exe::fn::settings::tuning, game::exe::fn::planes::placeInFormation + 0x4DA);  // GameTuning_GetSingleton
    if (memory<u8>(eax + 0x3E9) != u8(ebx)) goto at7F2896;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x0 = {}; x0.u[0] = bits; }
    x0.f[0] -= memory<float>(esp + 0x28);
    memory<u32>(esp + 0x28) = x0.u[0];
at7F2896:
    if (memory<u8>(esp + 0x1B) != 0) goto at7F28BF;
    enter(c, esp, game::exe::fn::settings::tuning, game::exe::fn::planes::placeInFormation + 0x502);  // GameTuning_GetSingleton
    if (memory<u8>(eax + 0x3E8) != 0) goto at7F28BF;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x0 = {}; x0.u[0] = bits; }
    x0.f[0] -= memory<float>(esp + 0x2C);
    memory<u32>(esp + 0x2C) = x0.u[0];
at7F28BF:
    eax = esp + 0x40;
    push(c, eax);
    ecx = esp + 0x38;
    push(c, ecx);
    ecx = esp + 0x2C;
    enter(c, esp, game::exe::fn::ship::showImpact, game::exe::fn::planes::placeInFormation + 0x532);  // Vector3f_TransformAffinePoint
    { const u32 bits = memory<u32>(esp + 0x34); x0 = {}; x0.u[0] = bits; }
    memory<u32>(ebp) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x38); x0 = {}; x0.u[0] = bits; }
    memory<u32>(ebp + 4) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x3C); x0 = {}; x0.u[0] = bits; }
    edi = pop(c);
    memory<u32>(ebp + 8) = x0.u[0];
    ebp = pop(c);
at7F28F5:
    esi = pop(c);
    ebx = pop(c);
    esp += 0xB0u;
    c.esp = esp + 0xC; return;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::planes::placeInFormation), "auto_ai", "PlaneSquadron_FormationStationPoint", enter_7F23A0},
};
const bool installed = install(rows);
}  // namespace
}
