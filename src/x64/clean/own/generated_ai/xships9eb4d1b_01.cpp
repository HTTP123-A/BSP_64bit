// xships9eb4d1b_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships9eb4d1b_calls.h"
#include "../auto/plain_support.h"

namespace game::xships9eb4d1b {
namespace {
// 9F1420
// to be polished: plain form, because: plain form asked for
void enter_9F1420(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool carry = false, zero = false, less = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word6C = memory<u32>(entry - 0x6C), &word70 = memory<u32>(entry - 0x70), &word74 = memory<u32>(entry - 0x74), &word78 = memory<u32>(entry - 0x78);
    u32 &word7C = memory<u32>(entry - 0x7C), &word80 = memory<u32>(entry - 0x80), &word84 = memory<u32>(entry - 0x84), &word88 = memory<u32>(entry - 0x88);
    u32 &word8C = memory<u32>(entry - 0x8C), &word90 = memory<u32>(entry - 0x90), &word94 = memory<u32>(entry - 0x94), &word98 = memory<u32>(entry - 0x98);
    u32 &word9C = memory<u32>(entry - 0x9C), &wordA0 = memory<u32>(entry - 0xA0), &wordA4 = memory<u32>(entry - 0xA4), &wordA8 = memory<u32>(entry - 0xA8);
    u32 &wordAC = memory<u32>(entry - 0xAC), &wordB0 = memory<u32>(entry - 0xB0), &wordB4 = memory<u32>(entry - 0xB4), &wordB8 = memory<u32>(entry - 0xB8);
    u32 &wordBC = memory<u32>(entry - 0xBC), &wordC0 = memory<u32>(entry - 0xC0);
    word4 = 0xFFFFFFFFu;
    eax = memory<u32>(x32::g_fs);
    word8 = game::exe::fn::eh::BSP_ShipAi_BrainPrePass;
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    wordAC = ebx;
    wordB0 = ebp;
    wordB4 = esi;
    wordB8 = edi;
    edi = ecx;
    ecx = memory<u32>(edi + 0xAB8);
    memory<u32>(edi + 0xAF0) = x0.u[0];
    memory<u8>(edi + 0xB38) = u8(0);
    memory<u8>(edi + 0x3AD) = u8(0);
    ebx = edi + 0xAF8;
    enter(c, entry - 0xB8, game::exe::fn::planes::orderedTarget, game::exe::fn::ships::BSP_ShipAi_BrainPrePass + 0x50);  // EntityCommand_ActiveTargetDescriptor
    wordBC = eax;
    ecx = ebx;
    enter(c, entry - 0xBC, game::exe::fn::ships::BSP_ShipAi_LatchCommandTarget, game::exe::fn::ships::BSP_ShipAi_BrainPrePass + 0x58);  // ShipAi_LatchCommandTarget
    esi = memory<u32>(edi + 0xB0C);
    { const u32 result = u32(esi); zero = result == 0; }
    memory<u32>(edi + 0xB20) = esi;
    if (zero) goto at9F1497;
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x5C);
    wordBC = 2;
    ecx = esi;
    enter(c, entry - 0xBC, edx, game::exe::fn::ships::BSP_ShipAi_BrainPrePass + 0x73);
    if (u8(eax) != 0) goto at9F1499;
at9F1497:
    esi = 0;
at9F1499:
    memory<u32>(edi + 0xB24) = esi;
    fpu.push(memory<float>(edi + 0xB58));
    part<float>(wordA8, 0) = float(fpu.pop());
    fpu.push(part<float>(wordA8, 0));
    fpu.push(part<float>(arg1, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); }
    if (carry) goto at9F15B1;
    fpu[0] = fpu.sub(memory<float>(edi + 0xB54), fpu[0]);
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<float>(edi + 0xB58) = float(fpu.pop());
    eax = memory<u32>(edi + 0xB24);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(edi + 0xB28) = u8(1);
    if (zero) goto at9F1529;
    eax = memory<u32>(eax + 0x54);
    ecx = memory<u32>(edi + 0xAA8);
    if (eax == memory<u32>(ecx + 0x54)) goto at9F150A;
    ecx = memory<u32>(ecx + 0x54);
    enter(c, entry - 0xB8, game::exe::fn::entity::knowledgeOf, game::exe::fn::ships::BSP_ShipAi_BrainPrePass + 0xD1);  // Recon_EnsureSlot
    ecx = memory<u32>(edi + 0xB24);
    wordBC = ecx;
    ecx = eax;
    enter(c, entry - 0xBC, game::exe::fn::ai::BSP_Recon_FindTargetInUnionList, game::exe::fn::ships::BSP_ShipAi_BrainPrePass + 0xDF);  // Recon_FindTargetInUnionList
    setLow(edx, (eax != 0) ? 1 : 0);
    memory<u8>(edi + 0xB28) = u8(u8(edx));
at9F150A:
    if (memory<u8>(edi + 0xB28) != 0) goto at9F1564;
    ecx = memory<u32>(edi + 0xB20);
    enter(c, entry - 0xB8, game::exe::fn::entity::isSurfaceTargetThunk, game::exe::fn::ships::BSP_ShipAi_BrainPrePass + 0xFE);  // Entity_IsSurfaceTargetThunk_00922dc0
    if (u8(eax) == 0) goto at9F1529;
    memory<u8>(edi + 0xB28) = u8(1);
at9F1529:
    if (memory<u8>(edi + 0xB28) != 0) goto at9F1564;
    fpu.push(memory<float>(edi + 0xB30));
    fpu.push(memory<float>(edi + 0xB2C));
    fpu.push(memory<float>(edi + 0xB34));
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    { const double copy = fpu[2]; fpu.push(copy); }
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(wordA8, 0) = float(fpu.pop());
    fpu.push(part<float>(wordA8, 0));
    fpu.push(1.0);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9F158A;
at9F1564:
    eax = entry - 0x70;
    wordBC = eax;
    ecx = ebx;
    enter(c, entry - 0xBC, game::exe::fn::ships::BSP_ShipAi_ResolveCommandGoalPosition, game::exe::fn::ships::BSP_ShipAi_BrainPrePass + 0x150);  // ShipAi_ResolveCommandGoalPosition
    fpu.push(memory<float>(eax));
    memory<float>(edi + 0xB2C) = float(fpu.pop());
    fpu.push(memory<float>(eax + 4));
    memory<float>(edi + 0xB30) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    memory<float>(edi + 0xB34) = float(fpu.pop());
at9F158A:
    fpu.push(memory<float>(edi + 0xB48));
    part<float>(wordA8, 0) = float(fpu.pop());
    fpu.push(part<float>(wordA8, 0));
    fpu.push(part<float>(arg1, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); }
    if (carry) goto at9F15BE;
    fpu.push(memory<float>(edi + 0xB44));
    setLow(ebx, 1);
    fpu[0] = fpu.sub(fpu[0], fpu[1]);
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    goto at9F15C4;
at9F15B1:
    fpu[1] = fpu.sub(fpu[1], fpu[0]); fpu.drop();
    memory<float>(edi + 0xB58) = float(fpu.pop());
    goto at9F1529;
at9F15BE:
    { const double copy = fpu[0]; fpu.push(copy); }
    setLow(ebx, 0);
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
at9F15C4:
    std::swap(fpu[0], fpu[1]);
    memory<float>(edi + 0xB48) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0xB50));
    part<float>(wordA8, 0) = float(fpu.pop());
    fpu.push(part<float>(wordA8, 0));
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); }
    if (carry) goto at9F15EF;
    fpu[0] = fpu.sub(memory<float>(edi + 0xB4C), fpu[0]);
    part<u8>(wordA4, 3) = u8(1);
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    goto at9F15F6;
at9F15EF:
    fpu[1] = fpu.sub(fpu[1], fpu[0]); fpu.drop();
    part<u8>(wordA4, 3) = u8(0);
at9F15F6:
    { const u8 result = u8(u8(ebx)); zero = result == 0; }
    memory<float>(edi + 0xB50) = float(fpu.pop());
    if (!zero) goto at9F160A;
    if (part<u8>(wordA4, 3) == u8(ebx)) goto at9F1B57;
at9F160A:
    ebp = memory<u32>(edi + 4);
    { const u32 result = u32(ebp); zero = result == 0; }
    word80 = ebp;
    word70 = game::exe::var::rdata::rdata_CE37FC;
    word6C = ebp;
    if (zero) goto at9F162C;
    wordBC = ebp;
    enter(c, entry - 0xBC, memory<u32>(game::exe::var::imports::enterCriticalSection), game::exe::fn::ships::BSP_ShipAi_BrainPrePass + 0x208);
    memory<u32>(ebp + 0x18) += 1;
at9F162C:
    { const u8 result = u8(u8(ebx)); zero = result == 0; }
    word4 = 0;
    if (zero) goto at9F1856;
    esi = memory<u32>(edi + 0xAA8);
    if (memory<u8>(esi + 0xC8) != 0) goto at9F1655;
    ecx = esi;
    enter(c, entry - 0xB8, game::exe::fn::entity::refreshWorld, game::exe::fn::ships::BSP_ShipAi_BrainPrePass + 0x235);  // EntityPose_RefreshWorld
at9F1655:
    eax = memory<u32>(edi + 0xAA8);
    fpu.push(memory<float>(eax + 0x9C8));
    eax = memory<u32>(eax + 0x390);
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CEFF98));
    edx = memory<u32>(game::exe::var::data::data_F8A688);
    { const u32 bits = memory<u32>(esi + 0xFC); x0 = {}; x0.u[0] = bits; }
    ecx = eax + eax * 8;
    part<float>(word98, 0) = float(fpu.pop());
    eax = edx + ecx * 4;
    fpu.push(part<float>(word98, 0));
    word84 = x0.u[0];
    { const u32 bits = memory<u32>(esi + 0x104); x0 = {}; x0.u[0] = bits; }
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    word94 = x0.u[0];
    part<float>(word98, 0) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0xB44));
    part<float>(wordA8, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x20));
    fpu[0] = fpu.add(fpu[0], memory<float>(eax + 0x14));
    eax = memory<u32>(game::exe::var::theGame);
    fpu.push(part<float>(wordA8, 0));
    eax = memory<u32>(eax + 0x19CC);
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A2B0));
    ebx = memory<u32>(eax + 0x220);
    eax = memory<u32>(eax + 0x21C);
    { const u32 result = u32(eax); zero = result == 0; less = s32(result) < 0; }
    part<float>(wordA8, 0) = float(fpu.pop());
    fpu[0] = fpu.add(fpu[0], part<float>(wordA8, 0));
    part<float>(word7C, 0) = float(fpu.pop());
    if (less || zero) goto at9F1856;
    word88 = eax;
at9F16F0:
    esi = memory<u32>(ebx + 8);
    edx = memory<u32>(esi + 0x310);
    eax = memory<u32>(edx + 0x38);
    ebp = esi + 0x310;
    ecx = ebp;
    enter(c, entry - 0xB8, eax, game::exe::fn::ships::BSP_ShipAi_BrainPrePass + 0x2E6);
    if (u8(eax) == 0) goto at9F1844;
    edx = memory<u32>(ebp);
    eax = memory<u32>(edx + 0x2C);
    ecx = ebp;
    enter(c, entry - 0xB8, eax, game::exe::fn::ships::BSP_ShipAi_BrainPrePass + 0x2F8);
    if (eax == 0) goto at9F1844;
    if (memory<u8>(esi + 0x5D) != 0) goto at9F1844;
    eax = memory<u32>(esi + 0x4F8);
    if (eax == memory<u32>(edi + 0xAA8)) goto at9F1844;
    if (memory<u8>(esi + 0xC8) != 0) goto at9F174C;
    ecx = esi;
    enter(c, entry - 0xB8, game::exe::fn::entity::refreshWorld, game::exe::fn::ships::BSP_ShipAi_BrainPrePass + 0x32C);  // EntityPose_RefreshWorld
at9F174C:
    fpu.push(memory<float>(esi + 0xFC));
    ecx = memory<u32>(edi + 0xAA8);
    edx = memory<u32>(ecx);
    part<float>(wordA8, 0) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x104));
    edx = memory<u32>(edx + 0x34);
    part<float>(word9C, 0) = float(fpu.pop());
    eax = entry - 0x58;
    fpu.push(part<float>(word84, 0));
    wordBC = eax;
    fpu[0] = fpu.sub(fpu[0], part<float>(wordA8, 0));
    part<float>(wordA0, 0) = float(fpu.pop());
    fpu.push(part<float>(word94, 0));
    fpu[0] = fpu.sub(fpu[0], part<float>(word9C, 0));
    part<float>(wordA8, 0) = float(fpu.pop());
    enter(c, entry - 0xBC, edx, game::exe::fn::ships::BSP_ShipAi_BrainPrePass + 0x36A);
    ebp = eax;
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x34);
    ecx = entry - 0x64;
    wordBC = ecx;
    ecx = esi;
    enter(c, entry - 0xBC, edx, game::exe::fn::ships::BSP_ShipAi_BrainPrePass + 0x37A);
    fpu.push(memory<float>(eax));
    fpu[0] = fpu.sub(fpu[0], memory<float>(ebp));
    ecx = entry - 0x78;
    part<float>(word8C, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    fpu[0] = fpu.sub(fpu[0], memory<float>(ebp + 8));
    part<float>(word9C, 0) = float(fpu.pop());
    fpu.push(part<float>(word8C, 0));
    part<float>(word78, 0) = float(fpu.pop());
    fpu.push(part<float>(word9C, 0));
    part<float>(word74, 0) = float(fpu.pop());
    enter(c, entry - 0xB8, game::exe::fn::other::BSP_Vector2f_LengthWithCutoff, game::exe::fn::ships::BSP_ShipAi_BrainPrePass + 0x3A6);  // Vector2f_LengthWithCutoff
    fpu[0] = fpu.mul(fpu[0], part<float>(word7C, 0));
    part<float>(word90, 0) = float(fpu.pop());
    fpu.push(part<float>(word90, 0));
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    part<float>(word90, 0) = float(fpu.pop());
    fpu.push(part<float>(wordA8, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu.push(part<float>(wordA0, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    { const double copy = fpu[2]; fpu.push(copy); }
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(wordA0, 0) = float(fpu.pop());
    fpu.push(part<float>(wordA0, 0));
    fpu.push(part<float>(word98, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (carry || zero) goto at9F180F;
     fpu.drop();
    wordBC = esi;
    fpu[1] = fpu[0]; fpu.drop();
    ecx = edi + 8;
     fpu.drop();
    enter(c, entry - 0xBC, game::exe::fn::weapons::BSP_ShipAi_AdmitTorpedoContactTrack_Provisional, game::exe::fn::ships::BSP_ShipAi_BrainPrePass + 0x3ED);  // ShipAi_AdmitTorpedoContactTrack_Provisional
    goto at9F1844;
at9F180F:
    fpu.push(part<float>(word90, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9F1840;
    fpu[0] = fpu.mul(fpu[0], part<float>(word8C, 0));
    fpu.push(part<float>(word9C, 0));
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(wordA0, 0) = float(fpu.pop());
    fpu.push(0.0);
    fpu.push(part<float>(wordA0, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9F1844;
    wordBC = esi;
    ecx = edi + 8;
    enter(c, entry - 0xBC, game::exe::fn::weapons::BSP_ShipAi_AdmitTorpedoContactTrack_Provisional, game::exe::fn::ships::BSP_ShipAi_BrainPrePass + 0x41E);  // ShipAi_AdmitTorpedoContactTrack_Provisional
    goto at9F1844;
at9F1840:
    fpu[1] = fpu[0]; fpu.drop();
     fpu.drop();
at9F1844:
    { const u32 left = word88, right = 1, result = u32(left - right); word88 = result; zero = result == 0; }
    ebx = memory<u32>(ebx + 4);
    if (!zero) goto at9F16F0;
    ebp = word80;
at9F1856:
    if (part<u8>(wordA4, 3) == 0) goto at9F1B3F;
    esi = memory<u32>(edi + 0xAA8);
    if (memory<u8>(esi + 0xC8) != 0) goto at9F1877;
    ecx = esi;
    enter(c, entry - 0xB8, game::exe::fn::entity::refreshWorld, game::exe::fn::ships::BSP_ShipAi_BrainPrePass + 0x457);  // EntityPose_RefreshWorld
at9F1877:
    eax = memory<u32>(game::exe::var::theGame);
    eax = memory<u32>(eax + 0x19CC);
    ecx = memory<u32>(eax + 0x64);
    { const u32 bits = memory<u32>(esi + 0xFC); x0 = {}; x0.u[0] = bits; }
    eax = memory<u32>(eax + 0x60);
    { const u32 result = u32(eax); zero = result == 0; less = s32(result) < 0; }
    word7C = x0.u[0];
    { const u32 bits = memory<u32>(esi + 0x104); x0 = {}; x0.u[0] = bits; }
    word78 = x0.u[0];
    word90 = ecx;
    if (less || zero) goto at9F1A44;
    wordA8 = eax;
at9F18B4:
    edx = word90;
    esi = memory<u32>(edx + 8);
    if (esi == memory<u32>(edi + 0xAA8)) goto at9F1A2E;
    if (memory<u8>(esi + 0xC8) != 0) goto at9F18D7;
    ecx = esi;
    enter(c, entry - 0xB8, game::exe::fn::entity::refreshWorld, game::exe::fn::ships::BSP_ShipAi_BrainPrePass + 0x4B7);  // EntityPose_RefreshWorld
at9F18D7:
    ebp = memory<u32>(edi + 0xAA8);
    if (memory<u8>(ebp + 0xC8) != 0) goto at9F18ED;
    ecx = ebp;
    enter(c, entry - 0xB8, game::exe::fn::entity::refreshWorld, game::exe::fn::ships::BSP_ShipAi_BrainPrePass + 0x4CD);  // EntityPose_RefreshWorld
at9F18ED:
    fpu.push(memory<float>(esi + 0x100));
    fpu[0] = fpu.sub(fpu[0], memory<float>(ebp + 0x100));
    part<float>(wordA0, 0) = float(fpu.pop());
    fpu.push(0.0);
    fpu.push(part<float>(wordA0, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9F1911;
    { const u32 bits = wordA0; x0 = {}; x0.u[0] = bits; }
    goto at9F191F;
at9F1911:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x0 = {}; x0.u[0] = bits; }
    x0.f[0] -= part<float>(wordA0, 0);
at9F191F:
    word88 = x0.u[0];
    fpu.push(part<float>(word88, 0));
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CF3F20));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9F1A2A;
    if (memory<u8>(esi + 0xC8) != 0) goto at9F1949;
    ecx = esi;
    enter(c, entry - 0xB8, game::exe::fn::entity::refreshWorld, game::exe::fn::ships::BSP_ShipAi_BrainPrePass + 0x529);  // EntityPose_RefreshWorld
at9F1949:
    fpu.push(memory<float>(esi + 0xFC));
    eax = memory<u32>(edi + 0xAA8);
    part<float>(word94, 0) = float(fpu.pop());
    ebp = memory<u32>(eax + 0x538);
    fpu.push(memory<float>(esi + 0x104));
    ebx = memory<u32>(esi + 0x538);
    part<float>(word9C, 0) = float(fpu.pop());
    fpu.push(part<float>(word7C, 0));
    fpu[0] = fpu.sub(fpu[0], part<float>(word94, 0));
    part<float>(wordA0, 0) = float(fpu.pop());
    fpu.push(part<float>(word78, 0));
    fpu[0] = fpu.sub(fpu[0], part<float>(word9C, 0));
    part<float>(word94, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x9C8));
    fpu[0] = fpu.add(fpu[0], memory<float>(esi + 0x9C8));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A280));
    part<float>(word98, 0) = float(fpu.pop());
    enter(c, entry - 0xB8, game::exe::fn::settings::get, game::exe::fn::ships::BSP_ShipAi_BrainPrePass + 0x582);  // GameSettings_GetSingleton
    fpu.push(memory<float>(ebx + 0x500));
    fpu[0] = fpu.add(fpu[0], memory<float>(ebp + 0x500));
    fpu[0] = fpu.mul(fpu[0], memory<float>(eax + 0x19C));
    part<float>(word8C, 0) = float(fpu.pop());
    enter(c, entry - 0xB8, game::exe::fn::settings::get, game::exe::fn::ships::BSP_ShipAi_BrainPrePass + 0x59D);  // GameSettings_GetSingleton
    fpu.push(memory<float>(eax + 0x198));
    part<float>(word9C, 0) = float(fpu.pop());
    fpu.push(part<float>(word8C, 0));
    fpu.push(part<float>(word9C, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9F19DD;
    { const u32 bits = word9C; x0 = {}; x0.u[0] = bits; }
    goto at9F19E3;
at9F19DD:
    { const u32 bits = word8C; x0 = {}; x0.u[0] = bits; }
at9F19E3:
    fpu.push(part<float>(word98, 0));
    word84 = x0.u[0];
    fpu[0] = fpu.add(fpu[0], part<float>(word84, 0));
    part<float>(word98, 0) = float(fpu.pop());
    fpu.push(part<float>(word98, 0));
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    part<float>(word98, 0) = float(fpu.pop());
    fpu.push(part<float>(word94, 0));
    fpu.push(part<float>(wordA0, 0));
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(word94, 0) = float(fpu.pop());
    fpu.push(part<float>(word94, 0));
    fpu.push(part<float>(word98, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9F1A2A;
    wordBC = esi;
    ecx = edi + 8;
    enter(c, entry - 0xBC, game::exe::fn::ships::BSP_ShipAi_NeighbourListAdd, game::exe::fn::ships::BSP_ShipAi_BrainPrePass + 0x60A);  // ShipAi_NeighbourListAdd
at9F1A2A:
    ebp = word80;
at9F1A2E:
    { const u32 left = wordA8, right = 1, result = u32(left - right); wordA8 = result; zero = result == 0; }
    eax = word90;
    ecx = memory<u32>(eax + 4);
    word90 = ecx;
    if (!zero) goto at9F18B4;
at9F1A44:
    esi = memory<u32>(game::exe::var::data::data_F89AD8);
    if (esi == 0) goto at9F1B3F;
at9F1A52:
    if (memory<u8>(esi + 0xC8) != 0) goto at9F1B27;
    ecx = memory<u32>(esi + 0x3C);
    if (ecx == 0) goto at9F1A6B;
    enter(c, entry - 0xB8, game::exe::fn::entity::refreshWorld, game::exe::fn::ships::BSP_ShipAi_BrainPrePass + 0x64B);  // EntityPose_RefreshWorld
at9F1A6B:
    eax = memory<u32>(esi + 0x3C);
    if (eax == 0) goto at9F1A87;
    eax += 0xCCu;
    wordBC = eax;
    edx = entry - 0x4C;
    wordC0 = edx;
    ecx = esi + 0x74;
    enter(c, entry - 0xC0, game::exe::fn::ship::multiplied, game::exe::fn::ships::BSP_ShipAi_BrainPrePass + 0x665);  // Matrix_Multiply4x4
    goto at9F1A8A;
at9F1A87:
    eax = esi + 0x74;
at9F1A8A:
    fpu.push(memory<float>(eax));
    memory<float>(esi + 0xCC) = float(fpu.pop());
    fpu.push(memory<float>(eax + 4));
    memory<float>(esi + 0xD0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    memory<float>(esi + 0xD4) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0xC));
    memory<float>(esi + 0xD8) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x10));
    memory<float>(esi + 0xDC) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x14));
    memory<float>(esi + 0xE0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x18));
    memory<float>(esi + 0xE4) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x1C));
    memory<float>(esi + 0xE8) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x20));
    memory<float>(esi + 0xEC) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x24));
    memory<float>(esi + 0xF0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x28));
    memory<float>(esi + 0xF4) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x2C));
    memory<float>(esi + 0xF8) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x30));
    memory<float>(esi + 0xFC) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x34));
    memory<float>(esi + 0x100) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x38));
    memory<float>(esi + 0x104) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x3C));
    memory<float>(esi + 0x108) = float(fpu.pop());
    memory<u8>(esi + 0xC8) = u8(1);
    memory<u8>(esi + 0x10C) = u8(0);
at9F1B27:
    enter(c, entry - 0xB8, game::exe::fn::settings::get, game::exe::fn::ships::BSP_ShipAi_BrainPrePass + 0x70C);  // GameSettings_GetSingleton
    enter(c, entry - 0xB8, game::exe::fn::settings::get, game::exe::fn::ships::BSP_ShipAi_BrainPrePass + 0x711);  // GameSettings_GetSingleton
    esi = memory<u32>(esi + 0x340);
    if (esi != 0) goto at9F1A52;
at9F1B3F:
    eax |= 0xFFFFFFFFu;
    { const u32 result = u32(ebp); zero = result == 0; }
    word4 = eax;
    if (zero) goto at9F1B57;
    memory<u32>(ebp + 0x18) += eax;
    wordBC = ebp;
    enter(c, entry - 0xBC, memory<u32>(game::exe::var::imports::leaveCriticalSection), game::exe::fn::ships::BSP_ShipAi_BrainPrePass + 0x737);
at9F1B57:
    ecx = memory<u32>(edi + 0xAC4);
    if (ecx == 0) goto at9F1B71;
    fpu.push(part<float>(arg1, 0));
    wordBC = ecx;
    part<float>(wordBC, 0) = float(fpu.pop());
    enter(c, entry - 0xBC, game::exe::fn::ships::BSP_ShipAi_SubmarinePeriscopePrepass, game::exe::fn::ships::BSP_ShipAi_BrainPrePass + 0x751);  // ShipAi_SubmarinePeriscopePrepass
at9F1B71:
    enter(c, entry - 0xB8, game::exe::fn::settings::get, game::exe::fn::ships::BSP_ShipAi_BrainPrePass + 0x756);  // GameSettings_GetSingleton
    ecx = 0;
    { const u8 left = memory<u8>(eax + 4), right = u8(ecx), result = u8(left - right); zero = result == 0; }
    memory<u8>(edi + 0x3F4) = u8(1);
    setLow(ecx, (!zero) ? 1 : 0);
    memory<u8>(edi + 0x3FC) = u8(1);
    memory<u8>(edi + 0x3FD) = u8(0);
    ecx = ecx * 4 - 1;
    memory<u32>(edi + 0x3F8) = ecx;
    ecx = wordC;
    edi = wordB8;
    esi = wordB4;
    ebp = wordB0;
    memory<u32>(x32::g_fs) = ecx;
    ebx = wordAC;
    c.esp = entry + 8; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::ships::BSP_ShipAi_BrainPrePass), "auto_ai", "ShipAi_BrainPrePass", enter_9F1420},
};
const bool installed = install(rows);
}  // namespace
}
