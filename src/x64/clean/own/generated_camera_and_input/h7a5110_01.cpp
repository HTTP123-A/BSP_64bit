// by hand: fix_scene, 15.12.2026; the judge: proven
#include "h7a5110_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h7a5110 {
namespace {
// 7A5110
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list), kept below: still called in this file
void enter_7A5110(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1], &x2 = c.x[2];
    const Fpu fpu{c};
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word134 = memory<u32>(entry - 0x134), &word138 = memory<u32>(entry - 0x138), &word13C = memory<u32>(entry - 0x13C), &word140 = memory<u32>(entry - 0x140);
    u32 &word144 = memory<u32>(entry - 0x144), &word148 = memory<u32>(entry - 0x148), &word14C = memory<u32>(entry - 0x14C), &word150 = memory<u32>(entry - 0x150);
    u32 &word154 = memory<u32>(entry - 0x154), &word158 = memory<u32>(entry - 0x158), &word15C = memory<u32>(entry - 0x15C), &word160 = memory<u32>(entry - 0x160);
    u32 &word164 = memory<u32>(entry - 0x164), &word168 = memory<u32>(entry - 0x168), &word16C = memory<u32>(entry - 0x16C), &word170 = memory<u32>(entry - 0x170);
    u32 &word174 = memory<u32>(entry - 0x174), &word178 = memory<u32>(entry - 0x178), &word17C = memory<u32>(entry - 0x17C), &word180 = memory<u32>(entry - 0x180);
    u32 &word184 = memory<u32>(entry - 0x184), &word188 = memory<u32>(entry - 0x188), &word18C = memory<u32>(entry - 0x18C), &word190 = memory<u32>(entry - 0x190);
    u32 &word194 = memory<u32>(entry - 0x194), &word198 = memory<u32>(entry - 0x198), &word19C = memory<u32>(entry - 0x19C), &word1A0 = memory<u32>(entry - 0x1A0);
    u32 &word1A4 = memory<u32>(entry - 0x1A4), &word1A8 = memory<u32>(entry - 0x1A8), &word1AC = memory<u32>(entry - 0x1AC), &word1B0 = memory<u32>(entry - 0x1B0);
    u32 &word1B4 = memory<u32>(entry - 0x1B4), &word1B8 = memory<u32>(entry - 0x1B8), &word1BC = memory<u32>(entry - 0x1BC), &word1C0 = memory<u32>(entry - 0x1C0);
    word4 = 0xFFFFFFFFu;
    eax = memory<u32>(x32::g_fs);
    word8 = game::exe::fn::eh::BSP_MovCam_EnterMode;
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    x0 = {};
    word198 = ebx;
    word19C = ebp;
    word1A0 = esi;
    esi = ecx;
    ebx = 0;
    memory<u8>(esi + 0x4B4) = u8(u8(ebx));
    memory<u32>(esi + 0x3AC) = x0.u[0];
    memory<u32>(esi + 0x3B0) = x0.u[0];
    memory<u32>(esi + 0x3B4) = x0.u[0];
    memory<u32>(esi + 0x3D4) = x0.u[0];
    memory<u32>(esi + 0x3D8) = x0.u[0];
    ecx = memory<u32>(esi + 0x1BC);
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    word1A4 = edi;
    memory<u32>(esi + 0x460) = x0.u[0];
    if (zero) goto at7A51A2;
    fpu.push(memory<float>(game::exe::var::settings::debugCameraValue));
    word1A8 = ecx;
    part<float>(word1A8, 0) = float(fpu.pop());
    enter(c, entry - 0x1A8, game::exe::fn::camera::setValue1C4, game::exe::fn::other::BSP_MovCam_EnterMode + 0x7D);  // Camera_SetFieldOfView
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3958));
    word1A8 = ecx;
    ecx = memory<u32>(esi + 0x1BC);
    part<float>(word1A8, 0) = float(fpu.pop());
    enter(c, entry - 0x1A8, game::exe::fn::camera::setValue1D4, game::exe::fn::other::BSP_MovCam_EnterMode + 0x92);  // Camera_SetNearPlane
at7A51A2:
    eax = memory<u32>(esi + 0x3E4);
    if (memory<u32>(esi + 0x390) == eax) goto at7A51B8;
    if (memory<u32>(esi + 0x38C) != eax) goto at7A51C7;
at7A51B8:
    eax = memory<u32>(esi + 0x384);
    if (eax == ebx) goto at7A51C7;
    if (eax != 5) goto at7A51CD;
at7A51C7:
    memory<u32>(esi + 0x3E4) = ebx;
at7A51CD:
    eax = memory<u32>(esi + 0x384);
    if (eax != ebx) goto at7A520A;
    eax = memory<u32>(game::exe::var::theGame);
    edi = memory<u32>(eax + 0x19FC);
    if ((memory<u8>(edi + 0x5C) & 2) != 0) goto at7A51EF;
    ecx = edi;
    enter(c, entry - 0x1A4, game::exe::fn::node::refreshWorld, game::exe::fn::other::BSP_MovCam_EnterMode + 0xDF);  // Transform_RefreshWorldMatrix
at7A51EF:
    edi += 0xF0u;
    word1A8 = edi;
    ecx = esi + 0x74;
    enter(c, entry - 0x1A8, game::exe::fn::other::BSP_Matrix_Copy4x4X87, game::exe::fn::other::BSP_MovCam_EnterMode + 0xEE);  // Matrix_Copy4x4X87
    ecx = esi;
    enter(c, entry - 0x1A4, game::exe::fn::other::BSP_MovCam_SeedFromMover, game::exe::fn::other::BSP_MovCam_EnterMode + 0xF5);  // MovCam_SeedFromMover
    goto at7A59B3;
at7A520A:
    if (eax != 1) goto at7A53F0;
    eax = memory<u32>(esi + 0x38C);
    if (eax != ebx) goto at7A5228;
at7A521D:
    memory<u32>(esi + 0x384) = ebx;
    goto at7A59D6;
at7A5228:
    ecx = memory<u32>(eax + 0x538);
    fpu.push(memory<float>(ecx + 0xA0));
    edx = memory<u32>(game::exe::var::theGame);
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE4D78));
    edi = memory<u32>(edx + 0x19FC);
    { const u8 result = u8(memory<u8>(edi + 0x5C) & 2); zero = result == 0; }
    part<float>(word18C, 0) = float(fpu.pop());
    if (!zero) goto at7A5257;
    ecx = edi;
    enter(c, entry - 0x1A4, game::exe::fn::node::refreshWorld, game::exe::fn::other::BSP_MovCam_EnterMode + 0x147);  // Transform_RefreshWorldMatrix
at7A5257:
    edi += 0xF0u;
    word1A8 = edi;
    ecx = esi + 0x74;
    enter(c, entry - 0x1A8, game::exe::fn::other::BSP_Matrix_Copy4x4X87, game::exe::fn::other::BSP_MovCam_EnterMode + 0x156);  // Matrix_Copy4x4X87
    ecx = esi;
    enter(c, entry - 0x1A4, game::exe::fn::other::BSP_MovCam_SeedFromMover, game::exe::fn::other::BSP_MovCam_EnterMode + 0x15D);  // MovCam_SeedFromMover
    edi = memory<u32>(esi + 0x38C);
    if (memory<u8>(edi + 0xC8) != u8(ebx)) goto at7A5282;
    ecx = edi;
    enter(c, entry - 0x1A4, game::exe::fn::entity::refreshWorld, game::exe::fn::other::BSP_MovCam_EnterMode + 0x172);  // EntityPose_RefreshWorld
at7A5282:
    fpu.push(memory<float>(edi + 0xFC));
    ecx = entry - 0x188;
    fpu[0] = fpu.sub(fpu[0], memory<float>(esi + 0x394));
    part<float>(word188, 0) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x100));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esi + 0x398));
    part<float>(word184, 0) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x104));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esi + 0x39C));
    part<float>(word180, 0) = float(fpu.pop());
    enter(c, entry - 0x1A4, game::exe::fn::math::length, game::exe::fn::other::BSP_MovCam_EnterMode + 0x1AB);  // Vector3_LengthFloatThreshold
    { const u8 left = part<u8>(arg1, 0), right = u8(ebx), result = u8(left - right); zero = result == 0; }
    part<float>(word194, 0) = float(fpu.pop());
    if (zero) goto at7A59B3;
    edi = memory<u32>(esi + 0x38C);
    if (memory<u8>(edi + 0xC8) != u8(ebx)) goto at7A52E1;
    ecx = edi;
    enter(c, entry - 0x1A4, game::exe::fn::entity::refreshWorld, game::exe::fn::other::BSP_MovCam_EnterMode + 0x1D1);  // EntityPose_RefreshWorld
at7A52E1:
    fpu.push(memory<float>(edi + 0xFC));
    edx = entry - 0x188;
    fpu[0] = fpu.sub(fpu[0], memory<float>(esi + 0x394));
    word1A8 = edx;
    part<float>(word17C, 0) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x100));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esi + 0x398));
    part<float>(word178, 0) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x104));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esi + 0x39C));
    part<float>(word174, 0) = float(fpu.pop());
    fpu.push(part<float>(word18C, 0));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A348));
    fpu[0] = fpu.div(fpu[0], part<float>(word194, 0));
    fpu.push(1.0);
    fpu[1] = fpu.sub(fpu[0], fpu[1]); fpu.drop();
    part<float>(word194, 0) = float(fpu.pop());
    fpu.push(part<float>(word17C, 0));
    fpu.push(part<float>(word194, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(word188, 0) = float(fpu.pop());
    fpu.push(part<float>(word178, 0));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    part<float>(word184, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], part<float>(word174, 0));
    part<float>(word180, 0) = float(fpu.pop());
    fpu.push(part<float>(word188, 0));
    fpu[0] = fpu.add(fpu[0], memory<float>(esi + 0x394));
    memory<float>(esi + 0x394) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x398));
    fpu[0] = fpu.add(fpu[0], part<float>(word184, 0));
    memory<float>(esi + 0x398) = float(fpu.pop());
    fpu.push(part<float>(word180, 0));
    fpu[0] = fpu.add(fpu[0], memory<float>(esi + 0x39C));
    memory<float>(esi + 0x39C) = float(fpu.pop());
    ecx = memory<u32>(esi + 0x38C);
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax + 0x34);
    enter(c, entry - 0x1A8, eax, game::exe::fn::other::BSP_MovCam_EnterMode + 0x27D);
    fpu.push(memory<float>(eax));
    memory<float>(esi + 0x3A0) = float(fpu.pop());
    word1A8 = ecx;
    fpu.push(memory<float>(eax + 4));
    memory<float>(esi + 0x3A4) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    memory<float>(esi + 0x3A8) = float(fpu.pop());
    ecx = memory<u32>(esi + 0x38C);
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A260));
    part<float>(word1A8, 0) = float(fpu.pop());
    word1AC = ecx;
    ecx = esi;
    enter(c, entry - 0x1AC, game::exe::fn::ai::BSP_CameraPosition_AimAtTargetOffset, game::exe::fn::other::BSP_MovCam_EnterMode + 0x2AF);  // CameraPosition_AimAtTargetOffset
    edx = memory<u32>(esi + 0x38C);
    x0 = {};
    ecx = esi;
    memory<u32>(esi + 0x3E4) = edx;
    memory<u32>(esi + 0x3E8) = x0.u[0];
    enter(c, entry - 0x1A4, game::exe::fn::other::BSP_MovCam_WrapAndClampAngles, game::exe::fn::other::BSP_MovCam_EnterMode + 0x2CD);  // MovCam_WrapAndClampAngles
    ecx = esi;
    enter(c, entry - 0x1A4, game::exe::fn::other::BSP_MovCam_ApplyPositionAndAngles, game::exe::fn::other::BSP_MovCam_EnterMode + 0x2D4);  // MovCam_ApplyPositionAndAngles
    ecx = esi;
    enter(c, entry - 0x1A4, game::exe::fn::other::BSP_MovCam_ResetMotion, game::exe::fn::other::BSP_MovCam_EnterMode + 0x2DB);  // MovCam_ResetMotion
    goto at7A59B3;
at7A53F0:
    if (eax != 2) goto at7A5610;
    eax = memory<u32>(esi + 0x38C);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    edi = esi + 0x38C;
    if (zero) goto at7A521D;
    if (memory<u32>(esi + 0x3E4) != eax) goto at7A541B;
    memory<u32>(esi + 0x3E4) = ebx;
at7A541B:
    word1A8 = eax;
    ecx = esi;
    enter(c, entry - 0x1A8, game::exe::fn::camera::BSP_MovCam_SeedAnglesFromVehicleCamera, game::exe::fn::other::BSP_MovCam_EnterMode + 0x313);  // MovCam_SeedAnglesFromVehicleCamera
    ecx = memory<u32>(esi + 0x4D0);
    word1A8 = edi;
    ecx += 0x64u;
    enter(c, entry - 0x1A8, game::exe::fn::camera_and_input::fn_7A0AC0, game::exe::fn::other::BSP_MovCam_EnterMode + 0x322);
    ecx = memory<u32>(esi + 0x388);
    memory<u32>(eax) = ecx;
    eax = memory<u32>(edi);
    edx = memory<u32>(eax + 0x538);
    ecx = memory<u32>(edx + 0xBC);
    if (ecx == ebx) goto at7A54BB;
    ebp = memory<u32>(esi + 0x388);
    if (s32(memory<u32>(ecx + 4)) <= s32(ebp)) goto at7A54BB;
    eax = edx;
    ecx = memory<u32>(eax + 0xBC);
    word1A8 = ebp;
    enter(c, entry - 0x1A8, game::exe::fn::camera::BSP_VehicleCameraArray_At, game::exe::fn::other::BSP_MovCam_EnterMode + 0x355);  // VehicleCameraArray_At
    eax += 8;
    edx = eax + 0x30;
    ecx = entry - 0x170;
    ebp = esi + 0x420;
    enter(c, entry - 0x1A4, game::exe::fn::app::BSP_Transform_InitTranslation_0047e540, game::exe::fn::other::BSP_MovCam_EnterMode + 0x36A);  // Transform_InitTranslation_0047e540
    word1A8 = eax;
    ecx = ebp;
    enter(c, entry - 0x1A8, game::exe::fn::other::BSP_Matrix_Copy4x4X87, game::exe::fn::other::BSP_MovCam_EnterMode + 0x372);  // Matrix_Copy4x4X87
    edx = memory<u32>(edi);
    ecx = memory<u32>(esi + 0x388);
    eax = memory<u32>(edx + 0x538);
    word1A8 = ecx;
    ecx = memory<u32>(eax + 0xBC);
    enter(c, entry - 0x1A8, game::exe::fn::camera::BSP_VehicleCameraArray_At, game::exe::fn::other::BSP_MovCam_EnterMode + 0x38C);  // VehicleCameraArray_At
    ecx = (entry - 0x1AC);
    word190 = (entry - 0x1AC);
    word1B0 = eax;
    enter(c, entry - 0x1B0, game::exe::fn::other::BSP_NativeString_CopyConstruct, game::exe::fn::other::BSP_MovCam_EnterMode + 0x39B);  // NativeString_CopyConstruct
    ecx = memory<u32>(esi + 0x4D0);
    enter(c, entry - 0x1AC, game::exe::fn::hud::BSP_MovCam_ShowModeText, game::exe::fn::other::BSP_MovCam_EnterMode + 0x3A6);  // MovCam_ShowModeText
    goto at7A5540;
at7A54BB:
    x0 = {};
    { const u32 bits = memory<u32>(edx + 0xA0); x2 = {}; x2.u[0] = bits; }
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x1 = {}; x1.u[0] = bits; }
    edx = entry - 0x170;
    ebp = esi + 0x420;
    word1A8 = edx;
    ecx = ebp;
    word170 = x1.u[0];
    word16C = x0.u[0];
    word168 = x0.u[0];
    word164 = x0.u[0];
    word160 = x0.u[0];
    word15C = x1.u[0];
    word158 = x0.u[0];
    word154 = x0.u[0];
    word150 = x0.u[0];
    word14C = x0.u[0];
    word148 = x1.u[0];
    word144 = x0.u[0];
    word140 = x0.u[0];
    word13C = x0.u[0];
    word138 = x2.u[0];
    word134 = x1.u[0];
    enter(c, entry - 0x1A8, game::exe::fn::other::BSP_Matrix_Copy4x4X87, game::exe::fn::other::BSP_MovCam_EnterMode + 0x430);  // Matrix_Copy4x4X87
at7A5540:
    eax = memory<u32>(esi + 0x388);
    ecx = memory<u32>(esi + 0x4D0);
    word1A8 = eax;
    word1AC = edi;
    ecx += 0x70u;
    enter(c, entry - 0x1AC, game::exe::fn::camera_and_input::fn_7A4E10, game::exe::fn::other::BSP_MovCam_EnterMode + 0x446);
    ecx = eax;
    enter(c, entry - 0x1A8, game::exe::fn::camera_and_input::fn_418170, game::exe::fn::other::BSP_MovCam_EnterMode + 0x44D);
    fpu.push(memory<float>(eax));
    memory<float>(esi + 0x3C4) = float(fpu.pop());
    fpu.push(memory<float>(eax + 4));
    memory<float>(esi + 0x3C8) = float(fpu.pop());
    edi = memory<u32>(edi);
    if (memory<u8>(edi + 0xC8) != u8(ebx)) goto at7A557F;
    ecx = edi;
    enter(c, entry - 0x1A4, game::exe::fn::entity::refreshWorld, game::exe::fn::other::BSP_MovCam_EnterMode + 0x46F);  // EntityPose_RefreshWorld
at7A557F:
    fpu.push(memory<float>(esi + 0x3C8));
    eax = edi + 0xCC;
    word1A8 = eax;
    ecx = entry - 0x170;
    word1AC = ecx;
    word1B0 = ebp;
    edx = entry - 0x8C;
    word1B4 = edx;
    word1B8 = ecx;
    ecx = entry - 0x10C;
    part<float>(word1B8, 0) = float(fpu.pop());
    enter(c, entry - 0x1B8, game::exe::fn::other::BSP_Matrix_SetRotationYNegated, game::exe::fn::other::BSP_MovCam_EnterMode + 0x49A);  // Matrix_SetRotationYNegated
    fpu.push(memory<float>(esi + 0x3C4));
    word1B8 = eax;
    eax = entry - 0xCC;
    word1BC = eax;
    word1C0 = ecx;
    ecx = entry - 0x4C;
    part<float>(word1C0, 0) = float(fpu.pop());
    enter(c, entry - 0x1C0, game::exe::fn::other::BSP_Matrix_SetRotationXNegated, game::exe::fn::other::BSP_MovCam_EnterMode + 0x4B9);  // Matrix_SetRotationXNegated
    ecx = eax;
    enter(c, entry - 0x1BC, game::exe::fn::ship::multiplied, game::exe::fn::other::BSP_MovCam_EnterMode + 0x4C0);  // Matrix_Multiply4x4
    ecx = eax;
    enter(c, entry - 0x1B4, game::exe::fn::ship::multiplied, game::exe::fn::other::BSP_MovCam_EnterMode + 0x4C7);  // Matrix_Multiply4x4
    ecx = eax;
    enter(c, entry - 0x1AC, game::exe::fn::ship::multiplied, game::exe::fn::other::BSP_MovCam_EnterMode + 0x4CE);  // Matrix_Multiply4x4
    word1A8 = eax;
    ecx = esi + 0x74;
    enter(c, entry - 0x1A8, game::exe::fn::other::BSP_Matrix_Copy4x4X87, game::exe::fn::other::BSP_MovCam_EnterMode + 0x4D7);  // Matrix_Copy4x4X87
    ecx = memory<u32>(esi + 0x1BC);
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esi + 0x490) = u8(1);
    if (zero) goto at7A59B3;
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A2F0));
    word1A8 = ecx;
    part<float>(word1A8, 0) = float(fpu.pop());
    enter(c, entry - 0x1A8, game::exe::fn::camera::setValue1D4, game::exe::fn::other::BSP_MovCam_EnterMode + 0x4FB);  // Camera_SetNearPlane
    goto at7A59B3;
at7A5610:
    if (eax == 3) goto at7A5686;
    if (eax == 4) goto at7A5686;
    if (eax == 6) goto at7A5686;
    if (eax != 5) goto at7A59B3;
    if (memory<u32>(esi + 0x474) == ebx) goto at7A563C;
    ecx = esi;
    enter(c, entry - 0x1A4, game::exe::fn::camera::BSP_CameraPosition_UpdatePath, game::exe::fn::other::BSP_MovCam_EnterMode + 0x527);  // CameraPosition_UpdatePath
    goto at7A59A5;
at7A563C:
    fpu.push(memory<float>(esi + 0x468));
    word1A8 = ebx;
    ecx = entry - 0x124;
    word1AC = ecx;
    edi = esi + 0x394;
    word1B0 = edi;
    word1B4 = ecx;
    ecx = memory<u32>(esi + 0x464);
    part<float>(word1B4, 0) = float(fpu.pop());
    enter(c, entry - 0x1B4, game::exe::fn::camera::BSP_CameraPath_SampleWorld_007b04c0, game::exe::fn::other::BSP_MovCam_EnterMode + 0x551);  // CameraPath_SampleWorld_007b04c0
    edx = (entry - 0x1B0);
    word190 = (entry - 0x1B0);
    eax = entry - 0x124;
    word1B4 = eax;
    word1B8 = edx;
    ecx = edi;
    enter(c, entry - 0x1B8, game::exe::fn::other::BSP_Vector3f_AddTo, game::exe::fn::other::BSP_MovCam_EnterMode + 0x56A);  // Vector3f_AddTo
    ecx = esi;
    enter(c, entry - 0x1B0, game::exe::fn::camera::BSP_CameraPosition_AimAtPoint, game::exe::fn::other::BSP_MovCam_EnterMode + 0x571);  // CameraPosition_AimAtPoint
    goto at7A59A5;
at7A5686:
    ecx = memory<u32>(game::exe::var::theGame);
    edi = memory<u32>(ecx + 0x19FC);
    if ((memory<u8>(edi + 0x5C) & 2) != 0) goto at7A569F;
    ecx = edi;
    enter(c, entry - 0x1A4, game::exe::fn::node::refreshWorld, game::exe::fn::other::BSP_MovCam_EnterMode + 0x58F);  // Transform_RefreshWorldMatrix
at7A569F:
    edi += 0xF0u;
    ecx = esi + 0x74;
    word1A8 = edi;
    enter(c, entry - 0x1A8, game::exe::fn::other::BSP_Matrix_Copy4x4X87, game::exe::fn::other::BSP_MovCam_EnterMode + 0x59E);  // Matrix_Copy4x4X87
    ecx = esi;
    enter(c, entry - 0x1A4, game::exe::fn::other::BSP_MovCam_SeedFromMover, game::exe::fn::other::BSP_MovCam_EnterMode + 0x5A5);  // MovCam_SeedFromMover
    eax = memory<u32>(esi + 0x384);
    if (eax != 3) goto at7A5763;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3CCC); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x3E4) = ebx;
    fpu.push(memory<float>(esi + 0x3C4));
    memory<float>(esi + 0x418) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x3C8));
    memory<float>(esi + 0x41C) = float(fpu.pop());
    eax = memory<u32>(esi + 0x38C);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esi + 0x418) = x0.u[0];
    if (zero) goto at7A5717;
    x0 = {};
    word188 = x0.u[0];
    word184 = x0.u[0];
    word180 = x0.u[0];
    ecx = entry - 0x188;
    goto at7A571D;
at7A5717:
    ecx = esi + 0xA4;
at7A571D:
    word1A8 = ecx;
    word1AC = eax;
    ecx = entry - 0x170;
    enter(c, entry - 0x1AC, game::exe::fn::camera::BSP_CameraRef_ConstructPoint, game::exe::fn::other::BSP_MovCam_EnterMode + 0x618);  // CameraRef_ConstructPoint
    word1A8 = eax;
    ecx = esi + 0x3F0;
    word4 = ebx;
    enter(c, entry - 0x1A8, game::exe::fn::camera::BSP_CameraRef_Assign, game::exe::fn::other::BSP_MovCam_EnterMode + 0x62B);  // CameraRef_Assign
    ecx = entry - 0x170;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0x1A4, game::exe::fn::observer::end, game::exe::fn::other::BSP_MovCam_EnterMode + 0x63F);  // CallbackOwner_Destroy
    edx = memory<u32>(game::exe::var::view);
    eax = memory<u32>(edx + 0x98);
    fpu.push(memory<float>(eax + 0x5C));
    goto at7A58D1;
at7A5763:
    if (eax != 6) goto at7A58DD;
    ecx = memory<u32>(esi + 0x38C);
    enter(c, entry - 0x1A4, game::exe::fn::other::BSP_EntityPose_GetWorldMatrix, game::exe::fn::other::BSP_MovCam_EnterMode + 0x667);  // EntityPose_GetWorldMatrix
    fpu.push(memory<float>(esi + 0x460));
    edx = memory<u32>(esi + 0x4D0);
    word1A8 = ecx;
    part<float>(word1A8, 0) = float(fpu.pop());
    ecx = entry - 0x188;
    fpu.push(memory<float>(edx + 0x54));
    word1AC = ecx;
    word1B0 = ecx;
    part<float>(word1B0, 0) = float(fpu.pop());
    ecx = entry - 0x118;
    fpu.push(memory<float>(esi + 0x488));
    word1B4 = ecx;
    word1B8 = ecx;
    edx = entry - 0x130;
    part<float>(word1B8, 0) = float(fpu.pop());
    word1BC = edx;
    ecx = eax + 0x20;
    enter(c, entry - 0x1BC, game::exe::fn::other::BSP_Vector3f_ScaleTo, game::exe::fn::other::BSP_MovCam_EnterMode + 0x6A5);  // Vector3f_ScaleTo
    ecx = eax;
    enter(c, entry - 0x1B4, game::exe::fn::other::BSP_Vector3f_ScaleTo, game::exe::fn::other::BSP_MovCam_EnterMode + 0x6AC);  // Vector3f_ScaleTo
    ecx = eax;
    enter(c, entry - 0x1AC, game::exe::fn::other::BSP_Vector3f_DivideScalarTo, game::exe::fn::other::BSP_MovCam_EnterMode + 0x6B3);  // Vector3f_DivideScalarTo
    ecx = memory<u32>(esi + 0x38C);
    word1A8 = eax;
    eax = entry - 0x17C;
    word1AC = eax;
    enter(c, entry - 0x1AC, game::exe::fn::entity::worldPosition, game::exe::fn::other::BSP_MovCam_EnterMode + 0x6C4);  // EntityPose_GetWorldPositionRefreshed
    ecx = eax;
    enter(c, entry - 0x1AC, game::exe::fn::other::BSP_Vector3f_AddTo, game::exe::fn::other::BSP_MovCam_EnterMode + 0x6CB);  // Vector3f_AddTo
    ecx = memory<u32>(esi + 0x390);
    enter(c, entry - 0x1A4, game::exe::fn::entity::worldPosition, game::exe::fn::other::BSP_MovCam_EnterMode + 0x6D6);  // EntityPose_GetWorldPositionRefreshed
    fpu.push(part<float>(word17C, 0));
    fpu[0] = fpu.sub(fpu[0], memory<float>(eax));
    edx = entry - 0x188;
    ecx = entry - 0x130;
    part<float>(word194, 0) = float(fpu.pop());
    fpu.push(part<float>(word178, 0));
    fpu[0] = fpu.sub(fpu[0], memory<float>(eax + 4));
    part<float>(word18C, 0) = float(fpu.pop());
    fpu.push(part<float>(word174, 0));
    fpu[0] = fpu.sub(fpu[0], memory<float>(eax + 8));
    part<float>(word190, 0) = float(fpu.pop());
    fpu.push(part<float>(word194, 0));
    part<float>(word188, 0) = float(fpu.pop());
    fpu.push(part<float>(word18C, 0));
    part<float>(word184, 0) = float(fpu.pop());
    fpu.push(part<float>(word190, 0));
    part<float>(word180, 0) = float(fpu.pop());
    enter(c, entry - 0x1A4, game::exe::fn::other::BSP_Vector3f_Normalize, game::exe::fn::other::BSP_MovCam_EnterMode + 0x71B);  // Vector3f_Normalize
    fpu.push(memory<float>(esi + 0x488));
    ecx = entry - 0x188;
    part<float>(word190, 0) = float(fpu.pop());
    word1A8 = ecx;
    fpu.push(memory<float>(eax));
    fpu.push(part<float>(word190, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(word190, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 4));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    part<float>(word194, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(eax + 8));
    part<float>(word18C, 0) = float(fpu.pop());
    fpu.push(part<float>(word190, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(word17C, 0));
    part<float>(word190, 0) = float(fpu.pop());
    fpu.push(part<float>(word178, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(word194, 0));
    part<float>(word194, 0) = float(fpu.pop());
    fpu.push(part<float>(word174, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(word18C, 0));
    part<float>(word18C, 0) = float(fpu.pop());
    fpu.push(part<float>(word190, 0));
    part<float>(word188, 0) = float(fpu.pop());
    fpu.push(part<float>(word194, 0));
    part<float>(word184, 0) = float(fpu.pop());
    fpu.push(part<float>(word18C, 0));
    part<float>(word180, 0) = float(fpu.pop());
    word1AC = ebx;
    ecx = entry - 0x170;
    enter(c, entry - 0x1AC, game::exe::fn::camera::BSP_CameraRef_ConstructPoint, game::exe::fn::other::BSP_MovCam_EnterMode + 0x790);  // CameraRef_ConstructPoint
    word1A8 = eax;
    ecx = esi + 0x3F0;
    word4 = 1;
    enter(c, entry - 0x1A8, game::exe::fn::camera::BSP_CameraRef_Assign, game::exe::fn::other::BSP_MovCam_EnterMode + 0x7A7);  // CameraRef_Assign
    ecx = entry - 0x170;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0x1A4, game::exe::fn::observer::end, game::exe::fn::other::BSP_MovCam_EnterMode + 0x7BB);  // CallbackOwner_Destroy
    fpu.push(memory<float>(esi + 0x48C));
at7A58D1:
    fpu[0] = fpu.add(fpu[0], memory<float>(esi + 0x40C));
    memory<float>(esi + 0x40C) = float(fpu.pop());
at7A58DD:
    if (part<u8>(arg1, 0) == u8(ebx)) goto at7A59B3;
    word1A8 = 1;
    edx = entry - 0x130;
    word1AC = edx;
    ecx = esi + 0x3F0;
    enter(c, entry - 0x1AC, game::exe::fn::camera::BSP_CameraRef_Resolve, game::exe::fn::other::BSP_MovCam_EnterMode + 0x7EC);  // CameraRef_Resolve
    fpu.push(memory<float>(eax));
    memory<float>(esi + 0x394) = float(fpu.pop());
    edx = entry - 0x130;
    fpu.push(memory<float>(eax + 4));
    word1A8 = edx;
    memory<float>(esi + 0x398) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    memory<float>(esi + 0x39C) = float(fpu.pop());
    ecx = memory<u32>(esi + 0x38C);
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax + 0x34);
    enter(c, entry - 0x1A8, eax, game::exe::fn::other::BSP_MovCam_EnterMode + 0x818);
    fpu.push(memory<float>(eax));
    memory<float>(esi + 0x3A0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 4));
    memory<float>(esi + 0x3A4) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    memory<float>(esi + 0x3A8) = float(fpu.pop());
    if (memory<u32>(esi + 0x384) != 3) goto at7A5965;
    fpu.push(memory<float>(esi + 0x418));
    memory<float>(esi + 0x3C4) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x41C));
    memory<float>(esi + 0x3C8) = float(fpu.pop());
    goto at7A59A5;
at7A5965:
    edi = memory<u32>(esi + 0x390);
    if (edi != ebx) goto at7A5975;
    edi = memory<u32>(esi + 0x38C);
at7A5975:
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A260));
    word1A8 = ecx;
    part<float>(word1A8, 0) = float(fpu.pop());
    word1AC = edi;
    ecx = esi;
    enter(c, entry - 0x1AC, game::exe::fn::ai::BSP_CameraPosition_AimAtTargetOffset, game::exe::fn::other::BSP_MovCam_EnterMode + 0x877);  // CameraPosition_AimAtTargetOffset
    memory<u32>(esi + 0x3E4) = edi;
    fpu.push(memory<float>(esi + 0x3C4));
    memory<float>(esi + 0x418) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x3C8));
    memory<float>(esi + 0x41C) = float(fpu.pop());
at7A59A5:
    ecx = esi;
    enter(c, entry - 0x1A4, game::exe::fn::other::BSP_MovCam_ResetMotion, game::exe::fn::other::BSP_MovCam_EnterMode + 0x89C);  // MovCam_ResetMotion
    ecx = esi;
    enter(c, entry - 0x1A4, game::exe::fn::other::BSP_MovCam_ApplyPositionAndAngles, game::exe::fn::other::BSP_MovCam_EnterMode + 0x8A3);  // MovCam_ApplyPositionAndAngles
at7A59B3:
    edx = memory<u32>(esi + 0x170);
    eax = memory<u32>(edx + 0xC);
    ecx = esi + 0x170;
    enter(c, entry - 0x1A4, eax, game::exe::fn::other::BSP_MovCam_EnterMode + 0x8B4);
    ecx = memory<u32>(game::exe::var::theGame);
    ecx = memory<u32>(ecx + 0x21C4);
    word1A8 = esi;
    enter(c, entry - 0x1A8, game::exe::fn::camera::BSP_WeatherConfig_ApplyCameraShake, game::exe::fn::other::BSP_MovCam_EnterMode + 0x8C6);  // WeatherConfig_ApplyCameraShake
at7A59D6:
    ecx = wordC;
    edi = word1A4;
    esi = word1A0;
    ebp = word19C;
    memory<u32>(x32::g_fs) = ecx;
    ebx = word198;
    c.esp = entry + 8; return;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_MovCam_EnterMode), "auto_camera_and_input", "MovCam_EnterMode", enter_7A5110},
};
extern "C" const x32::Fn k3a_007A5110 = enter_7A5110; extern "C" void k3_007A5110(x32::Cpu& c) { k3a_007A5110(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}  // namespace game::h7a5110
