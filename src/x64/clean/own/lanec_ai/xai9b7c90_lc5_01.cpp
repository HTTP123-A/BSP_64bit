// xai9b7c90_lc5_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai9b7c90_lc5_calls.h"
#include "../auto/plain_support.h"

namespace game::xai9b7c90_lc5 {
namespace {
// 9B7C90
// to be polished: plain form, because: plain form asked for
void enter_9B7C90(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C);
    u32 &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C);
    u32 &word30 = memory<u32>(entry - 0x30);
    fpu.push(part<float>(arg1, 0));
    word28 = esi;
    esi = ecx;
    word2C = ecx;
    ecx = esi + 0x30;
    part<float>(word2C, 0) = float(fpu.pop());
    enter(c, entry - 0x2C, game::exe::fn::ai::BSP_BotApproachTargetRef_Update, game::exe::fn::weapons::BSP_BotApproachLevelBomb_Update + 0x16);  // BotApproachTargetRef_Update
    eax = memory<u32>(esi + 0xC);
    ecx = memory<u32>(esi + 4);
    memory<u8>(esi + 0xCC) = u8(0);
    fpu.push(memory<float>(eax + 0x398));
    memory<float>(esi + 0xB0) = float(fpu.pop());
    if (memory<u8>(ecx + 0xC25) != 0) goto at9B7CEE;
    if (s32(memory<u32>(ecx + 0xC20)) > 0) goto at9B7CEE;
    word2C = 0;
    enter(c, entry - 0x2C, game::exe::fn::armedPlane::carriesBombs, game::exe::fn::weapons::BSP_BotApproachLevelBomb_Update + 0x48);  // WeaponController_HasGeneralBombOrdnance
    if (u8(eax) != 0) goto at9B7CEE;
    ecx = memory<u32>(esi + 4);
    word2C = 0;
    enter(c, entry - 0x2C, game::exe::fn::armedPlane::carriesMen, game::exe::fn::weapons::BSP_BotApproachLevelBomb_Update + 0x56);  // WeaponController_HasParatrooperOrdnance
    if (u8(eax) != 0) goto at9B7CEE;
    eax = 0;
    goto at9B7CF3;
at9B7CEE:
    eax = 1;
at9B7CF3:
    { const u32 left = memory<u32>(esi + 0x48), right = 0, result = u32(left - right); zero = result == 0; }
    memory<u8>(esi + 0xCE) = u8(u8(eax));
    if (zero) goto at9B80E9;
    word2C = edi;
    edi = memory<u32>(esi + 4);
    if (memory<u8>(edi + 0xC8) != 0) goto at9B7D17;
    ecx = edi;
    enter(c, entry - 0x2C, game::exe::fn::entity::refreshWorld, game::exe::fn::weapons::BSP_BotApproachLevelBomb_Update + 0x87);  // EntityPose_RefreshWorld
at9B7D17:
    edx = memory<u32>(esi);
    edx = memory<u32>(edx);
    eax = entry - 0x18;
    word30 = eax;
    ecx = esi;
    enter(c, entry - 0x30, edx, game::exe::fn::weapons::BSP_BotApproachLevelBomb_Update + 0x94);
    fpu.push(memory<float>(eax));
    fpu[0] = fpu.sub(fpu[0], memory<float>(edi + 0xFC));
    ecx = memory<u32>(esi + 4);
    word30 = ecx;
    part<float>(wordC, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 4));
    fpu[0] = fpu.sub(fpu[0], memory<float>(edi + 0x100));
    part<float>(word8, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    fpu[0] = fpu.sub(fpu[0], memory<float>(edi + 0x104));
    part<float>(word4, 0) = float(fpu.pop());
    fpu.push(part<float>(word8, 0));
    fpu[0] = -fpu[0];
    part<float>(word30, 0) = float(fpu.pop());
    enter(c, entry - 0x30, game::exe::fn::weapon::dropFallTime, game::exe::fn::weapons::BSP_BotApproachLevelBomb_Update + 0xCC);  // Weapon_DropFallTime
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE6618));
    ecx = memory<u32>(esi + 4);
    word30 = 0;
    memory<float>(esi + 0xA4) = float(fpu.pop());
    enter(c, entry - 0x30, game::exe::fn::armedPlane::carriesMen, game::exe::fn::weapons::BSP_BotApproachLevelBomb_Update + 0xE2);  // WeaponController_HasParatrooperOrdnance
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    ecx = memory<u32>(esi + 4);
    if (zero) goto at9B7E24;
    eax = entry - 0x18;
    word30 = eax;
    enter(c, entry - 0x30, game::exe::fn::planes::BSP_Plane_OrdnanceReleasePointWorld, game::exe::fn::weapons::BSP_BotApproachLevelBomb_Update + 0xF7);  // Plane_OrdnanceReleasePointWorld
    fpu.push(memory<float>(eax));
    memory<float>(esi + 0xD0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 4));
    memory<float>(esi + 0xD4) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    eax = entry - 0x24;
    memory<float>(esi + 0xD8) = float(fpu.pop());
    ecx = memory<u32>(esi + 4);
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x34);
    word30 = eax;
    enter(c, entry - 0x30, edx, game::exe::fn::weapons::BSP_BotApproachLevelBomb_Update + 0x120);
    fpu.push(memory<float>(esi + 0xA8));
    part<float>(arg1, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax));
    fpu.push(part<float>(arg1, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(word18, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 4));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    part<float>(word14, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(eax + 8));
    part<float>(word10, 0) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0xD0));
    fpu[0] = fpu.add(fpu[0], part<float>(word18, 0));
    memory<float>(esi + 0xD0) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0xD4));
    fpu[0] = fpu.add(fpu[0], part<float>(word14, 0));
    memory<float>(esi + 0xD4) = float(fpu.pop());
    fpu.push(part<float>(word10, 0));
    fpu[0] = fpu.add(fpu[0], memory<float>(esi + 0xD8));
    memory<float>(esi + 0xD8) = float(fpu.pop());
    ecx = memory<u32>(esi + 4);
    if (memory<u8>(ecx + 0xC8) != 0) goto at9B7EBB;
    enter(c, entry - 0x2C, game::exe::fn::entity::refreshWorld, game::exe::fn::weapons::BSP_BotApproachLevelBomb_Update + 0x18F);  // EntityPose_RefreshWorld
    goto at9B7EBB;
at9B7E24:
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax + 0x34);
    edx = entry - 0x24;
    word30 = edx;
    enter(c, entry - 0x30, eax, game::exe::fn::weapons::BSP_BotApproachLevelBomb_Update + 0x1A0);
    fpu.push(memory<float>(esi + 0xA8));
    fpu[0] = fpu.add(fpu[0], memory<float>(esi + 0xA4));
    edi = memory<u32>(esi + 4);
    { const u8 left = memory<u8>(edi + 0xC8), right = 0, result = u8(left - right); zero = result == 0; }
    part<float>(arg1, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax));
    fpu.push(part<float>(arg1, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(word18, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 4));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    part<float>(word14, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(eax + 8));
    part<float>(word10, 0) = float(fpu.pop());
    if (!zero) goto at9B7E73;
    ecx = edi;
    enter(c, entry - 0x2C, game::exe::fn::entity::refreshWorld, game::exe::fn::weapons::BSP_BotApproachLevelBomb_Update + 0x1E3);  // EntityPose_RefreshWorld
at9B7E73:
    fpu.push(memory<float>(edi + 0xFC));
    fpu[0] = fpu.add(fpu[0], part<float>(word18, 0));
    part<float>(word24, 0) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x100));
    fpu[0] = fpu.add(fpu[0], part<float>(word14, 0));
    part<float>(word20, 0) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x104));
    fpu[0] = fpu.add(fpu[0], part<float>(word10, 0));
    part<float>(word1C, 0) = float(fpu.pop());
    fpu.push(part<float>(word24, 0));
    memory<float>(esi + 0xD0) = float(fpu.pop());
    fpu.push(part<float>(word20, 0));
    memory<float>(esi + 0xD4) = float(fpu.pop());
    fpu.push(part<float>(word1C, 0));
    memory<float>(esi + 0xD8) = float(fpu.pop());
at9B7EBB:
    edx = memory<u32>(esi);
    edx = memory<u32>(edx);
    eax = entry - 0x18;
    word30 = eax;
    ecx = esi;
    enter(c, entry - 0x30, edx, game::exe::fn::weapons::BSP_BotApproachLevelBomb_Update + 0x238);
    fpu.push(memory<float>(eax + 4));
    memory<float>(esi + 0xD4) = float(fpu.pop());
    fpu.push(part<float>(word4, 0));
    fpu.push(part<float>(wordC, 0));
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(arg1, 0) = float(fpu.pop());
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE3820));
    fpu.push(part<float>(arg1, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at9B7F08;
    fpu[0] = fpu.root(fpu[0]);  // sqrt
    part<float>(arg1, 0) = float(fpu.pop());
    fpu.push(part<float>(arg1, 0));
    part<float>(arg1, 0) = float(fpu.pop());
    goto at9B7F13;
at9B7F08:
    x0 = {};
     fpu.drop();
    arg1 = x0.u[0];
at9B7F13:
    fpu.push(part<float>(word4, 0));
    { const u32 bits = arg1; x0 = {}; x0.u[0] = bits; }
    fpu.push(part<float>(wordC, 0));
    memory<u32>(esi + 0xBC) = x0.u[0];
    fpu[1] = arcTangent(fpu[1], fpu[0]); fpu.drop();  // atan2
    part<float>(word24, 0) = float(fpu.pop());
    fpu.push(part<float>(word24, 0));
    fpu[0] = fpu.sub(memory<double>(game::exe::var::rdata::rdata_CE3830), fpu[0]);
    part<float>(word24, 0) = float(fpu.pop());
    fpu.push(part<float>(word24, 0));
    fpu.push(0.0);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (carry || zero) goto at9B7F56;
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3828));
    part<float>(word24, 0) = float(fpu.pop());
    goto at9B7F58;
at9B7F56:
     fpu.drop();
at9B7F58:
    { const u8 left = memory<u8>(esi + 0xCD), right = 0, result = u8(left - right); zero = result == 0; }
    { const u32 bits = word24; x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0xC0) = x0.u[0];
    if (zero) goto at9B7FDF;
    eax = memory<u32>(esi + 0xC);
    if (memory<u8>(eax + 0x369) == 0) goto at9B7F84;
    if (memory<u8>(game::exe::var::ai::squadronsStayValue) != 0) goto at9B7FEF;
at9B7F84:
    fpu.push(part<float>(arg1, 0));
    fpu.push(memory<float>(esi + 0xB8));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3DF0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto at9B7FEF;
at9B7F9A:
    eax = 0;
at9B7F9C:
    { const u8 left = memory<u8>(esi + 0xCE), right = 0, result = u8(left - right); zero = result == 0; }
    memory<u8>(esi + 0xCD) = u8(u8(eax));
    if (zero) goto at9B803C;
    fpu.push(memory<float>(esi + 0xA8));
    x1 = {};
    fpu[0] = fpu.add(fpu[0], memory<float>(esi + 0xA4));
    fpu[0] = fpu.add(fpu[0], memory<float>(esi + 0xC4));
    fpu[0] = fpu.sub(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A308));
    part<float>(arg1, 0) = float(fpu.pop());
    fpu.push(part<float>(arg1, 0));
    fpu.push(0.0);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9B7FF6;
    x0 = x1;
    goto at9B7FFC;
at9B7FDF:
    fpu.push(part<float>(arg1, 0));
    fpu.push(memory<float>(esi + 0xB8));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9B7F9A;
at9B7FEF:
    eax = 1;
    goto at9B7F9C;
at9B7FF6:
    { const u32 bits = arg1; x0 = {}; x0.u[0] = bits; }
at9B7FFC:
    { const double left = x1.f[0], right = x0.f[0]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    arg1 = x0.u[0];
    if (carry || zero) goto at9B8017;
    x0 = x1;
    edi = word2C;
    memory<u32>(esi + 0x74) = x0.u[0];
    esi = word28;
    c.esp = entry + 8; return;
at9B8017:
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE7630));
    fpu.push(part<float>(arg1, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9B802F;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE38C8); x0 = {}; x0.u[0] = bits; }
at9B802F:
    memory<u32>(esi + 0x74) = x0.u[0];
at9B8034:
    edi = word2C;
    esi = word28;
    c.esp = entry + 8; return;
at9B803C:
    ecx = memory<u32>(esi + 0xC);
    if (memory<u8>(ecx + 0x369) == 0) goto at9B8051;
    if (memory<u8>(game::exe::var::ai::squadronsStayValue) != 0) goto at9B8034;
at9B8051:
    edi = memory<u32>(ecx + 0x3D0);
    { const u32 left = edi, right = memory<u32>(esi + 4), result = u32(left - right); zero = result == 0; }
    setLow(eax, 1);
    if (zero) goto at9B80DB;
    if (memory<u8>(edi + 0xC8) != 0) goto at9B806E;
    ecx = edi;
    enter(c, entry - 0x2C, game::exe::fn::entity::refreshWorld, game::exe::fn::weapons::BSP_BotApproachLevelBomb_Update + 0x3DE);  // EntityPose_RefreshWorld
at9B806E:
    fpu.push(memory<float>(edi + 0xFC));
    edx = memory<u32>(esi);
    edx = memory<u32>(edx);
    part<float>(word18, 0) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x104));
    eax = entry - 0xC;
    word30 = eax;
    part<float>(word14, 0) = float(fpu.pop());
    ecx = esi;
    enter(c, entry - 0x30, edx, game::exe::fn::weapons::BSP_BotApproachLevelBomb_Update + 0x3FF);
    fpu.push(memory<float>(eax));
    part<float>(word24, 0) = float(fpu.pop());
    ecx = entry - 0xC;
    fpu.push(memory<float>(eax + 8));
    part<float>(word20, 0) = float(fpu.pop());
    fpu.push(part<float>(word24, 0));
    fpu[0] = fpu.sub(fpu[0], part<float>(word18, 0));
    part<float>(wordC, 0) = float(fpu.pop());
    fpu.push(part<float>(word20, 0));
    fpu[0] = fpu.sub(fpu[0], part<float>(word14, 0));
    part<float>(word8, 0) = float(fpu.pop());
    enter(c, entry - 0x2C, game::exe::fn::other::BSP_Vector2f_LengthWithCutoff, game::exe::fn::weapons::BSP_BotApproachLevelBomb_Update + 0x42D);  // Vector2f_LengthWithCutoff
    fpu.push(memory<float>(esi + 0xB8));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9B80D9;
    setLow(eax, 1);
    memory<u8>(esi + 0xCD) = u8(memory<u8>(esi + 0xCD) & u8(eax));
    edi = word2C;
    esi = word28;
    c.esp = entry + 8; return;
at9B80D9:
    setLow(eax, 0);
at9B80DB:
    memory<u8>(esi + 0xCD) = u8(memory<u8>(esi + 0xCD) & u8(eax));
    edi = word2C;
    esi = word28;
    c.esp = entry + 8; return;
at9B80E9:
    memory<u8>(esi + 0xCD) = u8(0);
    esi = word28;
    c.esp = entry + 8; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::weapons::BSP_BotApproachLevelBomb_Update), "lanec_ai", "BotApproachLevelBomb_Update", enter_9B7C90},
};
const bool installed = install(rows);
}  // namespace
}
