// xscene990970o_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/scene/map_edge.h"
#include "xscene990970o_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xscene990970o {
namespace {
// 990970
// to be polished: plain form, because: plain form asked for
void enter_990970(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    word4 = ebx;
    word8 = esi;
    esi = ecx;
    ebx = 0;
    { const u32 left = memory<u32>(esi + 0x4C), right = ebx, result = u32(left - right); zero = result == 0; }
    wordC = edi;
    edi = esi;
    if (zero) goto at990998;
    enter(c, entry - 0xC, game::exe::fn::scene::fn_98FFE0, game::exe::fn::other::std_basic_filebuf_close_00990970 + 0x13);
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    eax = memory<u32>(esi + 0x4C);
    word10 = eax;
    if (zero) edi = ebx;
    enter(c, entry - 0x10, game::exe::fn::mission::closeFile, game::exe::fn::other::std_basic_filebuf_close_00990970 + 0x21);
    if (eax == 0) goto at99099A;
at990998:
    edi = 0;
at99099A:
    ecx = esi;
    memory<u8>(esi + 0x48) = u8(u8(ebx));
    memory<u8>(esi + 0x41) = u8(u8(ebx));
    enter(c, entry - 0xC, game::exe::fn::scene::fn_98E250, game::exe::fn::other::std_basic_filebuf_close_00990970 + 0x37);
    memory<u32>(esi + 0x4C) = ebx;
    ecx = memory<u32>(game::exe::var::data::data_F8A2E8);
    eax = edi;
    edi = wordC;
    memory<u32>(esi + 0x3C) = ebx;
    memory<u32>(esi + 0x44) = ecx;
    esi = word8;
    ebx = word4;
    c.esp = entry + 4; return;
}

// 9FD570
// to be polished: plain form, because: plain form asked for
void enter_9FD570(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1];
    const Fpu fpu{c};
    bool carry = false, zero = false, negative = false, less = false;
    push(c, 0xFFFFFFFFu);
    push(c, game::exe::fn::eh::BSP_Bot_FlyToPointHeading);
    eax = memory<u32>(x32::g_fs);
    push(c, eax);
    memory<u32>(x32::g_fs) = esp;
    esp -= 0xA8u;
    push(c, esi);
    esi = memory<u32>(esp + 0xC0);
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x34);
    push(c, edi);
    edi = ecx;
    ecx = esp + 0x4C;
    push(c, ecx);
    ecx = esi;
    memory<u32>(esp + 0x18) = edi;
    enter(c, esp, edx, game::exe::fn::ai::BSP_Bot_FlyToPointHeading + 0x38);
    fpu.push(memory<float>(eax));
    { const u8 left = memory<u8>(esi + 0xC8), right = 0, result = u8(left - right); zero = result == 0; }
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A2B0));
    fpu[1] = fpu.mul(fpu[1], fpu[0]);
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu.push(memory<float>(eax + 4));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(eax + 8));
    memory<float>(esp + 0x38) = float(fpu.pop());
    if (!zero) goto at9FD5D8;
    ecx = esi;
    enter(c, esp, game::exe::fn::entity::refreshWorld, game::exe::fn::ai::BSP_Bot_FlyToPointHeading + 0x68);  // EntityPose_RefreshWorld
at9FD5D8:
    fpu.push(memory<float>(esi + 0xFC));
    push(c, ebx);
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x10));
    ebx = memory<u32>(esi + 0x54);
    push(c, ebp);
    memory<float>(esp + 0x50) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x100));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x18));
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x104));
    { const u32 left = memory<u32>(edi + 8), right = 0xFFFFFFFFu, result = u32(left + right); memory<u32>(edi + 8) = result; negative = s32(result) < 0; }
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x40));
    memory<float>(esp + 0x40) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x50));
    memory<float>(esp + 0x6C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x14));
    memory<float>(esp + 0x70) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x40));
    memory<float>(esp + 0x74) = float(fpu.pop());
    if (!negative) goto at9FD7D9;
    ebp = edi + 0xC;
    push(c, 0);
    ecx = ebp;
    memory<u32>(edi + 8) = 0x14u;
    enter(c, esp, game::exe::fn::other::BSP_LandStateObserverVector_Resize, game::exe::fn::ai::BSP_Bot_FlyToPointHeading + 0xCC);  // LandStateObserverVector_Resize
    esi = memory<u32>(game::exe::var::theGame);
    eax = memory<u32>(esi + 0x19CC);
    edi = memory<u32>(eax + 0x64);
    if (edi == 0) goto at9FD749;
at9FD653:
    esi = memory<u32>(edi + 8);
    if (memory<u32>(esi + 0x54) == ebx) goto at9FD738;
    if (memory<u8>(esi + 0xC8) != 0) goto at9FD66F;
    ecx = esi;
    enter(c, esp, game::exe::fn::entity::refreshWorld, game::exe::fn::ai::BSP_Bot_FlyToPointHeading + 0xFF);  // EntityPose_RefreshWorld
at9FD66F:
    fpu.push(memory<float>(esp + 0x50));
    edx = esi + 0x444;
    fpu[0] = fpu.sub(fpu[0], memory<float>(esi + 0xFC));
    ecx = esi + 0x448;
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x40));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esi + 0x104));
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x14));
    fpu.push(memory<float>(esp + 0x18));
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu.push(0.0);
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(edx));
    fpu.push(memory<float>(ecx));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto at9FD6BD;
    ecx = edx;
at9FD6BD:
    fpu.push(memory<float>(esi + 0x434));
    edx = esi + 0x434;
    fpu.push(memory<float>(ecx));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto at9FD6D3;
    ecx = edx;
at9FD6D3:
    fpu.push(memory<float>(ecx));
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x14));
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A220));
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x14));
    fpu.push(memory<float>(esp + 0x18));
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9FD738;
    push(c, esi);
    ecx = esp + 0x58;
    enter(c, esp, game::exe::fn::other::BSP_PointObserverElement_Construct, game::exe::fn::ai::BSP_Bot_FlyToPointHeading + 0x195);  // PointObserverElement_Construct
    memory<u32>(esp + 0x54) = game::exe::var::rdata::rdata_CF5C94;
    ecx = esp + 0x54;
    push(c, ecx);
    ecx = ebp;
    memory<u32>(esp + 0xC4) = 0;
    enter(c, esp, game::exe::fn::other::BSP_LandStateObserverVector_PushBack, game::exe::fn::ai::BSP_Bot_FlyToPointHeading + 0x1B4);  // LandStateObserverVector_PushBack
    ecx = esp + 0x54;
    memory<u32>(esp + 0xC0) = 0xFFFFFFFFu;
    enter(c, esp, game::exe::fn::other::BSP_ObservedOwnerBase_Destroy, game::exe::fn::ai::BSP_Bot_FlyToPointHeading + 0x1C8);  // ObservedOwnerBase_Destroy
at9FD738:
    edi = memory<u32>(edi + 4);
    if (edi != 0) goto at9FD653;
    esi = memory<u32>(game::exe::var::theGame);
at9FD749:
    edi = memory<u32>(esp + 0x1C);
at9FD74D:
    { const u32 bits = memory<u32>(game::exe::var::nowhere); x0 = {}; x0.u[0] = bits; }
    eax = memory<u32>(edi + 0x10);
    { const u32 result = u32(eax); zero = result == 0; less = s32(result) < 0; }
    memory<u32>(esp + 0x28) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::data::data_F87578); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x2C) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::data::data_F8757C); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x30) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A260); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x20) = x0.u[0];
    if (less || zero) goto at9FDA87;
    ebp = 0;
    ebx = eax;
at9FD794:
    edx = memory<u32>(edi + 0xC);
    { const u32 left = memory<u32>(edx + ebp + 0x14), right = 0, result = u32(left - right); zero = result == 0; }
    eax = edx + ebp + 0x14;
    if (zero) goto at9FD9CE;
    esi = memory<u32>(eax);
    if (memory<u8>(esi + 0xC8) != 0) goto at9FD801;
    ecx = memory<u32>(esi + 0x3C);
    if (ecx == 0) goto at9FD7BD;
    enter(c, esp, game::exe::fn::entity::refreshWorld, game::exe::fn::ai::BSP_Bot_FlyToPointHeading + 0x24D);  // EntityPose_RefreshWorld
at9FD7BD:
    eax = memory<u32>(esi + 0x3C);
    if (eax == 0) goto at9FD7E4;
    eax += 0xCCu;
    push(c, eax);
    eax = esp + 0x7C;
    push(c, eax);
    ecx = esi + 0x74;
    enter(c, esp, game::exe::fn::ship::multiplied, game::exe::fn::ai::BSP_Bot_FlyToPointHeading + 0x267);  // Matrix_Multiply4x4
    goto at9FD7E7;
at9FD7D9:
    esi = memory<u32>(game::exe::var::theGame);
    goto at9FD74D;
at9FD7E4:
    eax = esi + 0x74;
at9FD7E7:
    push(c, eax);
    ecx = esi + 0xCC;
    enter(c, esp, game::exe::fn::other::BSP_Matrix_Copy4x4X87, game::exe::fn::ai::BSP_Bot_FlyToPointHeading + 0x283);  // Matrix_Copy4x4X87
    memory<u8>(esi + 0xC8) = u8(1);
    memory<u8>(esi + 0x10C) = u8(0);
at9FD801:
    fpu.push(memory<float>(esp + 0x50));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esi + 0xFC));
    memory<float>(esp + 0x44) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x40));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esi + 0x104));
    memory<float>(esp + 0x4C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x44));
    fpu.push(memory<float>(esp + 0x4C));
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu.push(0.0);
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE3820));
    fpu.push(memory<float>(esp + 0x14));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at9FD85A;
    fpu[0] = fpu.root(fpu[0]);  // sqrt
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x14));
    memory<float>(esp + 0x24) = float(fpu.pop());
    goto at9FD865;
at9FD85A:
    x0 = {};
     fpu.drop();
    memory<u32>(esp + 0x24) = x0.u[0];
at9FD865:
    ecx = memory<u32>(edi + 0xC);
    edi = ecx + ebp + 0x14;
    ecx = memory<u32>(edi);
    fpu.push(memory<float>(ecx + 0x444));
    esi = ecx + 0x444;
    fpu.push(memory<float>(ecx + 0x448));
    edx = ecx + 0x448;
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto at9FD88E;
    edx = esi;
at9FD88E:
    fpu.push(memory<float>(ecx + 0x434));
    ecx += 0x434u;
    fpu.push(memory<float>(edx));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9FD8A4;
    ecx = edx;
at9FD8A4:
    { const u32 bits = memory<u32>(ecx); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x10) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x24); x0 = {}; x0.u[0] = bits; }
    if (!(x0.f[0] > memory<float>(game::exe::var::rdata::rdata_D7A24C))) goto at9FD9CA;
    fpu.push(memory<float>(esp + 0x10));
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A220));
    fpu.push(memory<float>(esp + 0x24));
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    if (carry || zero) goto at9FD9C6;
    fpu.push(memory<float>(esp + 0x44));
    esp -= 0x14u;
    fpu[0] = fpu.div(fpu[0], fpu[2]);
    memory<float>(esp + 0x48) = float(fpu.pop());
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu.push(0.0);
    fpu[1] = fpu.div(fpu[0], fpu[1]); fpu.drop();
    memory<float>(esp + 0x4C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x60));
    fpu[0] = fpu.div(fpu[0], fpu[2]);
    memory<float>(esp + 0x50) = float(fpu.pop());
    fpu[1] = fpu.div(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x28) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x28));
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(0.0);
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu.push(1.0);
    memory<float>(esp + 8) = float(fpu[0]);
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3E18));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::rampThroughTwo, game::exe::fn::ai::BSP_Bot_FlyToPointHeading + 0x3B6);  // Math_InterpolateClamped
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x14));
    eax = memory<u32>(edi);
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x34));
    memory<float>(esp + 0x34) = float(fpu.pop());
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x38));
    memory<float>(esp + 0x38) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x3C));
    memory<float>(esp + 0x3C) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x474));
    fpu[0] = fpu.add(fpu[0], memory<float>(eax + 0x464));
    fpu[0] = fpu.add(fpu[0], memory<float>(eax + 0x478));
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x34));
    fpu.push(memory<float>(esp + 0x18));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x34) = float(fpu.pop());
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x38));
    memory<float>(esp + 0x38) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x3C));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    memory<float>(esp + 0x3C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x20));
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9FD9A0;
    { const u32 bits = memory<u32>(esp + 0x18); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x20) = x0.u[0];
at9FD9A0:
    fpu.push(memory<float>(esp + 0x34));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x28));
    memory<float>(esp + 0x28) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x2C));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x38));
    memory<float>(esp + 0x2C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x3C));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x30));
    memory<float>(esp + 0x30) = float(fpu.pop());
    goto at9FD9CA;
at9FD9C6:
    fpu[1] = fpu[0]; fpu.drop();
     fpu.drop();
at9FD9CA:
    edi = memory<u32>(esp + 0x1C);
at9FD9CE:
    ebp += 0x18u;
    ebx -= 1;
    if (ebx != 0) goto at9FD794;
    x0 = {};
    { const u32 bits = memory<u32>(esp + 0x20); x1 = {}; x1.u[0] = bits; }
    if (!(x1.f[0] > x0.f[0])) goto at9FDA81;
    fpu.push(memory<float>(esp + 0x28));
    fpu.push(memory<float>(esp + 0x2C));
    fpu.push(memory<float>(esp + 0x30));
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    { const double copy = fpu[2]; fpu.push(copy); }
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE3820));
    fpu.push(memory<float>(esp + 0x10));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at9FDA2F;
    fpu[0] = fpu.root(fpu[0]);  // sqrt
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    memory<float>(esp + 0x24) = float(fpu.pop());
    goto at9FDA37;
at9FDA2F:
     fpu.drop();
    memory<u32>(esp + 0x24) = x0.u[0];
at9FDA37:
    fpu.push(memory<float>(esp + 0x20));
    fpu.push(memory<float>(esp + 0x24));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9FDA4D;
    { const u32 bits = memory<u32>(esp + 0x24); x0 = {}; x0.u[0] = bits; }
    goto at9FDA53;
at9FDA4D:
    { const u32 bits = memory<u32>(esp + 0x20); x0 = {}; x0.u[0] = bits; }
at9FDA53:
    memory<u32>(esp + 0x18) = x0.u[0];
    fpu.push(memory<float>(esp + 0x18));
    fpu[0] = fpu.div(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A2B0));
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x28));
    fpu.push(memory<float>(esp + 0x10));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.div(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x28) = float(fpu.pop());
    fpu[0] = fpu.div(memory<float>(esp + 0x30), fpu[0]);
    memory<float>(esp + 0x30) = float(fpu.pop());
at9FDA81:
    esi = memory<u32>(game::exe::var::theGame);
at9FDA87:
    eax = memory<u32>(esp + 0xC8);
    fpu.push(memory<float>(esp + 0x50));
    fpu[0] = fpu.sub(fpu[0], memory<float>(eax));
    memory<float>(esp + 0x44) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x40));
    fpu[0] = fpu.sub(fpu[0], memory<float>(eax + 8));
    memory<float>(esp + 0x4C) = float(fpu.pop());
    fpu.push(0.0);
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x44));
    fpu.push(memory<float>(esp + 0x4C));
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x14));
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x10));
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    fpu[0] = fpu.root(fpu[0]);  // sqrt
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    ebp = pop(c);
    memory<float>(esp + 0xC) = float(fpu.pop());
    ebx = pop(c);
    fpu.push(0.0);
    fpu.push(memory<float>(esp + 8));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at9FDB04;
    fpu.push(1.0);
    fpu[1] = fpu.div(fpu[0], fpu[1]); fpu.drop();
    memory<float>(esp + 0x10) = float(fpu.pop());
    goto at9FDB0F;
at9FDB04:
    x0 = {};
     fpu.drop();
    memory<u32>(esp + 0x10) = x0.u[0];
at9FDB0F:
    fpu.push(memory<float>(esp + 0x3C));
    fpu.push(memory<float>(esp + 0x10));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x4C) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x44));
    memory<float>(esp + 0x54) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x4C));
    memory<float>(esp + 0x2C) = float(fpu[0]);
    fpu.push(memory<float>(esp + 0x54));
    memory<float>(esp + 0x34) = float(fpu[0]);
    fpu.push(memory<float>(esp + 0xD0));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0xC8));
    memory<float>(esp + 0x1C) = float(fpu.pop());
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D21CE8));
    fpu.push(memory<float>(esp + 0x1C));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at9FDD33;
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0xD4));
    memory<float>(esp + 0x1C) = float(fpu.pop());
    std::swap(fpu[0], fpu[1]);
    fpu[1] = arcTangent(fpu[1], fpu[0]); fpu.drop();  // atan2
    memory<float>(esp + 8) = float(fpu.pop());
    fpu.push(memory<float>(esp + 8));
    fpu[0] = fpu.sub(memory<double>(game::exe::var::rdata::rdata_CE3830), fpu[0]);
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x14));
    fpu.push(0.0);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (carry || zero) goto at9FDB99;
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3828));
    memory<float>(esp + 0x14) = float(fpu.pop());
    goto at9FDB9B;
at9FDB99:
     fpu.drop();
at9FDB9B:
    { const u32 bits = memory<u32>(esp + 0x18); x0 = {}; x0.u[0] = bits; }
    { const double left = x0.f[0], right = memory<float>(game::exe::var::rdata::rdata_D7A218); carry = !(left >= right); zero = sameOrUnordered(left, right); }
    esi = memory<u32>(esp + 0xCC);
    if (carry || zero) goto at9FDC4C;
    fpu.push(memory<float>(esp + 0x28));
    fpu.push(memory<float>(esp + 0x20));
    fpu[1] = arcTangent(fpu[1], fpu[0]); fpu.drop();  // atan2
    memory<float>(esp + 8) = float(fpu.pop());
    fpu.push(memory<float>(esp + 8));
    fpu[0] = fpu.sub(memory<double>(game::exe::var::rdata::rdata_CE3830), fpu[0]);
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    fpu.push(0.0);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (carry || zero) goto at9FDBEC;
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3828));
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
at9FDBEC:
    esp -= 8;
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x1C));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::turnBetween, game::exe::fn::ai::BSP_Bot_FlyToPointHeading + 0x68F);  // Math_SubtractWrappedAngle
    memory<float>(esp + 8) = float(fpu.pop());
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A3A0));
    fpu.push(memory<float>(esp + 8));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at9FDC2C;
    { const u32 bits = memory<u32>(esi); x0 = {}; x0.u[0] = bits; }
    if (!(x0.f[0] > memory<float>(game::exe::var::rdata::rdata_D7A218))) goto at9FDC2C;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A260); x0 = {}; x0.u[0] = bits; }
     fpu.drop();
    goto at9FDC48;
at9FDC2C:
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE3928));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9FDC4C;
    x0 = {};
    if (!(x0.f[0] > memory<float>(esi))) goto at9FDC4C;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
at9FDC48:
    memory<u32>(esi) = x0.u[0];
at9FDC4C:
    fpu.push(memory<float>(esp + 0x1C));
    esp -= 0x14u;
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A264));
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3AE8));
    memory<float>(esp + 8) = float(fpu.pop());
    fpu.push(0.0);
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE77E4));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::rampThroughTwo, game::exe::fn::ai::BSP_Bot_FlyToPointHeading + 0x70F);  // Math_InterpolateClamped
    fpu[0] = fpu.mul(fpu[0], memory<float>(esi));
    esp -= 8;
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x1C));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::addWrappedAngle, game::exe::fn::ai::BSP_Bot_FlyToPointHeading + 0x72C);  // Math_AddWrappedAngle
    fpu[0] = fpu.sub(memory<double>(game::exe::var::rdata::rdata_CE3830), fpu[0]);
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x14));
    fpu.push(0.0);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (carry || zero) goto at9FDCBC;
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3828));
    memory<float>(esp + 0x14) = float(fpu.pop());
    goto at9FDCBE;
at9FDCBC:
     fpu.drop();
at9FDCBE:
    fpu.push(memory<float>(esp + 0x14));
    x32::x87_cos(&fpu[0]);
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    memory<float>(esp + 0x4C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x14));
    x32::x87_sin(&fpu[0]);
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x1C));
    esp -= 0x14u;
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3D34));
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3AE8));
    memory<float>(esp + 8) = float(fpu.pop());
    fpu.push(1.0);
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE77E4));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::rampThroughTwo, game::exe::fn::ai::BSP_Bot_FlyToPointHeading + 0x79D);  // Math_InterpolateClamped
    memory<float>(esp + 8) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x4C));
    esi = memory<u32>(game::exe::var::theGame);
    fpu.push(memory<float>(esp + 8));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x2C) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x10));
    memory<float>(esp + 0x34) = float(fpu.pop());
    goto at9FDD39;
at9FDD33:
    fpu[2] = fpu[0]; fpu.drop();
     fpu.drop();
     fpu.drop();
at9FDD39:
    fpu.push(memory<float>(esp + 0x2C));
    push(c, ecx);
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x24));
    edx = esp + 0x68;
    ecx = esi;
    memory<float>(esp + 0x24) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x38));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x2C));
    memory<float>(esp + 0x2C) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE397C));
    memory<float>(esp) = float(fpu.pop());
    push(c, edx);
    enter(c, esp, game::exe::fn::other::BSP_GGame_NearWorldEdge, game::exe::fn::ai::BSP_Bot_FlyToPointHeading + 0x7F7);  // GGame_NearWorldEdge
    if (u8(eax) == 0) goto at9FDE8F;
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE397C));
    push(c, ecx);
    eax = esp + 0x68;
    memory<float>(esp) = float(fpu.pop());
    push(c, eax);
    ecx = esi;
    enter(c, esp, game::exe::fn::other::BSP_GGame_WorldEdgeOverrun, game::exe::fn::ai::BSP_Bot_FlyToPointHeading + 0x815);  // GGame_WorldEdgeOverrun
    fpu[0] = fpu.div(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3D68));
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(::map::edgeOf(esi).east);
    fpu[0] = fpu.add(fpu[0], ::map::edgeOf(esi).west);
    memory<float>(esp + 0x4C) = float(fpu.pop());
    fpu.push(::map::edgeOf(esi).south);
    fpu[0] = fpu.add(fpu[0], ::map::edgeOf(esi).north);
    memory<float>(esp + 0x54) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x4C));
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A280));
    fpu[1] = fpu.mul(fpu[1], fpu[0]);
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x64) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x54));
    memory<float>(esp + 0x6C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x64));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x48));
    memory<float>(esp + 0x3C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x6C));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x38));
    memory<float>(esp + 0x44) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x3C));
    fpu.push(memory<float>(esp + 0x44));
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 8) = float(fpu.pop());
    fpu.push(memory<float>(esp + 8));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0xC));
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 8) = float(fpu.pop());
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 8));
    memory<float>(esp + 8) = float(fpu.pop());
    fpu.push(memory<float>(esp + 8));
    fpu[0] = fpu.root(fpu[0]);  // sqrt
    memory<float>(esp + 8) = float(fpu.pop());
    fpu.push(memory<float>(esp + 8));
    memory<float>(esp + 8) = float(fpu.pop());
    fpu.push(0.0);
    fpu.push(memory<float>(esp + 8));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at9FDE38;
    fpu.push(1.0);
    fpu[1] = fpu.div(fpu[0], fpu[1]); fpu.drop();
    memory<float>(esp + 0xC) = float(fpu.pop());
    goto at9FDE43;
at9FDE38:
    x0 = {};
     fpu.drop();
    memory<u32>(esp + 0xC) = x0.u[0];
at9FDE43:
    fpu.push(memory<float>(esp + 0x3C));
    fpu.push(memory<float>(esp + 0xC));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x4C) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x44));
    memory<float>(esp + 0x54) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x4C));
    fpu.push(memory<float>(esp + 0x10));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x2C) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x54));
    memory<float>(esp + 0x34) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x2C));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x20));
    memory<float>(esp + 0x20) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x34));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x28));
    memory<float>(esp + 0x28) = float(fpu.pop());
at9FDE8F:
    fpu.push(memory<float>(esp + 0x28));
    fpu.push(memory<float>(esp + 0x20));
    fpu[1] = arcTangent(fpu[1], fpu[0]); fpu.drop();  // atan2
    memory<float>(esp + 8) = float(fpu.pop());
    fpu.push(memory<float>(esp + 8));
    edi = pop(c);
    fpu[0] = fpu.sub(memory<double>(game::exe::var::rdata::rdata_CE3830), fpu[0]);
    esi = pop(c);
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0xC));
    fpu.push(0.0);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (carry || zero) goto at9FDEC8;
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3828));
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0xC));
at9FDEC8:
    ecx = memory<u32>(esp + 0xA8);
    memory<u32>(x32::g_fs) = ecx;
    esp += 0xB4u;
    c.esp = esp + 0x1C; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::other::std_basic_filebuf_close_00990970), "auto_scene", "std_basic_filebuf_close", enter_990970},
    {s32(game::exe::fn::ai::BSP_Bot_FlyToPointHeading), "auto_scene", "Bot_FlyToPointHeading", enter_9FD570},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00990970 = &::game::xscene990970o::enter_990970; extern "C" void k3_00990970(x32::Cpu& c) { k3a_00990970(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_009FD570 = &::game::xscene990970o::enter_9FD570; extern "C" void k3_009FD570(x32::Cpu& c) { k3a_009FD570(c); }   // K3 direct target (batch 6: adapter of this module)
