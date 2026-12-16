// xmenu640d70b_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenu640d70b_calls.h"
#include "../auto/plain_support.h"

namespace game::xmenu640d70b {
namespace {
// 640D70
// to be polished: plain form, because: plain form asked for
void enter_640D70(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1], &x2 = c.x[2], &x3 = c.x[3], &x4 = c.x[4], &x5 = c.x[5];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    push(c, ebp);
    ebp = esp;
    esp &= 0xFFFFFFF8u;
    push(c, 0xFFFFFFFFu);
    push(c, game::exe::fn::eh::BSP_InGameHudMarkers_UpdateTargetSectionCallout);
    eax = memory<u32>(x32::g_fs);
    push(c, eax);
    memory<u32>(x32::g_fs) = esp;
    esp -= 0x184u;
    push(c, ebx);
    push(c, ebp);
    push(c, esi);
    push(c, edi);
    esi = ecx;
    edi = 0;
    { const u32 left = memory<u32>(esi + 0x20), right = edi, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x74) = esi;
    if (zero) goto at6418EE;
    ecx = memory<u32>(esi + 0x20);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x5C);
    push(c, 6);
    enter(c, esp, edx, game::exe::fn::ai::BSP_InGameHudMarkers_UpdateTargetSectionCallout + 0x42);
    if (u8(eax) == 0) goto at6418EE;
    ecx = memory<u32>(esi + 0x20);
    enter(c, esp, game::exe::fn::unitInstance::getPartsObject, game::exe::fn::ai::BSP_InGameHudMarkers_UpdateTargetSectionCallout + 0x52);  // UnitInstance_GetPartsObject
    if (memory<u8>(eax + 0x14) == 1) goto at6418EE;
    ebx = memory<u32>(esi + 0x20);
    eax = memory<u32>(game::exe::var::theGame);
    esi = memory<u32>(eax + 0x19FC);
    { const u8 result = u8(memory<u8>(esi + 0x5C) & 2); zero = result == 0; }
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A248); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x28) = ebx;
    memory<u32>(esp + 0x30) = x0.u[0];
    memory<u32>(esp + 0x14) = edi;
    if (!zero) goto at640DFD;
    ecx = esi;
    enter(c, esp, game::exe::fn::node::refreshWorld, game::exe::fn::ai::BSP_InGameHudMarkers_UpdateTargetSectionCallout + 0x8D);  // Transform_RefreshWorldMatrix
at640DFD:
    { const u32 bits = memory<u32>(esi + 0x120); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x78) = x0.u[0];
    { const u32 bits = memory<u32>(esi + 0x124); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x7C) = x0.u[0];
    { const u32 bits = memory<u32>(esi + 0x128); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x80) = x0.u[0];
    memory<u32>(esp + 0x54) = edi;
    memory<u32>(esp + 0x58) = edi;
    memory<u32>(esp + 0x5C) = edi;
    memory<u32>(esp + 0x19C) = edi;
    enter(c, esp, game::exe::fn::hud::playerUnit, game::exe::fn::ai::BSP_InGameHudMarkers_UpdateTargetSectionCallout + 0xD2);  // Game_GetControlledVehicle
    if (eax == 0) goto at6418E5;
    if (ebx == edi) goto at6418E5;
    ecx = memory<u32>(game::exe::var::theGame);
    edx = memory<u32>(ecx + 0x18EC);
    eax = memory<u32>(ebx + 0x54);
    ecx = memory<u32>(ecx + edx * 4 + 0x18CC);
    if (eax == memory<u32>(ecx + 0x28)) goto at6418E5;
    push(c, 5);
    ecx = ebx;
    enter(c, esp, game::exe::fn::entity::worldPosition, game::exe::fn::ai::BSP_InGameHudMarkers_UpdateTargetSectionCallout + 0x10A);  // EntityPose_GetWorldPositionRefreshed
    esi = eax;
    enter(c, esp, game::exe::fn::hud::playerUnit, game::exe::fn::ai::BSP_InGameHudMarkers_UpdateTargetSectionCallout + 0x111);  // Game_GetControlledVehicle
    edx = esi;
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_Unit_SensorsDetectPoint, game::exe::fn::ai::BSP_InGameHudMarkers_UpdateTargetSectionCallout + 0x11A);  // Unit_SensorsDetectPoint
    if (u8(eax) == 0) goto at6418E5;
    ecx = ebx;
    enter(c, esp, game::exe::fn::entity::getVisualClassField160, game::exe::fn::ai::BSP_InGameHudMarkers_UpdateTargetSectionCallout + 0x129);  // Entity_GetVisualClassField160
    ecx = esp + 0x140;
    eax += 0x3Cu;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, game::exe::fn::menu::fn_63AC70, game::exe::fn::ai::BSP_InGameHudMarkers_UpdateTargetSectionCallout + 0x13B);
    ebp = memory<u32>(eax);
    edx = memory<u32>(eax + 4);
    memory<u32>(esp + 0x60) = ebp;
    memory<u32>(esp + 0x64) = edx;
at640EB8:
    ecx = ebx;
    enter(c, esp, game::exe::fn::entity::getVisualClassField160, game::exe::fn::ai::BSP_InGameHudMarkers_UpdateTargetSectionCallout + 0x14F);  // Entity_GetVisualClassField160
    esi = eax;
    edi = memory<u32>(esi + 0x44);
    esi += 0x3Cu;
    if (memory<u32>(esi + 4) <= edi) goto at640ED1;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::ai::BSP_InGameHudMarkers_UpdateTargetSectionCallout + 0x161);  // LIBCRT_unmatched_00bf6713
at640ED1:
    if (ebp == 0) goto at640ED9;
    if (ebp == esi) goto at640EDE;
at640ED9:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::ai::BSP_InGameHudMarkers_UpdateTargetSectionCallout + 0x16E);  // LIBCRT_unmatched_00bf6713
at640EDE:
    if (memory<u32>(esp + 0x64) == edi) goto at641357;
    ecx = esp + 0x60;
    enter(c, esp, game::exe::fn::menu::fn_63ACE0, game::exe::fn::ai::BSP_InGameHudMarkers_UpdateTargetSectionCallout + 0x181);
    eax = memory<u32>(eax);
    if (eax == 0) goto at641336;
    esi = eax + 8;
    edi = 0;
    memory<u32>(esp + 0x8C) = esi;
at640F07:
    eax = memory<u32>(esi + 4);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0x2C) = edi;
    if (zero) goto at641336;
    ecx = memory<u32>(esi + 8);
    ecx -= eax;
    eax = 0x2E8BA2E9u;
    { const int64_t product = int64_t(s32(eax)) * s32(ecx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 3);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    if (edi >= eax) goto at641336;
    push(c, edi);
    ecx = esi;
    enter(c, esp, game::exe::fn::menu::fn_637660, game::exe::fn::ai::BSP_InGameHudMarkers_UpdateTargetSectionCallout + 0x1CC);
    edi = eax;
    eax = memory<u32>(edi + 4);
    { const u32 left = eax, right = 8, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x4C) = edi;
    if (zero) goto at640F58;
    if (eax == 5) goto at640F58;
    if (eax != 6) goto at641326;
at640F58:
    eax = esp + 0x4C;
    push(c, eax);
    ecx = esp + 0x54;
    enter(c, esp, game::exe::fn::other::fn_6403F0, game::exe::fn::ai::BSP_InGameHudMarkers_UpdateTargetSectionCallout + 0x1F6);
    eax = memory<u32>(edi + 0x20);
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    { const u32 bits = memory<u32>(eax + 4); x1 = {}; x1.u[0] = bits; }
    { const u32 bits = memory<u32>(eax + 8); x2 = {}; x2.u[0] = bits; }
    eax = memory<u32>(edi + 0x24);
    { const u32 bits = memory<u32>(eax); x3 = {}; x3.u[0] = bits; }
    { const u32 bits = memory<u32>(eax + 4); x4 = {}; x4.u[0] = bits; }
    { const u32 bits = memory<u32>(eax + 8); x5 = {}; x5.u[0] = bits; }
    memory<u32>(esp + 0x40) = x0.u[0];
    memory<u32>(esp + 0x90) = x0.u[0];
    memory<u32>(esp + 0x9C) = x0.u[0];
    memory<u32>(esp + 0xA8) = x0.u[0];
    memory<u32>(esp + 0xB4) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A248); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x18) = x0.u[0];
    memory<u32>(esp + 0x1C) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A244); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x44) = x1.u[0];
    memory<u32>(esp + 0x48) = x2.u[0];
    memory<u32>(esp + 0x34) = x3.u[0];
    memory<u32>(esp + 0x38) = x4.u[0];
    memory<u32>(esp + 0x3C) = x5.u[0];
    memory<u32>(esp + 0x94) = x1.u[0];
    memory<u32>(esp + 0x98) = x2.u[0];
    memory<u32>(esp + 0xA0) = x1.u[0];
    memory<u32>(esp + 0xA4) = x5.u[0];
    memory<u32>(esp + 0xAC) = x4.u[0];
    memory<u32>(esp + 0xB0) = x2.u[0];
    memory<u32>(esp + 0xB8) = x4.u[0];
    memory<u32>(esp + 0xBC) = x5.u[0];
    memory<u32>(esp + 0xC0) = x3.u[0];
    memory<u32>(esp + 0xC4) = x1.u[0];
    memory<u32>(esp + 0xC8) = x2.u[0];
    memory<u32>(esp + 0xCC) = x3.u[0];
    memory<u32>(esp + 0xD0) = x1.u[0];
    memory<u32>(esp + 0xD4) = x5.u[0];
    memory<u32>(esp + 0xD8) = x3.u[0];
    memory<u32>(esp + 0xDC) = x4.u[0];
    memory<u32>(esp + 0xE0) = x2.u[0];
    memory<u32>(esp + 0xE4) = x3.u[0];
    memory<u32>(esp + 0xE8) = x4.u[0];
    memory<u32>(esp + 0xEC) = x5.u[0];
    memory<u32>(esp + 0x24) = x0.u[0];
    memory<u32>(esp + 0x20) = x0.u[0];
    ebx += 0xCCu;
    esi = esp + 0x90;
    ebp = 7;
    edi = edi;
at6410C0:
    ecx = memory<u32>(esp + 0x28);
    if (memory<u8>(ecx + 0xC8) != 0) goto at6410D2;
    enter(c, esp, game::exe::fn::entity::refreshWorld, game::exe::fn::ai::BSP_InGameHudMarkers_UpdateTargetSectionCallout + 0x362);  // EntityPose_RefreshWorld
at6410D2:
    push(c, ebx);
    ecx = esp + 0x188;
    push(c, ecx);
    ecx = esi;
    enter(c, esp, game::exe::fn::ship::showImpact, game::exe::fn::ai::BSP_InGameHudMarkers_UpdateTargetSectionCallout + 0x372);  // Vector3f_TransformAffinePoint
    edx = esp + 0x68;
    ecx = eax;
    enter(c, esp, game::exe::fn::hud::project, game::exe::fn::ai::BSP_InGameHudMarkers_UpdateTargetSectionCallout + 0x37D);  // HudMarker_ProjectAndClip
    fpu.push(memory<float>(esp + 0x68));
    fpu.push(memory<float>(esp + 0x24));
    { const u32 bits = memory<u32>(esp + 0x68); x1 = {}; x1.u[0] = bits; }
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (!carry && !zero) goto at641105;
    memory<u32>(esp + 0x24) = x1.u[0];
at641105:
    fpu.push(memory<float>(esp + 0x6C));
    { const u32 bits = memory<u32>(esp + 0x6C); x0 = {}; x0.u[0] = bits; }
    fpu.push(memory<float>(esp + 0x20));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (!carry && !zero) goto at64111D;
    memory<u32>(esp + 0x20) = x0.u[0];
at64111D:
    fpu.push(memory<float>(esp + 0x18));
    std::swap(fpu[0], fpu[2]);
    { const double left = fpu[0], right = fpu[2]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    fpu[1] = fpu[0]; fpu.drop();
    if (!carry && !zero) goto at64112F;
    memory<u32>(esp + 0x18) = x1.u[0];
at64112F:
    fpu.push(memory<float>(esp + 0x1C));
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto at641141;
    memory<u32>(esp + 0x1C) = x0.u[0];
at641141:
    esi += 0xCu;
    ebp -= 1;
    if (ebp != 0) goto at6410C0;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3800); x0 = {}; x0.u[0] = bits; }
    { const u32 bits = memory<u32>(esp + 0x20); x1 = {}; x1.u[0] = bits; }
    if (!(x1.f[0] > x0.f[0])) goto at64131B;
    { const u32 bits = memory<u32>(esp + 0x24); x1 = {}; x1.u[0] = bits; }
    if (!(x1.f[0] > x0.f[0])) goto at64131B;
    if (!(x0.f[0] > memory<float>(esp + 0x1C))) goto at64131B;
    if (!(x0.f[0] > memory<float>(esp + 0x18))) goto at64131B;
    fpu.push(memory<float>(esp + 0x34));
    ecx = esp + 0x14C;
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x40));
    memory<float>(esp + 0x88) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x88));
    memory<float>(esp + 0x128) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x38));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x44));
    memory<float>(esp + 0x84) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x84));
    memory<float>(esp + 0x12C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x3C));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x48));
    memory<float>(esp + 0x4C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x4C));
    memory<float>(esp + 0x130) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x128));
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A280));
    fpu[1] = fpu.mul(fpu[1], fpu[0]);
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x110) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x12C));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    memory<float>(esp + 0x114) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x130));
    memory<float>(esp + 0x118) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x78));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x110));
    memory<float>(esp + 0x14C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x7C));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x114));
    memory<float>(esp + 0x150) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x80));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x118));
    memory<float>(esp + 0x154) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x30));
    memory<double>(esp + 0x140) = fpu.pop();
    enter(c, esp, game::exe::fn::other::BSP_Vector3f_Length, game::exe::fn::ai::BSP_InGameHudMarkers_UpdateTargetSectionCallout + 0x4F0);  // Vector3f_Length
    fpu.push(memory<double>(esp + 0x140));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at64131B;
    fpu.push(memory<float>(esp + 0x88));
    ecx = esp + 0x104;
    memory<float>(esp + 0x11C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x84));
    memory<float>(esp + 0x120) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x4C));
    memory<float>(esp + 0x124) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x11C));
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A280));
    fpu[1] = fpu.mul(fpu[1], fpu[0]);
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x134) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x120));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    memory<float>(esp + 0x138) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x124));
    memory<float>(esp + 0x13C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x78));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x134));
    memory<float>(esp + 0x104) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x7C));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x138));
    memory<float>(esp + 0x108) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x80));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x13C));
    memory<float>(esp + 0x10C) = float(fpu.pop());
    enter(c, esp, game::exe::fn::other::BSP_Vector3f_Length, game::exe::fn::ai::BSP_InGameHudMarkers_UpdateTargetSectionCallout + 0x5A3);  // Vector3f_Length
    memory<float>(esp + 0x30) = float(fpu.pop());
    memory<u32>(esp + 0x14) = edi;
at64131B:
    ebx = memory<u32>(esp + 0x28);
    esi = memory<u32>(esp + 0x8C);
at641326:
    edi = memory<u32>(esp + 0x2C);
    ebp = memory<u32>(esp + 0x60);
    edi += 1;
    goto at640F07;
at641336:
    if (ebp != 0) goto at64133F;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::ai::BSP_InGameHudMarkers_UpdateTargetSectionCallout + 0x5CF);  // LIBCRT_unmatched_00bf6713
at64133F:
    edx = memory<u32>(esp + 0x64);
    if (edx < memory<u32>(ebp + 8)) goto at64134D;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::ai::BSP_InGameHudMarkers_UpdateTargetSectionCallout + 0x5DD);  // LIBCRT_unmatched_00bf6713
at64134D:
    memory<u32>(esp + 0x64) += 8;
    goto at640EB8;
at641357:
    ecx = memory<u32>(esp + 0x14);
    { const u32 result = u32(ecx); zero = result == 0; }
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A248); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x30) = x0.u[0];
    if (!zero) goto at6415F6;
    edi = 0;
at641373:
    ecx = memory<u32>(esp + 0x54);
    if (ecx == 0) goto at6415E7;
    eax = memory<u32>(esp + 0x58);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (edi >= eax) goto at6415E7;
    push(c, edi);
    ecx = esp + 0x54;
    enter(c, esp, game::exe::fn::menu::fn_637850, game::exe::fn::ai::BSP_InGameHudMarkers_UpdateTargetSectionCallout + 0x62A);
    ecx = memory<u32>(eax);
    eax = memory<u32>(ecx + 0x20);
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    { const u32 bits = memory<u32>(eax + 4); x1 = {}; x1.u[0] = bits; }
    { const u32 bits = memory<u32>(eax + 8); x2 = {}; x2.u[0] = bits; }
    eax = memory<u32>(ecx + 0x24);
    { const u32 bits = memory<u32>(eax); x3 = {}; x3.u[0] = bits; }
    { const u32 bits = memory<u32>(eax + 4); x4 = {}; x4.u[0] = bits; }
    { const u32 bits = memory<u32>(eax + 8); x5 = {}; x5.u[0] = bits; }
    memory<u32>(esp + 0x34) = x3.u[0];
    fpu.push(memory<float>(esp + 0x34));
    memory<u32>(esp + 0x40) = x0.u[0];
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x40));
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A280));
    memory<u32>(esp + 0x38) = x4.u[0];
    fpu[1] = fpu.mul(fpu[1], fpu[0]);
    memory<u32>(esp + 0x44) = x1.u[0];
    std::swap(fpu[0], fpu[1]);
    memory<u32>(esp + 0x3C) = x5.u[0];
    memory<u32>(esp + 0x48) = x2.u[0];
    memory<float>(esp + 0xF0) = float(fpu.pop());
    memory<u32>(esp + 0x90) = x0.u[0];
    fpu.push(memory<float>(esp + 0x38));
    memory<u32>(esp + 0x94) = x1.u[0];
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x44));
    memory<u32>(esp + 0x98) = x2.u[0];
    memory<u32>(esp + 0x9C) = x0.u[0];
    memory<u32>(esp + 0xA0) = x1.u[0];
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    memory<u32>(esp + 0xA4) = x5.u[0];
    memory<u32>(esp + 0xA8) = x0.u[0];
    memory<u32>(esp + 0xAC) = x4.u[0];
    memory<float>(esp + 0xF4) = float(fpu.pop());
    memory<u32>(esp + 0xB0) = x2.u[0];
    fpu.push(memory<float>(esp + 0x3C));
    memory<u32>(esp + 0xB4) = x0.u[0];
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x48));
    memory<u32>(esp + 0xB8) = x4.u[0];
    memory<u32>(esp + 0xBC) = x5.u[0];
    memory<u32>(esp + 0xC0) = x3.u[0];
    fpu[1] = fpu.mul(fpu[1], fpu[0]); fpu.drop();
    memory<u32>(esp + 0xC4) = x1.u[0];
    memory<u32>(esp + 0xC8) = x2.u[0];
    memory<u32>(esp + 0xCC) = x3.u[0];
    memory<float>(esp + 0xF8) = float(fpu.pop());
    memory<u32>(esp + 0xD0) = x1.u[0];
    memory<u32>(esp + 0xD4) = x5.u[0];
    memory<u32>(esp + 0xD8) = x3.u[0];
    memory<u32>(esp + 0xDC) = x4.u[0];
    memory<u32>(esp + 0xE0) = x2.u[0];
    memory<u32>(esp + 0xE4) = x3.u[0];
    memory<u32>(esp + 0xE8) = x4.u[0];
    memory<u32>(esp + 0xEC) = x5.u[0];
    ebx += 0xCCu;
    esi = esp + 0x90;
    ebp = 9;
    goto at641510;
at641510:
    ecx = memory<u32>(esp + 0x28);
    if (memory<u8>(ecx + 0xC8) != 0) goto at641522;
    enter(c, esp, game::exe::fn::entity::refreshWorld, game::exe::fn::ai::BSP_InGameHudMarkers_UpdateTargetSectionCallout + 0x7B2);  // EntityPose_RefreshWorld
at641522:
    push(c, ebx);
    eax = esp + 0x188;
    push(c, eax);
    ecx = esi;
    enter(c, esp, game::exe::fn::ship::showImpact, game::exe::fn::ai::BSP_InGameHudMarkers_UpdateTargetSectionCallout + 0x7C2);  // Vector3f_TransformAffinePoint
    edx = esp + 0x158;
    ecx = eax;
    enter(c, esp, game::exe::fn::hud::project, game::exe::fn::ai::BSP_InGameHudMarkers_UpdateTargetSectionCallout + 0x7D0);  // HudMarker_ProjectAndClip
    if (u8(eax) == 0) goto at6415CF;
    fpu.push(memory<float>(esp + 0x158));
    x0 = {};
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A280));
    ecx = esp + 0x104;
    { const double copy = fpu[0]; fpu.push(copy); }
    memory<u32>(esp + 0x160) = x0.u[0];
    fpu[2] = fpu.sub(fpu[0], fpu[2]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x104) = float(fpu.pop());
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x15C));
    memory<float>(esp + 0x108) = float(fpu.pop());
    fpu.push(0.0);
    fpu[0] = fpu.sub(fpu[0], fpu[0]);
    memory<float>(esp + 0x10C) = float(fpu.pop());
    enter(c, esp, game::exe::fn::other::BSP_Vector3f_Length, game::exe::fn::ai::BSP_InGameHudMarkers_UpdateTargetSectionCallout + 0x823);  // Vector3f_Length
    memory<float>(esp + 0x2C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x2C));
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3910));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (carry || zero) goto at6415CD;
    fpu.push(memory<float>(esp + 0x30));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at6415CF;
    { const u32 bits = memory<u32>(esp + 0x2C); x0 = {}; x0.u[0] = bits; }
    push(c, edi);
    ecx = esp + 0x54;
    memory<u32>(esp + 0x34) = x0.u[0];
    enter(c, esp, game::exe::fn::menu::fn_637850, game::exe::fn::ai::BSP_InGameHudMarkers_UpdateTargetSectionCallout + 0x855);
    ecx = memory<u32>(eax);
    memory<u32>(esp + 0x14) = ecx;
    goto at6415CF;
at6415CD:
     fpu.drop();
at6415CF:
    esi += 0xCu;
    ebp -= 1;
    if (ebp != 0) goto at641510;
    ebx = memory<u32>(esp + 0x28);
    edi += 1;
    goto at641373;
at6415E7:
    if (memory<u32>(esp + 0x14) == 0) goto at6418C2;
    ecx = memory<u32>(esp + 0x14);
at6415F6:
    eax = memory<u32>(ecx + 4);
    if (eax != 8) goto at641608;
    memory<u32>(esp + 0x14) = game::exe::var::text::ingame_sections_magazine;  // "ingame.sections_magazine"
    goto at641628;
at641608:
    if (eax != 5) goto at641617;
    memory<u32>(esp + 0x14) = game::exe::var::text::ingame_sections_engine;  // "ingame.sections_engine"
    goto at641628;
at641617:
    if (eax != 6) goto at6418E5;
    memory<u32>(esp + 0x14) = game::exe::var::text::ingame_sections_fuel;  // "ingame.sections_fuel"
at641628:
    edx = esp + 0x34;
    push(c, edx);
    eax = esp + 0x44;
    push(c, eax);
    enter(c, esp, game::exe::fn::hud::BSP_HudMarker_GetEndpoints_00638B20, game::exe::fn::ai::BSP_InGameHudMarkers_UpdateTargetSectionCallout + 0x8C7);  // HudMarker_GetEndpoints_00638B20
    { const u32 bits = memory<u32>(esp + 0x40); x0 = {}; x0.u[0] = bits; }
    { const u32 bits = memory<u32>(esp + 0x44); x1 = {}; x1.u[0] = bits; }
    { const u32 bits = memory<u32>(esp + 0x48); x2 = {}; x2.u[0] = bits; }
    { const u32 bits = memory<u32>(esp + 0x3C); x3 = {}; x3.u[0] = bits; }
    { const u32 bits = memory<u32>(esp + 0x38); x4 = {}; x4.u[0] = bits; }
    memory<u32>(esp + 0x90) = x0.u[0];
    memory<u32>(esp + 0x9C) = x0.u[0];
    memory<u32>(esp + 0xA8) = x0.u[0];
    memory<u32>(esp + 0xB4) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x34); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xC0) = x0.u[0];
    memory<u32>(esp + 0xCC) = x0.u[0];
    memory<u32>(esp + 0xD8) = x0.u[0];
    memory<u32>(esp + 0xE4) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A248); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x18) = x0.u[0];
    memory<u32>(esp + 0x1C) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A244); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x94) = x1.u[0];
    memory<u32>(esp + 0x98) = x2.u[0];
    memory<u32>(esp + 0xA0) = x1.u[0];
    memory<u32>(esp + 0xA4) = x3.u[0];
    memory<u32>(esp + 0xAC) = x4.u[0];
    memory<u32>(esp + 0xB0) = x2.u[0];
    memory<u32>(esp + 0xB8) = x4.u[0];
    memory<u32>(esp + 0xBC) = x3.u[0];
    memory<u32>(esp + 0xC4) = x1.u[0];
    memory<u32>(esp + 0xC8) = x2.u[0];
    memory<u32>(esp + 0xD0) = x1.u[0];
    memory<u32>(esp + 0xD4) = x3.u[0];
    memory<u32>(esp + 0xDC) = x4.u[0];
    memory<u32>(esp + 0xE0) = x2.u[0];
    memory<u32>(esp + 0xE8) = x4.u[0];
    memory<u32>(esp + 0xEC) = x3.u[0];
    memory<u32>(esp + 0x20) = x0.u[0];
    memory<u32>(esp + 0x24) = x0.u[0];
    ebp = ebx + 0xCC;
    esi = esp + 0x90;
    edi = 7;
    ecx = ecx;
at641770:
    if (memory<u8>(ebx + 0xC8) != 0) goto at641780;
    ecx = ebx;
    enter(c, esp, game::exe::fn::entity::refreshWorld, game::exe::fn::ai::BSP_InGameHudMarkers_UpdateTargetSectionCallout + 0xA10);  // EntityPose_RefreshWorld
at641780:
    push(c, ebp);
    ecx = esp + 0x188;
    push(c, ecx);
    ecx = esi;
    enter(c, esp, game::exe::fn::ship::showImpact, game::exe::fn::ai::BSP_InGameHudMarkers_UpdateTargetSectionCallout + 0xA20);  // Vector3f_TransformAffinePoint
    edx = esp + 0x68;
    ecx = eax;
    enter(c, esp, game::exe::fn::hud::project, game::exe::fn::ai::BSP_InGameHudMarkers_UpdateTargetSectionCallout + 0xA2B);  // HudMarker_ProjectAndClip
    fpu.push(memory<float>(esp + 0x68));
    fpu.push(memory<float>(esp + 0x20));
    { const u32 bits = memory<u32>(esp + 0x68); x1 = {}; x1.u[0] = bits; }
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (!carry && !zero) goto at6417B3;
    memory<u32>(esp + 0x20) = x1.u[0];
at6417B3:
    fpu.push(memory<float>(esp + 0x6C));
    { const u32 bits = memory<u32>(esp + 0x6C); x0 = {}; x0.u[0] = bits; }
    fpu.push(memory<float>(esp + 0x24));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (!carry && !zero) goto at6417CB;
    memory<u32>(esp + 0x24) = x0.u[0];
at6417CB:
    fpu.push(memory<float>(esp + 0x18));
    std::swap(fpu[0], fpu[2]);
    { const double left = fpu[0], right = fpu[2]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    fpu[1] = fpu[0]; fpu.drop();
    if (!carry && !zero) goto at6417DD;
    memory<u32>(esp + 0x18) = x1.u[0];
at6417DD:
    fpu.push(memory<float>(esp + 0x1C));
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto at6417EF;
    memory<u32>(esp + 0x1C) = x0.u[0];
at6417EF:
    esi += 0xCu;
    edi -= 1;
    if (edi != 0) goto at641770;
    { const u32 bits = memory<u32>(esp + 0x18); x1 = {}; x1.u[0] = bits; }
    { const u32 bits = memory<u32>(esp + 0x1C); x0 = {}; x0.u[0] = bits; }
    { const u32 bits = memory<u32>(esp + 0x20); x2 = {}; x2.u[0] = bits; }
    ecx = memory<u32>(esp + 0x74);
    memory<u32>(esp + 0x164) = x1.u[0];
    memory<u32>(esp + 0x16C) = x1.u[0];
    { const u32 bits = memory<u32>(esp + 0x24); x1 = {}; x1.u[0] = bits; }
    push(c, edi);
    memory<u32>(esp + 0x16C) = x0.u[0];
    memory<u32>(esp + 0x174) = x1.u[0];
    memory<u32>(esp + 0x178) = x2.u[0];
    memory<u32>(esp + 0x17C) = x1.u[0];
    memory<u32>(esp + 0x180) = x2.u[0];
    memory<u32>(esp + 0x184) = x0.u[0];
    enter(c, esp, game::exe::fn::hud::BSP_InGameHudMarkers_AcquireMarkerWidgets, game::exe::fn::ai::BSP_InGameHudMarkers_UpdateTargetSectionCallout + 0xAF5);  // InGameHudMarkers_AcquireMarkerWidgets
    fpu.push(0.0);
    edx = memory<u32>(esp + 0x50);
    ecx = memory<u32>(esp + 0x54);
    push(c, edi);
    esp -= 0x10u;
    esi = eax;
    eax = esp;
    memory<u32>(eax) = edx;
    edx = memory<u32>(esp + 0x6C);
    memory<u32>(eax + 4) = ecx;
    ecx = memory<u32>(esp + 0x70);
    esp -= 0xCu;
    memory<u32>(eax + 8) = edx;
    memory<u32>(eax + 0xC) = ecx;
    memory<float>(esp + 8) = float(fpu.pop());
    ecx = esp;
    memory<u32>(esp + 0x94) = esp;
    push(c, game::exe::var::strings::empty);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::ai::BSP_InGameHudMarkers_UpdateTargetSectionCallout + 0xB34);  // NativeString_Assign
    edx = memory<u32>(esp + 0x34);
    push(c, edi);
    push(c, edx);
    push(c, 1);
    push(c, edi);
    push(c, 3);
    eax = esp + 0x198;
    push(c, eax);
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::emitBox, game::exe::fn::ai::BSP_InGameHudMarkers_UpdateTargetSectionCallout + 0xB4E);  // HudMarker_EmitBoxMarker
    ecx = memory<u32>(esp + 0x54);
at6418C2:
    if (ecx == 0) goto at6418EE;
    push(c, ecx);
    enter(c, esp, game::exe::fn::ship::deleteSlot, game::exe::fn::ai::BSP_InGameHudMarkers_UpdateTargetSectionCallout + 0xB5C);  // _free
    esp += 4;
    ecx = memory<u32>(esp + 0x194);
    memory<u32>(x32::g_fs) = ecx;
    edi = pop(c);
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 4; return;
at6418E5:
    ecx = esp + 0x50;
    enter(c, esp, game::exe::fn::other::fn_63BED0, game::exe::fn::ai::BSP_InGameHudMarkers_UpdateTargetSectionCallout + 0xB7E);
at6418EE:
    ecx = memory<u32>(esp + 0x194);
    edi = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::ai::BSP_InGameHudMarkers_UpdateTargetSectionCallout), "auto_menu", "InGameHudMarkers_UpdateTargetSectionCallout", enter_640D70},
};
const bool installed = install(rows);
}  // namespace
}
