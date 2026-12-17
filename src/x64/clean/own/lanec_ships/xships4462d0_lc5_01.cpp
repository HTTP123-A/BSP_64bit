// xships4462d0_lc5_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships4462d0_lc5_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xships4462d0_lc5 {
namespace {
// 4462D0
// to be polished: plain form, because: plain form asked for
void enter_4462D0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1], &x2 = c.x[2], &x3 = c.x[3];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38), &word3C = memory<u32>(entry - 0x3C), &word40 = memory<u32>(entry - 0x40);
    u32 &word44 = memory<u32>(entry - 0x44), &word48 = memory<u32>(entry - 0x48), &word4C = memory<u32>(entry - 0x4C), &word50 = memory<u32>(entry - 0x50);
    u32 &word54 = memory<u32>(entry - 0x54), &word58 = memory<u32>(entry - 0x58), &word5C = memory<u32>(entry - 0x5C), &word60 = memory<u32>(entry - 0x60);
    u32 &word64 = memory<u32>(entry - 0x64), &word68 = memory<u32>(entry - 0x68);
    word54 = ebx;
    word58 = ebp;
    word5C = esi;
    ebp = 0;
    word60 = edi;
    edi = ecx;
    word4C = ebp;
at4462E0:
    ecx = memory<u32>(edi + 0x14);
    if (ecx == 0) goto at44651C;
    eax = memory<u32>(edi + 0x18);
    eax -= ecx;
    eax = u32(s32(eax) >> 5);
    if (ebp >= eax) goto at44651C;
    if (ecx == 0) goto at44630B;
    eax = memory<u32>(edi + 0x18);
    eax -= ecx;
    eax = u32(s32(eax) >> 5);
    if (ebp < eax) goto at446310;
at44630B:
    enter(c, entry - 0x60, game::exe::fn::crt::invalidParameter, game::exe::fn::ships::BSP_GameDynamicsList_ApplyBuoyancyStep + 0x40);  // LIBCRT_unmatched_00bf6713
at446310:
    eax = memory<u32>(edi + 0x14);
    ecx = word4C;
    esi = memory<u32>(eax + ecx + 0xC);
    ecx = esi;
    enter(c, entry - 0x60, game::exe::fn::object::fieldAt8Accessor, game::exe::fn::ships::BSP_GameDynamicsList_ApplyBuoyancyStep + 0x52);  // Object_FieldAt8Accessor
    edx = memory<u32>(game::exe::var::theGame);
    ecx = memory<u32>(edx + 0x19F0);
    ebx = eax;
    fpu.push(memory<float>(ebx + 0x2C));
    part<float>(word64, 0) = float(fpu.pop());
    fpu.push(memory<float>(ebx + 0x24));
    part<float>(word68, 0) = float(fpu.pop());
    enter(c, entry - 0x68, game::exe::fn::sea::waveHeight, game::exe::fn::ships::BSP_GameDynamicsList_ApplyBuoyancyStep + 0x75);  // GameWorld_SampleWaterHeight
    eax = entry - 0x24;
    part<float>(word34, 0) = float(fpu.pop());
    word64 = eax;
    ecx = entry - 0x18;
    word68 = ecx;
    ecx = esi;
    enter(c, entry - 0x68, game::exe::fn::ship::sprayAbove, game::exe::fn::ships::BSP_GameDynamicsList_ApplyBuoyancyStep + 0x8A);
    fpu.push(part<float>(word24, 0));
    fpu[0] = fpu.sub(fpu[0], part<float>(word18, 0));
    { const u32 bits = memory<u32>(ebx + 4); x0 = {}; x0.u[0] = bits; }
    x2 = {};
    { const double left = x0.f[0], right = x2.f[0]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x1 = {}; x1.u[0] = bits; }
    part<float>(word30, 0) = float(fpu.pop());
    fpu.push(part<float>(word20, 0));
    fpu[0] = fpu.sub(fpu[0], part<float>(word14, 0));
    part<float>(word2C, 0) = float(fpu.pop());
    fpu.push(part<float>(word1C, 0));
    fpu[0] = fpu.sub(fpu[0], part<float>(word10, 0));
    part<float>(word28, 0) = float(fpu.pop());
    if (carry || zero) goto at44639B;
    word44 = x0.u[0];
    goto at4463A8;
at44639B:
    x3 = x1;
    x3.f[0] -= x0.f[0];
    word44 = x3.u[0];
at4463A8:
    { const u32 bits = memory<u32>(ebx + 0x10); x0 = {}; x0.u[0] = bits; }
    if (!(x0.f[0] > x2.f[0])) goto at4463BA;
    word48 = x0.u[0];
    goto at4463C7;
at4463BA:
    x3 = x1;
    x3.f[0] -= x0.f[0];
    word48 = x3.u[0];
at4463C7:
    { const u32 bits = memory<u32>(ebx + 0x1C); x0 = {}; x0.u[0] = bits; }
    if (!(x0.f[0] > x2.f[0])) goto at4463D9;
    word40 = x0.u[0];
    goto at4463E3;
at4463D9:
    x1.f[0] -= x0.f[0];
    word40 = x1.u[0];
at4463E3:
    fpu.push(part<float>(word48, 0));
    fpu[0] = fpu.mul(fpu[0], part<float>(word2C, 0));
    fpu.push(part<float>(word44, 0));
    fpu[0] = fpu.mul(fpu[0], part<float>(word30, 0));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    fpu.push(part<float>(word40, 0));
    fpu[0] = fpu.mul(fpu[0], part<float>(word28, 0));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A280));
    part<float>(word38, 0) = float(fpu.pop());
    fpu.push(memory<float>(ebx + 0x28));
    part<float>(word3C, 0) = float(fpu.pop());
    fpu.push(part<float>(word3C, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu.push(part<float>(word38, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(word38, 0) = float(fpu.pop());
    fpu.push(part<float>(word34, 0));
    fpu.push(part<float>(word38, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[3]);
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(word34, 0) = float(fpu.pop());
    fpu.push(part<float>(word34, 0));
    fpu[2] = fpu.sub(fpu[0], fpu[2]); fpu.drop();
    fpu[1] = fpu.div(fpu[0], fpu[1]); fpu.drop();
    part<float>(word3C, 0) = float(fpu.pop());
    fpu.push(part<float>(word3C, 0));
    fpu.push(0.0);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at44645A;
    word50 = x2.u[0];
    goto at44647B;
at44645A:
    { const u32 bits = word3C; x0 = {}; x0.u[0] = bits; }
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x1 = {}; x1.u[0] = bits; }
    if (!(x0.f[0] > x1.f[0])) goto at446475;
    word50 = x1.u[0];
    goto at44647B;
at446475:
    word50 = x0.u[0];
at44647B:
    ecx = memory<u32>(edi + 0x14);
    if (ecx == 0) goto at44648E;
    eax = memory<u32>(edi + 0x18);
    eax -= ecx;
    eax = u32(s32(eax) >> 5);
    if (ebp < eax) goto at446493;
at44648E:
    enter(c, entry - 0x60, game::exe::fn::crt::invalidParameter, game::exe::fn::ships::BSP_GameDynamicsList_ApplyBuoyancyStep + 0x1C3);  // LIBCRT_unmatched_00bf6713
at446493:
    ebx = memory<u32>(edi + 0x14);
    ebx += word4C;
    ecx = esi;
    enter(c, entry - 0x60, game::exe::fn::other::Dyn_Body_GetMass, game::exe::fn::ships::BSP_GameDynamicsList_ApplyBuoyancyStep + 0x1D1);  // Dyn_Body_GetMass
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3DC0));
    x0 = {};
    edx = entry - 0xC;
    fpu[0] = fpu.mul(fpu[0], part<float>(word50, 0));
    word64 = edx;
    ecx = esi;
    fpu[0] = fpu.div(fpu[0], memory<float>(ebx + 0x1C));
    wordC = x0.u[0];
    word4 = x0.u[0];
    part<float>(word34, 0) = float(fpu.pop());
    fpu.push(part<float>(word34, 0));
    part<float>(word8, 0) = float(fpu.pop());
    enter(c, entry - 0x64, game::exe::fn::ships::fn_C32050, game::exe::fn::ships::BSP_GameDynamicsList_ApplyBuoyancyStep + 0x205);
    fpu.push(memory<float>(game::exe::var::data::data_E0819C));
    fpu[0] = fpu.mul(fpu[0], part<float>(word50, 0));
    word64 = ecx;
    ecx = esi;
    part<float>(word34, 0) = float(fpu.pop());
    fpu.push(part<float>(word34, 0));
    part<float>(word64, 0) = float(fpu.pop());
    enter(c, entry - 0x64, game::exe::fn::other::Dyn_Body_SetAngularDamping, game::exe::fn::ships::BSP_GameDynamicsList_ApplyBuoyancyStep + 0x222);  // Dyn_Body_SetAngularDamping
    fpu.push(memory<float>(game::exe::var::data::data_E0819C));
    word64 = ecx;
    fpu[0] = fpu.mul(fpu[0], part<float>(word50, 0));
    ecx = esi;
    part<float>(word34, 0) = float(fpu.pop());
    fpu.push(part<float>(word34, 0));
    part<float>(word64, 0) = float(fpu.pop());
    enter(c, entry - 0x64, game::exe::fn::other::Dyn_Body_SetLinearDamping, game::exe::fn::ships::BSP_GameDynamicsList_ApplyBuoyancyStep + 0x23F);  // Dyn_Body_SetLinearDamping
    ebp += 1;
    word4C += 0x20u;
    goto at4462E0;
at44651C:
    edi = word60;
    esi = word5C;
    ebp = word58;
    ebx = word54;
    c.esp = entry + 8; return;
}

// 468A90
// to be polished: plain form, because: plain form asked for
void enter_468A90(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool carry = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14);
    eax = arg1;
    word4 = ebx;
    word8 = ebp;
    ebp = memory<u32>(eax + 4);
    wordC = esi;
    esi = memory<u32>(eax);
    word10 = edi;
    edi = esi;
    edi |= 0x20u;
    edi = edi >> 5;
    if (ebp != 0) goto at468AAE;
    ebp = game::exe::var::data::data_E18560;
at468AAE:
    { const u32 left = esi, right = edi, result = u32(left - right); carry = left < right; }
    ebx = esi;
    if (carry) goto at468ADD;
at468AB4:
    eax = u32(s32(s8(memory<u8>(ebp))));
    word14 = eax;
    enter(c, entry - 0x14, game::exe::fn::other::fn_BF924E, game::exe::fn::other::BSP_SceneClassMap_BucketInsensitive + 0x2E);
    eax = u8(eax);
    ecx = esi;
    ecx = ecx << 5;
    edx = esi;
    eax += ecx;
    edx = edx >> 2;
    eax += edx;
    ebx -= edi;
    esi ^= eax;
    ebp += 1;
    if (ebx >= edi) goto at468AB4;
at468ADD:
    edi = word10;
    eax = esi;
    esi = wordC;
    ebp = word8;
    eax &= 0x3Fu;
    ebx = word4;
    c.esp = entry + 8; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::ships::BSP_GameDynamicsList_ApplyBuoyancyStep), "lanec_ships", "GameDynamicsList_ApplyBuoyancyStep", enter_4462D0},
    {s32(game::exe::fn::other::BSP_SceneClassMap_BucketInsensitive), "lanec_ships", "SceneClassMap_BucketInsensitive", enter_468A90},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00468A90 = &::game::xships4462d0_lc5::enter_468A90; extern "C" void k3_00468A90(x32::Cpu& c) { k3a_00468A90(c); }   // K3 direct target (batch 6: adapter of this module)
