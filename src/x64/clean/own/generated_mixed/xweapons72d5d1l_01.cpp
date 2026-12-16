// xweapons72d5d1l_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xweapons72d5d1l_calls.h"
#include "../auto/plain_support.h"

namespace game::xweapons72d5d1l {
namespace {
// 797469
// to be polished: plain form, because: plain form asked for
void enter_797469(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    goto at797469;
at797370:
    ecx = memory<u32>(ebp + 0x47C);
    if (ecx == 0) goto at797488;
    eax = memory<u32>(ebp + 0x480);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (ebx >= eax) goto at797488;
    if (ecx == 0) goto at7973A4;
    eax = memory<u32>(ebp + 0x480);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (ebx < eax) goto at7973A9;
at7973A4:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::camera::BSP_CameraPosition_UpdatePath + 0xB9);  // LIBCRT_unmatched_00bf6713
at7973A9:
    eax = memory<u32>(ebp + 0x47C);
    eax = memory<u32>(eax + ebx * 4);
    esi = memory<u32>(eax + 0x14);
    { const u32 result = u32(esi); zero = result == 0; }
    memory<u32>(esp + 0x20) = eax;
    if (!zero) goto at7973DD;
    { const u32 bits = memory<u32>(eax + 0x18); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x30) = x0.u[0];
    { const u32 bits = memory<u32>(eax + 0x1C); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x34) = x0.u[0];
    { const u32 bits = memory<u32>(eax + 0x20); x0 = {}; x0.u[0] = bits; }
    goto at797469;
at7973DD:
    if (memory<u8>(esi + 0xC8) != 0) goto at7973ED;
    ecx = esi;
    enter(c, esp, game::exe::fn::entity::refreshWorld, game::exe::fn::camera::BSP_CameraPosition_UpdatePath + 0xFD);  // EntityPose_RefreshWorld
at7973ED:
    { const u32 bits = memory<u32>(game::exe::var::data::data_F8758C); x0 = {}; x0.u[0] = bits; }
    esi += 0xCCu;
    ecx = 0x10u;
    edi = esp + 0x58;
    for (; ecx; --ecx) { memory<u32>(edi) = memory<u32>(esi); edi += 4; esi += 4; }
    memory<u32>(esp + 0x68) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::data::data_F87590); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x6C) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::data::data_F87594); x0 = {}; x0.u[0] = bits; }
    ecx = esp + 0x58;
    memory<u32>(esp + 0x70) = x0.u[0];
    enter(c, esp, game::exe::fn::other::BSP_Matrix_OrthonormalizeFromRowYThenZ, game::exe::fn::camera::BSP_CameraPosition_UpdatePath + 0x141);  // Matrix_OrthonormalizeFromRowYThenZ
    ecx = esp + 0x58;
    push(c, ecx);
    ecx = memory<u32>(esp + 0x24);
    edx = esp + 0x44;
    push(c, edx);
    ecx += 0x18u;
    enter(c, esp, game::exe::fn::ship::showImpact, game::exe::fn::camera::BSP_CameraPosition_UpdatePath + 0x157);  // Vector3f_TransformAffinePoint
    { const u32 bits = memory<u32>(esp + 0x40); x0 = {}; x0.u[0] = bits; }
    edi = memory<u32>(esp + 0x18);
    memory<u32>(esp + 0x30) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x44); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x34) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x48); x0 = {}; x0.u[0] = bits; }
at797469:
    ecx = memory<u32>(ebp + 0x474);
    eax = esp + 0x30;
    push(c, eax);
    push(c, ebx);
    memory<u32>(esp + 0x40) = x0.u[0];
    enter(c, esp, game::exe::fn::other::BSP_PathPoints_SetPointLocal, game::exe::fn::shared::fn_797469 + 0x17);  // PathPoints_SetPointLocal
    ebx += 1;
    goto at797370;
at797488:
    ecx = memory<u32>(ebp + 0x474);
    if (memory<u8>(ecx + 0x18) != 0) goto at797499;
    enter(c, esp, game::exe::fn::camera::BSP_CameraPath_DeriveKnots, game::exe::fn::shared::fn_797469 + 0x30);  // CameraPath_DeriveKnots
at797499:
    ecx = memory<u32>(ebp + 0x474);
    eax = edi + 1;
    push(c, eax);
    enter(c, esp, game::exe::fn::shared::fn_7B05E0, game::exe::fn::shared::fn_797469 + 0x3F);
    memory<double>(esp + 0x20) = fpu.pop();
    ecx = memory<u32>(ebp + 0x474);
    push(c, edi);
    enter(c, esp, game::exe::fn::shared::fn_7B05E0, game::exe::fn::shared::fn_797469 + 0x4F);
    fpu[0] = fpu.sub(memory<double>(esp + 0x20), fpu[0]);
    ecx = memory<u32>(ebp + 0x474);
    push(c, edi);
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x2C));
    memory<double>(esp + 0x2C) = fpu.pop();
    enter(c, esp, game::exe::fn::shared::fn_7B05E0, game::exe::fn::shared::fn_797469 + 0x67);
    fpu[0] = fpu.add(fpu[0], memory<double>(esp + 0x28));
    memory<float>(esp + 0x28) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x28));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.sub(fpu[0], memory<float>(ebp + 0x468));
    fpu[0] = fpu.add(fpu[0], memory<float>(ebp + 0x4FC));
    memory<float>(ebp + 0x4FC) = float(fpu.pop());
    memory<float>(ebp + 0x468) = float(fpu.pop());
    ecx = memory<u32>(ebp + 0x47C);
    if (ecx != 0) goto at797504;
    eax = 0;
    goto at79750F;
at797504:
    eax = memory<u32>(ebp + 0x480);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
at79750F:
    ecx = memory<u32>(ebp + 0x474);
    eax += 0xFFFFFFFFu;
    push(c, eax);
    enter(c, esp, game::exe::fn::shared::fn_7B05E0, game::exe::fn::shared::fn_797469 + 0xB5);
    memory<float>(esp + 0x28) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x28));
    memory<float>(ebp + 0x46C) = float(fpu[0]);
    fpu[0] = fpu.sub(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A358));
    memory<float>(esp + 0x20) = float(fpu.pop());
    fpu.push(memory<float>(ebp + 0x468));
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    fpu.push(memory<float>(esp + 0x20));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at797556;
    { const u32 bits = memory<u32>(esp + 0x18); x0 = {}; x0.u[0] = bits; }
    goto at79755C;
at797556:
    { const u32 bits = memory<u32>(esp + 0x20); x0 = {}; x0.u[0] = bits; }
at79755C:
    push(c, 0);
    ecx = esp + 0x50;
    push(c, ecx);
    esi = ebp + 0x394;
    memory<u32>(esp + 0x28) = x0.u[0];
    fpu.push(memory<float>(esp + 0x28));
    push(c, esi);
    push(c, ecx);
    ecx = memory<u32>(ebp + 0x464);
    memory<float>(esp) = float(fpu.pop());
    memory<u32>(ebp + 0x468) = x0.u[0];
    enter(c, esp, game::exe::fn::camera::BSP_CameraPath_SampleWorld_007b04c0, game::exe::fn::shared::fn_797469 + 0x122);  // CameraPath_SampleWorld_007b04c0
    fpu.push(memory<float>(esi + 4));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x50));
    esp -= 0xCu;
    eax = esp;
    ecx = ebp;
    memory<float>(esp + 0x34) = float(fpu.pop());
    fpu.push(memory<float>(esi + 8));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x60));
    memory<float>(esp + 0x2C) = float(fpu.pop());
    fpu.push(memory<float>(esi));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x58));
    memory<float>(eax) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x34));
    memory<float>(eax + 4) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x2C));
    memory<float>(eax + 8) = float(fpu.pop());
    enter(c, esp, game::exe::fn::camera::BSP_CameraPosition_AimAtPoint, game::exe::fn::shared::fn_797469 + 0x15A);  // CameraPosition_AimAtPoint
    fpu.push(memory<float>(ebp + 0x468));
    push(c, ecx);
    ecx = memory<u32>(ebp + 0x474);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::camera_and_input::fn_7B0610, game::exe::fn::shared::fn_797469 + 0x16F);
    ecx = memory<u32>(ebp + 0x47C);
    { const u32 result = u32(ecx); zero = result == 0; }
    esi = eax;
    if (zero) goto at7975F3;
    eax = memory<u32>(ebp + 0x480);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (esi < eax) goto at7975F8;
at7975F3:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_797469 + 0x18F);  // LIBCRT_unmatched_00bf6713
at7975F8:
    edx = memory<u32>(ebp + 0x47C);
    eax = memory<u32>(edx + esi * 4);
    if (memory<u32>(eax + 0x48) != 0) goto at79763B;
    ecx = edx;
    { const u32 result = u32(ecx); zero = result == 0; }
    edi = esi + 1;
    if (zero) goto at79761F;
    eax = memory<u32>(ebp + 0x480);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (edi < eax) goto at797624;
at79761F:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_797469 + 0x1BB);  // LIBCRT_unmatched_00bf6713
at797624:
    ecx = memory<u32>(ebp + 0x47C);
    edx = memory<u32>(ecx + edi * 4);
    if (memory<u32>(edx + 0x48) != 0) goto at79763B;
    setLow(ebx, 0);
    memory<u8>(esp + 0x17) = u8(u8(ebx));
    goto at797644;
at79763B:
    memory<u8>(esp + 0x17) = u8(1);
    setLow(ebx, memory<u8>(esp + 0x17));
at797644:
    fpu.push(memory<float>(ebp + 0x468));
    ecx = memory<u32>(ebp + 0x474);
    push(c, esi);
    memory<double>(esp + 0x2C) = fpu.pop();
    enter(c, esp, game::exe::fn::shared::fn_7B05E0, game::exe::fn::shared::fn_797469 + 0x1F1);
    fpu[0] = fpu.sub(memory<double>(esp + 0x28), fpu[0]);
    ecx = memory<u32>(ebp + 0x474);
    edi = esi + 1;
    push(c, edi);
    memory<double>(esp + 0x24) = fpu.pop();
    enter(c, esp, game::exe::fn::shared::fn_7B05E0, game::exe::fn::shared::fn_797469 + 0x208);
    memory<double>(esp + 0x28) = fpu.pop();
    ecx = memory<u32>(ebp + 0x474);
    push(c, esi);
    enter(c, esp, game::exe::fn::shared::fn_7B05E0, game::exe::fn::shared::fn_797469 + 0x218);
    fpu[0] = fpu.sub(memory<double>(esp + 0x28), fpu[0]);
    ecx = memory<u32>(ebp + 0x47C);
    { const u32 result = u32(ecx); zero = result == 0; }
    fpu[0] = fpu.div(memory<double>(esp + 0x20), fpu[0]);
    memory<float>(esp + 0x28) = float(fpu.pop());
    if (zero) goto at7976A6;
    eax = memory<u32>(ebp + 0x480);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (esi < eax) goto at7976AB;
at7976A6:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_797469 + 0x242);  // LIBCRT_unmatched_00bf6713
at7976AB:
    eax = memory<u32>(ebp + 0x47C);
    ecx = memory<u32>(eax + esi * 4);
    { const u32 bits = memory<u32>(ecx + 0x40); x0 = {}; x0.u[0] = bits; }
    ecx = eax;
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0x20) = x0.u[0];
    if (zero) goto at7976D4;
    eax = memory<u32>(ebp + 0x480);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (edi < eax) goto at7976D9;
at7976D4:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_797469 + 0x270);  // LIBCRT_unmatched_00bf6713
at7976D9:
    edx = memory<u32>(ebp + 0x47C);
    eax = memory<u32>(edx + edi * 4);
    fpu.push(memory<float>(eax + 0x3C));
    fpu.push(1.0);
    fpu[1] = fpu.sub(fpu[0], fpu[1]); fpu.drop();
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x28));
    fpu.push(memory<float>(esp + 0x20));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    if (carry || zero) goto at797744;
    ecx = edx;
    fpu[1] = fpu[0]; fpu.drop();
    { const u32 result = u32(ecx); zero = result == 0; }
     fpu.drop();
    if (zero) goto at797712;
    eax = memory<u32>(ebp + 0x480);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (esi < eax) goto at797717;
at797712:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_797469 + 0x2AE);  // LIBCRT_unmatched_00bf6713
at797717:
    { const u8 result = u8(u8(ebx)); zero = result == 0; }
    ecx = memory<u32>(ebp + 0x47C);
    edx = memory<u32>(ecx + esi * 4);
    eax = memory<u32>(ebp + 0x4D0);
    fpu.push(memory<float>(edx + 0x44));
    memory<float>(eax + 0x34) = float(fpu.pop());
    if (zero) goto at797968;
    push(c, esi);
    ecx = ebp;
    enter(c, esp, game::exe::fn::camera::BSP_CameraPosition_ApplyRecordMode, game::exe::fn::shared::fn_797469 + 0x2D3);  // CameraPosition_ApplyRecordMode
    edi = pop(c);
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 4; return;
at797744:
    fpu.push(memory<float>(esp + 0x18));
    std::swap(fpu[0], fpu[2]);
    { const double left = fpu[0], right = fpu[2]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    if (carry || zero) goto at79779F;
    ecx = memory<u32>(ebp + 0x47C);
     fpu.drop();
    { const u32 result = u32(ecx); zero = result == 0; }
     fpu.drop();
     fpu.drop();
    if (zero) goto at79776D;
    eax = memory<u32>(ebp + 0x480);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (edi < eax) goto at797772;
at79776D:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_797469 + 0x309);  // LIBCRT_unmatched_00bf6713
at797772:
    { const u8 result = u8(u8(ebx)); zero = result == 0; }
    ecx = memory<u32>(ebp + 0x47C);
    edx = memory<u32>(ecx + edi * 4);
    eax = memory<u32>(ebp + 0x4D0);
    fpu.push(memory<float>(edx + 0x44));
    memory<float>(eax + 0x34) = float(fpu.pop());
    if (zero) goto at797968;
    push(c, edi);
    ecx = ebp;
    enter(c, esp, game::exe::fn::camera::BSP_CameraPosition_ApplyRecordMode, game::exe::fn::shared::fn_797469 + 0x32E);  // CameraPosition_ApplyRecordMode
    edi = pop(c);
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 4; return;
at79779F:
    fpu[0] = fpu.sub(fpu[0], fpu[1]);
    push(c, ecx);
    std::swap(fpu[0], fpu[2]);
    fpu[1] = fpu.sub(fpu[0], fpu[1]); fpu.drop();
    fpu[1] = fpu.div(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x2C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x2C));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::menu::ease, game::exe::fn::shared::fn_797469 + 0x34F);  // MovieCamera_EaseInOutQuad
    memory<float>(esp + 0x20) = float(fpu.pop());
    ecx = memory<u32>(ebp + 0x47C);
    if (ecx == 0) goto at7977D5;
    eax = memory<u32>(ebp + 0x480);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (esi < eax) goto at7977DA;
at7977D5:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_797469 + 0x371);  // LIBCRT_unmatched_00bf6713
at7977DA:
    ebx = memory<u32>(ebp + 0x47C);
    ecx = memory<u32>(ebp + 0x47C);
    eax = esi * 4;
    ebx += eax;
    if (ecx == 0) goto at797802;
    eax = memory<u32>(ebp + 0x480);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (edi < eax) goto at797807;
at797802:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_797469 + 0x39E);  // LIBCRT_unmatched_00bf6713
at797807:
    { const u8 left = memory<u8>(esp + 0x17), right = 0, result = u8(left - right); zero = result == 0; }
    fpu.push(memory<float>(esp + 0x20));
    ecx = memory<u32>(ebp + 0x47C);
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu.push(1.0);
    edx = memory<u32>(ecx + edi * 4);
    eax = memory<u32>(ebx);
    fpu[1] = fpu.sub(fpu[0], fpu[1]); fpu.drop();
    ecx = memory<u32>(ebp + 0x4D0);
    memory<double>(esp + 0x30) = fpu[0];
    fpu.push(memory<float>(edx + 0x44));
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu[0] = fpu.mul(fpu[0], memory<float>(eax + 0x44));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x28) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x28));
    memory<float>(ecx + 0x34) = float(fpu.pop());
    if (zero) goto at797968;
    push(c, esi);
    ecx = ebp;
    enter(c, esp, game::exe::fn::camera::BSP_CameraPosition_ApplyRecordMode, game::exe::fn::shared::fn_797469 + 0x3E5);  // CameraPosition_ApplyRecordMode
    fpu.push(memory<float>(ebp + 0x3C4));
    { const u32 bits = memory<u32>(ebp + 0x3C8); x0 = {}; x0.u[0] = bits; }
    memory<float>(esp + 0x28) = float(fpu.pop());
    push(c, edi);
    ecx = ebp;
    memory<u32>(esp + 0x30) = x0.u[0];
    enter(c, esp, game::exe::fn::camera::BSP_CameraPosition_ApplyRecordMode, game::exe::fn::shared::fn_797469 + 0x405);  // CameraPosition_ApplyRecordMode
    fpu.push(memory<float>(ebp + 0x3C4));
    { const u32 bits = memory<u32>(ebp + 0x3C8); x0 = {}; x0.u[0] = bits; }
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x28));
    memory<u32>(esp + 0x1C) = x0.u[0];
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu.push(memory<float>(esp + 0x18));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE3D28));
    std::swap(fpu[0], fpu[2]);
    { const double left = fpu[0], right = fpu[2]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE3828));
    if (carry || zero) goto at7978B4;
    fpu[3] = fpu.sub(fpu[3], fpu[0]);
    std::swap(fpu[0], fpu[3]);
    memory<float>(esp + 0x28) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x28));
    goto at7978CC;
at7978B4:
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[0] = fpu.sub(fpu[0], fpu[4]);
    { const double left = fpu[0], right = fpu[3]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (carry || zero) goto at7978CA;
    fpu[1] = fpu.sub(fpu[1], fpu[0]);
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    std::swap(fpu[0], fpu[1]);
at7978CA:
    std::swap(fpu[0], fpu[3]);
at7978CC:
    fpu.push(memory<float>(esp + 0x2C));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu.push(memory<float>(esp + 0x1C));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[5]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (carry || zero) goto at7978F0;
    fpu[4] = fpu[0]; fpu.drop();
    fpu[4] = fpu.sub(fpu[0], fpu[4]); fpu.drop();
    std::swap(fpu[0], fpu[3]);
    memory<float>(esp + 0x2C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x2C));
    goto at79790A;
at7978F0:
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.sub(fpu[0], fpu[2]);
    { const double left = fpu[0], right = fpu[5]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    fpu[4] = fpu[0]; fpu.drop();
    if (carry || zero) goto at797970;
    std::swap(fpu[0], fpu[3]);
    fpu[4] = fpu.sub(fpu[0], fpu[4]); fpu.drop();
    std::swap(fpu[0], fpu[3]);
    memory<float>(esp + 0x1C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x1C));
    std::swap(fpu[0], fpu[2]);
at79790A:
    fpu.push(memory<float>(esp + 0x20));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[2]);
    memory<float>(esp + 0x20) = float(fpu.pop());
    std::swap(fpu[0], fpu[2]);
    fpu[1] = fpu.mul(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x24) = float(fpu.pop());
    fpu.push(memory<double>(esp + 0x30));
    memory<float>(esp + 0x28) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x28));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[2]);
    memory<float>(esp + 0x28) = float(fpu.pop());
    fpu[1] = fpu.mul(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x2C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x28));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x20));
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x2C));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x24));
    memory<float>(esp + 0x1C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    memory<float>(ebp + 0x3C4) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x1C));
    memory<float>(ebp + 0x3C8) = float(fpu.pop());
at797968:
    edi = pop(c);
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 4; return;
at797970:
    fpu[4] = fpu[0]; fpu.drop();
    std::swap(fpu[0], fpu[3]);
    goto at79790A;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_797469), "auto_mixed", "sub_797469", enter_797469},
};
const bool installed = install(rows);
}  // namespace
}
