// xships9eb4d1_lc5_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships9eb4d1_lc5_calls.h"
#include "../auto/plain_support.h"

namespace game::xships9eb4d1_lc5 {
namespace {
// 9F1BC0
// to be polished: plain form, because: plain form asked for
void enter_9F1BC0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1], &x2 = c.x[2];
    const Fpu fpu{c};
    bool carry = false, zero = false, less = false;
    push(c, 0xFFFFFFFFu);
    eax = memory<u32>(x32::g_fs);
    push(c, 0xCB0BA0u);
    push(c, eax);
    memory<u32>(x32::g_fs) = esp;
    { const u32 bits = memory<u32>(0xCE4C04u); x0 = {}; x0.u[0] = bits; }
    esp -= 0xF0u;
    push(c, ebx);
    push(c, ebp);
    ebp = ecx;
    fpu.push(memory<float>(ebp + 0x1220));
    eax = memory<u32>(ebp);
    fpu.push(memory<float>(esp + 0x108));
    memory<u32>(ebp + 0x1210) = x0.u[0];
    { const double copy = fpu[0]; fpu.push(copy); }
    push(c, esi);
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    push(c, edi);
    std::swap(fpu[0], fpu[1]);
    memory<float>(ebp + 0x1220) = float(fpu.pop());
    fpu[0] = fpu.sub(memory<float>(ebp + 0x1224), fpu[0]);
    memory<float>(ebp + 0x1224) = float(fpu.pop());
    ecx = memory<u32>(eax + 0xAA8);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x50);
    enter(c, esp, eax, 0x9F1C26u);
    memory<float>(ebp + 0x11EC) = float(fpu.pop());
    ecx = memory<u32>(ebp);
    esi = memory<u32>(ecx + 0xAA8);
    if (memory<u8>(esi + 0xC8) != 0) goto at9F1C45;
    ecx = esi;
    enter(c, esp, 0x414DB0u, 0x9F1C45u);  // EntityPose_RefreshWorld
at9F1C45:
    fpu.push(memory<float>(esi + 0xFC));
    { const u32 bits = memory<u32>(esi + 0x100); x0 = {}; x0.u[0] = bits; }
    memory<float>(esp + 0x58) = float(fpu.pop());
    memory<u32>(esp + 0x5C) = x0.u[0];
    fpu.push(memory<float>(esi + 0x104));
    esi = memory<u32>(ebp);
    memory<float>(esp + 0x60) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0xB2C));
    memory<float>(esp + 0x30) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0xB34));
    memory<float>(esp + 0x38) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x30));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x58));
    memory<float>(esp + 0x1C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x38));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x60));
    memory<float>(esp + 0x20) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x1C));
    fpu.push(memory<float>(esp + 0x20));
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu.push(0.0);
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x1C) = float(fpu.pop());
    fpu.push(memory<double>(0xCE3820u));
    fpu.push(memory<float>(esp + 0x1C));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at9F1CD9;
    fpu[0] = fpu.root(fpu[0]);  // sqrt
    memory<float>(esp + 0x1C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x1C));
    memory<float>(esp + 0x1C) = float(fpu.pop());
    { const u32 bits = memory<u32>(esp + 0x1C); x0 = {}; x0.u[0] = bits; }
    goto at9F1CDE;
at9F1CD9:
    x0 = {};
     fpu.drop();
at9F1CDE:
    memory<u32>(ebp + 0x11E0) = x0.u[0];
    { const u32 bits = memory<u32>(esi + 0xB2C); x0 = {}; x0.u[0] = bits; }
    { const u32 bits = memory<u32>(esi + 0xB34); x1 = {}; x1.u[0] = bits; }
    memory<u32>(esp + 0x70) = x0.u[0];
    memory<u32>(esp + 0x74) = x1.u[0];
    ecx = memory<u32>(esi + 0xAA8);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 8);
    enter(c, esp, eax, 0x9F1D11u);
    memory<u8>(esp + 0x2F) = u8(u8(eax));
    eax = memory<u32>(ebp);
    ecx = memory<u32>(eax + 0xAAC);
    fpu.push(memory<float>(ecx + 0x500));
    eax = memory<u32>(eax + 0xAA8);
    fpu[0] = fpu.mul(fpu[0], memory<double>(0xCE3DC0u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp + 0x2C) = float(fpu.pop());
    fpu.push(1.0);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, 0x811A30u, 0x9F1D41u);  // Unit_TurnCircleRadiusAtThrottle
    fpu[0] = fpu.mul(fpu[0], memory<double>(0xCE3D78u));
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x28));
    fpu.push(memory<float>(esp + 0x14));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9F1D61;
    { const u32 bits = memory<u32>(esp + 0x14); x0 = {}; x0.u[0] = bits; }
    goto at9F1D67;
at9F1D61:
    { const u32 bits = memory<u32>(esp + 0x28); x0 = {}; x0.u[0] = bits; }
at9F1D67:
    fpu.push(memory<float>(ebp + 0x11D8));
    memory<u32>(ebp + 0x11F0) = x0.u[0];
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x110));
    memory<float>(esp + 0x1C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x1C));
    memory<float>(ebp + 0x11D8) = float(fpu[0]);
    fpu.push(0.0);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9F1DBF;
    fpu.push(memory<float>(0xCE3854u));
    esp -= 8;
    memory<float>(esp + 4) = float(fpu.pop());
    ecx = 1;
    fpu.push(memory<float>(0xCE3958u));
    memory<u8>(ebp + 0x11D6) = u8(0);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, 0xBD2F10u, 0x9F1DB9u);  // Random_UniformFloatRange
    memory<float>(ebp + 0x11D8) = float(fpu.pop());
at9F1DBF:
    ecx = memory<u32>(ebp);
    esi = memory<u32>(ecx + 0xB20);
    if (esi == 0) goto at9F1DDB;
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x5C);
    push(c, 6);
    ecx = esi;
    enter(c, esp, eax, 0x9F1DD7u);
    if (u8(eax) != 0) goto at9F1DDD;
at9F1DDB:
    esi = 0;
at9F1DDD:
    ecx = memory<u32>(ebp);
    ecx = memory<u32>(ecx + 0xB20);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0x1C) = esi;
    if (zero) goto at9F1E0A;
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 0x1Cu);
    enter(c, esp, eax, 0x9F1DF7u);
    if (u8(eax) == 0) goto at9F1E0A;
    ecx = memory<u32>(ebp);
    ebx = memory<u32>(ecx + 0xB20);
    memory<u32>(esp + 0x28) = ebx;
    goto at9F1E16;
at9F1E0A:
    memory<u32>(esp + 0x28) = 0;
    ebx = memory<u32>(esp + 0x28);
at9F1E16:
    { const u32 result = u32(esi); zero = result == 0; }
    fpu.push(memory<float>(ebp + 0x121C));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x110));
    edi = 2;
    memory<float>(ebp + 0x121C) = float(fpu.pop());
    if (zero) goto at9F2003;
    ecx = memory<u32>(esi + 0x740);
    if (ecx == 0) goto at9F1F0D;
    edx = memory<u32>(ebp);
    eax = memory<u32>(edx + 0xAA8);
    edx = memory<u32>(eax + 0x538);
    eax = memory<u32>(ecx);
    ebx = memory<u32>(edx + 0x570);
    edx = memory<u32>(eax + 0x2C);
    enter(c, esp, edx, 0x9F1E60u);
    { const u32 left = eax, right = ebx, result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    eax = memory<u32>(ebp);
    if (!less) goto at9F1F10;
    ecx = memory<u32>(eax + 0xAA8);
    ecx = memory<u32>(ecx + 0x538);
    enter(c, esp, 0x82ADC0u, 0x9F1E7Cu);  // ShipClass_NavigationGroup570
    fpu.push(memory<float>(0xCE89CCu));
    push(c, 1);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    edx = esp + 0x78;
    push(c, edx);
    ecx = esp + 0x58;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, 0x417B10u, 0x9F1E99u);  // AvoidZoneGroup_OffsetPointSequential
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    { const u32 bits = memory<u32>(eax + 4); x1 = {}; x1.u[0] = bits; }
    memory<u32>(ebp + 0x1228) = x0.u[0];
    x0 = {};
    memory<u32>(ebp + 0x122C) = x0.u[0];
    memory<u32>(ebp + 0x1230) = x1.u[0];
    fpu.push(memory<float>(ebp + 0x1228));
    memory<float>(esp + 0x3C) = float(fpu.pop());
    fpu.push(memory<float>(ebp + 0x1230));
    memory<float>(esp + 0x40) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x3C));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x70));
    memory<float>(esp + 0x44) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x40));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x74));
    memory<float>(esp + 0x48) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x48));
    fpu.push(memory<float>(esp + 0x44));
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x20) = float(fpu.pop());
    fpu.push(1.0);
    fpu.push(memory<float>(esp + 0x20));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9F1F45;
    setLow(ebx, 1);
    goto at9F1F47;
at9F1F0D:
    eax = memory<u32>(ebp);
at9F1F10:
    { const u32 bits = memory<u32>(eax + 0xB2C); x0 = {}; x0.u[0] = bits; }
    { const u32 bits = memory<u32>(eax + 0xB30); x1 = {}; x1.u[0] = bits; }
    { const u32 bits = memory<u32>(eax + 0xB34); x2 = {}; x2.u[0] = bits; }
    eax += 0xB2Cu;
    memory<u32>(ebp + 0x1230) = x2.u[0];
    memory<u32>(ebp + 0x122C) = x1.u[0];
    memory<u32>(ebp + 0x1228) = x0.u[0];
at9F1F45:
    setLow(ebx, 0);
at9F1F47:
    if (memory<u8>(esp + 0x2F) != 0) goto at9F1FF4;
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x5C);
    push(c, 8);
    ecx = esi;
    enter(c, esp, eax, 0x9F1F5Du);
    if (u8(eax) == 0) goto at9F1FF4;
    if (u8(ebx) != 0) goto at9F1FF4;
    ecx = memory<u32>(ebp);
    ecx = memory<u32>(ecx + 0xAAC);
    enter(c, esp, 0x827F70u, 0x9F1F7Bu);  // VehicleClass_IsTorpedoBoatOrSmallLandingShip
    if (u8(eax) != 0) goto at9F1FF4;
    edi = 1;
    if (memory<u32>(ebp + 0x1234) != edi) goto at9F1F96;
    { const u32 bits = memory<u32>(0xD0B3C8u); x0 = {}; x0.u[0] = bits; }
    goto at9F1F9E;
at9F1F96:
    { const u32 bits = memory<u32>(0xD21A94u); x0 = {}; x0.u[0] = bits; }
at9F1F9E:
    edx = memory<u32>(ebp);
    fpu.push(memory<float>(ebp + 0x11E0));
    ecx = memory<u32>(edx + 0xAA8);
    memory<double>(esp + 0x4C) = fpu.pop();
    fpu.push(1.0);
    esi = ebp + 0x11E0;
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    memory<u32>(esp + 0x18) = x0.u[0];
    enter(c, esp, 0x811A30u, 0x9F1FC8u);  // Unit_TurnCircleRadiusAtThrottle
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x14));
    fpu.push(memory<double>(esp + 0x4C));
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9F1FF4;
    edx = esi;
    esi = ebp + 0x11F0;
    ecx = esi;
    memory<u32>(ebp + 0x1234) = edi;
    enter(c, esp, 0x415510u, 0x9F1FEDu);  // Math_MinFloatByRef
    memory<float>(esi) = float(fpu.pop());
    goto at9F272D;
at9F1FF4:
    memory<u32>(ebp + 0x1234) = 0;
    goto at9F272D;
at9F2003:
    if (ebx == 0) goto at9F211A;
    eax = memory<u32>(ebp);
    ecx = memory<u32>(eax + 0xAA8);
    ecx = memory<u32>(ecx + 0x54);
    edx = memory<u32>(eax + 0xB20);
    if (ecx != memory<u32>(edx + 0x54)) goto at9F202D;
    memory<u32>(ebp + 0x1234) = edi;
    goto at9F2124;
at9F202D:
    eax = memory<u32>(eax + 0xAAC);
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x2C);
    enter(c, esp, eax, 0x9F203Cu);
    if (u8(eax) == 0) goto at9F20F7;
    ecx = memory<u32>(ebp);
    fpu.push(1.0);
    ecx = memory<u32>(ecx + 0xAA8);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, 0x811A30u, 0x9F2058u);  // Unit_TurnCircleRadiusAtThrottle
    { const u32 bits = memory<u32>(0xCE3AE8u); x0 = {}; x0.u[0] = bits; }
    fpu[0] = fpu.add(fpu[0], fpu[0]);
    edx = esp + 0x20;
    ecx = esp + 0x10;
    memory<float>(esp + 0x20) = float(fpu.pop());
    memory<u32>(esp + 0x10) = x0.u[0];
    enter(c, esp, 0x415550u, 0x9F2079u);  // Math_MaxFloatByRef
    memory<float>(esp + 0x20) = float(fpu.pop());
    edx = memory<u32>(ebp);
    ecx = memory<u32>(edx + 0xAA8);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x5C);
    push(c, 0xCu);
    enter(c, esp, edx, 0x9F208Fu);
    if (u8(eax) == 0) goto at9F20C0;
    ecx = ebx;
    enter(c, esp, 0x6F2D90u, 0x9F209Au);  // CommandBuilding_HasFreePad
    if (u8(eax) == 0) goto at9F20C0;
    fpu.push(memory<float>(ebp + 0x11E0));
    fpu.push(memory<s32>(ebx + 0x7C4));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x20));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); } fpu.drop();
     fpu.drop();
    if (carry) goto at9F20C0;
    memory<u32>(ebp + 0x1234) = 3;
    goto at9F20CA;
at9F20C0:
    memory<u32>(ebp + 0x1234) = 4;
at9F20CA:
    x0 = {};
    if (!(x0.f[0] > memory<float>(ebp + 0x121C))) goto at9F2124;
    { const u32 bits = memory<u32>(0xD7A24Cu); x0 = {}; x0.u[0] = bits; }
    memory<u8>(ebp + 0x11D6) = u8(0);
    memory<u32>(ebp + 0x11D8) = x0.u[0];
    memory<u32>(ebp + 0x121C) = x0.u[0];
    goto at9F2124;
at9F20F7:
    eax = memory<u32>(ebp);
    ecx = memory<u32>(eax + 0xB20);
    ecx = memory<u32>(ecx + 0x54);
    eax = memory<u32>(eax + 0xAA8);
    if (memory<u32>(eax + 0x54) == ecx) goto at9F2112;
    if (ecx != edi) goto at9F211A;
at9F2112:
    memory<u32>(ebp + 0x1234) = edi;
    goto at9F2124;
at9F211A:
    memory<u32>(ebp + 0x1234) = 0;
at9F2124:
    if (memory<u8>(ebp + 0x11D6) != 0) goto at9F272D;
    memory<u8>(ebp + 0x11D6) = u8(1);
    fpu.push(memory<float>(ebp + 0x11D8));
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x14));
    fpu.push(1.0);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9F2158;
    { const u32 bits = memory<u32>(0xD7A24Cu); x0 = {}; x0.u[0] = bits; }
    goto at9F215E;
at9F2158:
    { const u32 bits = memory<u32>(esp + 0x14); x0 = {}; x0.u[0] = bits; }
at9F215E:
    eax = memory<u32>(ebp);
    memory<u32>(ebp + 0x11D8) = x0.u[0];
    ecx = memory<u32>(eax + 0xB20);
    if (ecx == 0) goto at9F218B;
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 0x1Cu);
    enter(c, esp, eax, 0x9F217Cu);
    if (u8(eax) == 0) goto at9F218B;
    ecx = memory<u32>(ebp);
    edi = memory<u32>(ecx + 0xB20);
    goto at9F218D;
at9F218B:
    edi = 0;
at9F218D:
    eax = memory<u32>(ebp + 0x1234);
    { const u32 left = eax, right = 3, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x14) = edi;
    if (!zero) goto at9F233D;
    edx = memory<u32>(ebp);
    esi = memory<u32>(edx + 0xAA8);
    if (esi == 0) goto at9F21BC;
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x5C);
    push(c, 0xCu);
    ecx = esi;
    enter(c, esp, edx, 0x9F21B8u);
    if (u8(eax) != 0) goto at9F21BE;
at9F21BC:
    esi = 0;
at9F21BE:
    push(c, esi);
    ecx = edi;
    enter(c, esp, 0x6F2DE0u, 0x9F21C6u);  // CommandBuilding_ReleaseUnitPads
    push(c, 0);
    push(c, esi);
    ecx = edi;
    enter(c, esp, 0x6F2E60u, 0x9F21D0u);  // CommandBuilding_FindPadForUnit
    ebx = eax;
    if (ebx == 0) goto at9F272D;
    { const u8 left = memory<u8>(esi + 0xC8), right = 0, result = u8(left - right); zero = result == 0; }
    eax = memory<u32>(esi + 0x538);
    edi = memory<u32>(eax + 0x570);
    if (!zero) goto at9F21F6;
    ecx = esi;
    enter(c, esp, 0x414DB0u, 0x9F21F6u);  // EntityPose_RefreshWorld
at9F21F6:
    fpu.push(memory<float>(0xCE386Cu));
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, edi);
    eax = esi + 0xFC;
    push(c, eax);
    ecx = esp + 0x3C;
    push(c, ecx);
    ecx = ebx;
    enter(c, esp, 0x6AC5D0u, 0x9F2214u);  // ShipAi_LandPadApproachPoint
    fpu.push(memory<float>(eax));
    memory<float>(ebp + 0x1228) = float(fpu.pop());
    fpu.push(memory<float>(eax + 4));
    memory<float>(ebp + 0x122C) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    memory<float>(ebp + 0x1230) = float(fpu.pop());
    edx = memory<u32>(ebp);
    edi = memory<u32>(edx + 0xAA8);
    if (memory<u8>(edi + 0xC8) != 0) goto at9F2247;
    ecx = edi;
    enter(c, esp, 0x414DB0u, 0x9F2247u);  // EntityPose_RefreshWorld
at9F2247:
    fpu.push(memory<float>(ebp + 0x1228));
    ecx = esp + 0x30;
    fpu[0] = fpu.sub(fpu[0], memory<float>(edi + 0xFC));
    memory<float>(esp + 0x20) = float(fpu.pop());
    fpu.push(memory<float>(ebp + 0x122C));
    fpu[0] = fpu.sub(fpu[0], memory<float>(edi + 0x100));
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(ebp + 0x1230));
    fpu[0] = fpu.sub(fpu[0], memory<float>(edi + 0x104));
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x20));
    memory<float>(esp + 0x30) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    memory<float>(esp + 0x34) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    memory<float>(esp + 0x38) = float(fpu.pop());
    enter(c, esp, 0x42B2F0u, 0x9F2298u);  // Vector3_LengthFloatThreshold
    eax = memory<u32>(ebp);
    memory<float>(esp + 0x20) = float(fpu.pop());
    ecx = memory<u32>(eax + 0xAA8);
    fpu.push(1.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, 0x811A30u, 0x9F22B0u);  // Unit_TurnCircleRadiusAtThrottle
    fpu[0] = fpu.mul(fpu[0], memory<double>(0xCE3DE0u));
    { const u32 bits = memory<u32>(0xCE3AE8u); x0 = {}; x0.u[0] = bits; }
    edx = esp + 0x10;
    ecx = esp + 0x18;
    memory<float>(esp + 0x10) = float(fpu.pop());
    memory<u32>(esp + 0x18) = x0.u[0];
    fpu.push(memory<float>(esp + 0x20));
    memory<double>(esp + 0x4C) = fpu.pop();
    enter(c, esp, 0x415550u, 0x9F22DDu);  // Math_MaxFloatByRef
    fpu.push(memory<double>(esp + 0x4C));
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9F272D;
    eax = memory<u32>(ebp);
    memory<u8>(eax + 0x3FC) = u8(0);
    if (memory<u32>(esi + 0x1200) != 0) goto at9F272D;
    ecx = memory<u32>(esp + 0x14);
    push(c, ecx);
    push(c, ebx);
    ecx = esp + 0xE8;
    enter(c, esp, 0x749D90u, 0x9F2316u);  // SessionMessage_LandAtPad_Construct
    push(c, 0);
    push(c, 7);
    push(c, eax);
    ecx = esi;
    memory<u32>(esp + 0x114) = 0;
    enter(c, esp, 0x77C2A0u, 0x9F232Du);  // Session_RouteMessage
    memory<u32>(esp + 0x108) = 0xFFFFFFFFu;
    goto at9F272D;
at9F233D:
    if (eax != 4) goto at9F239A;
    edx = memory<u32>(ebp);
    esi = memory<u32>(edx + 0xAA8);
    { const u8 left = memory<u8>(esi + 0xC8), right = 0, result = u8(left - right); zero = result == 0; }
    eax = memory<u32>(esi + 0x538);
    ebx = memory<u32>(eax + 0x570);
    if (!zero) goto at9F2367;
    ecx = esi;
    enter(c, esp, 0x414DB0u, 0x9F2367u);  // EntityPose_RefreshWorld
at9F2367:
    push(c, ebx);
    esi += 0xFCu;
    push(c, esi);
    ecx = esp + 0x38;
    push(c, ecx);
    ecx = edi;
    enter(c, esp, 0x6F3AF0u, 0x9F237Bu);  // CommandBuilding_NearestPadStandoffPoint
    fpu.push(memory<float>(eax));
    memory<float>(ebp + 0x1228) = float(fpu.pop());
    fpu.push(memory<float>(eax + 4));
    memory<float>(ebp + 0x122C) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    memory<float>(ebp + 0x1230) = float(fpu.pop());
    goto at9F272D;
at9F239A:
    eax = memory<u32>(ebp);
    { const u32 bits = memory<u32>(eax + 0xB2C); x0 = {}; x0.u[0] = bits; }
    { const u32 bits = memory<u32>(eax + 0xB30); x1 = {}; x1.u[0] = bits; }
    { const u32 bits = memory<u32>(eax + 0xB34); x2 = {}; x2.u[0] = bits; }
    memory<u32>(ebp + 0x1228) = x0.u[0];
    memory<u32>(ebp + 0x122C) = x1.u[0];
    memory<u32>(ebp + 0x1230) = x2.u[0];
    edx = memory<u32>(ebp);
    eax = memory<u32>(edx + 0xAA8);
    ecx = memory<u32>(eax + 0x538);
    enter(c, esp, 0x82ADC0u, 0x9F23E1u);  // ShipClass_NavigationGroup570
    ecx = esp + 0x70;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, 0x4178F0u, 0x9F23EDu);  // AvoidZoneGroup_ZoneContainingPoint
    edi = eax;
    if (edi == 0) goto at9F272D;
    edx = memory<u32>(ebp);
    ecx = memory<u32>(edx + 0xB20);
    enter(c, esp, 0x8FE120u, 0x9F2405u);  // Entity_AsClass05OrNull
    { const u32 bits = memory<u32>(0xD7A248u); x0 = {}; x0.u[0] = bits; }
    esi = eax;
    eax = esp + 0x4C;
    push(c, eax);
    ecx = ebp;
    memory<u32>(esp + 0x24) = x0.u[0];
    enter(c, esp, 0x9E6120u, 0x9F2421u);  // ShipAiApproach_GoalPoint
    { const u32 result = u32(esi); zero = result == 0; }
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x64) = x0.u[0];
    { const u32 bits = memory<u32>(eax + 4); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x68) = x0.u[0];
    { const u32 bits = memory<u32>(eax + 8); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x6C) = x0.u[0];
    if (zero) goto at9F2455;
    esi = memory<u32>(esi + 0x538);
    { const u32 bits = memory<u32>(esi + 0xA8); x0 = {}; x0.u[0] = bits; }
    goto at9F2458;
at9F2455:
    x0 = {};
at9F2458:
    memory<u32>(esp + 0x14) = x0.u[0];
    { const u32 bits = memory<u32>(0xCEB4D4u); x0 = {}; x0.u[0] = bits; }
    edx = esp + 0x14;
    ecx = esp + 0x10;
    memory<u32>(esp + 0x10) = x0.u[0];
    enter(c, esp, 0x415550u, 0x9F2479u);  // Math_MaxFloatByRef
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x68));
    { const u32 bits = memory<u32>(esp + 0x64); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x44) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x6C); x0 = {}; x0.u[0] = bits; }
    memory<float>(esp + 0x68) = float(fpu.pop());
    memory<u32>(esp + 0x48) = x0.u[0];
    esi = ebp + 0x18;
    ebx = 0x3Cu;
at9F24A1:
    ecx = memory<u32>(ebp);
    fpu.push(memory<double>(0xD20198u));
    eax = memory<u32>(ecx + 0xAA8);
    fpu.push(memory<double>(0xCF81F0u));
    fpu.push(memory<float>(eax + 0x490));
    fpu[0] = fpu.mul(fpu[0], memory<double>(0xCEFF98u));
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x490));
    fpu[0] = fpu.sub(fpu[0], fpu[2]);
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    fpu.push(memory<float>(esp + 0x18));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9F24E8;
    { const u32 bits = memory<u32>(esp + 0x18); x0 = {}; x0.u[0] = bits; }
    goto at9F24EE;
at9F24E8:
    { const u32 bits = memory<u32>(esp + 0x10); x0 = {}; x0.u[0] = bits; }
at9F24EE:
    eax = memory<u32>(esp + 0x28);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0x14) = x0.u[0];
    if (zero) goto at9F2515;
    if (memory<u32>(ebp + 0x1234) != 2) goto at9F2515;
    fpu.push(memory<s32>(eax + 0x7A0));
    fpu[2] = fpu.sub(fpu[0], fpu[2]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x14) = float(fpu.pop());
    goto at9F2517;
at9F2515:
    fpu[1] = fpu[0]; fpu.drop();
at9F2517:
    fpu.push(memory<float>(esi - 8));
    edx = esp + 0x88;
    memory<float>(esp + 0x10) = float(fpu.pop());
    push(c, edx);
    fpu.push(memory<float>(esi));
    eax = esp + 0x40;
    memory<float>(esp + 0x1C) = float(fpu.pop());
    push(c, eax);
    fpu.push(memory<float>(esp + 0x18));
    ecx = esp + 0x4C;
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    push(c, ecx);
    edx = esp + 0x84;
    push(c, edx);
    memory<float>(esp + 0x20) = float(fpu.pop());
    ecx = edi;
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x28));
    memory<float>(esp + 0x28) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x20));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x54));
    memory<float>(esp + 0x20) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x58));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x28));
    memory<float>(esp + 0x28) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x20));
    memory<float>(esp + 0x88) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x28));
    memory<float>(esp + 0x8C) = float(fpu.pop());
    enter(c, esp, 0x416DD0u, 0x9F2585u);  // AvoidZone_SegmentHit
    fpu.push(memory<float>(esi - 8));
    { const u32 bits = memory<u32>(0xCEB4B0u); x0 = {}; x0.u[0] = bits; }
    fpu.push(memory<double>(0xD7A220u));
    ecx = esp + 0x8C;
    fpu[1] = fpu.mul(fpu[1], fpu[0]);
    memory<u32>(esp + 0x34) = x0.u[0];
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(esi));
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x3C));
    memory<float>(esp + 0x30) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x40));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x18));
    memory<float>(esp + 0x38) = float(fpu.pop());
    enter(c, esp, 0x470470u, 0x9F25CEu);  // HitRecord_Reset
    push(c, 0);
    eax = esp + 0x90;
    push(c, eax);
    eax = memory<u32>(0xE188A8u);
    ecx = esp + 0x38;
    push(c, ecx);
    ecx = memory<u32>(eax + 0x19CC);
    edx = esp + 0x70;
    push(c, edx);
    push(c, 0x44u);
    memory<u32>(esp + 0x11C) = 1;
    enter(c, esp, 0x904400u, 0x9F25FFu);
    if (u8(eax) != 0) goto at9F270A;
    fpu.push(memory<float>(esp + 0x30));
    ecx = esp + 0x80;
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x64));
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x38));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x6C));
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    memory<float>(esp + 0x80) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    memory<float>(esp + 0x84) = float(fpu.pop());
    enter(c, esp, 0x414C60u, 0x9F2641u);  // Vector2f_LengthWithCutoff
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    fpu.push(memory<float>(esp + 0x14));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9F270A;
    fpu.push(memory<float>(esp + 0x30));
    ecx = esp + 0x4C;
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x58));
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x38));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x60));
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    memory<float>(esp + 0x4C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    memory<float>(esp + 0x50) = float(fpu.pop());
    enter(c, esp, 0x414C60u, 0x9F2688u);  // Vector2f_LengthWithCutoff
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    fpu.push(memory<float>(esp + 0x20));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9F270A;
    fpu.push(memory<float>(esi - 8));
    { const u32 bits = memory<u32>(esp + 0x10); x0 = {}; x0.u[0] = bits; }
    fpu.push(memory<double>(0xCE3DC0u));
    memory<u32>(esp + 0x20) = x0.u[0];
    fpu[1] = fpu.mul(fpu[1], fpu[0]);
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esi - 4));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(esi));
    memory<float>(esp + 0x24) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x3C));
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    fpu[0] = fpu.add(fpu[0], memory<double>(0xD7A258u));
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x40));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x24));
    memory<float>(esp + 0x24) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    memory<float>(ebp + 0x1228) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    memory<float>(ebp + 0x122C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x24));
    memory<float>(ebp + 0x1230) = float(fpu.pop());
at9F270A:
    ecx = esp + 0x8C;
    memory<u32>(esp + 0x108) = 0xFFFFFFFFu;
    enter(c, esp, 0x4704B0u, 0x9F2721u);  // HitRecord_Destroy
    esi += 0x4Cu;
    ebx -= 1;
    if (ebx != 0) goto at9F24A1;
at9F272D:
    eax = memory<u32>(ebp + 0x1234);
    ebx = 1;
    if (eax == ebx) goto at9F278B;
    if (eax == 3) goto at9F278B;
    if (eax != 2) goto at9F274E;
    memory<u32>(ebp + 0x1204) = ebx;
    goto at9F2795;
at9F274E:
    if (eax != 4) goto at9F275B;
    memory<u32>(ebp + 0x1204) = ebx;
    goto at9F2795;
at9F275B:
    if (memory<u8>(ebp + 0x1208) == 0) goto at9F2770;
    memory<u32>(ebp + 0x1204) = 2;
    goto at9F2795;
at9F2770:
    ecx = ebp;
    enter(c, esp, 0x9E5E30u, 0x9F2777u);  // ShipAiApproach_TargetIsKind6
    if (u8(eax) != 0) goto at9F278B;
    if (memory<u8>(0xE0E2FCu) != u8(eax)) goto at9F278B;
    memory<u32>(ebp + 0x1204) = ebx;
    goto at9F2795;
at9F278B:
    memory<u32>(ebp + 0x1204) = 0;
at9F2795:
    { const u32 bits = memory<u32>(esp + 0x58); x0 = {}; x0.u[0] = bits; }
    eax = memory<u32>(ebp);
    edi = ebp + 0x11D5;
    push(c, edi);
    esi = ebp + 0x11D4;
    push(c, esi);
    ecx = esp + 0x54;
    memory<u32>(esp + 0x54) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x68); x0 = {}; x0.u[0] = bits; }
    push(c, ecx);
    ecx = eax + 8;
    memory<u32>(esp + 0x5C) = x0.u[0];
    enter(c, esp, 0x9E46F0u, 0x9F27CBu);  // ShipAi_ApproachArcCentre
    memory<float>(ebp + 0x11DC) = float(fpu.pop());
    if (memory<u8>(ebp + 0x1208) == 0) goto at9F282D;
    edx = memory<u32>(ebp);
    fpu.push(memory<float>(ebp + 0x11E0));
    eax = memory<u32>(edx + 0xAA8);
    memory<float>(esp + 0x24) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x490));
    memory<float>(esp + 0x20) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x24));
    fpu.push(memory<float>(esp + 0x20));
    fpu.push(memory<double>(0xCE3D90u));
    fpu[0] = fpu.sub(fpu[1], fpu[0]);
    memory<float>(esp + 0x24) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x24));
    std::swap(fpu[0], fpu[2]);
    { const double left = fpu[0], right = fpu[2]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[2] = fpu[0]; fpu.drop();
    if (carry || zero) goto at9F2821;
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9F2825;
    eax = ebx;
    goto at9F2827;
at9F2821:
    fpu[1] = fpu[0]; fpu.drop();
     fpu.drop();
at9F2825:
    eax = 0;
at9F2827:
    memory<u8>(ebp + 0x1209) = u8(u8(eax));
at9F282D:
    if (memory<u32>(ebp + 0x1234) != 2) goto at9F28B4;
    if (memory<u8>(esi) != 0) goto at9F28B4;
    if (memory<u8>(edi) != 0) goto at9F28B4;
    ecx = memory<u32>(ebp);
    ecx = memory<u32>(ecx + 0xB20);
    if (ecx == 0) goto at9F2869;
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 0x1Cu);
    enter(c, esp, eax, 0x9F285Au);
    if (u8(eax) == 0) goto at9F2869;
    ecx = memory<u32>(ebp);
    esi = memory<u32>(ecx + 0xB20);
    goto at9F286B;
at9F2869:
    esi = 0;
at9F286B:
    if (memory<u8>(esi + 0xC8) != 0) goto at9F287B;
    ecx = esi;
    enter(c, esp, 0x414DB0u, 0x9F287Bu);  // EntityPose_RefreshWorld
at9F287B:
    fpu.push(memory<float>(esi + 0xFC));
    ecx = esp + 0x30;
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x58));
    memory<float>(esp + 0x30) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x100));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x5C));
    memory<float>(esp + 0x34) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x104));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x60));
    memory<float>(esp + 0x38) = float(fpu.pop());
    enter(c, esp, 0x7B4E90u, 0x9F28AEu);  // Vector3_CompassHeading
    memory<float>(ebp + 0x11DC) = float(fpu.pop());
at9F28B4:
    fpu.push(memory<float>(ebp + 0x11EC));
    fpu[0] = fpu.add(fpu[0], memory<double>(0xD1A8A0u));
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x14));
    fpu.push(0.0);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    fpu.push(memory<double>(0xCE3828u));
    if (carry || zero) goto at9F28E2;
    fpu[1] = fpu.add(fpu[1], fpu[0]);
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x14));
    std::swap(fpu[0], fpu[1]);
at9F28E2:
    std::swap(fpu[0], fpu[1]);
    fpu[0] = fpu.mul(fpu[0], memory<double>(0xCE3D68u));
    fpu[1] = fpu.div(fpu[0], fpu[1]); fpu.drop();
    eax = truncated(fpu.pop());  // to a whole number
    memory<u32>(ebp + 0x11E8) = eax;
    eax = memory<u32>(ebp);
    edx = memory<u32>(eax + 0xAA8);
    ecx = memory<u32>(edx + 0x538);
    fpu.push(memory<float>(ecx + 0x4C));
    memory<float>(ebp + 0x1244) = float(fpu.pop());
    edx = memory<u32>(eax + 0xAA8);
    ecx = memory<u32>(edx + 0x538);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x24);
    enter(c, esp, edx, 0x9F2922u);
    memory<float>(ebp + 0x1248) = float(fpu.pop());
    eax = memory<u32>(ebp);
    ecx = memory<u32>(eax + 0xAA8);
    fpu.push(memory<float>(ecx + 0x370));
    { const u32 bits = memory<u32>(0xCE3850u); x0 = {}; x0.u[0] = bits; }
    memory<float>(ebp + 0x1240) = float(fpu.pop());
    edx = memory<u32>(eax + 0xAA8);
    fpu.push(memory<float>(edx + 0x9C8));
    memory<float>(ebp + 0x123C) = float(fpu.pop());
    ecx = memory<u32>(eax + 0xAA8);
    edx = memory<u32>(ecx + 0x538);
    fpu.push(memory<float>(edx + 0x6B8));
    memory<u32>(ebp + 0x125C) = x0.u[0];
    { const u32 bits = memory<u32>(0xCE3930u); x0 = {}; x0.u[0] = bits; }
    memory<float>(ebp + 0x1258) = float(fpu.pop());
    fpu.push(memory<float>(ebp + 0x11E0));
    memory<u32>(ebp + 0x1250) = x0.u[0];
    { const u32 bits = memory<u32>(0xCE38C8u); x0 = {}; x0.u[0] = bits; }
    memory<float>(ebp + 0x1238) = float(fpu.pop());
    fpu.push(memory<float>(ebp + 0x11DC));
    memory<u32>(ebp + 0x1254) = x0.u[0];
    x0 = {};
    memory<float>(ebp + 0x124C) = float(fpu.pop());
    memory<u8>(ebp + 0x1274) = u8(u8(ebx));
    memory<u8>(ebp + 0x1275) = u8(u8(ebx));
    memory<u8>(ebp + 0x1277) = u8(u8(ebx));
    memory<u8>(ebp + 0x1276) = u8(u8(ebx));
    memory<u8>(ebp + 0x1278) = u8(0);
    memory<u8>(ebp + 0x1279) = u8(0);
    memory<u32>(ebp + 0x1270) = x0.u[0];
    edi = memory<u32>(eax + 0xB20);
    if (edi == 0) goto at9F2A00;
    eax = memory<u32>(edi);
    edx = memory<u32>(eax + 0x5C);
    push(c, 5);
    ecx = edi;
    enter(c, esp, edx, 0x9F29F5u);
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    x0 = {};
    if (zero) goto at9F2A00;
    ebx = edi;
    goto at9F2A02;
at9F2A00:
    ebx = 0;
at9F2A02:
    { const u32 result = u32(ebx); zero = result == 0; }
    fpu.push(memory<float>(ebp + 0x11E0));
    memory<float>(ebp + 0x127C) = float(fpu.pop());
    memory<u32>(ebp + 0x12B4) = x0.u[0];
    fpu.push(memory<float>(ebp + 0x11DC));
    memory<float>(ebp + 0x1290) = float(fpu.pop());
    if (zero) goto at9F2A91;
    esi = memory<u32>(ebx + 0x538);
    fpu.push(memory<float>(esi + 0x4C));
    ecx = esi;
    memory<float>(ebp + 0x1288) = float(fpu.pop());
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x24);
    enter(c, esp, edx, 0x9F2A3Eu);
    memory<float>(ebp + 0x128C) = float(fpu.pop());
    fpu.push(memory<float>(ebx + 0x370));
    push(c, 6);
    memory<float>(ebp + 0x1284) = float(fpu.pop());
    ecx = ebx;
    fpu.push(memory<float>(esi + 0xA0));
    memory<float>(ebp + 0x1280) = float(fpu.pop());
    eax = memory<u32>(ebx);
    edx = memory<u32>(eax + 0x5C);
    enter(c, esp, edx, 0x9F2A67u);
    if (u8(eax) == 0) goto at9F2A7F;
    eax = memory<u32>(ebx + 0x538);
    fpu.push(memory<float>(eax + 0x6B8));
    memory<float>(ebp + 0x129C) = float(fpu.pop());
    goto at9F2AC9;
at9F2A7F:
    { const u32 bits = memory<u32>(0xCE3D64u); x0 = {}; x0.u[0] = bits; }
    memory<u32>(ebp + 0x129C) = x0.u[0];
    goto at9F2AC9;
at9F2A91:
    memory<u32>(ebp + 0x1288) = x0.u[0];
    memory<u32>(ebp + 0x128C) = x0.u[0];
    { const u32 bits = memory<u32>(0xCE3D64u); x0 = {}; x0.u[0] = bits; }
    memory<u32>(ebp + 0x1284) = x0.u[0];
    memory<u32>(ebp + 0x129C) = x0.u[0];
    { const u32 bits = memory<u32>(0xCE3D08u); x0 = {}; x0.u[0] = bits; }
    memory<u32>(ebp + 0x1280) = x0.u[0];
at9F2AC9:
    if (edi == 0) goto at9F2DF7;
    ecx = memory<u32>(ebp);
    ecx = memory<u32>(ecx + 0xAA8);
    enter(c, esp, 0x80E160u, 0x9F2ADFu);  // UnitInstance_WeaponDirectorDirect
    setLow(eax, memory<u8>(eax + 0x221));
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    memory<u8>(ebp + 0x12B8) = u8(u8(eax));
    if (zero) goto at9F2B0A;
    edx = memory<u32>(ebp);
    eax = memory<u32>(edx + 0xAA8);
    ecx = memory<u32>(eax + 0x6DC);
    push(c, edi);
    enter(c, esp, 0x8637D0u, 0x9F2B04u);  // UnitGunneryAi_AnyCategoryAcceptsTarget
    memory<u8>(ebp + 0x12B8) = u8(u8(eax));
at9F2B0A:
    ecx = memory<u32>(ebp);
    ecx = memory<u32>(ecx + 0xAA8);
    enter(c, esp, 0x80E160u, 0x9F2B18u);  // UnitInstance_WeaponDirectorDirect
    setLow(eax, memory<u8>(eax + 0x220));
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    memory<u8>(ebp + 0x12B9) = u8(u8(eax));
    if (zero) goto at9F2B43;
    edx = memory<u32>(ebp);
    eax = memory<u32>(edx + 0xAA8);
    ecx = memory<u32>(eax + 0x6DC);
    push(c, edi);
    enter(c, esp, 0x863840u, 0x9F2B3Du);  // UnitGunneryAi_ArtilleryGroupAcceptsTarget
    memory<u8>(ebp + 0x12B9) = u8(u8(eax));
at9F2B43:
    esi = memory<u32>(esp + 0x1C);
    if (esi == 0) goto at9F2B69;
    ecx = memory<u32>(ebp);
    ecx = memory<u32>(ecx + 0xAA8);
    enter(c, esp, 0x80E160u, 0x9F2B59u);  // UnitInstance_WeaponDirectorDirect
    if (memory<u8>(eax + 0x223) == 0) goto at9F2B69;
    eax = 1;
    goto at9F2B6B;
at9F2B69:
    eax = 0;
at9F2B6B:
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    memory<u8>(ebp + 0x12BB) = u8(u8(eax));
    if (zero) goto at9F2B90;
    edx = memory<u32>(ebp);
    eax = memory<u32>(edx + 0xAA8);
    ecx = memory<u32>(eax + 0x6DC);
    push(c, edi);
    enter(c, esp, 0x8638B0u, 0x9F2B8Au);  // UnitGunneryAi_DepthChargeGroupAcceptsTarget
    memory<u8>(ebp + 0x12BB) = u8(u8(eax));
at9F2B90:
    { const u32 result = u32(esi); zero = result == 0; }
    x0 = {};
    memory<u32>(ebp + 0x12A0) = x0.u[0];
    if (zero) goto at9F2BBD;
    ecx = memory<u32>(ebp);
    ecx = memory<u32>(ecx + 0xAA8);
    enter(c, esp, 0x80E160u, 0x9F2BADu);  // UnitInstance_WeaponDirectorDirect
    if (memory<u8>(eax + 0x222) == 0) goto at9F2BBD;
    eax = 1;
    goto at9F2BBF;
at9F2BBD:
    eax = 0;
at9F2BBF:
    edx = memory<u32>(ebp);
    memory<u8>(ebp + 0x12BA) = u8(u8(eax));
    ecx = memory<u32>(edx + 0xAA8);
    enter(c, esp, 0x923BE0u, 0x9F2BD3u);  // UnitInstance_GetHealth
    esp -= 0x14u;
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(1.0);
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu.push(memory<float>(0xCE7804u));
    memory<float>(esp + 8) = float(fpu.pop());
    fpu.push(memory<float>(0xCE3854u));
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(0.0);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, 0x419010u, 0x9F2BFEu);  // Math_InterpolateClamped
    memory<float>(esp + 0x20) = float(fpu.pop());
    if (memory<u8>(ebp + 0x12BA) == 0) goto at9F2EA1;
    eax = memory<u32>(ebp);
    ecx = memory<u32>(eax + 0xAA8);
    ecx = memory<u32>(ecx + 0x6DC);
    push(c, edi);
    enter(c, esp, 0x863920u, 0x9F2C24u);  // UnitGunneryAi_TorpedoGroupAcceptsTarget
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    memory<u8>(ebp + 0x12BA) = u8(u8(eax));
    if (zero) goto at9F2EA1;
    if (ebx == 0) goto at9F2EA1;
    edx = memory<u32>(ebp);
    ecx = memory<u32>(edx + 0xAA8);
    push(c, 7);
    enter(c, esp, 0x814350u, 0x9F2C4Au);  // UnitInstance_FirstCategoryProjectileClass
    if (eax == 0) goto at9F2D0B;
    fpu.push(memory<float>(ebp + 0x1218));
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, eax);
    ecx = ebx;
    enter(c, esp, 0x95E9A0u, 0x9F2C64u);  // Unit_TorpedoHitsToSink
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x20));
    eax = memory<u32>(ebp);
    memory<float>(ebp + 0x12A0) = float(fpu.pop());
    ecx = memory<u32>(eax + 0xAA8);
    enter(c, esp, 0x80DF40u, 0x9F2C7Cu);  // UnitInstance_ReadyTorpedoBarrels
    if (s32(eax) <= 0) goto at9F2D0B;
    ecx = memory<u32>(ebp);
    ecx = memory<u32>(ecx + 0xAA8);
    push(c, ebx);
    enter(c, esp, 0x814390u, 0x9F2C93u);  // UnitInstance_CountOwnTorpedoesThreatening
    memory<u32>(esp + 0x24) = eax;
    fpu.push(memory<s32>(esp + 0x24));
    fpu[0] = fpu.mul(fpu[0], memory<double>(0xD7A280u));
    memory<float>(esp + 0x28) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x28));
    fpu.push(memory<float>(ebp + 0x12A0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9F2CE4;
    edx = memory<u32>(ebx);
    eax = memory<u32>(edx + 0x1D4);
    ecx = ebx;
    enter(c, esp, eax, 0x9F2CC1u);
    memory<u32>(esp + 0x24) = eax;
    fpu.push(memory<s32>(esp + 0x24));
    edx = esp + 0x24;
    ecx = esp + 0x28;
    fpu[0] = fpu.div(fpu[0], memory<double>(0xD7A370u));
    memory<float>(esp + 0x24) = float(fpu.pop());
    enter(c, esp, 0x415550u, 0x9F2CE0u);  // Math_MaxFloatByRef
    memory<float>(esp + 0x28) = float(fpu.pop());
at9F2CE4:
    fpu.push(memory<float>(ebp + 0x12A0));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x28));
    memory<float>(esp + 0x24) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x24));
    memory<float>(ebp + 0x12A0) = float(fpu[0]);
    fpu.push(0.0);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); } fpu.drop();
     fpu.drop();
    if (carry) goto at9F2D0B;
    memory<u8>(ebp + 0x12BA) = u8(0);
at9F2D0B:
    if (memory<u8>(ebp + 0x12BA) == 0) goto at9F2EA1;
    ecx = memory<u32>(ebp);
    eax = memory<u32>(ecx + 0xAA8);
    if (s32(memory<u32>(eax + 0x3E8)) <= 0) goto at9F2DEB;
    edx = memory<u32>(eax + 0x3EC);
    ecx = memory<u32>(edx + 8);
    { const u32 result = u32(ecx); zero = result == 0; }
    x0 = {};
    memory<u32>(esp + 0x1C) = x0.u[0];
    if (zero) goto at9F2D4F;
    push(c, 7);
    enter(c, esp, 0x729F40u, 0x9F2D4Bu);  // Gun_TorpedoBotAccuracyOrOne
    memory<float>(esp + 0x1C) = float(fpu.pop());
at9F2D4F:
    eax = memory<u32>(ebp);
    ecx = memory<u32>(eax + 0xAA8);
    fpu.push(memory<float>(ecx + 0x44C));
    memory<float>(esp + 0x24) = float(fpu.pop());
    enter(c, esp, 0x424C40u, 0x9F2D67u);  // GameSettings_GetSingleton
    fpu.push(memory<float>(esp + 0x1C));
    esp -= 0xCu;
    memory<float>(esp + 8) = float(fpu.pop());
    ecx = eax;
    fpu.push(memory<float>(esp + 0x30));
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(ebp + 0x1280));
    memory<float>(esp) = float(fpu.pop());
    push(c, 7);
    enter(c, esp, 0x8387B0u, 0x9F2D8Cu);  // GameSettings_SelectWeaponHitAccuracy
    memory<float>(ebp + 0x12B4) = float(fpu.pop());
    ecx = ebp + 0x13B0;
    enter(c, esp, 0x952530u, 0x9F2D9Du);  // ShipAi_RangeCurveEffectiveRange
    memory<float>(esp + 0x24) = float(fpu.pop());
    { const u32 bits = memory<u32>(0xCE3AE8u); x0 = {}; x0.u[0] = bits; }
    edx = esp + 0x24;
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = x0.u[0];
    enter(c, esp, 0x415550u, 0x9F2DBCu);  // Math_MaxFloatByRef
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x20));
    memory<float>(esp + 0x1C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x1C));
    fpu.push(memory<float>(ebp + 0x12B4));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9F2EA1;
    { const u32 bits = memory<u32>(esp + 0x1C); x0 = {}; x0.u[0] = bits; }
    memory<u32>(ebp + 0x12B4) = x0.u[0];
    goto at9F2EA1;
at9F2DEB:
    memory<u8>(ebp + 0x12BA) = u8(0);
    goto at9F2EA1;
at9F2DF7:
    edx = memory<u32>(ebp);
    ecx = memory<u32>(edx + 0xAA8);
    enter(c, esp, 0x80E160u, 0x9F2E05u);  // UnitInstance_WeaponDirectorDirect
    eax = memory<u8>(eax + 0x221);
    ecx = memory<u32>(ebp);
    memory<u8>(ebp + 0x12B8) = u8(u8(eax));
    ecx = memory<u32>(ecx + 0xAA8);
    enter(c, esp, 0x80E160u, 0x9F2E20u);  // UnitInstance_WeaponDirectorDirect
    setLow(edx, memory<u8>(eax + 0x220));
    eax = memory<u32>(ebp);
    memory<u8>(ebp + 0x12B9) = u8(u8(edx));
    ecx = memory<u32>(eax + 0xAA8);
    enter(c, esp, 0x80E160u, 0x9F2E3Au);  // UnitInstance_WeaponDirectorDirect
    setLow(ecx, memory<u8>(eax + 0x223));
    edx = memory<u32>(ebp);
    memory<u8>(ebp + 0x12BB) = u8(u8(ecx));
    ecx = memory<u32>(edx + 0xAA8);
    enter(c, esp, 0x80E160u, 0x9F2E54u);  // UnitInstance_WeaponDirectorDirect
    setLow(eax, memory<u8>(eax + 0x222));
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    memory<u8>(ebp + 0x12BA) = u8(u8(eax));
    if (zero) goto at9F2E6E;
    { const u32 bits = memory<u32>(0xCE3850u); x0 = {}; x0.u[0] = bits; }
    goto at9F2E71;
at9F2E6E:
    x0 = {};
at9F2E71:
    { const u8 left = memory<u8>(ebp + 0x12BA), right = 0, result = u8(left - right); zero = result == 0; }
    memory<u32>(ebp + 0x12A0) = x0.u[0];
    if (zero) goto at9F2E99;
    eax = memory<u32>(ebp);
    ecx = memory<u32>(eax + 0xAA8);
    fpu.push(memory<float>(ecx + 0x44C));
    fpu[0] = fpu.mul(fpu[0], memory<double>(0xCE3D40u));
    goto at9F2E9B;
at9F2E99:
    fpu.push(0.0);
at9F2E9B:
    memory<float>(ebp + 0x12B4) = float(fpu.pop());
at9F2EA1:
    { const u32 bits = memory<u32>(0xCE3930u); x0 = {}; x0.u[0] = bits; }
    memory<u32>(ebp + 0x1294) = x0.u[0];
    { const u32 bits = memory<u32>(0xCE38C8u); x0 = {}; x0.u[0] = bits; }
    memory<u32>(ebp + 0x1298) = x0.u[0];
    x0 = {};
    { const double left = x0.f[0], right = memory<float>(ebp + 0x1220); carry = !(left >= right); zero = sameOrUnordered(left, right); }
    memory<u8>(ebp + 0x12BC) = u8(0);
    memory<u8>(ebp + 0x12BD) = u8(1);
    if (carry || zero) goto at9F2F26;
    if (memory<u32>(ebp + 0x1234) != 0) goto at9F2F26;
    if (memory<u8>(ebp + 0x1208) != 0) goto at9F2F26;
    eax = memory<u32>(ebp);
    push(c, 1);
    edx = ebp + 0x12C0;
    push(c, edx);
    esp -= 0x44u;
    edi = esp;
    ecx = 0x11u;
    esi = ebp + 0x127C;
    for (; ecx; --ecx) { memory<u32>(edi) = memory<u32>(esi); edi += 4; esi += 4; }
    ecx = memory<u32>(eax + 0xAA8);
    enter(c, esp, 0x95F080u, 0x9F2F16u);  // Unit_BuildWeaponDamageRangeProfile
    { const u32 bits = memory<u32>(0xCE380Cu); x0 = {}; x0.u[0] = bits; }
    memory<u32>(ebp + 0x1220) = x0.u[0];
at9F2F26:
    ecx = memory<u32>(ebp);
    ebx = memory<u32>(ecx + 0xB20);
    if (ebx == 0) goto at9F2FC0;
    edx = memory<u32>(ebx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 5);
    ecx = ebx;
    enter(c, esp, eax, 0x9F2F42u);
    if (u8(eax) == 0) goto at9F2FDB;
    { const u32 left = memory<u32>(ebp + 0x1234), right = 0, result = u32(left - right); zero = result == 0; }
    { const u32 bits = memory<u32>(0xCE3930u); x0 = {}; x0.u[0] = bits; }
    memory<u32>(ebp + 0x1250) = x0.u[0];
    { const u32 bits = memory<u32>(0xCE3850u); x0 = {}; x0.u[0] = bits; }
    memory<u8>(ebp + 0x1278) = u8(0);
    memory<u8>(ebp + 0x1279) = u8(0);
    memory<u32>(ebp + 0x125C) = x0.u[0];
    if (!zero) goto at9F2FDB;
    x0 = {};
    if (!(x0.f[0] > memory<float>(ebp + 0x1224))) goto at9F2FDB;
    esi = ebp + 0x13B0;
    ecx = esi;
    enter(c, esp, 0x9523B0u, 0x9F2F9Au);
    push(c, 0);
    push(c, esi);
    esp -= 0x44u;
    edi = esp;
    ecx = 0x11u;
    esi = ebp + 0x1238;
    for (; ecx; --ecx) { memory<u32>(edi) = memory<u32>(esi); edi += 4; esi += 4; }
    ecx = ebx;
    enter(c, esp, 0x95F080u, 0x9F2FB6u);  // Unit_BuildWeaponDamageRangeProfile
    { const u32 bits = memory<u32>(0xCE3958u); x0 = {}; x0.u[0] = bits; }
    goto at9F2FD3;
at9F2FC0:
    ecx = ebp + 0x13B0;
    enter(c, esp, 0x9523B0u, 0x9F2FCBu);
    { const u32 bits = memory<u32>(0xD7A260u); x0 = {}; x0.u[0] = bits; }
at9F2FD3:
    memory<u32>(ebp + 0x1224) = x0.u[0];
at9F2FDB:
    ecx = memory<u32>(ebp);
    edx = memory<u32>(ecx + 0xAA8);
    ecx = memory<u32>(edx + 0x6DC);
    if (ecx == 0) goto at9F301B;
    if (memory<u8>(ebp + 0x12BA) == 0) goto at9F3013;
    fpu.push(memory<float>(ebp + 0x127C));
    fpu.push(memory<float>(ebp + 0x12B4));
    fpu[0] = fpu.add(fpu[0], memory<double>(0xCE3938u));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9F3013;
    setLow(eax, 1);
    goto at9F3015;
at9F3013:
    setLow(eax, 0);
at9F3015:
    push(c, eax);
    enter(c, esp, 0x863780u, 0x9F301Bu);  // UnitGunneryAi_SetFlag7DClearGunTargets
at9F301B:
    eax = memory<u32>(ebp + 0x1234);
    if (eax == 4) goto at9F3035;
    if (eax == 2) goto at9F3035;
    { const u32 bits = memory<u32>(0xD7A260u); x0 = {}; x0.u[0] = bits; }
    goto at9F3049;
at9F3035:
    x0 = {};
    if (!(x0.f[0] > memory<float>(ebp + 0x11FC))) goto at9F3051;
    { const u32 bits = memory<u32>(0xD7A24Cu); x0 = {}; x0.u[0] = bits; }
at9F3049:
    memory<u32>(ebp + 0x11FC) = x0.u[0];
at9F3051:
    if (eax != 3) goto at9F3069;
    eax = memory<u32>(ebp);
    { const u32 bits = memory<u32>(0xD7A24Cu); x0 = {}; x0.u[0] = bits; }
    memory<u32>(eax + 0x308) = x0.u[0];
at9F3069:
    ecx = memory<u32>(esp + 0x100);
    edi = pop(c);
    esi = pop(c);
    ebp = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    ebx = pop(c);
    esp += 0xFCu;
    c.esp = esp + 8; return;
}

x32::Rep rows[] = {
    {0x9F1BC0, "lanec_ai", "ShipAi_ApproachFrameState", enter_9F1BC0},
};
const bool installed = install(rows);
}  // namespace
}
