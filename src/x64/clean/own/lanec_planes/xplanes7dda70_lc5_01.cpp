// xplanes7dda70_lc5_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xplanes7dda70_lc5_calls.h"
#include "../auto/plain_support.h"

namespace game::xplanes7dda70_lc5 {
namespace {
// 7DF4F0
// to be polished: plain form, because: plain form asked for
void enter_7DF4F0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1], &x2 = c.x[2], &x3 = c.x[3];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    push(c, ebp);
    ebp = esp;
    esp &= 0xFFFFFFF8u;
    esp -= 0x284u;
    push(c, ebx);
    push(c, esi);
    esi = ecx;
    ebx = memory<u32>(esi + 4);
    { const u32 result = u32(ebx); zero = result == 0; }
    push(c, edi);
    memory<u32>(esp + 0xA4) = esi;
    if (zero) goto at7DF517;
    ebx += u32(-784);
    goto at7DF519;
at7DF517:
    ebx = 0;
at7DF519:
    eax = memory<u32>(ebx + 0x72C);
    edx = memory<u32>(eax + 0x38);
    ecx = ebx + 0x72C;
    enter(c, esp, edx, game::exe::fn::planes::BSP_PlaneNeighbours_InsertCollisionBands + 0x3A);
    if (u8(eax) != 0) goto at7DF53B;
    if (memory<u32>(ebx + 0x900) != 6) goto at7E0736;
at7DF53B:
    if (memory<u32>(esi + 0x34) == 0) goto at7E0736;
    eax = memory<u32>(ebx + 0x538);
    ecx = memory<u32>(eax + 0x50);
    fpu.push(memory<float>(ecx + 0x2C));
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x0 = {}; x0.u[0] = bits; }
    x0.f[0] -= memory<float>(ecx + 0x28);
    fpu[0] = -fpu[0];
    ecx += 0x28u;
    memory<float>(esp + 0x30) = float(fpu.pop());
    fpu.push(memory<float>(ecx + 0x10));
    memory<u32>(esp + 0x64) = x0.u[0];
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x30));
    fpu.push(memory<float>(esp + 0x10));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at7DF58A;
    { const u32 bits = memory<u32>(esp + 0x10); x1 = {}; x1.u[0] = bits; }
    goto at7DF590;
at7DF58A:
    { const u32 bits = memory<u32>(esp + 0x30); x1 = {}; x1.u[0] = bits; }
at7DF590:
    fpu.push(memory<float>(ecx + 0xC));
    memory<u32>(esp + 0x30) = x1.u[0];
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x64));
    fpu.push(memory<float>(esp + 0x10));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at7DF5B1;
    { const u32 bits = memory<u32>(esp + 0x10); x0 = {}; x0.u[0] = bits; }
at7DF5B1:
    { const u8 left = memory<u8>(ebx + 0xC8), right = 0, result = u8(left - right); zero = result == 0; }
    memory<u32>(esp + 0x10) = x0.u[0];
    fpu.push(memory<float>(esp + 0x10));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CEC160));
    memory<float>(esp + 0x190) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x30));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3D78));
    memory<float>(esp + 0x194) = float(fpu.pop());
    if (!zero) goto at7DF5E9;
    ecx = ebx;
    enter(c, esp, game::exe::fn::entity::refreshWorld, game::exe::fn::planes::BSP_PlaneNeighbours_InsertCollisionBands + 0xF9);  // EntityPose_RefreshWorld
at7DF5E9:
    { const u32 bits = memory<u32>(ebx + 0xFC); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x80) = x0.u[0];
    { const u32 bits = memory<u32>(ebx + 0x100); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x84) = x0.u[0];
    { const u32 bits = memory<u32>(ebx + 0x104); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x88) = x0.u[0];
    edx = memory<u32>(ebx);
    edx = memory<u32>(edx + 0x34);
    eax = esp + 0x8C;
    push(c, eax);
    ecx = ebx;
    enter(c, esp, edx, game::exe::fn::planes::BSP_PlaneNeighbours_InsertCollisionBands + 0x13D);
    { const u32 bits = memory<u32>(ebx + 0xB04); x0 = {}; x0.u[0] = bits; }
    eax = memory<u32>(ebx);
    edx = memory<u32>(eax + 0x38);
    memory<u32>(esp + 0x68) = x0.u[0];
    { const u32 bits = memory<u32>(ebx + 0xB08); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x6C) = x0.u[0];
    { const u32 bits = memory<u32>(ebx + 0xB0C); x0 = {}; x0.u[0] = bits; }
    ecx = ebx;
    memory<u32>(esp + 0x70) = x0.u[0];
    enter(c, esp, edx, game::exe::fn::planes::BSP_PlaneNeighbours_InsertCollisionBands + 0x170);
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE38B8));
    fpu.push(memory<float>(esp + 0x10));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at7DF931;
    ecx = esp + 0x68;
    enter(c, esp, game::exe::fn::math::length, game::exe::fn::planes::BSP_PlaneNeighbours_InsertCollisionBands + 0x191);  // Vector3_LengthFloatThreshold
    fpu[0] = fpu.div(fpu[0], memory<float>(esp + 0x10));
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A3A0));
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at7DF931;
    fpu.push(memory<float>(esp + 0x8C));
    edx = esp + 0x34;
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x68));
    ecx = esp + 0xC4;
    memory<float>(esp + 0x74) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x90));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x6C));
    memory<float>(esp + 0x78) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x94));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x70));
    memory<float>(esp + 0x7C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x74));
    memory<float>(esp + 0x34) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x78));
    memory<float>(esp + 0x38) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x7C));
    memory<float>(esp + 0x3C) = float(fpu.pop());
    enter(c, esp, game::exe::fn::other::BSP_Vector3f_Normalize, game::exe::fn::planes::BSP_PlaneNeighbours_InsertCollisionBands + 0x1FC);  // Vector3f_Normalize
    { const u8 left = memory<u8>(ebx + 0xC8), right = 0, result = u8(left - right); zero = result == 0; }
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x34) = x0.u[0];
    { const u32 bits = memory<u32>(eax + 4); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x38) = x0.u[0];
    { const u32 bits = memory<u32>(eax + 8); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x3C) = x0.u[0];
    if (!zero) goto at7DF71C;
    ecx = ebx;
    enter(c, esp, game::exe::fn::entity::refreshWorld, game::exe::fn::planes::BSP_PlaneNeighbours_InsertCollisionBands + 0x22C);  // EntityPose_RefreshWorld
at7DF71C:
    { const u32 bits = memory<u32>(ebx + 0xCC); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x40) = x0.u[0];
    { const u32 bits = memory<u32>(ebx + 0xD0); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x44) = x0.u[0];
    { const u32 bits = memory<u32>(ebx + 0xD4); x0 = {}; x0.u[0] = bits; }
    edx = esp + 0x40;
    ecx = esp + 0xC4;
    memory<u32>(esp + 0x48) = x0.u[0];
    enter(c, esp, game::exe::fn::other::BSP_Vector3f_Normalize, game::exe::fn::planes::BSP_PlaneNeighbours_InsertCollisionBands + 0x266);  // Vector3f_Normalize
    fpu.push(memory<float>(eax));
    memory<float>(esp + 0x40) = float(fpu.pop());
    fpu.push(memory<float>(eax + 4));
    memory<float>(esp + 0x44) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    memory<float>(esp + 0x48) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x44));
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x38));
    fpu.push(memory<float>(esp + 0x40));
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x34));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    fpu.push(memory<float>(esp + 0x48));
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x3C));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x2C) = float(fpu.pop());
    fpu.push(0.0);
    fpu.push(memory<float>(esp + 0x2C));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at7DF79E;
    { const u32 bits = memory<u32>(esp + 0x2C); x0 = {}; x0.u[0] = bits; }
    goto at7DF7AC;
at7DF79E:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x0 = {}; x0.u[0] = bits; }
    x0.f[0] -= memory<float>(esp + 0x2C);
at7DF7AC:
    memory<u32>(esp + 0x10) = x0.u[0];
    fpu.push(memory<float>(esp + 0x10));
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CED5D0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at7DF927;
    x0 = {};
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x1 = {}; x1.u[0] = bits; }
    eax = esp + 0x1F0;
    push(c, eax);
    ecx = esp + 0xE4;
    memory<u32>(esp + 0x1F4) = x1.u[0];
    memory<u32>(esp + 0x1F8) = x0.u[0];
    memory<u32>(esp + 0x1FC) = x0.u[0];
    memory<u32>(esp + 0x200) = x0.u[0];
    memory<u32>(esp + 0x204) = x0.u[0];
    memory<u32>(esp + 0x208) = x1.u[0];
    memory<u32>(esp + 0x20C) = x0.u[0];
    memory<u32>(esp + 0x210) = x0.u[0];
    memory<u32>(esp + 0x214) = x0.u[0];
    memory<u32>(esp + 0x218) = x0.u[0];
    memory<u32>(esp + 0x21C) = x1.u[0];
    memory<u32>(esp + 0x220) = x0.u[0];
    memory<u32>(esp + 0x224) = x0.u[0];
    memory<u32>(esp + 0x228) = x0.u[0];
    memory<u32>(esp + 0x22C) = x0.u[0];
    memory<u32>(esp + 0x230) = x1.u[0];
    enter(c, esp, game::exe::fn::other::BSP_Matrix_Copy4x4X87, game::exe::fn::planes::BSP_PlaneNeighbours_InsertCollisionBands + 0x385);  // Matrix_Copy4x4X87
    { const u32 bits = memory<u32>(esp + 0x34); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x100) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x38); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x104) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x3C); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x108) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x40); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xE0) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x44); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xE4) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x48); x0 = {}; x0.u[0] = bits; }
    ecx = esp + 0xE0;
    memory<u32>(esp + 0xE8) = x0.u[0];
    enter(c, esp, game::exe::fn::other::BSP_Matrix_OrthonormalizeFromRowZ, game::exe::fn::planes::BSP_PlaneNeighbours_InsertCollisionBands + 0x3EB);  // Matrix_OrthonormalizeFromRowZ
    { const u32 bits = memory<u32>(esp + 0x80); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x110) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x84); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x114) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x88); x0 = {}; x0.u[0] = bits; }
    edx = esp + 0xE0;
    ecx = esp + 0x1F0;
    memory<u32>(esp + 0x118) = x0.u[0];
    enter(c, esp, game::exe::fn::cameraInput::inverse, game::exe::fn::planes::BSP_PlaneNeighbours_InsertCollisionBands + 0x434);  // Matrix4f_InvertGeneral
    push(c, eax);
    goto at7DF960;
at7DF927:
    ecx = ebx;
    enter(c, esp, game::exe::fn::entity::inverseOf, game::exe::fn::planes::BSP_PlaneNeighbours_InsertCollisionBands + 0x43E);  // EntityPose_GetDerivedAffineInverse
    push(c, eax);
    goto at7DF960;
at7DF931:
    if (memory<u8>(ebx + 0x10C) != 0) goto at7DF959;
    ecx = ebx;
    enter(c, esp, game::exe::fn::entity::refreshWorld, game::exe::fn::planes::BSP_PlaneNeighbours_InsertCollisionBands + 0x451);  // EntityPose_RefreshWorld
    edx = ebx + 0xCC;
    ecx = ebx + 0x110;
    memory<u8>(ebx + 0x10C) = u8(1);
    enter(c, esp, game::exe::fn::math::invertAffine, game::exe::fn::planes::BSP_PlaneNeighbours_InsertCollisionBands + 0x469);  // Matrix_BuildOrthogonalScaledAffineInverse
at7DF959:
    ecx = ebx + 0x110;
    push(c, ecx);
at7DF960:
    ecx = esp + 0xE4;
    enter(c, esp, game::exe::fn::other::BSP_Matrix_Copy4x4X87, game::exe::fn::planes::BSP_PlaneNeighbours_InsertCollisionBands + 0x47C);  // Matrix_Copy4x4X87
    eax = memory<u32>(esi + 0x30);
    edx = memory<u32>(esi + 0x34);
    ecx = eax;
    edx = ecx + edx * 4;
    { const u32 left = eax, right = edx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x64) = eax;
    if (zero) goto at7E0736;
at7DF983:
    esi = memory<u32>(eax);
    { const u32 result = u32(esi); zero = result == 0; }
    edi = memory<u32>(ebp + 8);
    if (zero) goto at7E0713;
    if (esi == memory<u32>(edi + 0x260)) goto at7E0713;
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x5C);
    push(c, 0xFu);
    ecx = esi;
    enter(c, esp, edx, game::exe::fn::planes::BSP_PlaneNeighbours_InsertCollisionBands + 0x4B7);
    if (u8(eax) == 0) goto at7DFE8A;
    if (memory<u8>(esi + 0xC8) != 0) goto at7DF9BF;
    ecx = esi;
    enter(c, esp, game::exe::fn::entity::refreshWorld, game::exe::fn::planes::BSP_PlaneNeighbours_InsertCollisionBands + 0x4CF);  // EntityPose_RefreshWorld
at7DF9BF:
    { const u32 bits = memory<u32>(esi + 0xFC); x0 = {}; x0.u[0] = bits; }
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x34);
    memory<u32>(esp + 0x68) = x0.u[0];
    { const u32 bits = memory<u32>(esi + 0x100); x0 = {}; x0.u[0] = bits; }
    ecx = esp + 0x58;
    memory<u32>(esp + 0x6C) = x0.u[0];
    { const u32 bits = memory<u32>(esi + 0x104); x0 = {}; x0.u[0] = bits; }
    push(c, ecx);
    ecx = esi;
    memory<u32>(esp + 0x74) = x0.u[0];
    enter(c, esp, edx, game::exe::fn::planes::BSP_PlaneNeighbours_InsertCollisionBands + 0x507);
    fpu.push(memory<float>(esp + 0x58));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x8C));
    eax = esp + 0xE0;
    push(c, eax);
    ecx = esp + 0x38;
    memory<float>(esp + 0x5C) = float(fpu.pop());
    push(c, ecx);
    fpu.push(memory<float>(esp + 0x64));
    ecx = esp + 0x70;
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x98));
    memory<float>(esp + 0x64) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x68));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x9C));
    memory<float>(esp + 0x68) = float(fpu.pop());
    enter(c, esp, game::exe::fn::ship::showImpact, game::exe::fn::planes::BSP_PlaneNeighbours_InsertCollisionBands + 0x54A);  // Vector3f_TransformAffinePoint
    { const u32 bits = memory<u32>(esp + 0x34); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x68) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x38); x0 = {}; x0.u[0] = bits; }
    push(c, 0);
    edx = esp + 0xE4;
    memory<u32>(esp + 0x70) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x40); x0 = {}; x0.u[0] = bits; }
    push(c, edx);
    edx = esp + 0x60;
    ecx = esp + 0x238;
    memory<u32>(esp + 0x78) = x0.u[0];
    enter(c, esp, game::exe::fn::entity::intoWorld, game::exe::fn::planes::BSP_PlaneNeighbours_InsertCollisionBands + 0x588);  // Vector3f_TransformDirectionOptionalNormalize
    fpu.push(memory<float>(eax));
    memory<float>(esp + 0x58) = float(fpu.pop());
    fpu.push(memory<float>(eax + 4));
    memory<float>(esp + 0x5C) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    memory<float>(esp + 0x60) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x34));
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x58));
    fpu.push(memory<float>(esp + 0x38));
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x5C));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    fpu.push(memory<float>(esp + 0x3C));
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x60));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu.push(0.0);
    fpu.push(memory<float>(esp + 0xC));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); } fpu.drop();
     fpu.drop();
    if (!carry) goto at7E0713;
    ecx = esp + 0x68;
    enter(c, esp, game::exe::fn::math::length, game::exe::fn::planes::BSP_PlaneNeighbours_InsertCollisionBands + 0x5D5);  // Vector3_LengthFloatThreshold
    memory<float>(esp + 0x18) = float(fpu.pop());
    eax = memory<u32>(esi + 0x538);
    fpu.push(memory<float>(eax + 0x500));
    ecx = memory<u32>(ebx + 0x538);
    fpu[0] = fpu.add(fpu[0], memory<float>(ecx + 0x500));
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE5444); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xBC) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3958); x0 = {}; x0.u[0] = bits; }
    ecx = esp + 0x58;
    memory<float>(esp + 0x20) = float(fpu.pop());
    memory<u32>(esp + 0xC0) = x0.u[0];
    enter(c, esp, game::exe::fn::math::length, game::exe::fn::planes::BSP_PlaneNeighbours_InsertCollisionBands + 0x620);  // Vector3_LengthFloatThreshold
    memory<float>(esp + 0x10) = float(fpu.pop());
    edx = esp + 0xBC;
    push(c, edx);
    edx = esp + 0xC4;
    ecx = esp + 0x14;
    enter(c, esp, game::exe::fn::other::BSP_Math_ClampFloatByRef, game::exe::fn::planes::BSP_PlaneNeighbours_InsertCollisionBands + 0x63C);  // Math_ClampFloatByRef
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x20));
    fpu.push(memory<float>(esp + 0x18));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu.push(memory<float>(esp + 0x10));
    if (carry || zero) goto at7DFB66;
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A268));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (!carry && !zero) goto at7E070D;
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[0] = fpu.sub(fpu[0], fpu[3]);
    fpu[0] = fpu.div(fpu[0], fpu[1]);
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A370));
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto at7E070D;
at7DFB66:
    { const u32 bits = memory<u32>(esp + 0x34); x0 = {}; x0.u[0] = bits; }
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[2]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    memory<u32>(esp + 0x40) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x38); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x44) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x3C); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x48) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x18); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x2C) = x0.u[0];
    x0 = {};
    memory<u32>(esp + 0x30) = x0.u[0];
    if (carry || zero) goto at7DFC32;
    fpu[1] = fpu[0]; fpu.drop();
    ecx = esp + 0x40;
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[1] = fpu.mul(fpu[1], fpu[0]); fpu.drop();
    fpu[0] = fpu.div(memory<float>(esp + 0xC), fpu[0]);
    fpu[0] = -fpu[0];
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x58));
    fpu.push(memory<float>(esp + 0xC));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0xB0) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x5C));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    memory<float>(esp + 0xB4) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x60));
    memory<float>(esp + 0xB8) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0xB0));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x34));
    memory<float>(esp + 0x40) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0xB4));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x38));
    memory<float>(esp + 0x44) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0xB8));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x3C));
    memory<float>(esp + 0x48) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::length, game::exe::fn::planes::BSP_PlaneNeighbours_InsertCollisionBands + 0x72C);  // Vector3_LengthFloatThreshold
    { const u32 bits = memory<u32>(esp + 0xC); x0 = {}; x0.u[0] = bits; }
    memory<float>(esp + 0x2C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x20));
    memory<u32>(esp + 0x30) = x0.u[0];
    goto at7DFC34;
at7DFC32:
     fpu.drop();
at7DFC34:
    fpu[0] = fpu.div(memory<float>(esp + 0x2C), fpu[0]);
    esp -= 0x14u;
    memory<float>(esp + 0x20) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x20));
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(0.0);
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D06BB4));
    memory<float>(esp + 8) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CF29A8));
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE74F8));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::rampThroughTwo, game::exe::fn::planes::BSP_PlaneNeighbours_InsertCollisionBands + 0x77F);  // Math_InterpolateClamped
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x30));
    esp -= 0x14u;
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(0.0);
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3850));
    memory<float>(esp + 8) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D06BB4));
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3800));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::rampThroughTwo, game::exe::fn::planes::BSP_PlaneNeighbours_InsertCollisionBands + 0x7B6);  // Math_InterpolateClamped
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0xC));
    x0 = {};
    { const double left = x0.f[0], right = memory<float>(esp + 0x3C); carry = !(left >= right); zero = sameOrUnordered(left, right); }
    memory<float>(esp + 0xC) = float(fpu.pop());
    if (carry || zero) goto at7DFCC6;
    fpu.push(memory<float>(esp + 0xC));
    fpu[0] = fpu.sub(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A280));
    memory<float>(esp + 0xC) = float(fpu.pop());
at7DFCC6:
    { const u32 bits = memory<u32>(esp + 0xC); x1 = {}; x1.u[0] = bits; }
    if (!(x1.f[0] > x0.f[0])) goto at7E0713;
    fpu.push(memory<float>(esp + 0x2C));
    fpu.push(memory<float>(esp + 0x20));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (carry || zero) goto at7DFCF3;
    { const u32 bits = memory<u32>(esp + 0x20); x1 = {}; x1.u[0] = bits; }
     fpu.drop();
    memory<u32>(esp + 0x2C) = x1.u[0];
    fpu.push(memory<float>(esp + 0x2C));
at7DFCF3:
    fpu.push(memory<float>(esp + 0x40));
    fpu[0] = fpu.div(fpu[0], fpu[1]);
    memory<float>(esp + 0x40) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x44));
    fpu[0] = fpu.div(fpu[0], fpu[1]);
    memory<float>(esp + 0x44) = float(fpu.pop());
    fpu[0] = fpu.div(memory<float>(esp + 0x48), fpu[0]);
    memory<float>(esp + 0x48) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x40));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu.push(memory<float>(esp + 0xC));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x1C) = float(fpu.pop());
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x44));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.sub(fpu[0], fpu[2]);
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x20) = float(fpu.pop());
    fpu.push(0.0);
    fpu.push(memory<float>(esp + 0x1C));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (!carry && !zero) goto at7DFD64;
    if (x0.f[0] > memory<float>(esp + 0xC)) goto at7DFD64;
    if (!(x0.f[0] >= memory<float>(esp + 0x18))) goto at7DFD86;
    { const u32 bits = memory<u32>(esp + 0x20); x1 = {}; x1.u[0] = bits; }
    if (!(x1.f[0] >= x0.f[0])) goto at7DFD86;
at7DFD64:
    fpu.push(memory<float>(esp + 0xC));
    esp -= 8;
    memory<float>(esp + 4) = float(fpu.pop());
    ecx = edi + 4;
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::planes::BSP_PilotAvoidBands_Insert, game::exe::fn::planes::BSP_PlaneNeighbours_InsertCollisionBands + 0x88A);  // PilotAvoidBands_Insert
    memory<u32>(edi + 0x26C) |= 2;
    x0 = {};
    goto at7DFD88;
at7DFD86:
     fpu.drop();
at7DFD88:
    { const u32 bits = memory<u32>(esp + 0x18); x1 = {}; x1.u[0] = bits; }
    if (x1.f[0] > x0.f[0]) goto at7DFDAC;
    if (x0.f[0] > memory<float>(esp + 0x20)) goto at7DFDAC;
    if (!(x0.f[0] >= memory<float>(esp + 0x1C))) goto at7DFDD3;
    { const u32 bits = memory<u32>(esp + 0xC); x1 = {}; x1.u[0] = bits; }
    if (!(x1.f[0] >= x0.f[0])) goto at7DFDD3;
at7DFDAC:
    fpu.push(memory<float>(esp + 0x20));
    esp -= 8;
    memory<float>(esp + 4) = float(fpu.pop());
    ecx = edi + 0xCC;
    fpu.push(memory<float>(esp + 0x20));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::planes::BSP_PilotAvoidBands_Insert, game::exe::fn::planes::BSP_PlaneNeighbours_InsertCollisionBands + 0x8D9);  // PilotAvoidBands_Insert
    memory<u32>(edi + 0x26C) |= 2;
    x0 = {};
at7DFDD3:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D06888); x1 = {}; x1.u[0] = bits; }
    { const u32 bits = memory<u32>(esp + 0xC); x2 = {}; x2.u[0] = bits; }
    if (!(x2.f[0] > x1.f[0])) goto at7E0713;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE69C8); x2 = {}; x2.u[0] = bits; }
    if (!(x2.f[0] > memory<float>(esp + 0x1C))) goto at7E0713;
    { const u32 bits = memory<u32>(esp + 0x20); x3 = {}; x3.u[0] = bits; }
    if (!(x3.f[0] > x1.f[0])) goto at7E0713;
    if (!(x2.f[0] > memory<float>(esp + 0x18))) goto at7E0713;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE4D90); x1 = {}; x1.u[0] = bits; }
    if (!(x1.f[0] > memory<float>(esp + 0x10))) goto at7E0713;
    { const u32 bits = memory<u32>(esp + 0x3C); x1 = {}; x1.u[0] = bits; }
    if (!(x1.f[0] > x0.f[0])) goto at7E0713;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3958); x0 = {}; x0.u[0] = bits; }
    if (!(x0.f[0] > memory<float>(esp + 0x30))) goto at7E0713;
    fpu.push(memory<float>(esp + 0x10));
    esp -= 0x14u;
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A260));
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE5380));
    memory<float>(esp + 8) = float(fpu.pop());
    fpu.push(1.0);
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3854));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::rampThroughTwo, game::exe::fn::planes::BSP_PlaneNeighbours_InsertCollisionBands + 0x98F);  // Math_InterpolateClamped
    memory<float>(edi + 0x25C) = float(fpu.pop());
    goto at7E0713;
at7DFE8A:
    if (memory<u8>(esi + 0xC8) != 0) goto at7DFE9A;
    ecx = esi;
    enter(c, esp, game::exe::fn::entity::refreshWorld, game::exe::fn::planes::BSP_PlaneNeighbours_InsertCollisionBands + 0x9AA);  // EntityPose_RefreshWorld
at7DFE9A:
    fpu.push(memory<float>(esi + 0xFC));
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x34);
    memory<float>(esp + 0x4C) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x100));
    ecx = esp + 0x160;
    memory<float>(esp + 0x50) = float(fpu.pop());
    push(c, ecx);
    fpu.push(memory<float>(esi + 0x104));
    ecx = esi;
    memory<float>(esp + 0x58) = float(fpu.pop());
    enter(c, esp, edx, game::exe::fn::planes::BSP_PlaneNeighbours_InsertCollisionBands + 0x9D9);
    fpu.push(memory<float>(esp + 0x4C));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x80));
    memory<float>(esp + 0x98) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x50));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x84));
    memory<float>(esp + 0x9C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x54));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x88));
    memory<float>(esp + 0xA0) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x8C));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x160));
    memory<float>(esp + 0x74) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x90));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x164));
    memory<float>(esp + 0x78) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x94));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x168));
    memory<float>(esp + 0x7C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x74));
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x98));
    fpu.push(memory<float>(esp + 0x78));
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x9C));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    fpu.push(memory<float>(esp + 0x7C));
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0xA0));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(0.0);
    fpu.push(memory<float>(esp + 0x10));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at7E0713;
    eax = memory<u32>(esi + 0x538);
    fpu.push(memory<float>(ebx + 0x9B4));
    edi = memory<u32>(eax + 0x50);
    fpu.push(memory<float>(edi + 0x38));
    edi += 0x28u;
    fpu[0] = fpu.sub(fpu[0], memory<float>(edi + 4));
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A370));
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto at7E0713;
    ecx = esp + 0x98;
    enter(c, esp, game::exe::fn::math::length, game::exe::fn::planes::BSP_PlaneNeighbours_InsertCollisionBands + 0xAB4);  // Vector3_LengthFloatThreshold
    ecx = memory<u32>(ebx + 0x538);
    fpu.push(memory<float>(ecx + 0x500));
    edx = esp + 0x80;
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A370));
    push(c, edx);
    eax = esp + 0x270;
    push(c, eax);
    fpu[1] = fpu.sub(fpu[1], fpu[0]); fpu.drop();
    ecx = esi;
    memory<float>(esp + 0x14) = float(fpu.pop());
    enter(c, esp, game::exe::fn::ships::BSP_Unit_ClampPointToHullBox, game::exe::fn::planes::BSP_PlaneNeighbours_InsertCollisionBands + 0xAE3);  // Unit_ClampPointToHullBox
    fpu.push(memory<float>(esp + 0x4C));
    ecx = esp + 0x124;
    fpu[0] = fpu.sub(fpu[0], memory<float>(eax));
    memory<float>(esp + 0x124) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x50));
    fpu[0] = fpu.sub(fpu[0], memory<float>(eax + 4));
    memory<float>(esp + 0x128) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x54));
    fpu[0] = fpu.sub(fpu[0], memory<float>(eax + 8));
    memory<float>(esp + 0x12C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0xC));
    memory<double>(esp + 0x10) = fpu.pop();
    enter(c, esp, game::exe::fn::math::length, game::exe::fn::planes::BSP_PlaneNeighbours_InsertCollisionBands + 0xB20);  // Vector3_LengthFloatThreshold
    fpu[0] = fpu.sub(memory<double>(esp + 0x10), fpu[0]);
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0xC));
    fpu.push(1.0);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at7E0032;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xC) = x0.u[0];
at7E0032:
    ecx = esp + 0x74;
    enter(c, esp, game::exe::fn::math::length, game::exe::fn::planes::BSP_PlaneNeighbours_InsertCollisionBands + 0xB4B);  // Vector3_LengthFloatThreshold
    memory<float>(esp + 0x10) = float(fpu.pop());
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    fpu.push(memory<float>(esp + 0xC));
    edx = esp + 0x10;
    memory<double>(esp + 0x20) = fpu.pop();
    ecx = esp + 0xA8;
    memory<u32>(esp + 0xA8) = x0.u[0];
    enter(c, esp, game::exe::fn::other::BSP_Math_MaxFloatByRef, game::exe::fn::planes::BSP_PlaneNeighbours_InsertCollisionBands + 0xB78);  // Math_MaxFloatByRef
    fpu[0] = fpu.div(memory<double>(esp + 0x20), fpu[0]);
    ecx = memory<u32>(ebx + 0x538);
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    fpu.push(memory<float>(ecx + 0x1AC));
    fpu[0] = fpu.div(memory<double>(game::exe::var::rdata::rdata_CE3D78), fpu[0]);
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto at7E0713;
    edx = esp + 0xE0;
    push(c, edx);
    edx = esp + 0x50;
    ecx = esp + 0x288;
    enter(c, esp, game::exe::fn::other::BSP_Vector3f_TransformAffinePointViaScratch, game::exe::fn::planes::BSP_PlaneNeighbours_InsertCollisionBands + 0xBBA);  // Vector3f_TransformAffinePointViaScratch
    fpu.push(memory<float>(eax));
    { const u32 bits = memory<u32>(eax + 4); x0 = {}; x0.u[0] = bits; }
    memory<float>(esp + 0x4C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x190));
    memory<u32>(esp + 0x50) = x0.u[0];
    fpu.push(memory<float>(esp + 0x4C));
    { const u32 bits = memory<u32>(eax + 8); x0 = {}; x0.u[0] = bits; }
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    memory<u32>(esp + 0x54) = x0.u[0];
    if (carry || zero) goto at7E00DD;
    fpu[1] = fpu.sub(fpu[0], fpu[1]); fpu.drop();
    memory<float>(esp + 0x4C) = float(fpu.pop());
    goto at7E00FA;
at7E00DD:
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[0] = -fpu[0];
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (carry || zero) goto at7E00ED;
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x4C) = float(fpu.pop());
    goto at7E00FA;
at7E00ED:
    x0 = {};
     fpu.drop();
     fpu.drop();
    memory<u32>(esp + 0x4C) = x0.u[0];
at7E00FA:
    fpu.push(memory<float>(esp + 0x194));
    fpu.push(memory<float>(esp + 0x50));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    if (carry || zero) goto at7E0111;
    fpu[1] = fpu.sub(fpu[0], fpu[1]); fpu.drop();
    memory<float>(esp + 0x50) = float(fpu.pop());
    goto at7E012E;
at7E0111:
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[0] = -fpu[0];
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (carry || zero) goto at7E0121;
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x50) = float(fpu.pop());
    goto at7E012E;
at7E0121:
    x0 = {};
     fpu.drop();
     fpu.drop();
    memory<u32>(esp + 0x50) = x0.u[0];
at7E012E:
    ecx = esi;
    enter(c, esp, game::exe::fn::other::BSP_EntityPose_GetWorldMatrix, game::exe::fn::planes::BSP_PlaneNeighbours_InsertCollisionBands + 0xC45);  // EntityPose_GetWorldMatrix
    push(c, 0);
    ecx = esp + 0xE4;
    push(c, ecx);
    edx = eax + 0x20;
    ecx = esp + 0x250;
    enter(c, esp, game::exe::fn::entity::intoWorld, game::exe::fn::planes::BSP_PlaneNeighbours_InsertCollisionBands + 0xC5E);  // Vector3f_TransformDirectionOptionalNormalize
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x13C) = x0.u[0];
    { const u32 bits = memory<u32>(eax + 4); x0 = {}; x0.u[0] = bits; }
    ecx = esi;
    memory<u32>(esp + 0x140) = x0.u[0];
    enter(c, esp, game::exe::fn::other::BSP_EntityPose_GetWorldMatrix, game::exe::fn::planes::BSP_PlaneNeighbours_InsertCollisionBands + 0xC80);  // EntityPose_GetWorldMatrix
    push(c, 0);
    edx = esp + 0xE4;
    push(c, edx);
    edx = eax + 0x10;
    ecx = esp + 0x280;
    enter(c, esp, game::exe::fn::entity::intoWorld, game::exe::fn::planes::BSP_PlaneNeighbours_InsertCollisionBands + 0xC99);  // Vector3f_TransformDirectionOptionalNormalize
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x19C) = x0.u[0];
    { const u32 bits = memory<u32>(eax + 4); x0 = {}; x0.u[0] = bits; }
    ecx = esi;
    memory<u32>(esp + 0x1A0) = x0.u[0];
    enter(c, esp, game::exe::fn::other::BSP_EntityPose_GetWorldMatrix, game::exe::fn::planes::BSP_PlaneNeighbours_InsertCollisionBands + 0xCBB);  // EntityPose_GetWorldMatrix
    push(c, 0);
    ecx = esp + 0xE4;
    push(c, ecx);
    edx = eax;
    ecx = esp + 0x268;
    enter(c, esp, game::exe::fn::entity::intoWorld, game::exe::fn::planes::BSP_PlaneNeighbours_InsertCollisionBands + 0xCD3);  // Vector3f_TransformDirectionOptionalNormalize
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    push(c, 0);
    edx = esp + 0xE4;
    memory<u32>(esp + 0xD8) = x0.u[0];
    { const u32 bits = memory<u32>(eax + 4); x0 = {}; x0.u[0] = bits; }
    eax = memory<u32>(esi);
    push(c, edx);
    edx = memory<u32>(eax + 0x34);
    ecx = esp + 0x244;
    push(c, ecx);
    ecx = esi;
    memory<u32>(esp + 0xE4) = x0.u[0];
    enter(c, esp, edx, game::exe::fn::planes::BSP_PlaneNeighbours_InsertCollisionBands + 0xD09);
    edx = eax;
    ecx = esp + 0x25C;
    enter(c, esp, game::exe::fn::entity::intoWorld, game::exe::fn::planes::BSP_PlaneNeighbours_InsertCollisionBands + 0xD17);  // Vector3f_TransformDirectionOptionalNormalize
    fpu.push(memory<float>(esp + 0x10));
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CF87C0));
    memory<u32>(esp + 0x130) = x0.u[0];
    { const u32 bits = memory<u32>(eax + 4); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x134) = x0.u[0];
    memory<float>(esp + 0x10) = float(fpu.pop());
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3958); x0 = {}; x0.u[0] = bits; }
    eax = esp + 0xD0;
    memory<u32>(esp + 0xD0) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3E18); x0 = {}; x0.u[0] = bits; }
    push(c, eax);
    edx = esp + 0xB0;
    ecx = esp + 0x14;
    memory<u32>(esp + 0xB0) = x0.u[0];
    enter(c, esp, game::exe::fn::other::BSP_Math_ClampFloatByRef, game::exe::fn::planes::BSP_PlaneNeighbours_InsertCollisionBands + 0xD7A);  // Math_ClampFloatByRef
    memory<float>(esp + 0x20) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x14));
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu.push(memory<float>(esp + 0x13C));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x1CC) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x140));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[2]);
    memory<float>(esp + 0x1D0) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x10));
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu.push(memory<float>(esp + 0x19C));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x1B4) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x1A0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[2]);
    memory<float>(esp + 0x1B8) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0xC));
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu.push(memory<float>(esp + 0xD4));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x154) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0xD8));
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x158) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x154));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x1B4));
    memory<float>(esp + 0x16C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x158));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x1B8));
    memory<float>(esp + 0x170) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x16C));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x1CC));
    memory<float>(esp + 0x1E4) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x170));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x1D0));
    memory<float>(esp + 0x1E8) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x1E4));
    fpu.push(memory<float>(esp + 0x20));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x148) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x1E8));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    memory<float>(esp + 0x14C) = float(fpu.pop());
    fpu.push(memory<float>(edi + 8));
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[6] = fpu.mul(fpu[6], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[5]);
    memory<float>(esp + 0x1D8) = float(fpu.pop());
    std::swap(fpu[0], fpu[5]);
    fpu[4] = fpu.mul(fpu[4], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[3]);
    memory<float>(esp + 0x1DC) = float(fpu.pop());
    fpu.push(memory<float>(edi + 4));
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x1C0) = float(fpu.pop());
    fpu[1] = fpu.mul(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x1C4) = float(fpu.pop());
    fpu.push(memory<float>(edi));
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x184) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0xD8));
    memory<float>(esp + 0x188) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x184));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x1C0));
    memory<float>(esp + 0x1A8) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x188));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x1C4));
    memory<float>(esp + 0x1AC) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x1A8));
    ecx = memory<u32>(ebx + 0x538);
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x1D8));
    memory<float>(esp + 0x178) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x1AC));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x1DC));
    memory<float>(esp + 0x17C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x178));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    memory<float>(esp + 0xC4) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x17C));
    memory<float>(esp + 0xC8) = float(fpu.pop());
    fpu.push(memory<float>(ecx + 0x1AC));
    ecx = memory<u32>(ebx + 0x900);
    { const u32 left = ecx, right = 6, result = u32(left - right); zero = result == 0; }
    fpu[0] = fpu.div(memory<double>(game::exe::var::rdata::rdata_D7A280), fpu[0]);
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0xC));
    memory<float>(esp + 0x20) = float(fpu.pop());
    if (!zero) goto at7E0497;
    fpu.push(memory<float>(esp + 0x20));
    fpu[0] = fpu.div(fpu[0], memory<double>(game::exe::var::rdata::rdata_D045F0));
    memory<float>(esp + 0x20) = float(fpu.pop());
at7E0497:
    fpu.push(memory<float>(esp + 0x130));
    fpu.push(memory<float>(esp + 0x4C));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    fpu.push(memory<float>(esp + 0x148));
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    fpu.push(memory<float>(esp + 0x20));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[3] = fpu.div(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[2]);
    memory<float>(esp + 0x1C) = float(fpu.pop());
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0xC4));
    fpu[0] = fpu.div(fpu[0], fpu[1]);
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x134));
    fpu.push(memory<float>(esp + 0x50));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    fpu.push(memory<float>(esp + 0x14C));
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    { const double copy = fpu[2]; fpu.push(copy); }
    fpu[2] = fpu.div(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0xC8));
    fpu[1] = fpu.div(fpu[0], fpu[1]); fpu.drop();
    memory<float>(esp + 0x20) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    fpu.push(memory<float>(esp + 0x1C));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at7E0524;
    { const u32 bits = memory<u32>(esp + 0x1C); x0 = {}; x0.u[0] = bits; }
    { const u32 bits = memory<u32>(esp + 0x18); x2 = {}; x2.u[0] = bits; }
    x3 = x0;
    memory<u32>(esp + 0x1C) = x2.u[0];
    memory<u32>(esp + 0x18) = x3.u[0];
    goto at7E0530;
at7E0524:
    { const u32 bits = memory<u32>(esp + 0x1C); x2 = {}; x2.u[0] = bits; }
    { const u32 bits = memory<u32>(esp + 0x18); x3 = {}; x3.u[0] = bits; }
at7E0530:
    fpu.push(memory<float>(esp + 0x20));
    fpu.push(memory<float>(esp + 0xC));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at7E0556;
    { const u32 bits = memory<u32>(esp + 0xC); x0 = {}; x0.u[0] = bits; }
    { const u32 bits = memory<u32>(esp + 0x20); x1 = {}; x1.u[0] = bits; }
    memory<u32>(esp + 0xC) = x1.u[0];
    memory<u32>(esp + 0x20) = x0.u[0];
at7E0556:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D06BB0); x0 = {}; x0.u[0] = bits; }
    if (!(x0.f[0] > x2.f[0])) goto at7E056C;
    x2 = x0;
    memory<u32>(esp + 0x1C) = x2.u[0];
at7E056C:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE6448); x1 = {}; x1.u[0] = bits; }
    if (!(x3.f[0] > x1.f[0])) goto at7E0582;
    x3 = x1;
    memory<u32>(esp + 0x18) = x3.u[0];
at7E0582:
    if (!(x0.f[0] > memory<float>(esp + 0xC))) goto at7E058F;
    memory<u32>(esp + 0xC) = x0.u[0];
at7E058F:
    { const u32 bits = memory<u32>(esp + 0x20); x0 = {}; x0.u[0] = bits; }
    if (!(x0.f[0] > x1.f[0])) goto at7E05A0;
    memory<u32>(esp + 0x20) = x1.u[0];
at7E05A0:
    { const u32 left = ecx, right = 6, result = u32(left - right); zero = result == 0; }
    x0 = {};
    if (!zero) goto at7E064C;
    if (!(x0.f[0] > x2.f[0])) goto at7E064C;
    if (!(x3.f[0] > x0.f[0])) goto at7E064C;
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D06BA8));
    fpu.push(memory<float>(esp + 0x1C));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at7E05DC;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE69CC); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x1C) = x0.u[0];
at7E05DC:
    fpu.push(memory<float>(esp + 0x18));
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE3D10));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at7E05FA;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE54A0); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x18) = x0.u[0];
at7E05FA:
    edx = memory<u32>(ebx);
    eax = memory<u32>(edx + 0x38);
    ecx = ebx;
    enter(c, esp, eax, game::exe::fn::planes::BSP_PlaneNeighbours_InsertCollisionBands + 0x1113);
    esp -= 0x14u;
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A260));
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3918));
    memory<float>(esp + 8) = float(fpu.pop());
    fpu.push(1.0);
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3854));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::rampThroughTwo, game::exe::fn::planes::BSP_PlaneNeighbours_InsertCollisionBands + 0x1142);  // Math_InterpolateClamped
    eax = memory<u32>(ebp + 8);
    { const u32 bits = memory<u32>(esp + 0x18); x3 = {}; x3.u[0] = bits; }
    memory<float>(eax + 0x25C) = float(fpu.pop());
    { const u32 bits = memory<u32>(esp + 0x1C); x2 = {}; x2.u[0] = bits; }
    x0 = {};
    goto at7E064F;
at7E064C:
    eax = memory<u32>(ebp + 8);
at7E064F:
    { const double left = x3.f[0], right = memory<float>(game::exe::var::rdata::rdata_D7A260); carry = !(left >= right); zero = sameOrUnordered(left, right); }
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x1 = {}; x1.u[0] = bits; }
    if (carry || zero) goto at7E0698;
    if (!(x1.f[0] > x2.f[0])) goto at7E0698;
    if (!(x0.f[0] > memory<float>(esp + 0xC))) goto at7E0698;
    { const u32 bits = memory<u32>(esp + 0x20); x1 = {}; x1.u[0] = bits; }
    if (!(x1.f[0] > x0.f[0])) goto at7E0698;
    fpu.push(memory<float>(esp + 0x18));
    memory<u32>(eax + 0x26C) |= 2;
    esp -= 8;
    memory<float>(esp + 4) = float(fpu.pop());
    ecx = eax + 4;
    fpu.push(memory<float>(esp + 0x24));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::planes::BSP_PilotAvoidBands_Insert, game::exe::fn::planes::BSP_PlaneNeighbours_InsertCollisionBands + 0x11A8);  // PilotAvoidBands_Insert
at7E0698:
    edx = memory<u32>(ebx + 0x72C);
    eax = memory<u32>(edx + 0x38);
    ecx = ebx + 0x72C;
    enter(c, esp, eax, game::exe::fn::planes::BSP_PlaneNeighbours_InsertCollisionBands + 0x11B9);
    if (u8(eax) == 0) goto at7E0713;
    { const u32 bits = memory<u32>(esp + 0x20); x2 = {}; x2.u[0] = bits; }
    { const double left = x2.f[0], right = memory<float>(game::exe::var::rdata::rdata_D7A260); carry = !(left >= right); zero = sameOrUnordered(left, right); }
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x1 = {}; x1.u[0] = bits; }
    { const u32 bits = memory<u32>(esp + 0xC); x0 = {}; x0.u[0] = bits; }
    if (carry || zero) goto at7E0713;
    if (!(x1.f[0] > x0.f[0])) goto at7E0713;
    x0 = {};
    if (!(x0.f[0] > memory<float>(esp + 0x1C))) goto at7E0713;
    { const u32 bits = memory<u32>(esp + 0x18); x1 = {}; x1.u[0] = bits; }
    if (!(x1.f[0] > x0.f[0])) goto at7E0713;
    eax = memory<u32>(ebp + 8);
    fpu.push(memory<float>(esp + 0x20));
    memory<u32>(eax + 0x26C) |= 2;
    esp -= 8;
    memory<float>(esp + 4) = float(fpu.pop());
    ecx = eax + 0xCC;
    fpu.push(memory<float>(esp + 0x14));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::planes::BSP_PilotAvoidBands_Insert, game::exe::fn::planes::BSP_PlaneNeighbours_InsertCollisionBands + 0x121B);  // PilotAvoidBands_Insert
    goto at7E0713;
at7E070D:
    fpu[2] = fpu[0]; fpu.drop();
    fpu[1] = fpu[0]; fpu.drop();
     fpu.drop();
at7E0713:
    ecx = memory<u32>(esp + 0xA4);
    edx = memory<u32>(ecx + 0x34);
    eax = memory<u32>(esp + 0x64);
    ecx = memory<u32>(ecx + 0x30);
    eax += 4;
    edx = ecx + edx * 4;
    { const u32 left = eax, right = edx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x64) = eax;
    if (!zero) goto at7DF983;
at7E0736:
    edi = pop(c);
    esi = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 8; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::planes::BSP_PlaneNeighbours_InsertCollisionBands), "lanec_planes", "PlaneNeighbours_InsertCollisionBands", enter_7DF4F0},
};
const bool installed = install(rows);
}  // namespace
}
