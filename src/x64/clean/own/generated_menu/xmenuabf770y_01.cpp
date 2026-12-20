// xmenuabf770y_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenuabf770y_calls.h"
#include "../auto/plain_support.h"

namespace game::xmenuabf770y {
namespace {
// ABF770
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (B10.64 U3), kept below: still called in this file
void enter_ABF770(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1], &x2 = c.x[2], &x3 = c.x[3], &x4 = c.x[4];
    const Fpu fpu{c};
    bool carry = false, zero = false, less = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38), &word3C = memory<u32>(entry - 0x3C), &word40 = memory<u32>(entry - 0x40);
    u32 &word44 = memory<u32>(entry - 0x44), &word48 = memory<u32>(entry - 0x48), &word4C = memory<u32>(entry - 0x4C), &word50 = memory<u32>(entry - 0x50);
    u32 &word54 = memory<u32>(entry - 0x54), &word58 = memory<u32>(entry - 0x58), &word5C = memory<u32>(entry - 0x5C), &word60 = memory<u32>(entry - 0x60);
    u32 &word64 = memory<u32>(entry - 0x64), &word68 = memory<u32>(entry - 0x68), &word6C = memory<u32>(entry - 0x6C), &word70 = memory<u32>(entry - 0x70);
    u32 &word74 = memory<u32>(entry - 0x74), &word78 = memory<u32>(entry - 0x78);
    word4 = 0xFFFFFFFFu;
    eax = memory<u32>(x32::g_fs);
    word8 = game::exe::fn::eh::GuiSection_EmitGeometry;
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    x1 = {};
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x2 = {}; x2.u[0] = bits; }
    word60 = ebx;
    word64 = ebp;
    word68 = esi;
    word6C = edi;
    edi = ecx;
    { const u32 bits = memory<u32>(edi + 0xF4); x0 = {}; x0.u[0] = bits; }
    if (!(x1.f[0] > x0.f[0])) goto atABF7AB;
    x0 = x1;
    goto atABF7B3;
atABF7AB:
    if (!(x0.f[0] > x2.f[0])) goto atABF7B3;
    x0 = x2;
atABF7B3:
    fpu.push(memory<float>(edi + 0xF8));
    word70 = ecx;
    part<float>(word70, 0) = float(fpu.pop());
    memory<u32>(edi + 0xF4) = x0.u[0];
    enter(c, entry - 0x70, game::exe::fn::guiSection::normalizeAngleProvisional, game::exe::fn::menu::GuiSection_EmitGeometry + 0x5A);  // GuiSection_NormalizeAngle_Provisional
    memory<float>(edi + 0xF8) = float(fpu.pop());
    ecx = memory<u32>(edi + 0x4C);
    eax = 0;
    word70 = eax;
    word40 = eax;
    word48 = eax;
    enter(c, entry - 0x70, game::exe::fn::effects::geometry, game::exe::fn::menu::GuiSection_EmitGeometry + 0x73);  // GeneratedModel_GetGeometry
    ebx = eax;
    ecx = ebx;
    word3C = ebx;
    enter(c, entry - 0x6C, game::exe::fn::scene::streamCount, game::exe::fn::menu::GuiSection_EmitGeometry + 0x80);  // Geometry_GetVertexStreamCount
    if (eax != 0) goto atABF8CD;
    word70 = game::exe::var::text::SimpleColor_mvfm;  // "SimpleColor.mvfm"
    ecx = entry - 0x14;
    enter(c, entry - 0x70, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::menu::GuiSection_EmitGeometry + 0x96);  // NativeString_Assign
    ecx = memory<u32>(game::exe::var::mission::renderer);
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax + 0x38);
    edx = entry - 0x14;
    word70 = edx;
    word4 = 0;
    enter(c, entry - 0x70, eax, game::exe::fn::menu::GuiSection_EmitGeometry + 0xB0);
    ebp = eax;
    eax = word10;
    { const u32 result = u32(eax); zero = result == 0; }
    word4 = 0xFFFFFFFFu;
    if (zero) goto atABF849;
    ecx = word14;
    word70 = 1;
    ecx += 1;
    word74 = ecx;
    word78 = eax;
    enter(c, entry - 0x78, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::menu::GuiSection_EmitGeometry + 0xD2);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x78, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::menu::GuiSection_EmitGeometry + 0xD9);  // SizedStoragePool_ReturnBlock
atABF849:
    ecx = memory<u32>(game::exe::var::mission::renderer);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    word70 = ebp;
    word74 = 1;
    word78 = 0x92u;
    enter(c, entry - 0x78, eax, game::exe::fn::menu::GuiSection_EmitGeometry + 0xEE);
    esi = eax;
    word70 = esi;
    word74 = 0;
    ecx = ebx;
    enter(c, entry - 0x74, game::exe::fn::menu::setCorners, game::exe::fn::menu::GuiSection_EmitGeometry + 0xFA);  // Geometry_SetVertexStream
    ecx = esi + 4;
    word70 = ecx;
    enter(c, entry - 0x70, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::menu::GuiSection_EmitGeometry + 0x104);
    if (eax != 0) goto atABF880;
    edx = memory<u32>(esi);
    eax = memory<u32>(edx);
    ecx = esi;
    enter(c, entry - 0x6C, eax, game::exe::fn::menu::GuiSection_EmitGeometry + 0x110);
atABF880:
    ecx = ebp + 4;
    word70 = ecx;
    enter(c, entry - 0x70, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::menu::GuiSection_EmitGeometry + 0x11A);
    if (eax != 0) goto atABF897;
    edx = memory<u32>(ebp);
    eax = memory<u32>(edx);
    ecx = ebp;
    enter(c, entry - 0x6C, eax, game::exe::fn::menu::GuiSection_EmitGeometry + 0x127);
atABF897:
    ecx = memory<u32>(game::exe::var::mission::renderer);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x60);
    word70 = 0x65u;
    word74 = 1;
    word78 = 0x1B0u;
    enter(c, entry - 0x78, eax, game::exe::fn::menu::GuiSection_EmitGeometry + 0x13D);
    esi = eax;
    word70 = esi;
    ecx = ebx;
    enter(c, entry - 0x70, game::exe::fn::menu::setNumbers, game::exe::fn::menu::GuiSection_EmitGeometry + 0x147);  // Geometry_SetIndexStream
    ecx = esi + 4;
    word70 = ecx;
    enter(c, entry - 0x70, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::menu::GuiSection_EmitGeometry + 0x151);
    if (eax != 0) goto atABF8CD;
    edx = memory<u32>(esi);
    eax = memory<u32>(edx);
    ecx = esi;
    enter(c, entry - 0x6C, eax, game::exe::fn::menu::GuiSection_EmitGeometry + 0x15D);
atABF8CD:
    word70 = 0;
    ecx = ebx;
    enter(c, entry - 0x70, game::exe::fn::effects::vertexStream, game::exe::fn::menu::GuiSection_EmitGeometry + 0x166);  // Geometry_GetVertexStream
    fpu.push(memory<float>(edi + 0xF4));
    ebx = memory<u32>(ebx + 0x60);
    part<float>(word30, 0) = float(fpu.pop());
    fpu.push(part<float>(word30, 0));
    esi = eax;
    { const double copy = fpu[0]; fpu.push(copy); }
    word44 = ebx;
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CF0058));
    fpu[1] = fpu.mul(fpu[1], fpu[0]);
    std::swap(fpu[0], fpu[1]);
    eax = truncated(fpu.pop());  // to a whole number
    ecx = eax;
    word30 = ecx;
    fpu.push(part<s32>(word30, 0));
    memory<u32>(edi + 0x128) = ecx;
    fpu[1] = fpu.div(fpu[0], fpu[1]); fpu.drop();
    fpu[0] = fpu.sub(fpu[1], fpu[0]);
    part<float>(word30, 0) = float(fpu.pop());
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE3C70));
    fpu.push(part<float>(word30, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto atABF934;
    if (s32(ecx) >= 72) goto atABF934;
    ecx += 1;
    memory<u32>(edi + 0x128) = ecx;
atABF934:
    { const u8 left = memory<u8>(edi + 0x74), right = 0, result = u8(left - right); zero = result == 0; }
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3828));
    part<float>(word4C, 0) = float(fpu.pop());
    if (!zero) goto atAC007F;
    eax = memory<u32>(edi + 0x110);
    eax -= 0;
    if (eax == 0) goto atABF965;
    eax -= 1;
    if (eax == 0) goto atABFA26;
    eax -= 1;
    if (eax != 0) goto atAC007F;
atABF965:
    fpu.push(memory<float>(edi + 0x124));
    eax = memory<u32>(esi);
    fpu[0] = fpu.add(fpu[0], memory<float>(edi + 0x11C));
    edx = memory<u32>(eax + 0x10);
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A280));
    word70 = 0;
    fpu[1] = fpu.mul(fpu[1], fpu[0]);
    word74 = 0;
    std::swap(fpu[0], fpu[1]);
    word78 = 0x4Au;
    ecx = esi;
    part<float>(word48, 0) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x120));
    fpu[0] = fpu.add(fpu[0], memory<float>(edi + 0x118));
    fpu[1] = fpu.mul(fpu[1], fpu[0]); fpu.drop();
    part<float>(word40, 0) = float(fpu.pop());
    enter(c, entry - 0x78, edx, game::exe::fn::menu::GuiSection_EmitGeometry + 0x230);
    fpu.push(memory<float>(edi + 0x11C));
    eax = memory<u32>(esi + 0x10);
    fpu[0] = fpu.sub(fpu[0], memory<float>(edi + 0x124));
    eax += memory<u32>(esi + 8);
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A280));
    x3 = {};
    fpu[1] = fpu.mul(fpu[1], fpu[0]);
    { const u32 bits = word40; x2 = {}; x2.u[0] = bits; }
    std::swap(fpu[0], fpu[1]);
    word58 = x3.u[0];
    part<float>(word2C, 0) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x120));
    fpu[0] = fpu.sub(fpu[0], memory<float>(edi + 0x118));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    part<float>(word28, 0) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x20));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    part<float>(word20, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(edi + 0x24));
    memory<u32>(eax + 8) = x3.u[0];
    part<float>(word24, 0) = float(fpu.pop());
    fpu.push(part<float>(word20, 0));
    memory<float>(eax) = float(fpu.pop());
    fpu.push(part<float>(word24, 0));
    memory<float>(eax + 4) = float(fpu.pop());
    eax = memory<u32>(edi + 0x110);
    eax -= 0;
    if (eax == 0) goto atABFDCC;
    eax -= 2;
    if (eax != 0) goto atABFDE3;
    { const u32 bits = word48; x0 = {}; x0.u[0] = bits; }
    goto atABFDD4;
atABFA26:
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x10);
    word70 = 0;
    word74 = 0;
    word78 = 0x92u;
    ecx = esi;
    enter(c, entry - 0x78, eax, game::exe::fn::menu::GuiSection_EmitGeometry + 0x2C8);
    fpu.push(memory<float>(edi + 0x108));
    fpu.push(1.0);
    eax = memory<u32>(edi + 0x128);
    fpu[1] = fpu.sub(fpu[0], fpu[1]); fpu.drop();
    word38 = eax;
    x3 = {};
    ebp = 0;
    eax += 1;
    { const u32 result = u32(eax); zero = result == 0; less = s32(result) < 0; }
    part<float>(word28, 0) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x118));
    word58 = x3.u[0];
    part<float>(word30, 0) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x120));
    fpu.push(part<float>(word30, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(word34, 0) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x100));
    part<float>(word30, 0) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x104));
    fpu.push(part<float>(word30, 0));
    word30 = ebp;
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    fpu.push(part<float>(word34, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    fpu.push(part<s32>(word38, 0));
    fpu[3] = fpu.div(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[2]);
    part<float>(word20, 0) = float(fpu.pop());
    fpu[1] = fpu.mul(fpu[1], fpu[0]); fpu.drop();
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(word40, 0) = float(fpu.pop());
    if (less || zero) goto atABFD25;
    { const u32 bits = word4C; x4 = {}; x4.u[0] = bits; }
    fpu.push(part<float>(word58, 0));
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x2 = {}; x2.u[0] = bits; }
    setLow(eax, 0xFFu);
    part<u8>(word54, 2) = u8(u8(eax));
    part<u8>(word54, 1) = u8(u8(eax));
    part<u8>(word54, 0) = u8(u8(eax));
    part<u8>(word54, 3) = u8(u8(eax));
    part<u8>(word50, 2) = u8(u8(eax));
    part<u8>(word50, 1) = u8(u8(eax));
    part<u8>(word50, 0) = u8(u8(eax));
    part<u8>(word50, 3) = u8(u8(eax));
    edx = ebp + 1;
atABFAF3:
    if (memory<u8>(edi + 0x10C) == 0) goto atABFB04;
    fpu[0] = fpu.add(fpu[0], memory<float>(edi + 0xF8));
    goto atABFB0A;
atABFB04:
    fpu[0] = fpu.sub(memory<float>(edi + 0xF8), fpu[0]);
atABFB0A:
    part<float>(word48, 0) = float(fpu.pop());
    fpu.push(part<float>(word48, 0));
    x32::x87_sin(&fpu[0]);
    part<float>(word38, 0) = float(fpu.pop());
    fpu.push(part<float>(word38, 0));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A280));
    part<float>(word2C, 0) = float(fpu.pop());
    fpu.push(part<float>(word48, 0));
    x32::x87_cos(&fpu[0]);
    part<float>(word34, 0) = float(fpu.pop());
    fpu.push(part<float>(word34, 0));
    eax = memory<u32>(esi + 0xC);
    fpu[0] = -fpu[0];
    ecx = ebp + ebp;
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A280));
    eax *= ecx;
    fpu[1] = fpu.mul(fpu[1], fpu[0]);
    std::swap(fpu[0], fpu[1]);
    part<float>(word24, 0) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x20));
    part<float>(word48, 0) = float(fpu.pop());
    fpu.push(part<float>(word48, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    eax += memory<u32>(esi + 0x10);
    fpu.push(part<float>(word2C, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu.push(part<float>(word28, 0));
    eax += memory<u32>(esi + 8);
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[3]);
    fpu[0] = fpu.mul(fpu[0], fpu[4]);
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(word2C, 0) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x24));
    memory<u32>(eax + 8) = x3.u[0];
    part<float>(word48, 0) = float(fpu.pop());
    fpu.push(part<float>(word48, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu.push(part<float>(word24, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    fpu[4] = fpu.mul(fpu[4], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    fpu[0] = fpu.mul(fpu[0], fpu[4]);
    fpu[3] = fpu.add(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[2]);
    part<float>(word24, 0) = float(fpu.pop());
    fpu.push(part<float>(word2C, 0));
    memory<float>(eax) = float(fpu.pop());
    fpu.push(part<float>(word24, 0));
    memory<float>(eax + 4) = float(fpu.pop());
    eax = memory<u32>(esi + 0x34);
    if (s32(eax) < 0) goto atABFBD3;
    ebx = memory<u32>(esi + 0xC);
    ebp = word54;
    ebx *= ecx;
    ebx += eax;
    eax = memory<u32>(esi + 8);
    memory<u32>(ebx + eax) = ebp;
    ebp = word30;
    goto atABFBFC;
atABFBD3:
    eax = memory<u32>(esi + 0xC);
    ebx = memory<u32>(esi + 0x38);
    eax *= ecx;
    eax += memory<u32>(esi + 8);
    memory<u32>(eax + ebx) = x2.u[0];
    ebx = memory<u32>(esi + 0x3C);
    memory<u32>(eax + ebx) = x2.u[0];
    ebx = memory<u32>(esi + 0x40);
    memory<u32>(eax + ebx) = x2.u[0];
    ebx = memory<u32>(esi + 0x44);
    memory<u32>(eax + ebx) = x2.u[0];
atABFBFC:
    eax = memory<u32>(esi + 0xC);
    { const u32 bits = memory<u32>(edi + 0x124); x0 = {}; x0.u[0] = bits; }
    eax *= ecx;
    eax += memory<u32>(esi + 0x28);
    { const u32 bits = word40; x1 = {}; x1.u[0] = bits; }
    ebx = word44;
    eax += memory<u32>(esi + 8);
    memory<u32>(eax) = x1.u[0];
    memory<u32>(eax + 4) = x0.u[0];
    fpu.push(memory<float>(edi + 0x20));
    part<float>(word48, 0) = float(fpu.pop());
    eax = memory<u32>(esi + 0xC);
    fpu.push(part<float>(word48, 0));
    eax *= edx;
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu[0] = fpu.mul(fpu[0], fpu[3]);
    eax += memory<u32>(esi + 0x10);
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(word24, 0) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x24));
    eax += memory<u32>(esi + 8);
    part<float>(word48, 0) = float(fpu.pop());
    fpu.push(part<float>(word48, 0));
    memory<u32>(eax + 8) = x3.u[0];
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(word2C, 0) = float(fpu.pop());
    fpu.push(part<float>(word24, 0));
    memory<float>(eax) = float(fpu.pop());
    fpu.push(part<float>(word2C, 0));
    memory<float>(eax + 4) = float(fpu.pop());
    eax = memory<u32>(esi + 0x34);
    if (s32(eax) < 0) goto atABFC8E;
    ecx = memory<u32>(esi + 0xC);
    ebx = word50;
    ecx *= edx;
    ecx += eax;
    eax = memory<u32>(esi + 8);
    memory<u32>(ecx + eax) = ebx;
    ebx = word44;
    goto atABFCB7;
atABFC8E:
    eax = memory<u32>(esi + 0xC);
    ecx = memory<u32>(esi + 0x38);
    eax *= edx;
    eax += memory<u32>(esi + 8);
    memory<u32>(eax + ecx) = x2.u[0];
    ecx = memory<u32>(esi + 0x3C);
    memory<u32>(eax + ecx) = x2.u[0];
    ecx = memory<u32>(esi + 0x40);
    memory<u32>(eax + ecx) = x2.u[0];
    ecx = memory<u32>(esi + 0x44);
    memory<u32>(eax + ecx) = x2.u[0];
atABFCB7:
    eax = memory<u32>(esi + 0xC);
    fpu.push(part<float>(word58, 0));
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_D5C970));
    { const u32 bits = memory<u32>(edi + 0x11C); x0 = {}; x0.u[0] = bits; }
    eax *= edx;
    part<float>(word58, 0) = float(fpu.pop());
    fpu.push(part<float>(word4C, 0));
    fpu.push(part<float>(word58, 0));
    eax += memory<u32>(esi + 0x28);
    eax += memory<u32>(esi + 8);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    memory<u32>(eax) = x1.u[0];
    memory<u32>(eax + 4) = x0.u[0];
    if (carry || zero) goto atABFCFC;
    word58 = x4.u[0];
     fpu.drop();
    fpu.push(part<float>(word58, 0));
atABFCFC:
    fpu.push(part<float>(word40, 0));
    eax = memory<u32>(edi + 0x128);
    fpu[0] = fpu.add(fpu[0], part<float>(word20, 0));
    ebp += 1;
    eax += 1;
    edx += 2;
    { const u32 left = ebp, right = eax, result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    part<float>(word40, 0) = float(fpu.pop());
    word30 = ebp;
    if (less) goto atABFAF3;
     fpu.drop();
atABFD25:
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x14);
    ecx = esi;
    enter(c, entry - 0x6C, eax, game::exe::fn::menu::GuiSection_EmitGeometry + 0x5BE);
    edx = memory<u32>(ebx);
    eax = memory<u32>(edx + 0xC);
    word70 = 0;
    word74 = 0;
    word78 = 0x1B0u;
    ecx = ebx;
    enter(c, entry - 0x78, eax, game::exe::fn::menu::GuiSection_EmitGeometry + 0x5D0);
    esi = 0;
    if (s32(memory<u32>(edi + 0x128)) <= s32(esi)) goto atABFDAD;
    ebx = ebx;
atABFD50:
    { const u8 left = memory<u8>(edi + 0x10C), right = 0, result = u8(left - right); zero = result == 0; }
    ecx = esi + esi;
    memory<u16>(eax) = u16(u16(ecx));
    if (zero) goto atABFD80;
    edx = ecx + 1;
    memory<u16>(eax + 2) = u16(u16(edx));
    edx = ecx + 3;
    memory<u16>(eax + 4) = u16(u16(edx));
    eax += 6;
    memory<u16>(eax) = u16(u16(ecx));
    ecx += 2;
    memory<u16>(eax + 2) = u16(u16(edx));
    memory<u16>(eax + 4) = u16(u16(ecx));
    goto atABFD9F;
atABFD80:
    edx = ecx + 3;
    memory<u16>(eax + 2) = u16(u16(edx));
    ebp = ecx + 1;
    memory<u16>(eax + 4) = u16(u16(ebp));
    eax += 6;
    memory<u16>(eax) = u16(u16(ecx));
    ecx += 2;
    memory<u16>(eax + 2) = u16(u16(ecx));
    memory<u16>(eax + 4) = u16(u16(edx));
atABFD9F:
    esi += 1;
    eax += 6;
    if (s32(esi) < s32(memory<u32>(edi + 0x128))) goto atABFD50;
atABFDAD:
    eax = memory<u32>(ebx);
    edx = memory<u32>(eax + 0x10);
    ecx = ebx;
    enter(c, entry - 0x6C, edx, game::exe::fn::menu::GuiSection_EmitGeometry + 0x646);
    eax = memory<u32>(edi + 0x128);
    edx = eax + eax;
    ecx = eax + eax + 2;
    word48 = edx;
    goto atAC007B;
atABFDCC:
    { const u32 bits = memory<u32>(edi + 0x124); x0 = {}; x0.u[0] = bits; }
atABFDD4:
    eax = memory<u32>(esi + 0x28);
    eax += memory<u32>(esi + 8);
    memory<u32>(eax + 4) = x0.u[0];
    memory<u32>(eax) = x2.u[0];
atABFDE3:
    ecx = memory<u32>(esi + 0x34);
    { const u32 result = u32(ecx); less = s32(result) < 0; }
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x1 = {}; x1.u[0] = bits; }
    setLow(eax, 0xFFu);
    part<u8>(word50, 2) = u8(u8(eax));
    part<u8>(word50, 1) = u8(u8(eax));
    part<u8>(word50, 0) = u8(u8(eax));
    part<u8>(word50, 3) = u8(u8(eax));
    if (less) goto atABFE10;
    edx = memory<u32>(esi + 8);
    ebp = word50;
    memory<u32>(ecx + edx) = ebp;
    goto atABFE33;
atABFE10:
    edx = memory<u32>(esi + 0x38);
    ecx = memory<u32>(esi + 8);
    memory<u32>(ecx + edx) = x1.u[0];
    edx = memory<u32>(esi + 0x3C);
    memory<u32>(ecx + edx) = x1.u[0];
    edx = memory<u32>(esi + 0x40);
    memory<u32>(ecx + edx) = x1.u[0];
    edx = memory<u32>(esi + 0x44);
    memory<u32>(ecx + edx) = x1.u[0];
atABFE33:
    edx = memory<u32>(edi + 0x128);
    ecx = 1;
    edx += 2;
    if (s32(edx) <= s32(ecx)) goto atAC0008;
    { const u32 bits = word4C; x4 = {}; x4.u[0] = bits; }
    fpu.push(part<float>(word58, 0));
    part<u8>(word50, 2) = u8(u8(eax));
    part<u8>(word50, 1) = u8(u8(eax));
    part<u8>(word50, 0) = u8(u8(eax));
    part<u8>(word50, 3) = u8(u8(eax));
    edx = word50;
atABFE67:
    if (memory<u8>(edi + 0x10C) == 0) goto atABFE78;
    fpu[0] = fpu.add(fpu[0], memory<float>(edi + 0xF8));
    goto atABFE7E;
atABFE78:
    fpu[0] = fpu.sub(memory<float>(edi + 0xF8), fpu[0]);
atABFE7E:
    part<float>(word50, 0) = float(fpu.pop());
    fpu.push(part<float>(word50, 0));
    x32::x87_sin(&fpu[0]);
    part<float>(word30, 0) = float(fpu.pop());
    fpu.push(part<float>(word30, 0));
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A280));
    fpu[1] = fpu.mul(fpu[1], fpu[0]);
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(word20, 0) = float(fpu.pop());
    fpu.push(part<float>(word50, 0));
    x32::x87_cos(&fpu[0]);
    part<float>(word34, 0) = float(fpu.pop());
    fpu.push(part<float>(word34, 0));
    eax = memory<u32>(esi + 0xC);
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A280));
    eax *= ecx;
    fpu[1] = fpu.mul(fpu[1], fpu[0]);
    fpu[1] = fpu.sub(fpu[0], fpu[1]); fpu.drop();
    part<float>(word24, 0) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x20));
    eax += memory<u32>(esi + 0x10);
    fpu[0] = fpu.mul(fpu[0], part<float>(word20, 0));
    eax += memory<u32>(esi + 8);
    part<float>(word20, 0) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x24));
    fpu[0] = fpu.mul(fpu[0], part<float>(word24, 0));
    memory<u32>(eax + 8) = x3.u[0];
    part<float>(word24, 0) = float(fpu.pop());
    fpu.push(part<float>(word20, 0));
    memory<float>(eax) = float(fpu.pop());
    fpu.push(part<float>(word24, 0));
    memory<float>(eax + 4) = float(fpu.pop());
    eax = memory<u32>(esi + 0x34);
    if (s32(eax) < 0) goto atABFF05;
    ebp = memory<u32>(esi + 0xC);
    ebp *= ecx;
    ebp += eax;
    eax = memory<u32>(esi + 8);
    memory<u32>(eax + ebp) = edx;
    goto atABFF2E;
atABFF05:
    eax = memory<u32>(esi + 0xC);
    ebp = memory<u32>(esi + 0x38);
    eax *= ecx;
    eax += memory<u32>(esi + 8);
    memory<u32>(eax + ebp) = x1.u[0];
    ebp = memory<u32>(esi + 0x3C);
    memory<u32>(eax + ebp) = x1.u[0];
    ebp = memory<u32>(esi + 0x40);
    memory<u32>(eax + ebp) = x1.u[0];
    ebp = memory<u32>(esi + 0x44);
    memory<u32>(eax + ebp) = x1.u[0];
atABFF2E:
    eax = memory<u32>(edi + 0x110);
    eax -= 0;
    if (eax == 0) goto atABFFAD;
    eax -= 2;
    if (eax != 0) goto atABFFCA;
    fpu.push(memory<float>(edi + 0xFC));
    fpu[0] = fpu.add(fpu[0], part<float>(word50, 0));
    part<float>(word20, 0) = float(fpu.pop());
    fpu.push(part<float>(word20, 0));
    x32::x87_sin(&fpu[0]);
    part<float>(word38, 0) = float(fpu.pop());
    fpu.push(part<float>(word38, 0));
    fpu[0] = fpu.mul(fpu[0], part<float>(word28, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(word40, 0));
    part<float>(word24, 0) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0xFC));
    fpu[0] = fpu.add(fpu[0], part<float>(word50, 0));
    part<float>(word20, 0) = float(fpu.pop());
    fpu.push(part<float>(word20, 0));
    x32::x87_cos(&fpu[0]);
    part<float>(word44, 0) = float(fpu.pop());
    eax = memory<u32>(esi + 0xC);
    fpu.push(part<float>(word44, 0));
    fpu[0] = fpu.mul(fpu[0], part<float>(word2C, 0));
    eax *= ecx;
    fpu[0] = fpu.add(fpu[0], part<float>(word48, 0));
    part<float>(word20, 0) = float(fpu.pop());
    fpu.push(part<float>(word24, 0));
    eax += memory<u32>(esi + 0x28);
    eax += memory<u32>(esi + 8);
    memory<float>(eax) = float(fpu.pop());
    fpu.push(part<float>(word20, 0));
    memory<float>(eax + 4) = float(fpu.pop());
    goto atABFFCA;
atABFFAD:
    eax = memory<u32>(esi + 0xC);
    { const u32 bits = memory<u32>(edi + 0x11C); x0 = {}; x0.u[0] = bits; }
    eax *= ecx;
    eax += memory<u32>(esi + 0x28);
    eax += memory<u32>(esi + 8);
    memory<u32>(eax) = x2.u[0];
    memory<u32>(eax + 4) = x0.u[0];
atABFFCA:
    fpu.push(part<float>(word58, 0));
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_D5C970));
    part<float>(word58, 0) = float(fpu.pop());
    fpu.push(part<float>(word4C, 0));
    fpu.push(part<float>(word58, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto atABFFF2;
    word58 = x4.u[0];
     fpu.drop();
    fpu.push(part<float>(word58, 0));
atABFFF2:
    eax = memory<u32>(edi + 0x128);
    ecx += 1;
    eax += 2;
    if (s32(ecx) < s32(eax)) goto atABFE67;
     fpu.drop();
atAC0008:
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x14);
    ecx = esi;
    enter(c, entry - 0x6C, eax, game::exe::fn::menu::GuiSection_EmitGeometry + 0x8A1);
    edx = memory<u32>(ebx);
    eax = memory<u32>(edx + 0xC);
    word70 = 0;
    word74 = 0;
    word78 = 0xD8u;
    ecx = ebx;
    enter(c, entry - 0x78, eax, game::exe::fn::menu::GuiSection_EmitGeometry + 0x8B3);
    ecx = 0;
    if (s32(memory<u32>(edi + 0x128)) <= s32(ecx)) goto atAC0065;
    ecx = ecx;
atAC0030:
    memory<u16>(eax) = u16(0);
    { const u8 left = memory<u8>(edi + 0x10C), right = 0, result = u8(left - right); zero = result == 0; }
    edx = u16(ecx);
    if (zero) goto atAC0049;
    esi = edx + 1;
    edx += 2;
    goto atAC004F;
atAC0049:
    esi = edx + 2;
    edx += 1;
atAC004F:
    memory<u16>(eax + 4) = u16(u16(edx));
    memory<u16>(eax + 2) = u16(u16(esi));
    ecx += 1;
    eax += 6;
    if (s32(ecx) < s32(memory<u32>(edi + 0x128))) goto atAC0030;
atAC0065:
    edx = memory<u32>(ebx);
    eax = memory<u32>(edx + 0x10);
    ecx = ebx;
    enter(c, entry - 0x6C, eax, game::exe::fn::menu::GuiSection_EmitGeometry + 0x8FE);
    eax = memory<u32>(edi + 0x128);
    ecx = eax + 2;
    word48 = eax;
atAC007B:
    word40 = ecx;
atAC007F:
    ecx = word3C;
    setLow(ebx, 1);
    enter(c, entry - 0x6C, game::exe::fn::menu::elements, game::exe::fn::menu::GuiSection_EmitGeometry + 0x91A);  // MeshObject_GetCount58
    if (eax != 0) goto atAC0130;
    ecx = eax + 0x60;
    enter(c, entry - 0x6C, game::exe::fn::section::take, game::exe::fn::menu::GuiSection_EmitGeometry + 0x92A);  // DrawSectionPool_AllocateStaticSlot
    word20 = eax;
    ebp = 0;
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    word4 = 1;
    if (zero) goto atAC00B5;
    ecx = eax;
    enter(c, entry - 0x6C, game::exe::fn::render::startSection, game::exe::fn::menu::GuiSection_EmitGeometry + 0x943);  // DrawSection_Construct
    goto atAC00B7;
atAC00B5:
    eax = 0;
atAC00B7:
    word70 = 1;
    word74 = 0xFu;
    ecx = entry - 0x14;
    word4 = 0xFFFFFFFFu;
    esi = eax;
    word14 = ebp;
    word10 = ebp;
    enter(c, entry - 0x74, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::menu::GuiSection_EmitGeometry + 0x966);  // NativeString_Resize
    eax = word10;
    if (eax == ebp) goto atAC00F4;
    ecx = word14;
    ecx += 1;
    word70 = ecx;
    word74 = game::exe::var::text::GuiDefault_mshd;  // "GuiDefault.mshd"
    word78 = eax;
    enter(c, entry - 0x78, game::exe::fn::other::memcpy, game::exe::fn::menu::GuiSection_EmitGeometry + 0x981);  // _memcpy
atAC00F4:
    ecx = entry - 0x14;
    word4 = 2;
    enter(c, entry - 0x6C, game::exe::fn::menu::createMaterial, game::exe::fn::menu::GuiSection_EmitGeometry + 0x995);  // Material_CreateForEffectName
    ebp = eax;
    eax = word10;
    { const u32 result = u32(eax); zero = result == 0; }
    word4 = 0xFFFFFFFFu;
    if (zero) goto atAC015B;
    ecx = word14;
    word70 = 1;
    ecx += 1;
    word74 = ecx;
    word78 = eax;
    enter(c, entry - 0x78, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::menu::GuiSection_EmitGeometry + 0x9B7);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x78, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::menu::GuiSection_EmitGeometry + 0x9BE);  // SizedStoragePool_ReturnBlock
    goto atAC015B;
atAC0130:
    ecx = word3C;
    word70 = 0;
    enter(c, entry - 0x70, game::exe::fn::effects::part, game::exe::fn::menu::GuiSection_EmitGeometry + 0x9CB);  // MeshObject_GetElement
    ebx = memory<u32>(game::exe::var::imports::interlockedIncrement);
    esi = eax;
    edx = esi + 4;
    word70 = edx;
    enter(c, entry - 0x70, ebx, game::exe::fn::menu::GuiSection_EmitGeometry + 0x9D9);
    ebp = memory<u32>(esi + 0x20);
    edx = ebp + 4;
    word70 = edx;
    part<u8>(word5C, 3) = u8(0);
    enter(c, entry - 0x70, ebx, game::exe::fn::menu::GuiSection_EmitGeometry + 0x9E7);
    setLow(ebx, part<u8>(word5C, 3));
atAC015B:
    eax = 0;
    word70 = 1;
    word74 = 0x11u;
    ecx = entry - 0x1C;
    word1C = eax;
    word18 = eax;
    enter(c, entry - 0x74, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::menu::GuiSection_EmitGeometry + 0xA02);  // NativeString_Resize
    eax = word18;
    if (eax == 0) goto atAC0190;
    ecx = word1C;
    ecx += 1;
    word70 = ecx;
    word74 = game::exe::var::text::cOverbrightFactor;  // "cOverbrightFactor"
    word78 = eax;
    enter(c, entry - 0x78, game::exe::fn::other::memcpy, game::exe::fn::menu::GuiSection_EmitGeometry + 0xA1D);  // _memcpy
atAC0190:
    edx = edi + 0x94;
    word70 = edx;
    eax = entry - 0x1C;
    word74 = eax;
    ecx = ebp;
    word4 = 3;
    enter(c, entry - 0x74, game::exe::fn::effects::numberOfMaterial, game::exe::fn::menu::GuiSection_EmitGeometry + 0xA3B);  // Material_RegisterFloatParameter
    eax = word18;
    { const u32 result = u32(eax); zero = result == 0; }
    word4 = 0xFFFFFFFFu;
    if (zero) goto atAC01D2;
    ecx = word1C;
    word70 = 1;
    ecx += 1;
    word74 = ecx;
    word78 = eax;
    enter(c, entry - 0x78, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::menu::GuiSection_EmitGeometry + 0xA5B);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x78, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::menu::GuiSection_EmitGeometry + 0xA62);  // SizedStoragePool_ReturnBlock
atAC01D2:
    ecx = memory<u32>(edi + 0x114);
    word70 = ecx;
    word74 = 0;
    ecx = ebp;
    enter(c, entry - 0x74, game::exe::fn::material::setTextureSlot, game::exe::fn::menu::GuiSection_EmitGeometry + 0xA72);  // Material_SetTextureSlot
    word70 = ebp;
    ecx = esi;
    enter(c, entry - 0x70, game::exe::fn::section::setMaterial, game::exe::fn::menu::GuiSection_EmitGeometry + 0xA7A);  // DrawSection_SetMaterial
    edx = ebp + 4;
    word70 = edx;
    enter(c, entry - 0x70, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::menu::GuiSection_EmitGeometry + 0xA84);
    if (eax != 0) goto atAC0201;
    eax = memory<u32>(ebp);
    edx = memory<u32>(eax);
    ecx = ebp;
    enter(c, entry - 0x6C, edx, game::exe::fn::menu::GuiSection_EmitGeometry + 0xA91);
atAC0201:
    ecx = word48;
    ebp = word3C;
    eax = 0;
    memory<u32>(esi + 0xC) = eax;
    memory<u32>(esi + 0x14) = eax;
    eax = word40;
    memory<u32>(esi + 0x18) = ecx;
    word70 = ebp;
    ecx = esi;
    memory<u32>(esi + 8) = 4;
    memory<u32>(esi + 0x10) = eax;
    enter(c, entry - 0x70, game::exe::fn::menu::rebuildLayout, game::exe::fn::menu::GuiSection_EmitGeometry + 0xABA);  // DrawSection_RebuildVertexLayout
    if (u8(ebx) == 0) goto atAC0236;
    word70 = esi;
    ecx = ebp;
    enter(c, entry - 0x70, game::exe::fn::menu::appendSection, game::exe::fn::menu::GuiSection_EmitGeometry + 0xAC6);  // Geometry_AppendDrawSection
atAC0236:
    edx = esi + 4;
    word70 = edx;
    enter(c, entry - 0x70, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::menu::GuiSection_EmitGeometry + 0xAD0);
    if (eax != 0) goto atAC024C;
    eax = memory<u32>(esi);
    edx = memory<u32>(eax);
    ecx = esi;
    enter(c, entry - 0x6C, edx, game::exe::fn::menu::GuiSection_EmitGeometry + 0xADC);
atAC024C:
    ecx = edi;
    enter(c, entry - 0x6C, game::exe::fn::widget::recompose, game::exe::fn::menu::GuiSection_EmitGeometry + 0xAE3);  // GuiWidget_RecomposeLocalTransform
    eax = memory<u32>(edi);
    edx = memory<u32>(eax + 0x50);
    ecx = edi + 0x50;
    word70 = ecx;
    ecx = edi;
    enter(c, entry - 0x70, edx, game::exe::fn::menu::GuiSection_EmitGeometry + 0xAF0);
    ecx = wordC;
    edi = word6C;
    esi = word68;
    ebp = word64;
    ebx = word60;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 4; return;
}


// AD0D80
// to polish: 71 places without a name, block left with break, long
s32 GuiFrameBox_RebuildGeometry(GuiFrameBox* self, s32 arg1) {
    self->stateIndex = u16(arg1);
    auto* geometry = exe::GeneratedModel_GetGeometry(self->sceneNode, 0);
    struct { String part; u8 rest[28]; } string_{};
    String& string = string_.part;
    at<s32>(&string, 16) = addressOf(geometry);
    if (exe::Geometry_GetVertexStreamCount(geometry) == 0) {
        exe::NativeString_Assign(advance(&string, 8), kText_SimpleColor_mvfm);
        auto* result = callVirtual<Object_25*>(g_F8D394.get(), 14, {advance(&string, 8)});
        advance(&string, 8)->destroy();
        auto* result2 = callVirtual<Object_5*>(g_F8D394.get(), 23, {54, 1, result});
        exe::Geometry_SetVertexStream(geometry, 0, result2);
        letGo(result2);
        letGo(result);
    }
    Object_7* vertexStream{};
    s32 value{};
    Material* forEffectName{};
    do {
        vertexStream = exe::Geometry_GetVertexStream(geometry, 0);
        callVirtual(vertexStream, 4, {54, 0, 0});
        if (exe::MeshObject_GetCount58(geometry) == 0) {
            at<s32>(&string, 8) = addressOf(exe::DrawSection_Create());
            exe::NativeString_Assign(&string, s32(game::exe::var::strings::empty));
            auto* string2 = &self->field_104;
            const s32 value2 = exe::NativeString_NotEqualCaseInsensitive(string2, &string);
            string.destroy();
            if (u8(value2) == 0) {
                s32 value3{};
                s32 value4{};
                if (self->secondPair == 0) {
                    exe::NativeString_Assign(advance(&string, 20), kText_guifade_mshd);
                    forEffectName = exe::Material_CreateForEffectName(advance(&string, 20));
                    value4 = at<s32>(&string, 24);
                    if (value4 == 0) {
                        value = 1;
                        break;
                    }
                    value3 = at<s32>(&string, 20);
                }
                else {
                    exe::NativeString_Assign(advance(&string, 28), kText_GuiDefault_mshd);
                    forEffectName = exe::Material_CreateForEffectName(advance(&string, 28));
                    value4 = at<s32>(&string, 32);
                    if (value4 == 0) {
                        value = 1;
                        break;
                    }
                    value3 = at<s32>(&string, 28);
                }
                SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(value3 + 1);
                auto* singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool);
                exe::SizedStoragePool_ReturnBlock(singleton, singleton, value4, sizedStoragePool, 1);
                value = 1;
            }
            else {
                forEffectName = exe::Material_CreateForEffectName(string2);
                value = 1;
            }
        }
        else {
            auto* element = exe::MeshObject_GetElement(geometry, 0);
            const s32 global_CE221C = g_CE221C;
            at<s32>(&string, 8) = addressOf(element);
            call(u32(global_CE221C), 0, {&element->references});
            forEffectName = element->material.get();
            call(u32(global_CE221C), 0, {&forEffectName->references});
            value = 0;
        }
    } while (false);
    string.construct(pointer<char>(kText_cOverbrightFactor));
    exe::Material_RegisterFloatParameter(forEffectName, &string, &self->field_94);
    string.destroy();
    string.construct(pointer<char>(kText_cLowColor));
    exe::Material_RegisterFloat4Parameter(forEffectName, &string, &self->field_A4);
    string.destroy();
    string.construct(pointer<char>(kText_cHighColor));
    exe::Material_RegisterFloat4Parameter(forEffectName, &string, &self->field_B4);
    string.destroy();
    string.construct(pointer<char>(kText_cBlendFactor));
    exe::Material_RegisterFloatParameter(forEffectName, &string, &self->field_C4);
    string.destroy();
    exe::UIContext_RegisterClipParameters(self, forEffectName);
    exe::Material_SetParameterOwner(forEffectName, self, 1);
    DrawSection* drawSection = pointer<DrawSection>(at<s32>(&string, 8));
    drawSection->primitiveType = 4;
    drawSection->threshold = 0;
    drawSection->actualFileTypeIds0109db58 = 0;
    drawSection->adoptedSubstreams = 54;
    drawSection->depth = 18;
    if (self->secondPair == 0) {
        exe::Material_SetTextureSlot(forEffectName, 0, 0);
    }
    else {
        const s32 value5 = s16(self->stateIndex);
        checked::checkIndex<44>(&self->states, value5);
        Object_26* object = pointer<Object_26>(value5 * 44 + self->firstPair);
        exe::Material_SetTextureSlot(forEffectName, 0, object->field_0);
        self->size = object->field_14;
        self->field_24 = object->field_18;
        self->pivot = object->field_C;
        self->field_1C = object->field_10;
    }
    const s32 value_74 = self->field_74;
    part<u8>(string.length, 2) = 255;
    part<u8>(string.length, 1) = 255;
    part<u8>(string.length, 0) = 255;
    part<u8>(string.length, 3) = 255;
    if (value_74 == 0) {
        if (self->secondPair == 0) {
            callVirtual(self, 31 /* WriteNineSliceGeometry */, {vertexStream, &self->size});
        }
        else {
            Object_27* object2 = pointer<Object_27>(exe::STL_Vector_FrameBoxState_At(&self->states, s16(self->stateIndex)) + 20);
            self->pivot = at<float>(object2, -8);
            self->field_1C = at<float>(object2, -4);
            self->size = object2->field_0;
            self->field_24 = object2->field_4;
            callVirtual(self, 31 /* WriteNineSliceGeometry */, {vertexStream, object2});
        }
        const s32 length2 = string.length;
        s32 value6 = 2;
        do {
            const s32 value_34 = vertexStream->field_34;
            if (value_34 < 0) {
                auto* object3 = as<Object_10>(&vertexStream->field_8->items_0[(value6 - 2) * vertexStream->field_C]);
                at<float>(vertexStream->field_38, s32(addressOf(object3))) = 1.0f;
                at<float>(vertexStream->field_3C, s32(addressOf(object3))) = 1.0f;
                at<float>(vertexStream->field_40, s32(addressOf(object3))) = 1.0f;
                at<float>(vertexStream->field_44, s32(addressOf(object3))) = 1.0f;
            }
            else {
                auto* object4 = as<Object_10>(&vertexStream->field_8->items_0[(value6 - 2) * vertexStream->field_C]);
                at<s32>(object4, value_34) = length2;
            }
            const s32 value_342 = vertexStream->field_34;
            if (value_342 < 0) {
                auto* object5 = as<Object_10>(&vertexStream->field_8->items_0[(value6 - 1) * vertexStream->field_C]);
                at<float>(vertexStream->field_38, s32(addressOf(object5))) = 1.0f;
                at<float>(vertexStream->field_3C, s32(addressOf(object5))) = 1.0f;
                at<float>(vertexStream->field_40, s32(addressOf(object5))) = 1.0f;
                at<float>(vertexStream->field_44, s32(addressOf(object5))) = 1.0f;
            }
            else {
                auto* object6 = as<Object_10>(&vertexStream->field_8->items_0[(value6 - 1) * vertexStream->field_C]);
                at<s32>(object6, value_342) = length2;
            }
            const s32 value_343 = vertexStream->field_34;
            if (value_343 < 0) {
                auto* object7 = as<Object_10>(&vertexStream->field_8->items_0[vertexStream->field_C * value6]);
                at<float>(vertexStream->field_38, s32(addressOf(object7))) = 1.0f;
                at<float>(vertexStream->field_3C, s32(addressOf(object7))) = 1.0f;
                at<float>(vertexStream->field_40, s32(addressOf(object7))) = 1.0f;
                at<float>(vertexStream->field_44, s32(addressOf(object7))) = 1.0f;
            }
            else {
                at<s32>(vertexStream->field_8, vertexStream->field_C * value6 + value_343) = length2;
            }
            const s32 value_344 = vertexStream->field_34;
            if (value_344 < 0) {
                auto* object8 = as<Object_10>(&vertexStream->field_8->items_0[(value6 + 1) * vertexStream->field_C]);
                at<float>(vertexStream->field_38, s32(addressOf(object8))) = 1.0f;
                at<float>(vertexStream->field_3C, s32(addressOf(object8))) = 1.0f;
                at<float>(vertexStream->field_40, s32(addressOf(object8))) = 1.0f;
                at<float>(vertexStream->field_44, s32(addressOf(object8))) = 1.0f;
            }
            else {
                auto* object9 = as<Object_10>(&vertexStream->field_8->items_0[(value6 + 1) * vertexStream->field_C]);
                at<s32>(object9, value_344) = length2;
            }
            const s32 value_345 = vertexStream->field_34;
            if (value_345 < 0) {
                auto* object10 = as<Object_10>(&vertexStream->field_8->items_0[(value6 + 2) * vertexStream->field_C]);
                at<float>(vertexStream->field_38, s32(addressOf(object10))) = 1.0f;
                at<float>(vertexStream->field_3C, s32(addressOf(object10))) = 1.0f;
                at<float>(vertexStream->field_40, s32(addressOf(object10))) = 1.0f;
                at<float>(vertexStream->field_44, s32(addressOf(object10))) = 1.0f;
            }
            else {
                auto* object11 = as<Object_10>(&vertexStream->field_8->items_0[(value6 + 2) * vertexStream->field_C]);
                at<s32>(object11, value_345) = length2;
            }
            const s32 value_346 = vertexStream->field_34;
            if (value_346 < 0) {
                auto* object12 = as<Object_10>(&vertexStream->field_8->items_0[(value6 + 3) * vertexStream->field_C]);
                at<float>(vertexStream->field_38, s32(addressOf(object12))) = 1.0f;
                at<float>(vertexStream->field_3C, s32(addressOf(object12))) = 1.0f;
                at<float>(vertexStream->field_40, s32(addressOf(object12))) = 1.0f;
                at<float>(vertexStream->field_44, s32(addressOf(object12))) = 1.0f;
            }
            else {
                auto* object13 = as<Object_10>(&vertexStream->field_8->items_0[(value6 + 3) * vertexStream->field_C]);
                at<s32>(object13, value_346) = length2;
            }
            const s32 value_347 = vertexStream->field_34;
            if (value_347 < 0) {
                auto* object14 = as<Object_10>(&vertexStream->field_8->items_0[(value6 + 4) * vertexStream->field_C]);
                at<float>(vertexStream->field_38, s32(addressOf(object14))) = 1.0f;
                at<float>(vertexStream->field_3C, s32(addressOf(object14))) = 1.0f;
                at<float>(vertexStream->field_40, s32(addressOf(object14))) = 1.0f;
                at<float>(vertexStream->field_44, s32(addressOf(object14))) = 1.0f;
            }
            else {
                auto* object15 = as<Object_10>(&vertexStream->field_8->items_0[(value6 + 4) * vertexStream->field_C]);
                at<s32>(object15, value_347) = length2;
            }
            const s32 value_348 = vertexStream->field_34;
            if (value_348 < 0) {
                auto* object16 = as<Object_10>(&vertexStream->field_8->items_0[(value6 + 5) * vertexStream->field_C]);
                at<float>(vertexStream->field_38, s32(addressOf(object16))) = 1.0f;
                at<float>(vertexStream->field_3C, s32(addressOf(object16))) = 1.0f;
                at<float>(vertexStream->field_40, s32(addressOf(object16))) = 1.0f;
                at<float>(vertexStream->field_44, s32(addressOf(object16))) = 1.0f;
            }
            else {
                auto* object17 = as<Object_10>(&vertexStream->field_8->items_0[(value6 + 5) * vertexStream->field_C]);
                at<s32>(object17, value_348) = length2;
            }
            const s32 value_349 = vertexStream->field_34;
            if (value_349 < 0) {
                auto* object18 = as<Object_10>(&vertexStream->field_8->items_0[(value6 + 6) * vertexStream->field_C]);
                at<float>(vertexStream->field_38, s32(addressOf(object18))) = 1.0f;
                at<float>(vertexStream->field_3C, s32(addressOf(object18))) = 1.0f;
                at<float>(vertexStream->field_40, s32(addressOf(object18))) = 1.0f;
                at<float>(vertexStream->field_44, s32(addressOf(object18))) = 1.0f;
            }
            else {
                auto* object19 = as<Object_10>(&vertexStream->field_8->items_0[(value6 + 6) * vertexStream->field_C]);
                at<s32>(object19, value_349) = length2;
            }
            value6 += 9;
        } while (value6 - 2 < 54);
    }
    callVirtual(vertexStream, 5);
    exe::GuiWidget_RecomposeLocalTransform(self);
    DrawSection* drawSection2 = pointer<DrawSection>(at<s32>(&string, 8));
    exe::DrawSection_SetMaterial(drawSection2, forEffectName);
    const s32 global_CE2220 = g_CE2220;
    if (call<s32>(u32(global_CE2220), 0, {&forEffectName->references}) == 0) {
        callVirtual(forEffectName, 0 /* InvokeDeletingDestructor */);
    }
    Geometry* geometry2 = pointer<Geometry>(at<s32>(&string, 16));
    exe::DrawSection_RebuildVertexLayout(drawSection2, geometry2);
    if (u8(value) != 0) exe::Geometry_AppendDrawSection(geometry2, drawSection2);
    if (call<s32>(u32(global_CE2220), 0, {&drawSection2->references}) == 0) {
        callVirtual(drawSection2, 0 /* InvokeDeletingDestructor */);
    }
    return callVirtual<s32>(self, 20 /* SetColor */, {&self->colour});
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::GuiSection_EmitGeometry), "auto_menu", "GuiSection_EmitGeometry", enter_ABF770},
    {EXE_ROW(fn::menu::GuiFrameBox_RebuildGeometry), "auto_menu", "GuiFrameBox_RebuildGeometry", GAME_MEMBER(GuiFrameBox_RebuildGeometry)},
};
const bool installed = install(rows);
}  // namespace
}
