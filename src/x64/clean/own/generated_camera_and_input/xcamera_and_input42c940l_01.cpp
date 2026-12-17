// xcamera_and_input42c940l_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xcamera_and_input42c940l_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xcamera_and_input42c940l {
namespace {
// 42C940
// to be polished: plain form, because: plain form asked for
void enter_42C940(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word144 = memory<u32>(entry - 0x144), &word148 = memory<u32>(entry - 0x148), &word14C = memory<u32>(entry - 0x14C);
    u32 &word150 = memory<u32>(entry - 0x150), &word154 = memory<u32>(entry - 0x154), &word158 = memory<u32>(entry - 0x158), &word15C = memory<u32>(entry - 0x15C);
    u32 &word160 = memory<u32>(entry - 0x160), &word164 = memory<u32>(entry - 0x164), &word168 = memory<u32>(entry - 0x168), &word16C = memory<u32>(entry - 0x16C);
    u32 &word170 = memory<u32>(entry - 0x170), &word174 = memory<u32>(entry - 0x174);
    word164 = ebx;
    word168 = esi;
    esi = ecx;
    fpu.push(memory<float>(esi + 0x3EC));
    word16C = edi;
    part<float>(word160, 0) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x3F0));
    fpu.push(part<float>(word160, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A348));
    part<float>(word160, 0) = float(fpu.pop());
    fpu[0] = fpu.add(fpu[0], part<float>(word160, 0));
    part<float>(word15C, 0) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x388));
    part<float>(word160, 0) = float(fpu.pop());
    fpu.push(part<float>(word160, 0));
    fpu.push(part<float>(word15C, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at42C997;
    { const u32 bits = word15C; x0 = {}; x0.u[0] = bits; }
    goto at42C9A8;
at42C997:
    { const u32 bits = word160; x0 = {}; x0.u[0] = bits; }
    x1 = {};
    if (!(x0.f[0] > x1.f[0])) goto at42C9A8;
    x0 = x1;
at42C9A8:
    fpu.push(memory<float>(esi + 0x384));
    edx = entry - 0x160;
    fpu[0] = fpu.add(fpu[0], part<float>(arg1, 0));
    ecx = entry - 0x40;
    memory<u32>(esi + 0x388) = x0.u[0];
    part<float>(word160, 0) = float(fpu.pop());
    fpu.push(part<float>(word160, 0));
    fpu[0] = -fpu[0];
    part<float>(word160, 0) = float(fpu.pop());
    enter(c, entry - 0x16C, game::exe::fn::matrix::buildRotationY, game::exe::fn::weaponGroups::turnCamera + 0x9B);  // Matrix_BuildRotationY
    word170 = eax;
    ecx = entry - 0x100;
    enter(c, entry - 0x170, game::exe::fn::other::BSP_Matrix_Copy4x4X87, game::exe::fn::weaponGroups::turnCamera + 0xA5);  // Matrix_Copy4x4X87
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3CC4); x0 = {}; x0.u[0] = bits; }
    edx = entry - 0x15C;
    ecx = entry - 0xC0;
    word15C = x0.u[0];
    enter(c, entry - 0x16C, game::exe::fn::ship::moveRamps, game::exe::fn::weaponGroups::turnCamera + 0xC3);  // Matrix_BuildRotationX
    word170 = eax;
    ecx = entry - 0x140;
    enter(c, entry - 0x170, game::exe::fn::other::BSP_Matrix_Copy4x4X87, game::exe::fn::weaponGroups::turnCamera + 0xCD);  // Matrix_Copy4x4X87
    eax = entry - 0x100;
    word170 = eax;
    ecx = entry - 0x80;
    word174 = ecx;
    ecx = entry - 0x140;
    enter(c, entry - 0x174, game::exe::fn::ship::multiplied, game::exe::fn::weaponGroups::turnCamera + 0xE3);  // Matrix_Multiply4x4
    ebx = esi + 0x2B8;
    word170 = eax;
    ecx = ebx;
    enter(c, entry - 0x170, game::exe::fn::other::BSP_Matrix_Copy4x4X87, game::exe::fn::weaponGroups::turnCamera + 0xF1);  // Matrix_Copy4x4X87
    fpu.push(memory<float>(esi + 0x38C));
    fpu[0] = fpu.add(fpu[0], fpu[0]);
    edi = memory<u32>(esi + 0x3AC);
    { const u8 left = memory<u8>(edi + 0xC8), right = 0, result = u8(left - right); zero = result == 0; }
    part<float>(word160, 0) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x2D8));
    fpu.push(part<float>(word160, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(word158, 0) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x2DC));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    part<float>(word154, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(esi + 0x2E0));
    part<float>(word150, 0) = float(fpu.pop());
    if (!zero) goto at42CA7D;
    ecx = edi;
    enter(c, entry - 0x16C, game::exe::fn::entity::refreshWorld, game::exe::fn::weaponGroups::turnCamera + 0x13D);  // EntityPose_RefreshWorld
at42CA7D:
    fpu.push(memory<float>(edi + 0xFC));
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x0 = {}; x0.u[0] = bits; }
    fpu[0] = fpu.sub(fpu[0], part<float>(word158, 0));
    edx = entry - 0x160;
    ecx = entry - 0x80;
    part<float>(word14C, 0) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x100));
    fpu[0] = fpu.sub(fpu[0], part<float>(word154, 0));
    part<float>(word148, 0) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x104));
    fpu[0] = fpu.sub(fpu[0], part<float>(word150, 0));
    part<float>(word144, 0) = float(fpu.pop());
    fpu.push(part<float>(word14C, 0));
    memory<float>(esi + 0x2E8) = float(fpu.pop());
    fpu.push(part<float>(word148, 0));
    memory<float>(esi + 0x2EC) = float(fpu.pop());
    fpu.push(part<float>(word144, 0));
    memory<float>(esi + 0x2F0) = float(fpu.pop());
    x0.f[0] -= memory<float>(esi + 0x388);
    word160 = x0.u[0];
    enter(c, entry - 0x16C, game::exe::fn::ship::moveRamps, game::exe::fn::weaponGroups::turnCamera + 0x1AB);  // Matrix_BuildRotationX
    word170 = eax;
    ecx = entry - 0x140;
    enter(c, entry - 0x170, game::exe::fn::other::BSP_Matrix_Copy4x4X87, game::exe::fn::weaponGroups::turnCamera + 0x1B5);  // Matrix_Copy4x4X87
    word170 = ebx;
    edx = entry - 0xC0;
    word174 = edx;
    ecx = entry - 0x140;
    enter(c, entry - 0x174, game::exe::fn::ship::multiplied, game::exe::fn::weaponGroups::turnCamera + 0x1C7);  // Matrix_Multiply4x4
    word170 = eax;
    ecx = ebx;
    enter(c, entry - 0x170, game::exe::fn::other::BSP_Matrix_Copy4x4X87, game::exe::fn::weaponGroups::turnCamera + 0x1CF);  // Matrix_Copy4x4X87
    ecx = esi;
    enter(c, entry - 0x16C, game::exe::fn::camera::BSP_CameraMover_ApplyZoom, game::exe::fn::weaponGroups::turnCamera + 0x1D6);  // CameraMover_ApplyZoom
    edi = word16C;
    memory<u8>(esi + 0x400) = u8(1);
    esi = word168;
    ebx = word164;
    c.esp = entry + 8; return;
}

// 42D2E0
// to be polished: plain form, because: plain form asked for
void enter_42D2E0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    u32 &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    u32 &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28);
    u32 &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30), &word34 = memory<u32>(entry - 0x34);
    { const u32 bits = memory<u32>(ecx); x0 = {}; x0.u[0] = bits; }
    fpu.push(memory<float>(ecx + 0x24));
    wordC = x0.u[0];
    part<float>(word20, 0) = float(fpu.pop());
    { const u32 bits = memory<u32>(ecx + 4); x0 = {}; x0.u[0] = bits; }
    word8 = x0.u[0];
    { const u32 bits = memory<u32>(ecx + 8); x0 = {}; x0.u[0] = bits; }
    word4 = x0.u[0];
    { const u32 bits = memory<u32>(ecx + 0x10); x0 = {}; x0.u[0] = bits; }
    word18 = x0.u[0];
    { const u32 bits = memory<u32>(ecx + 0x14); x0 = {}; x0.u[0] = bits; }
    word14 = x0.u[0];
    { const u32 bits = memory<u32>(ecx + 0x18); x0 = {}; x0.u[0] = bits; }
    word10 = x0.u[0];
    { const u32 bits = memory<u32>(ecx + 0x20); x0 = {}; x0.u[0] = bits; }
    word24 = x0.u[0];
    { const u32 bits = memory<u32>(ecx + 0x28); x0 = {}; x0.u[0] = bits; }
    word30 = esi;
    ecx = entry - 0xC;
    esi = edx;
    word1C = x0.u[0];
    enter(c, entry - 0x30, game::exe::fn::math::normalize, game::exe::fn::matrix::extractNormalizedBasisAngles + 0x6D);  // Geometry_NormalizeVectorWithFloor
    ecx = entry - 0x18;
    enter(c, entry - 0x30, game::exe::fn::math::normalize, game::exe::fn::matrix::extractNormalizedBasisAngles + 0x76);  // Geometry_NormalizeVectorWithFloor
    ecx = entry - 0x24;
    enter(c, entry - 0x30, game::exe::fn::math::normalize, game::exe::fn::matrix::extractNormalizedBasisAngles + 0x7F);  // Geometry_NormalizeVectorWithFloor
    fpu.push(part<float>(word20, 0));
    word34 = ecx;
    part<float>(word34, 0) = float(fpu.pop());
    enter(c, entry - 0x34, game::exe::fn::other::BSP_Geometry_AsinClamped, game::exe::fn::matrix::extractNormalizedBasisAngles + 0x8C);  // Geometry_AsinClamped
    fpu[0] = -fpu[0];
    part<float>(word2C, 0) = float(fpu.pop());
    fpu.push(part<float>(word2C, 0));
    memory<float>(esi) = float(fpu[0]);
    part<float>(word28, 0) = float(fpu.pop());
    fpu.push(part<float>(word28, 0));
    x32::x87_cos(&fpu[0]);
    part<float>(word2C, 0) = float(fpu.pop());
    fpu.push(part<float>(word2C, 0));
    esi = word30;
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = std::fabs(fpu[0]);
    part<float>(word28, 0) = float(fpu.pop());
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A268));
    fpu.push(part<float>(word28, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at42D412;
    fpu.push(part<float>(word8, 0));
    fpu[0] = fpu.div(fpu[0], fpu[1]);
    part<float>(word28, 0) = float(fpu.pop());
    fpu.push(part<float>(word28, 0));
    fpu.push(part<float>(word14, 0));
    fpu[2] = fpu.div(fpu[0], fpu[2]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(word28, 0) = float(fpu.pop());
    fpu.push(part<float>(word28, 0));
    fpu[1] = arcTangent(fpu[1], fpu[0]); fpu.drop();  // atan2
    part<float>(word28, 0) = float(fpu.pop());
    eax = arg2;
    fpu.push(part<float>(word28, 0));
    memory<float>(eax) = float(fpu.pop());
    fpu.push(part<float>(word24, 0));
    fpu.push(part<float>(word2C, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.div(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(arg2, 0) = float(fpu.pop());
    fpu.push(part<float>(arg2, 0));
    fpu.push(part<float>(word1C, 0));
    fpu[2] = fpu.div(fpu[0], fpu[2]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(arg2, 0) = float(fpu.pop());
    fpu.push(part<float>(arg2, 0));
    fpu[1] = arcTangent(fpu[1], fpu[0]); fpu.drop();  // atan2
    part<float>(arg2, 0) = float(fpu.pop());
    fpu.push(part<float>(arg2, 0));
    ecx = arg1;
    memory<float>(ecx) = float(fpu.pop());
    c.esp = entry + 0xC; return;
at42D412:
    edx = arg2;
     fpu.drop();
    fpu.push(part<float>(word18, 0));
    x0 = {};
    fpu.push(part<float>(wordC, 0));
    memory<u32>(edx) = x0.u[0];
    fpu[1] = arcTangent(fpu[1], fpu[0]); fpu.drop();  // atan2
    part<float>(arg2, 0) = float(fpu.pop());
    fpu.push(part<float>(arg2, 0));
    eax = arg1;
    memory<float>(eax) = float(fpu.pop());
    c.esp = entry + 0xC; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::weaponGroups::turnCamera), "auto_camera_and_input", "CameraMover_OrbitTargetFromYaw", enter_42C940},
    {s32(game::exe::fn::matrix::extractNormalizedBasisAngles), "auto_camera_and_input", "Matrix_ExtractNormalizedBasisAngles", enter_42D2E0},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_0042C940 = &::game::xcamera_and_input42c940l::enter_42C940; extern "C" void k3_0042C940(x32::Cpu& c) { k3a_0042C940(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_0042D2E0 = &::game::xcamera_and_input42c940l::enter_42D2E0; extern "C" void k3_0042D2E0(x32::Cpu& c) { k3a_0042D2E0(c); }   // K3 direct target (batch 6: adapter of this module)
