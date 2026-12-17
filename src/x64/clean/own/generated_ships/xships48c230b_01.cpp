// xships48c230b_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships48c230b_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xships48c230b {
namespace {
// 48C230
// to be polished: plain form, because: plain form asked for
void enter_48C230(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1];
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
    u32 &word74 = memory<u32>(entry - 0x74), &word78 = memory<u32>(entry - 0x78), &word7C = memory<u32>(entry - 0x7C), &word80 = memory<u32>(entry - 0x80);
    u32 &word84 = memory<u32>(entry - 0x84), &word88 = memory<u32>(entry - 0x88), &word8C = memory<u32>(entry - 0x8C), &word90 = memory<u32>(entry - 0x90);
    u32 &word94 = memory<u32>(entry - 0x94), &word98 = memory<u32>(entry - 0x98), &word9C = memory<u32>(entry - 0x9C), &wordA0 = memory<u32>(entry - 0xA0);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::BSP_LandingLane_RebuildPathOntoIsland;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word84 = ebx;
    word88 = ebp;
    word8C = esi;
    esi = ecx;
    eax = memory<u32>(esi + 0x14C);
    memory<u8>(esi + 0x180) = u8(1);
    { const u32 bits = memory<u32>(eax + 0x11B4); x0 = {}; x0.u[0] = bits; }
    word70 = x0.u[0];
    { const u32 bits = memory<u32>(eax + 0x11B8); x0 = {}; x0.u[0] = bits; }
    word6C = x0.u[0];
    { const u32 bits = memory<u32>(eax + 0x11BC); x0 = {}; x0.u[0] = bits; }
    eax = memory<u32>(game::exe::var::theGame);
    ecx = memory<u32>(eax + 0x19CC);
    word90 = edi;
    edi = memory<u32>(ecx + 0x34C);
    { const u32 result = u32(edi); zero = result == 0; }
    word68 = x0.u[0];
    if (zero) goto at48C2E9;
    ebx = ebx;
at48C2A0:
    ecx = memory<u32>(edi + 8);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    word94 = 0x44u;
    enter(c, entry - 0x94, eax, game::exe::fn::planes::BSP_LandingLane_RebuildPathOntoIsland + 0x7C);
    if (u8(eax) == 0) goto at48C2DA;
    fpu.push(part<float>(word68, 0));
    ebx = memory<u32>(edi + 8);
    part<float>(word94, 0) = float(fpu.pop());
    ecx = ebx;
    fpu.push(part<float>(word70, 0));
    part<float>(word98, 0) = float(fpu.pop());
    enter(c, entry - 0x98, game::exe::fn::entity::groundHeight, game::exe::fn::planes::BSP_LandingLane_RebuildPathOntoIsland + 0x9C);  // Landscape_ForwardHeightAt
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE6658));
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto at48C2E3;
at48C2DA:
    edi = memory<u32>(edi + 4);
    if (edi != 0) goto at48C2A0;
    goto at48C2E9;
at48C2E3:
    memory<u32>(esi + 0xD8) = ebx;
at48C2E9:
    word94 = 0x210u;
    enter(c, entry - 0x94, game::exe::fn::memory::takeBytes, game::exe::fn::planes::BSP_LandingLane_RebuildPathOntoIsland + 0xC3);  // operator_new
    word98 = 0x210u;
    edi = eax;
    word9C = 0;
    wordA0 = edi;
    enter(c, entry - 0xA0, game::exe::fn::other::memset, game::exe::fn::planes::BSP_LandingLane_RebuildPathOntoIsland + 0xD2);  // _memset
    word80 = edi;
    { const u32 result = u32(edi); zero = result == 0; }
    word4 = 0;
    if (zero) goto at48C325;
    word94 = 0;
    ecx = edi;
    enter(c, entry - 0x94, game::exe::fn::other::BSP_Path_Construct, game::exe::fn::planes::BSP_LandingLane_RebuildPathOntoIsland + 0xF1);  // Path_Construct
    ebx = eax;
    goto at48C327;
at48C325:
    ebx = 0;
at48C327:
    x0 = {};
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x1 = {}; x1.u[0] = bits; }
    eax = memory<u32>(esi + 0xD8);
    edx = memory<u32>(ebx);
    edx = memory<u32>(edx + 0x98);
    ecx = entry - 0x4C;
    word94 = ecx;
    word4C = x1.u[0];
    word48 = x0.u[0];
    word44 = x0.u[0];
    word40 = x0.u[0];
    word3C = x0.u[0];
    word38 = x1.u[0];
    word34 = x0.u[0];
    word30 = x0.u[0];
    word2C = x0.u[0];
    word28 = x0.u[0];
    word24 = x1.u[0];
    word20 = x0.u[0];
    word1C = x0.u[0];
    word18 = x0.u[0];
    word14 = x0.u[0];
    word10 = x1.u[0];
    ecx = memory<u32>(eax + 0x30);
    word98 = ecx;
    word9C = eax;
    ecx = ebx;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0x9C, edx, game::exe::fn::planes::BSP_LandingLane_RebuildPathOntoIsland + 0x18F);
    edi = 0;
at48C3C1:
    ecx = memory<u32>(esi + 0x20);
    edx = memory<u32>(ecx + 8);
    if (edx != 0) goto at48C3CF;
    eax = 0;
    goto at48C3D7;
at48C3CF:
    eax = memory<u32>(ecx + 0xC);
    eax -= edx;
    eax = u32(s32(eax) >> 2);
at48C3D7:
    if (s32(edi) >= s32(eax)) goto at48C3F7;
    word94 = edi;
    eax = entry - 0x58;
    word98 = eax;
    enter(c, entry - 0x98, game::exe::fn::planes::pointOfPath, game::exe::fn::planes::BSP_LandingLane_RebuildPathOntoIsland + 0x1B6);  // ScenePath_TransformPointToWorld
    word94 = eax;
    ecx = ebx + 0x1E4;
    enter(c, entry - 0x94, game::exe::fn::other::BSP_PathPoints_AddPointLocal, game::exe::fn::planes::BSP_LandingLane_RebuildPathOntoIsland + 0x1C2);  // PathPoints_AddPointLocal
    edi += 1;
    goto at48C3C1;
at48C3F7:
    fpu.push(memory<float>(esi + 0x184));
    eax = memory<u32>(esi + 0x14C);
    fpu[0] = fpu.sub(fpu[0], memory<float>(esi + 0x18C));
    eax += 0x94u;
    ecx = memory<u32>(esi + 0xD8);
    part<float>(word80, 0) = float(fpu.pop());
    fpu.push(part<float>(word80, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], memory<float>(eax));
    part<float>(word64, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 4));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    part<float>(word60, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(eax + 8));
    part<float>(word5C, 0) = float(fpu.pop());
    fpu.push(part<float>(word64, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(word70, 0));
    part<float>(word7C, 0) = float(fpu.pop());
    fpu.push(part<float>(word60, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(word6C, 0));
    part<float>(word78, 0) = float(fpu.pop());
    fpu.push(part<float>(word5C, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(word68, 0));
    part<float>(word74, 0) = float(fpu.pop());
    fpu.push(part<float>(word74, 0));
    part<float>(word94, 0) = float(fpu.pop());
    fpu.push(part<float>(word7C, 0));
    part<float>(word98, 0) = float(fpu.pop());
    enter(c, entry - 0x98, game::exe::fn::entity::groundHeight, game::exe::fn::planes::BSP_LandingLane_RebuildPathOntoIsland + 0x23F);  // Landscape_ForwardHeightAt
    ecx = entry - 0x7C;
    part<float>(word78, 0) = float(fpu.pop());
    edi = ebx + 0x1E4;
    word94 = ecx;
    ecx = edi;
    enter(c, entry - 0x94, game::exe::fn::other::BSP_PathPoints_AddPointLocal, game::exe::fn::planes::BSP_LandingLane_RebuildPathOntoIsland + 0x255);  // PathPoints_AddPointLocal
    fpu.push(memory<float>(esi + 0x190));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esi + 0x184));
    eax = memory<u32>(esi + 0x14C);
    eax += 0x94u;
    ecx = memory<u32>(esi + 0xD8);
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A210));
    part<float>(word80, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax));
    fpu.push(part<float>(word80, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(word64, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 4));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    part<float>(word60, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(eax + 8));
    part<float>(word5C, 0) = float(fpu.pop());
    fpu.push(part<float>(word64, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(word70, 0));
    part<float>(word58, 0) = float(fpu.pop());
    fpu.push(part<float>(word60, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(word6C, 0));
    part<float>(word54, 0) = float(fpu.pop());
    fpu.push(part<float>(word5C, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(word68, 0));
    part<float>(word50, 0) = float(fpu.pop());
    fpu.push(part<float>(word58, 0));
    part<float>(word7C, 0) = float(fpu[0]);
    fpu.push(part<float>(word54, 0));
    part<float>(word78, 0) = float(fpu.pop());
    fpu.push(part<float>(word50, 0));
    part<float>(word74, 0) = float(fpu[0]);
    part<float>(word94, 0) = float(fpu.pop());
    part<float>(word98, 0) = float(fpu.pop());
    enter(c, entry - 0x98, game::exe::fn::entity::groundHeight, game::exe::fn::planes::BSP_LandingLane_RebuildPathOntoIsland + 0x2E7);  // Landscape_ForwardHeightAt
    edx = entry - 0x7C;
    part<float>(word78, 0) = float(fpu.pop());
    word94 = edx;
    ecx = edi;
    enter(c, entry - 0x94, game::exe::fn::other::BSP_PathPoints_AddPointLocal, game::exe::fn::planes::BSP_LandingLane_RebuildPathOntoIsland + 0x2F7);  // PathPoints_AddPointLocal
    eax = memory<u32>(ebx + 0x1EC);
    if (eax != 0) goto at48C535;
    ebx = 0;
    goto at48C540;
at48C535:
    ebx = memory<u32>(ebx + 0x1F0);
    ebx -= eax;
    ebx = u32(s32(ebx) >> 2);
at48C540:
    ebx += 0xFFFFFFFFu;
    word94 = ebx;
    ecx = edi;
    enter(c, entry - 0x94, game::exe::fn::shared::fn_7B05E0, game::exe::fn::planes::BSP_LandingLane_RebuildPathOntoIsland + 0x31B);
    fpu[0] = fpu.sub(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A210));
    memory<u32>(esi + 0x28) += 2;
    memory<u32>(esi + 0x20) = edi;
    memory<float>(esi + 0x190) = float(fpu.pop());
    eax = memory<u32>(esi + 0x24);
    ebx = memory<u32>(esi + 0x28);
    if (s32(eax) >= s32(ebx)) goto at48C56A;
    ebx = eax;
at48C56A:
    ebp = memory<u32>(esi + 0x28);
    if (s32(eax) <= s32(ebp)) goto at48C573;
    ebp = eax;
at48C573:
    word94 = ebx;
    eax = entry - 0x58;
    word98 = eax;
    ecx = edi;
    enter(c, entry - 0x98, game::exe::fn::planes::pointOfPath, game::exe::fn::planes::BSP_LandingLane_RebuildPathOntoIsland + 0x350);  // ScenePath_TransformPointToWorld
    fpu.push(memory<float>(eax));
    memory<float>(esi + 0x1A8) = float(fpu.pop());
    edi = esi + 0x19C;
    fpu.push(memory<float>(eax + 4));
    ebx += 1;
    { const u32 left = ebx, right = ebp, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    memory<float>(esi + 0x1AC) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    memory<float>(esi + 0x1B0) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x1A8));
    memory<float>(edi) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x1AC));
    memory<float>(edi + 4) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x1B0));
    memory<float>(edi + 8) = float(fpu.pop());
    if (!less && !zero) goto at48C5DE;
at48C5C1:
    word94 = ebx;
    ecx = entry - 0x58;
    word98 = ecx;
    ecx = memory<u32>(esi + 0x20);
    enter(c, entry - 0x98, game::exe::fn::planes::pointOfPath, game::exe::fn::planes::BSP_LandingLane_RebuildPathOntoIsland + 0x39F);  // ScenePath_TransformPointToWorld
    word94 = eax;
    ecx = edi;
    enter(c, entry - 0x94, game::exe::fn::other::BSP_Aabb3_IncludePoint, game::exe::fn::planes::BSP_LandingLane_RebuildPathOntoIsland + 0x3A7);  // Aabb3_IncludePoint
    ebx += 1;
    if (s32(ebx) <= s32(ebp)) goto at48C5C1;
at48C5DE:
    fpu.push(memory<float>(esi + 0x190));
    ecx = esi;
    fpu[0] = fpu.sub(fpu[0], memory<float>(esi + 0x184));
    fpu[0] = fpu.mul(fpu[0], memory<float>(esi + 0x188));
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A210));
    fpu[0] = fpu.mul(fpu[0], memory<float>(esi + 0x3C));
    part<float>(word80, 0) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x138));
    fpu.push(part<float>(word80, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(word58, 0) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x13C));
    fpu[0] = fpu.add(fpu[0], fpu[1]);
    part<float>(word54, 0) = float(fpu.pop());
    fpu[0] = fpu.add(fpu[0], memory<float>(esi + 0x140));
    part<float>(word50, 0) = float(fpu.pop());
    fpu.push(memory<float>(edi));
    fpu.push(part<float>(word58, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(edi) = float(fpu.pop());
    fpu.push(memory<float>(edi + 4));
    fpu.push(part<float>(word54, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(edi + 4) = float(fpu.pop());
    fpu.push(memory<float>(edi + 8));
    fpu.push(part<float>(word50, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(edi + 8) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x1A8));
    fpu[3] = fpu.add(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[2]);
    memory<float>(esi + 0x1A8) = float(fpu.pop());
    fpu[0] = fpu.add(fpu[0], memory<float>(esi + 0x1AC));
    memory<float>(esi + 0x1AC) = float(fpu.pop());
    fpu[0] = fpu.add(fpu[0], memory<float>(esi + 0x1B0));
    memory<float>(esi + 0x1B0) = float(fpu.pop());
    enter(c, entry - 0x90, game::exe::fn::other::BSP_TrafficRuntime_KillAllMembers, game::exe::fn::planes::BSP_LandingLane_RebuildPathOntoIsland + 0x454);  // TrafficRuntime_KillAllMembers
    ecx = wordC;
    edi = word90;
    esi = word8C;
    ebp = word88;
    ebx = word84;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::planes::BSP_LandingLane_RebuildPathOntoIsland), "auto_ships", "LandingLane_RebuildPathOntoIsland", enter_48C230},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_0048C230 = &::game::xships48c230b::enter_48C230; extern "C" void k3_0048C230(x32::Cpu& c) { k3a_0048C230(c); }   // K3 direct target (batch 6: adapter of this module)
