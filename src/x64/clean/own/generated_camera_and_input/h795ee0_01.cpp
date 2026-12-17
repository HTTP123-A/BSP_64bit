// by hand: fix_scene, 15.12.2026; the judge: weak
#include "h795ee0_calls.h"
#include "../auto/plain_support.h"

namespace game::h795ee0 {
namespace {
// 795EE0
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list), kept below: still called in this file
void enter_795EE0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1], &x2 = c.x[2];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &arg3 = memory<u32>(entry + 0xC), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    u32 &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    u32 &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28);
    u32 &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30), &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    u32 &word3C = memory<u32>(entry - 0x3C), &word40 = memory<u32>(entry - 0x40), &word44 = memory<u32>(entry - 0x44), &word48 = memory<u32>(entry - 0x48);
    u32 &word4C = memory<u32>(entry - 0x4C), &word50 = memory<u32>(entry - 0x50), &word54 = memory<u32>(entry - 0x54), &word58 = memory<u32>(entry - 0x58);
    u32 &word5C = memory<u32>(entry - 0x5C), &word60 = memory<u32>(entry - 0x60), &word64 = memory<u32>(entry - 0x64), &word68 = memory<u32>(entry - 0x68);
    u32 &word6C = memory<u32>(entry - 0x6C), &word70 = memory<u32>(entry - 0x70), &word74 = memory<u32>(entry - 0x74), &word78 = memory<u32>(entry - 0x78);
    u32 &word7C = memory<u32>(entry - 0x7C);
    fpu.push(part<float>(arg1, 0));
    x2 = {};
    fpu[0] = fpu.add(fpu[0], part<float>(arg3, 0));
    word6C = esi;
    esi = ecx;
    eax = memory<u32>(esi + 4);
    part<float>(arg1, 0) = float(fpu.pop());
    fpu.push(part<float>(arg1, 0));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esi + 0xC));
    memory<u32>(eax + 0xCC) = x2.u[0];
    part<float>(word50, 0) = float(fpu.pop());
    fpu.push(0.0);
    fpu.push(part<float>(word50, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at7965C2;
    if (memory<u32>(esi + 8) == 0) goto at7965B7;
    word70 = edi;
    word64 = x2.u[0];
    word60 = x2.u[0];
    word68 = x2.u[0];
    arg3 = x2.u[0];
    edi = 0;
at795F40:
    ecx = memory<u32>(esi + 0x1C);
    if (ecx == 0) goto at795FF6;
    eax = memory<u32>(esi + 0x20);
    eax -= ecx;
    eax = u32(s32(eax) >> 3);
    if (edi >= eax) goto at795FF6;
    if (ecx == 0) goto at795F6B;
    eax = memory<u32>(esi + 0x20);
    eax -= ecx;
    eax = u32(s32(eax) >> 3);
    if (edi < eax) goto at795F70;
at795F6B:
    enter(c, entry - 0x70, game::exe::fn::crt::invalidParameter, game::exe::fn::camera_and_input::GameCameraModifier_Evaluate + 0x90);  // LIBCRT_unmatched_00bf6713
at795F70:
    ecx = memory<u32>(esi + 0x1C);
    fpu.push(memory<float>(ecx + edi * 8));
    fpu.push(part<float>(arg1, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); } fpu.drop();
     fpu.drop();
    if (carry) goto at795FB7;
    if (ecx == 0) goto at795F90;
    eax = memory<u32>(esi + 0x20);
    eax -= ecx;
    eax = u32(s32(eax) >> 3);
    if (edi < eax) goto at795F95;
at795F90:
    enter(c, entry - 0x70, game::exe::fn::crt::invalidParameter, game::exe::fn::camera_and_input::GameCameraModifier_Evaluate + 0xB5);  // LIBCRT_unmatched_00bf6713
at795F95:
    edx = memory<u32>(esi + 0x1C);
    { const u32 bits = memory<u32>(edx + edi * 8); x0 = {}; x0.u[0] = bits; }
    word74 = edi;
    ecx = esi;
    word68 = x0.u[0];
    enter(c, entry - 0x74, game::exe::fn::camera::BSP_GameCameraModifier_ResolveThetaKey, game::exe::fn::camera_and_input::GameCameraModifier_Evaluate + 0xCB);  // GameCameraModifier_ResolveThetaKey
    part<float>(word64, 0) = float(fpu.pop());
    x2 = {};
    edi += 1;
    goto at795F40;
at795FB7:
    if (ecx == 0) goto at795FC7;
    eax = memory<u32>(esi + 0x20);
    eax -= ecx;
    eax = u32(s32(eax) >> 3);
    if (edi < eax) goto at795FCC;
at795FC7:
    enter(c, entry - 0x70, game::exe::fn::crt::invalidParameter, game::exe::fn::camera_and_input::GameCameraModifier_Evaluate + 0xEC);  // LIBCRT_unmatched_00bf6713
at795FCC:
    fpu.push(part<float>(arg1, 0));
    eax = memory<u32>(esi + 0x1C);
    fpu.push(part<float>(word68, 0));
    word74 = edi;
    { const double copy = fpu[0]; fpu.push(copy); }
    ecx = esi;
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    fpu[0] = fpu.sub(memory<float>(eax + edi * 8), fpu[0]);
    fpu[1] = fpu.div(fpu[1], fpu[0]); fpu.drop();
    part<float>(arg3, 0) = float(fpu.pop());
    enter(c, entry - 0x74, game::exe::fn::camera::BSP_GameCameraModifier_ResolveThetaKey, game::exe::fn::camera_and_input::GameCameraModifier_Evaluate + 0x10F);  // GameCameraModifier_ResolveThetaKey
    part<float>(word60, 0) = float(fpu.pop());
    x2 = {};
at795FF6:
    fpu.push(memory<float>(esi + 0x10));
    word74 = ecx;
    part<float>(word54, 0) = float(fpu.pop());
    fpu.push(part<float>(arg3, 0));
    part<float>(word74, 0) = float(fpu.pop());
    enter(c, entry - 0x74, game::exe::fn::menu::ease, game::exe::fn::camera_and_input::GameCameraModifier_Evaluate + 0x12D);  // MovieCamera_EaseInOutQuad
    fpu.push(part<float>(word54, 0));
    word54 = x2.u[0];
    { const double copy = fpu[0]; fpu.push(copy); }
    edi = 0;
    fpu.push(1.0);
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.sub(fpu[0], fpu[2]); fpu.drop();
    std::swap(fpu[0], fpu[3]);
    fpu[1] = fpu.mul(fpu[1], fpu[0]); fpu.drop();
    fpu.push(part<float>(arg3, 0));
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(arg3, 0) = float(fpu.pop());
    fpu.push(part<float>(arg3, 0));
    arg3 = x2.u[0];
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    fpu.push(part<float>(word64, 0));
    word64 = x2.u[0];
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu[0] = fpu.mul(fpu[0], part<float>(word60, 0));
    word60 = x2.u[0];
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(word68, 0) = float(fpu.pop());
    goto at796060;
at796060:
    ecx = memory<u32>(esi + 0x2C);
    if (ecx == 0) goto at796246;
    eax = memory<u32>(esi + 0x30);
    eax -= ecx;
    eax = u32(s32(eax) >> 3);
    if (edi >= eax) goto at796246;
    if (ecx == 0) goto at79608B;
    eax = memory<u32>(esi + 0x30);
    eax -= ecx;
    eax = u32(s32(eax) >> 3);
    if (edi < eax) goto at796090;
at79608B:
    enter(c, entry - 0x70, game::exe::fn::crt::invalidParameter, game::exe::fn::camera_and_input::GameCameraModifier_Evaluate + 0x1B0);  // LIBCRT_unmatched_00bf6713
at796090:
    ecx = memory<u32>(esi + 0x2C);
    fpu.push(memory<float>(ecx + edi * 8));
    fpu.push(part<float>(arg1, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); } fpu.drop();
     fpu.drop();
    if (carry) goto at7960D4;
    if (ecx == 0) goto at7960B0;
    eax = memory<u32>(esi + 0x30);
    eax -= ecx;
    eax = u32(s32(eax) >> 3);
    if (edi < eax) goto at7960B5;
at7960B0:
    enter(c, entry - 0x70, game::exe::fn::crt::invalidParameter, game::exe::fn::camera_and_input::GameCameraModifier_Evaluate + 0x1D5);  // LIBCRT_unmatched_00bf6713
at7960B5:
    edx = memory<u32>(esi + 0x2C);
    { const u32 bits = memory<u32>(edx + edi * 8); x0 = {}; x0.u[0] = bits; }
    word74 = edi;
    ecx = esi;
    word60 = x0.u[0];
    enter(c, entry - 0x74, game::exe::fn::camera::BSP_GameCameraModifier_ResolveRhoKey, game::exe::fn::camera_and_input::GameCameraModifier_Evaluate + 0x1EB);  // GameCameraModifier_ResolveRhoKey
    part<float>(word64, 0) = float(fpu.pop());
    edi += 1;
    goto at796060;
at7960D4:
    if (ecx == 0) goto at7960E4;
    eax = memory<u32>(esi + 0x30);
    eax -= ecx;
    eax = u32(s32(eax) >> 3);
    if (edi < eax) goto at7960E9;
at7960E4:
    enter(c, entry - 0x70, game::exe::fn::crt::invalidParameter, game::exe::fn::camera_and_input::GameCameraModifier_Evaluate + 0x209);  // LIBCRT_unmatched_00bf6713
at7960E9:
    fpu.push(part<float>(arg1, 0));
    eax = memory<u32>(esi + 0x2C);
    fpu.push(part<float>(word60, 0));
    word74 = edi;
    { const double copy = fpu[0]; fpu.push(copy); }
    ecx = esi;
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    fpu[0] = fpu.sub(memory<float>(eax + edi * 8), fpu[0]);
    fpu[1] = fpu.div(fpu[1], fpu[0]); fpu.drop();
    part<float>(arg3, 0) = float(fpu.pop());
    enter(c, entry - 0x74, game::exe::fn::camera::BSP_GameCameraModifier_ResolveRhoKey, game::exe::fn::camera_and_input::GameCameraModifier_Evaluate + 0x22C);  // GameCameraModifier_ResolveRhoKey
    part<float>(word54, 0) = float(fpu.pop());
    fpu.push(part<float>(arg3, 0));
    fpu.push(0.0);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (carry || zero) goto at796125;
    x0 = {};
    arg3 = x0.u[0];
    goto at796175;
at796125:
    { const u32 bits = arg3; x0 = {}; x0.u[0] = bits; }
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x1 = {}; x1.u[0] = bits; }
    if (!(x0.f[0] > x1.f[0])) goto at796140;
    arg3 = x1.u[0];
    goto at796175;
at796140:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3800); x1 = {}; x1.u[0] = bits; }
    if (x1.f[0] > x0.f[0]) goto at79624A;
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu.push(1.0);
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.sub(fpu[0], fpu[2]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(arg3, 0) = float(fpu.pop());
    fpu.push(part<float>(arg3, 0));
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    part<float>(arg3, 0) = float(fpu.pop());
    fpu.push(part<float>(arg3, 0));
    fpu[0] = fpu.add(fpu[0], fpu[0]);
    fpu[1] = fpu.sub(fpu[1], fpu[0]); fpu.drop();
at796171:
    part<float>(arg3, 0) = float(fpu.pop());
at796175:
    fpu.push(memory<float>(esi + 0x14));
    eax = memory<u32>(esi + 0x2C);
    { const u32 result = u32(eax); zero = result == 0; }
    part<float>(word60, 0) = float(fpu.pop());
    fpu.push(part<float>(word60, 0));
    ecx = memory<u32>(esi + 4);
    { const double copy = fpu[0]; fpu.push(copy); }
    edi = memory<u32>(ecx + 0x1C);
    fpu.push(1.0);
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.sub(fpu[0], fpu[2]); fpu.drop();
    fpu.push(part<float>(arg3, 0));
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[2]);
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(arg3, 0) = float(fpu.pop());
    fpu.push(part<float>(arg3, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    fpu.push(part<float>(word64, 0));
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu[0] = fpu.mul(fpu[0], part<float>(word54, 0));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(arg3, 0) = float(fpu.pop());
    if (zero) goto at7961C9;
    edx = memory<u32>(esi + 0x30);
    edx -= eax;
    { const u32 old = u32(s32(edx)); const u32 result = u32(u32(s32(edx) >> 3)); edx = result; zero = result == 0; }
    if (!zero) goto at7961E4;
at7961C9:
    eax = memory<u32>(esi + 0x1C);
    if (eax == 0) goto at7961DA;
    ecx = memory<u32>(esi + 0x20);
    ecx -= eax;
    { const u32 old = u32(s32(ecx)); const u32 result = u32(u32(s32(ecx) >> 3)); ecx = result; zero = result == 0; }
    if (!zero) goto at7961E4;
at7961DA:
    if (memory<u32>(esi + 0x4C) == 0) goto at79637B;
at7961E4:
    edx = memory<u32>(edi);
    eax = memory<u32>(edx + 0x5C);
    word74 = 0xFu;
    ecx = edi;
    enter(c, entry - 0x74, eax, game::exe::fn::camera_and_input::GameCameraModifier_Evaluate + 0x30F);
    if (u8(eax) != 0) goto at79625D;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx + 0x5C);
    word74 = 0x18u;
    ecx = edi;
    enter(c, entry - 0x74, eax, game::exe::fn::camera_and_input::GameCameraModifier_Evaluate + 0x31E);
    if (u8(eax) != 0) goto at79625D;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx + 0x5C);
    word74 = 6;
    ecx = edi;
    enter(c, entry - 0x74, eax, game::exe::fn::camera_and_input::GameCameraModifier_Evaluate + 0x32D);
    if (u8(eax) == 0) goto at79637B;
    eax = memory<u32>(esi + 8);
    if (memory<u32>(eax + 0x3E8) != 0) goto at79637B;
    { const u32 bits = arg3; x0 = {}; x0.u[0] = bits; }
    memory<u32>(eax + 0x384) = x0.u[0];
    { const u32 bits = word68; x0 = {}; x0.u[0] = bits; }
    memory<u32>(eax + 0x388) = x0.u[0];
    goto at79637B;
at796246:
    fpu.push(part<float>(arg3, 0));
at79624A:
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    part<float>(arg3, 0) = float(fpu.pop());
    fpu.push(part<float>(arg3, 0));
    fpu[0] = fpu.add(fpu[0], fpu[0]);
    goto at796171;
at79625D:
    if (memory<u8>(esi + 0x78) == 0) goto at79634C;
    if (memory<u32>(esi + 0x4C) == 0) goto at79632B;
    if (memory<u8>(edi + 0x10C) != 0) goto at796299;
    ecx = edi;
    enter(c, entry - 0x70, game::exe::fn::entity::refreshWorld, game::exe::fn::camera_and_input::GameCameraModifier_Evaluate + 0x3A1);  // EntityPose_RefreshWorld
    edx = edi + 0xCC;
    ecx = edi + 0x110;
    memory<u8>(edi + 0x10C) = u8(1);
    enter(c, entry - 0x70, game::exe::fn::math::invertAffine, game::exe::fn::camera_and_input::GameCameraModifier_Evaluate + 0x3B9);  // Matrix_BuildOrthogonalScaledAffineInverse
at796299:
    word74 = ebp;
    ebp = memory<u32>(esi + 0x4C);
    if (memory<u8>(ebp + 0xC8) != 0) goto at7962AD;
    ecx = ebp;
    enter(c, entry - 0x74, game::exe::fn::entity::refreshWorld, game::exe::fn::camera_and_input::GameCameraModifier_Evaluate + 0x3CD);  // EntityPose_RefreshWorld
at7962AD:
    ecx = edi + 0x110;
    word78 = ecx;
    edx = entry - 0x60;
    word7C = edx;
    ecx = ebp + 0xFC;
    enter(c, entry - 0x7C, game::exe::fn::ship::showImpact, game::exe::fn::camera_and_input::GameCameraModifier_Evaluate + 0x3E4);  // Vector3f_TransformAffinePoint
    fpu.push(part<float>(word60, 0));
    fpu.push(part<float>(word58, 0));
    fpu[1] = arcTangent(fpu[1], fpu[0]); fpu.drop();  // atan2
    part<float>(arg3, 0) = float(fpu.pop());
    fpu.push(part<float>(arg3, 0));
    part<float>(arg3, 0) = float(fpu.pop());
    fpu.push(part<float>(word60, 0));
    fpu.push(part<float>(word58, 0));
    fpu.push(part<float>(word5C, 0));
    memory<double>(entry - 0x60) = fpu.pop();
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(word54, 0) = float(fpu.pop());
    fpu.push(part<float>(word54, 0));
    fpu[0] = fpu.root(fpu[0]);  // sqrt
    part<float>(word54, 0) = float(fpu.pop());
    fpu.push(memory<double>(entry - 0x60));
    fpu.push(part<float>(word54, 0));
    fpu[1] = arcTangent(fpu[1], fpu[0]); fpu.drop();  // atan2
    part<float>(word54, 0) = float(fpu.pop());
    fpu.push(part<float>(word54, 0));
    ebp = word74;
    fpu[0] = -fpu[0];
    part<float>(word68, 0) = float(fpu.pop());
at79632B:
    fpu.push(part<float>(word68, 0));
    ecx = memory<u32>(esi + 8);
    word74 = 1;
    part<float>(word78, 0) = float(fpu.pop());
    fpu.push(part<float>(arg3, 0));
    part<float>(word7C, 0) = float(fpu.pop());
    enter(c, entry - 0x7C, game::exe::fn::camera::BSP_Camera_SetAngles, game::exe::fn::camera_and_input::GameCameraModifier_Evaluate + 0x46A);  // Camera_SetAngles
    goto at79637B;
at79634C:
    eax = memory<u32>(esi + 8);
    { const u32 bits = word68; x0 = {}; x0.u[0] = bits; }
    { const u32 bits = arg3; x1 = {}; x1.u[0] = bits; }
    memory<u32>(eax + 0x3E8) = x0.u[0];
    memory<u32>(eax + 0x3E4) = x1.u[0];
    memory<u32>(eax + 0x3C8) = x0.u[0];
    memory<u32>(eax + 0x3C4) = x1.u[0];
at79637B:
    if (memory<u8>(esi + 0x78) == 0) goto at79639F;
    if (edi == 0) goto at79639F;
    eax = memory<u32>(edi);
    edx = memory<u32>(eax + 0x5C);
    word74 = 0xFu;
    ecx = edi;
    enter(c, entry - 0x74, edx, game::exe::fn::camera_and_input::GameCameraModifier_Evaluate + 0x4B0);
    if (u8(eax) == 0) goto at79639F;
    eax = memory<u32>(esi + 8);
    word74 = eax;
    ecx = edi;
    enter(c, entry - 0x74, game::exe::fn::weapons::BSP_Plane_SyncCockpitCameraGunShake, game::exe::fn::camera_and_input::GameCameraModifier_Evaluate + 0x4BF);  // Plane_SyncCockpitCameraGunShake
at79639F:
    ecx = memory<u32>(esi + 8);
    fpu.push(part<float>(word50, 0));
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0xDC);
    word74 = ecx;
    part<float>(word74, 0) = float(fpu.pop());
    enter(c, entry - 0x74, eax, game::exe::fn::camera_and_input::GameCameraModifier_Evaluate + 0x4D4);
    ecx = memory<u32>(esi + 8);
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x114);
    eax = entry - 0x40;
    word74 = eax;
    enter(c, entry - 0x74, edx, game::exe::fn::camera_and_input::GameCameraModifier_Evaluate + 0x4E6);
    eax = memory<u32>(esi + 4);
    { const u32 bits = word40; x0 = {}; x0.u[0] = bits; }
    memory<u32>(eax + 0x7C) = x0.u[0];
    { const u32 bits = word3C; x0 = {}; x0.u[0] = bits; }
    memory<u32>(eax + 0x80) = x0.u[0];
    { const u32 bits = word38; x0 = {}; x0.u[0] = bits; }
    memory<u32>(eax + 0x84) = x0.u[0];
    { const u32 bits = word34; x0 = {}; x0.u[0] = bits; }
    memory<u32>(eax + 0x88) = x0.u[0];
    { const u32 bits = word30; x0 = {}; x0.u[0] = bits; }
    eax += 0x7Cu;
    memory<u32>(eax + 0x10) = x0.u[0];
    { const u32 bits = word2C; x0 = {}; x0.u[0] = bits; }
    memory<u32>(eax + 0x14) = x0.u[0];
    { const u32 bits = word28; x0 = {}; x0.u[0] = bits; }
    memory<u32>(eax + 0x18) = x0.u[0];
    { const u32 bits = word24; x0 = {}; x0.u[0] = bits; }
    memory<u32>(eax + 0x1C) = x0.u[0];
    { const u32 bits = word20; x0 = {}; x0.u[0] = bits; }
    memory<u32>(eax + 0x20) = x0.u[0];
    { const u32 bits = word1C; x0 = {}; x0.u[0] = bits; }
    memory<u32>(eax + 0x24) = x0.u[0];
    { const u32 bits = word18; x0 = {}; x0.u[0] = bits; }
    memory<u32>(eax + 0x28) = x0.u[0];
    { const u32 bits = word14; x0 = {}; x0.u[0] = bits; }
    memory<u32>(eax + 0x2C) = x0.u[0];
    { const u32 bits = word10; x0 = {}; x0.u[0] = bits; }
    memory<u32>(eax + 0x30) = x0.u[0];
    { const u32 bits = wordC; x0 = {}; x0.u[0] = bits; }
    memory<u32>(eax + 0x34) = x0.u[0];
    { const u32 bits = word8; x0 = {}; x0.u[0] = bits; }
    memory<u32>(eax + 0x38) = x0.u[0];
    { const u32 bits = word4; x0 = {}; x0.u[0] = bits; }
    memory<u32>(eax + 0x3C) = x0.u[0];
    eax = memory<u32>(esi + 4);
    memory<u8>(eax + 0xBC) = u8(1);
    eax = memory<u32>(esi + 4);
    { const u32 bits = word10; x0 = {}; x0.u[0] = bits; }
    memory<u32>(eax + 0x40) = x0.u[0];
    { const u32 bits = wordC; x0 = {}; x0.u[0] = bits; }
    eax += 0x40u;
    memory<u32>(eax + 4) = x0.u[0];
    { const u32 bits = word8; x0 = {}; x0.u[0] = bits; }
    memory<u32>(eax + 8) = x0.u[0];
    eax = memory<u32>(esi + 4);
    { const u32 bits = word30; x0 = {}; x0.u[0] = bits; }
    eax += 0x64u;
    memory<u32>(eax) = x0.u[0];
    { const u32 bits = word2C; x0 = {}; x0.u[0] = bits; }
    memory<u32>(eax + 4) = x0.u[0];
    { const u32 bits = word28; x0 = {}; x0.u[0] = bits; }
    memory<u32>(eax + 8) = x0.u[0];
    eax = memory<u32>(esi + 4);
    { const u32 left = memory<u32>(eax + 0x20), right = 0, result = u32(left - right); zero = result == 0; }
    edi = word70;
    if (zero) goto at7965B7;
    fpu.push(memory<float>(eax + 0x40));
    { const u32 bits = memory<u32>(eax + 0x44); x0 = {}; x0.u[0] = bits; }
    part<float>(word60, 0) = float(fpu.pop());
    word5C = x0.u[0];
    fpu.push(part<float>(word20, 0));
    { const u32 bits = memory<u32>(eax + 0x48); x0 = {}; x0.u[0] = bits; }
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE4D70));
    eax = memory<u32>(eax + 0x20);
    fpu[1] = fpu.mul(fpu[1], fpu[0]);
    word58 = x0.u[0];
    std::swap(fpu[0], fpu[1]);
    part<float>(word4C, 0) = float(fpu.pop());
    fpu.push(part<float>(word1C, 0));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    part<float>(word48, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], part<float>(word18, 0));
    memory<u8>(eax + 0x25) = u8(1);
    { const u32 bits = word30; x0 = {}; x0.u[0] = bits; }
    memory<u32>(eax + 0x58) = x0.u[0];
    { const u32 bits = word2C; x0 = {}; x0.u[0] = bits; }
    part<float>(word44, 0) = float(fpu.pop());
    fpu.push(part<float>(word4C, 0));
    memory<u32>(eax + 0x5C) = x0.u[0];
    fpu[0] = fpu.add(fpu[0], part<float>(word60, 0));
    { const u32 bits = word28; x0 = {}; x0.u[0] = bits; }
    memory<u32>(eax + 0x60) = x0.u[0];
    part<float>(word60, 0) = float(fpu.pop());
    { const u32 bits = word60; x0 = {}; x0.u[0] = bits; }
    fpu.push(part<float>(word48, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(word5C, 0));
    part<float>(word5C, 0) = float(fpu.pop());
    { const u32 bits = word5C; x1 = {}; x1.u[0] = bits; }
    fpu.push(part<float>(word44, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(word58, 0));
    part<float>(word58, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x58));
    memory<float>(eax + 0x64) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x5C));
    memory<float>(eax + 0x68) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x60));
    memory<float>(eax + 0x6C) = float(fpu.pop());
    memory<u32>(eax + 0x38) = x1.u[0];
    fpu.push(part<float>(word58, 0));
    memory<u32>(eax + 0x34) = x0.u[0];
    memory<float>(eax + 0x3C) = float(fpu.pop());
    memory<u32>(eax + 0x40) = x0.u[0];
    fpu.push(memory<float>(eax + 0x38));
    memory<float>(eax + 0x44) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x3C));
    memory<float>(eax + 0x48) = float(fpu.pop());
at7965B7:
    { const u32 bits = arg1; x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0xC) = x0.u[0];
at7965C2:
    esi = word6C;
    c.esp = entry + 0x10; return;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::camera_and_input::GameCameraModifier_Evaluate), "auto_camera_and_input", "GameCameraModifier_Evaluate", enter_795EE0},
};
const bool installed = install(rows);
}  // namespace
}
