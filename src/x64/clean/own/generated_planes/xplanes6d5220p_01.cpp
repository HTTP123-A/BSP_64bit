// xplanes6d5220p_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xplanes6d5220p_calls.h"
#include "../auto/plain_support.h"

namespace game::xplanes6d5220p {
namespace {
// 6D5220
// to be polished: plain form, because: plain form asked for
void enter_6D5220(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1];
    const Fpu fpu{c};
    bool carry = false, zero = false, less = false;
    push(c, ebp);
    ebp = esp;
    esp &= 0xFFFFFFF8u;
    push(c, 0xFFFFFFFFu);
    eax = memory<u32>(x32::g_fs);
    push(c, game::exe::fn::eh::BSP_AirField_ReadHangarAndMarkerProperties);
    push(c, eax);
    memory<u32>(x32::g_fs) = esp;
    esp -= 0xC4u;
    push(c, ebx);
    push(c, ebp);
    push(c, esi);
    push(c, edi);
    esi = ecx;
    enter(c, esp, game::exe::fn::planes::readUnitProperties, game::exe::fn::planes::BSP_AirField_ReadHangarAndMarkerProperties + 0x2C);  // Unit_ReadCommonLuaProperties
    eax = memory<u32>(esi + 0xC0);
    if (eax == 0) goto at6D55B0;
    ecx = memory<u32>(eax + 4);
    ecx -= 1;
    if (ecx == 0) goto at6D589F;
    ecx -= 1;
    if (ecx == 0) goto at6D56B5;
    ecx -= 1;
    if (ecx != 0) goto at6D55B0;
    esp -= 0x14u;
    eax = esp;
    memory<u32>(esp + 0x2C) = esp;
    push(c, eax);
    ecx = esi;
    enter(c, esp, game::exe::fn::saved::data, game::exe::fn::planes::BSP_AirField_ReadHangarAndMarkerProperties + 0x69);  // SEntity_GetSavedEntityLuaData
    ecx = esp + 0x5C;
    enter(c, esp, game::exe::fn::script::BSP_LuaReader_Construct, game::exe::fn::planes::BSP_AirField_ReadHangarAndMarkerProperties + 0x72);  // LuaReader_Construct
    esp -= 8;
    eax = esp;
    ecx = esp + 0x50;
    memory<u32>(esp + 0xE4) = 0xBu;
    memory<u32>(esp + 0x20) = esp;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::airField;  // "_airField"
    enter(c, esp, game::exe::fn::saved::enterKey, game::exe::fn::planes::BSP_AirField_ReadHangarAndMarkerProperties + 0x9C);  // LuaReader_EnterKey
    esp -= 8;
    eax = esp;
    memory<u32>(esp + 0x20) = esp;
    memory<u32>(eax) = 2;
    ecx = esp + 0x9C;
    memory<u32>(eax + 4) = ecx;
    esp -= 8;
    eax = esp;
    ecx = esp + 0x58;
    memory<u32>(esp + 0x28) = esp;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::runwayWidth;  // "runwayWidth"
    enter(c, esp, game::exe::fn::saved::readField, game::exe::fn::planes::BSP_AirField_ReadHangarAndMarkerProperties + 0xD4);  // LuaReader_ReadField
    esp -= 8;
    eax = esp;
    memory<u32>(esp + 0x20) = esp;
    memory<u32>(eax) = 2;
    edx = esp + 0x2C;
    memory<u32>(eax + 4) = edx;
    esp -= 8;
    eax = esp;
    ecx = esp + 0x58;
    memory<u32>(esp + 0x28) = esp;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::runwayLength;  // "runwayLength"
    enter(c, esp, game::exe::fn::saved::readField, game::exe::fn::planes::BSP_AirField_ReadHangarAndMarkerProperties + 0x109);  // LuaReader_ReadField
    fpu.push(memory<float>(esp + 0x24));
    esp -= 8;
    memory<float>(esp + 4) = float(fpu.pop());
    ecx = esi + 0x72C;
    fpu.push(memory<float>(esp + 0x9C));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::other::BSP_AirOpsBlock_SetRunwayDimensions, game::exe::fn::planes::BSP_AirField_ReadHangarAndMarkerProperties + 0x129);  // AirOpsBlock_SetRunwayDimensions
    esp -= 8;
    eax = esp;
    ecx = esp + 0x50;
    memory<u32>(esp + 0x20) = esp;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::hangars;  // "hangars"
    enter(c, esp, game::exe::fn::saved::enterKey, game::exe::fn::planes::BSP_AirField_ReadHangarAndMarkerProperties + 0x148);  // LuaReader_EnterKey
    memory<u32>(esp + 0x14) = 0;
    ebp = 1;
at6D5375:
    esp -= 8;
    eax = esp;
    ecx = ebp - 1;
    memory<u32>(eax + 4) = ecx;
    ecx = esp + 0x50;
    memory<u32>(esp + 0x30) = esp;
    memory<u32>(eax) = 1;
    enter(c, esp, game::exe::fn::script::BSP_LuaReader_HasKey, game::exe::fn::planes::BSP_AirField_ReadHangarAndMarkerProperties + 0x173);  // LuaReader_HasKey
    if (u8(eax) == 0) goto at6D5542;
    if (ebp <= memory<u32>(esi + 0x834)) goto at6D545C;
    if (ebp <= memory<u32>(esi + 0x838)) goto at6D5424;
    eax = memory<u32>(esp + 0x14);
    eax += 0xCu;
    push(c, eax);
    memory<u32>(esi + 0x838) = ebp;
    enter(c, esp, game::exe::fn::memory::takeBytes, game::exe::fn::planes::BSP_AirField_ReadHangarAndMarkerProperties + 0x1A2);  // operator_new
    edx = 0;
    esp += 4;
    { const u32 left = memory<u32>(esi + 0x834), right = edx, result = u32(left - right); carry = left < right; zero = result == 0; }
    ebx = eax;
    memory<u32>(esp + 0x28) = ebx;
    if (carry || zero) goto at6D540B;
    edi = 0;
    ecx = ebx;
at6D53D9:
    if (ecx == 0) goto at6D53F6;
    eax = memory<u32>(esi + 0x830);
    ebx = memory<u32>(eax + edi);
    eax += edi;
    memory<u32>(ecx) = ebx;
    ebx = memory<u32>(eax + 4);
    memory<u32>(ecx + 4) = ebx;
    eax = memory<u32>(eax + 8);
    memory<u32>(ecx + 8) = eax;
at6D53F6:
    edx += 1;
    edi += 0xCu;
    ecx += 0xCu;
    if (edx < memory<u32>(esi + 0x834)) goto at6D53D9;
    ebx = memory<u32>(esp + 0x28);
at6D540B:
    eax = memory<u32>(esi + 0x830);
    if (eax == 0) goto at6D541E;
    push(c, eax);
    enter(c, esp, game::exe::fn::crt::free, game::exe::fn::planes::BSP_AirField_ReadHangarAndMarkerProperties + 0x1FB);  // _free_00bf6989
    esp += 4;
at6D541E:
    memory<u32>(esi + 0x830) = ebx;
at6D5424:
    eax = memory<u32>(esi + 0x834);
    if (eax >= ebp) goto at6D545C;
    edx = eax + eax * 2;
    edx += edx;
    edi = ebp;
    edx += edx;
    edi -= eax;
    esp = esp;
at6D5440:
    eax = memory<u32>(esi + 0x830);
    eax += edx;
    if (eax == 0) goto at6D5454;
    ecx = 0;
    memory<u32>(eax) = ecx;
    memory<u32>(eax + 4) = ecx;
    memory<u32>(eax + 8) = ecx;
at6D5454:
    edx += 0xCu;
    edi -= 1;
    if (edi != 0) goto at6D5440;
at6D545C:
    esp -= 8;
    memory<u32>(esi + 0x834) = ebp;
    edi = memory<u32>(esi + 0x830);
    edi += memory<u32>(esp + 0x1C);
    eax = esp;
    ecx = ebp - 1;
    memory<u32>(eax + 4) = ecx;
    ecx = esp + 0x50;
    memory<u32>(esp + 0x30) = esp;
    memory<u32>(eax) = 1;
    enter(c, esp, game::exe::fn::saved::enterKey, game::exe::fn::planes::BSP_AirField_ReadHangarAndMarkerProperties + 0x26A);  // LuaReader_EnterKey
    esp -= 8;
    eax = esp;
    edx = game::exe::var::text::entityID;  // "entityID"
    memory<u32>(esp + 0x30) = esp;
    ecx = 0;
    memory<u32>(eax) = 4;
    ebx = esp + 0x3C;
    memory<u32>(eax + 4) = ebx;
    push(c, edx);
    edx = memory<u32>(esp + 0x54);
    eax = memory<u32>(edx + 0x10);
    push(c, ecx);
    ecx = esp + 0x58;
    enter(c, esp, eax, game::exe::fn::planes::BSP_AirField_ReadHangarAndMarkerProperties + 0x296);
    ecx = memory<u32>(esp + 0x34);
    esp -= 8;
    eax = esp;
    memory<u32>(edi) = ecx;
    edx = game::exe::var::text::entryPathID;  // "entryPathID"
    memory<u32>(esp + 0x30) = esp;
    ecx = 0;
    memory<u32>(eax) = 4;
    ebx = esp + 0x34;
    memory<u32>(eax + 4) = ebx;
    push(c, edx);
    edx = memory<u32>(esp + 0x54);
    eax = memory<u32>(edx + 0x10);
    push(c, ecx);
    ecx = esp + 0x58;
    enter(c, esp, eax, game::exe::fn::planes::BSP_AirField_ReadHangarAndMarkerProperties + 0x2C8);
    ecx = memory<u32>(esp + 0x2C);
    enter(c, esp, game::exe::fn::entity::pathOf, game::exe::fn::planes::BSP_AirField_ReadHangarAndMarkerProperties + 0x2D1);  // Entity_PathInterfaceForKind
    memory<u32>(edi + 4) = eax;
    esp -= 8;
    eax = esp;
    edx = game::exe::var::text::exitPathID;  // "exitPathID"
    memory<u32>(esp + 0x30) = esp;
    ecx = 0;
    memory<u32>(eax) = 4;
    ebx = esp + 0x20;
    memory<u32>(eax + 4) = ebx;
    push(c, edx);
    edx = memory<u32>(esp + 0x54);
    eax = memory<u32>(edx + 0x10);
    push(c, ecx);
    ecx = esp + 0x58;
    enter(c, esp, eax, game::exe::fn::planes::BSP_AirField_ReadHangarAndMarkerProperties + 0x300);
    ecx = memory<u32>(esp + 0x18);
    enter(c, esp, game::exe::fn::entity::pathOf, game::exe::fn::planes::BSP_AirField_ReadHangarAndMarkerProperties + 0x309);  // Entity_PathInterfaceForKind
    ecx = esp + 0x48;
    memory<u32>(edi + 8) = eax;
    enter(c, esp, game::exe::fn::saved::leaveKey, game::exe::fn::planes::BSP_AirField_ReadHangarAndMarkerProperties + 0x315);  // LuaReader_LeaveKeyThunk
    ebp += 1;
    memory<u32>(esp + 0x14) += 0xCu;
    goto at6D5375;
at6D5542:
    ecx = esp + 0x48;
    enter(c, esp, game::exe::fn::saved::leaveKey, game::exe::fn::planes::BSP_AirField_ReadHangarAndMarkerProperties + 0x32B);  // LuaReader_LeaveKeyThunk
    edx = memory<u32>(esp + 0x48);
    edi = memory<u32>(esi + 0x8C8);
    ecx = game::exe::var::text::gameUnit;  // "gameUnit"
    eax = 0;
    push(c, ecx);
    push(c, eax);
    eax = memory<u32>(edx + 4);
    ecx = esp + 0x50;
    enter(c, esp, eax, game::exe::fn::planes::BSP_AirField_ReadHangarAndMarkerProperties + 0x347);
    ecx = esp + 0x48;
    push(c, ecx);
    ecx = edi;
    enter(c, esp, game::exe::fn::weapons::BSP_WeaponDirector_VisitEnables, game::exe::fn::planes::BSP_AirField_ReadHangarAndMarkerProperties + 0x353);  // WeaponDirector_VisitEnables
    edx = memory<u32>(esp + 0x48);
    eax = memory<u32>(edx + 8);
    ecx = esp + 0x48;
    enter(c, esp, eax, game::exe::fn::planes::BSP_AirField_ReadHangarAndMarkerProperties + 0x360);
    ecx = esp + 0x48;
    enter(c, esp, game::exe::fn::saved::leaveKey, game::exe::fn::planes::BSP_AirField_ReadHangarAndMarkerProperties + 0x369);  // LuaReader_LeaveKeyThunk
    memory<u32>(esp + 0x48) = game::exe::vtable::LuaReader;
    ecx = esp + 0x4C;
    memory<u32>(esp + 0xDC) = 0xCu;
    enter(c, esp, game::exe::fn::script::BSP_LuaObjectVector_Tidy, game::exe::fn::planes::BSP_AirField_ReadHangarAndMarkerProperties + 0x385);  // LuaObjectVector_Tidy
    memory<u32>(esp + 0xDC) = 0xFFFFFFFFu;
at6D55B0:
    ecx = esi;
    edi = esi + 0x72C;
    enter(c, esp, game::exe::fn::planes::BSP_AirFieldSite_Create, game::exe::fn::planes::BSP_AirField_ReadHangarAndMarkerProperties + 0x39D);  // AirFieldSite_Create
    push(c, eax);
    ecx = edi;
    enter(c, esp, game::exe::fn::other::fn_6BA690, game::exe::fn::planes::BSP_AirField_ReadHangarAndMarkerProperties + 0x3A5);
    eax = memory<u32>(esi + 0xC0);
    if (eax == 0) goto at6D567A;
    if (memory<u32>(eax + 4) != 3) goto at6D567A;
    esp -= 0x14u;
    edx = esp;
    memory<u32>(esp + 0x2C) = esp;
    push(c, edx);
    ecx = esi;
    enter(c, esp, game::exe::fn::saved::data, game::exe::fn::planes::BSP_AirField_ReadHangarAndMarkerProperties + 0x3CE);  // SEntity_GetSavedEntityLuaData
    ecx = esp + 0xC4;
    enter(c, esp, game::exe::fn::script::BSP_LuaReader_Construct, game::exe::fn::planes::BSP_AirField_ReadHangarAndMarkerProperties + 0x3DA);  // LuaReader_Construct
    esp -= 8;
    eax = esp;
    ecx = esp + 0xB8;
    memory<u32>(esp + 0xE4) = 0xDu;
    memory<u32>(esp + 0x20) = esp;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::airBase;  // "_airBase"
    enter(c, esp, game::exe::fn::saved::enterKey, game::exe::fn::planes::BSP_AirField_ReadHangarAndMarkerProperties + 0x407);  // LuaReader_EnterKey
    eax = esp + 0xB0;
    push(c, eax);
    ecx = edi;
    enter(c, esp, game::exe::fn::other::BSP_AirOpsBlock_ReadTrafficTable, game::exe::fn::planes::BSP_AirField_ReadHangarAndMarkerProperties + 0x416);  // AirOpsBlock_ReadTrafficTable
    ecx = esp + 0xB0;
    enter(c, esp, game::exe::fn::saved::leaveKey, game::exe::fn::planes::BSP_AirField_ReadHangarAndMarkerProperties + 0x422);  // LuaReader_LeaveKeyThunk
    memory<u32>(esp + 0xB0) = game::exe::vtable::LuaReader;
    ecx = esp + 0xB4;
    memory<u32>(esp + 0xDC) = 0xEu;
    enter(c, esp, game::exe::fn::script::BSP_LuaObjectVector_Tidy, game::exe::fn::planes::BSP_AirField_ReadHangarAndMarkerProperties + 0x444);  // LuaObjectVector_Tidy
    memory<u32>(esp + 0xDC) = 0xFFFFFFFFu;
    memory<u32>(esp + 0xB0) = game::exe::var::rdata::rdata_CE374C;
at6D567A:
    fpu.push(0.0);
    push(c, ecx);
    ecx = edi;
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::ship::stepAirBase, game::exe::fn::planes::BSP_AirField_ReadHangarAndMarkerProperties + 0x467);  // AirOpsBlock_ForwardToTraffic08
    ecx = esi;
    enter(c, esp, game::exe::fn::planes::findTargets, game::exe::fn::planes::BSP_AirField_ReadHangarAndMarkerProperties + 0x46E);  // AirField_RebuildAimPoints
    fpu.push(0.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = memory<u32>(esi + 0x7AC);
    enter(c, esp, game::exe::fn::runway::followOwner, game::exe::fn::planes::BSP_AirField_ReadHangarAndMarkerProperties + 0x47F);  // AirOpsHolder_CopyOwnerFrame
    ecx = memory<u32>(esp + 0xD4);
    edi = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 4; return;
at6D56B5:
    ebp = memory<u32>(eax + 8);
    ebx = memory<u32>(ebp + 0x138);
    { const u32 left = ebx, right = memory<u32>(esi + 0x834), result = u32(left - right); carry = left < right; zero = result == 0; }
    memory<u32>(esp + 0x14) = ebp;
    if (carry || zero) goto at6D5780;
    if (ebx <= memory<u32>(esi + 0x838)) goto at6D574F;
    ecx = ebx + ebx * 2;
    ecx += ecx;
    ecx += ecx;
    push(c, ecx);
    memory<u32>(esi + 0x838) = ebx;
    enter(c, esp, game::exe::fn::memory::takeBytes, game::exe::fn::planes::BSP_AirField_ReadHangarAndMarkerProperties + 0x4C9);  // operator_new
    edi = 0;
    esp += 4;
    { const u32 left = memory<u32>(esi + 0x834), right = edi, result = u32(left - right); carry = left < right; zero = result == 0; }
    ebp = eax;
    memory<u32>(esp + 0x18) = ebp;
    if (carry || zero) goto at6D5732;
    edx = 0;
    ecx = ebp;
at6D5700:
    if (ecx == 0) goto at6D571D;
    eax = memory<u32>(esi + 0x830);
    ebp = memory<u32>(eax + edx);
    eax += edx;
    memory<u32>(ecx) = ebp;
    ebp = memory<u32>(eax + 4);
    memory<u32>(ecx + 4) = ebp;
    eax = memory<u32>(eax + 8);
    memory<u32>(ecx + 8) = eax;
at6D571D:
    edi += 1;
    edx += 0xCu;
    ecx += 0xCu;
    if (edi < memory<u32>(esi + 0x834)) goto at6D5700;
    ebp = memory<u32>(esp + 0x18);
at6D5732:
    eax = memory<u32>(esi + 0x830);
    if (eax == 0) goto at6D5745;
    push(c, eax);
    enter(c, esp, game::exe::fn::crt::free, game::exe::fn::planes::BSP_AirField_ReadHangarAndMarkerProperties + 0x522);  // _free_00bf6989
    esp += 4;
at6D5745:
    memory<u32>(esi + 0x830) = ebp;
    ebp = memory<u32>(esp + 0x14);
at6D574F:
    eax = memory<u32>(esi + 0x834);
    if (eax >= ebx) goto at6D5780;
    edx = eax + eax * 2;
    edx += edx;
    edi = ebx;
    edx += edx;
    edi -= eax;
at6D5764:
    eax = memory<u32>(esi + 0x830);
    eax += edx;
    if (eax == 0) goto at6D5778;
    ecx = 0;
    memory<u32>(eax) = ecx;
    memory<u32>(eax + 4) = ecx;
    memory<u32>(eax + 8) = ecx;
at6D5778:
    edx += 0xCu;
    edi -= 1;
    if (edi != 0) goto at6D5764;
at6D5780:
    memory<u32>(esi + 0x834) = ebx;
    { const u32 left = memory<u32>(ebp + 0x138), right = 0, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    memory<u32>(esp + 0x24) = 0;
    if (less || zero) goto at6D55B0;
    ebp = 0;
    edi = 0;
at6D57A0:
    ecx = memory<u32>(esp + 0x14);
    edx = memory<u32>(ecx + 0x13C);
    eax = memory<u16>(edx + ebp);
    ebx = memory<u32>(esi + 0x830);
    eax = u16(eax);
    if (s32(eax) >= s32(memory<u32>(game::exe::var::data::endOfFirstUnits))) goto at6D57CD;
    eax -= memory<u32>(game::exe::var::planes::lowNumbers);
    edx = memory<u32>(game::exe::var::data::firstUnitTable);
    goto at6D57D9;
at6D57CD:
    eax -= memory<u32>(game::exe::var::planes::highNumbers);
    edx = memory<u32>(game::exe::var::data::secondUnitTable);
at6D57D9:
    eax = eax << 4;
    eax = memory<u32>(eax + edx + 0xC);
    memory<u32>(edi + ebx) = eax;
    eax = memory<u32>(ecx + 0x13C);
    eax = memory<u16>(eax + ebp + 2);
    eax = u16(eax);
    if (s32(eax) >= s32(memory<u32>(game::exe::var::data::endOfFirstUnits))) goto at6D580E;
    eax -= memory<u32>(game::exe::var::planes::lowNumbers);
    ecx = memory<u32>(game::exe::var::data::firstUnitTable);
    eax = eax << 4;
    eax = memory<u32>(eax + ecx + 0xC);
    goto at6D5821;
at6D580E:
    eax -= memory<u32>(game::exe::var::planes::highNumbers);
    edx = memory<u32>(game::exe::var::data::secondUnitTable);
    eax = eax << 4;
    eax = memory<u32>(eax + edx + 0xC);
at6D5821:
    ecx = eax;
    enter(c, esp, game::exe::fn::entity::pathOf, game::exe::fn::planes::BSP_AirField_ReadHangarAndMarkerProperties + 0x608);  // Entity_PathInterfaceForKind
    memory<u32>(edi + ebx + 4) = eax;
    eax = memory<u32>(esp + 0x14);
    ecx = memory<u32>(eax + 0x13C);
    eax = memory<u16>(ecx + ebp + 4);
    eax = u16(eax);
    if (s32(eax) >= s32(memory<u32>(game::exe::var::data::endOfFirstUnits))) goto at6D585B;
    eax -= memory<u32>(game::exe::var::planes::lowNumbers);
    edx = memory<u32>(game::exe::var::data::firstUnitTable);
    eax = eax << 4;
    eax = memory<u32>(eax + edx + 0xC);
    goto at6D586E;
at6D585B:
    eax -= memory<u32>(game::exe::var::planes::highNumbers);
    ecx = memory<u32>(game::exe::var::data::secondUnitTable);
    eax = eax << 4;
    eax = memory<u32>(eax + ecx + 0xC);
at6D586E:
    ecx = eax;
    enter(c, esp, game::exe::fn::entity::pathOf, game::exe::fn::planes::BSP_AirField_ReadHangarAndMarkerProperties + 0x655);  // Entity_PathInterfaceForKind
    edx = memory<u32>(esp + 0x14);
    memory<u32>(edi + ebx + 8) = eax;
    eax = memory<u32>(esp + 0x24);
    eax += 1;
    edi += 0xCu;
    ebp += 6;
    { const u32 left = eax, right = memory<u32>(edx + 0x138), result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    memory<u32>(esp + 0x24) = eax;
    if (less) goto at6D57A0;
    goto at6D55B0;
at6D589F:
    if (memory<u8>(esi + 0xC8) != 0) goto at6D58AF;
    ecx = esi;
    enter(c, esp, game::exe::fn::entity::refreshWorld, game::exe::fn::planes::BSP_AirField_ReadHangarAndMarkerProperties + 0x68F);  // EntityPose_RefreshWorld
at6D58AF:
    fpu.push(memory<float>(esi + 0xFC));
    ecx = memory<u32>(esi + 0xC0);
    fpu.push(0.0);
    edx = memory<u32>(ecx + 8);
    fpu[1] = fpu.add(fpu[1], fpu[0]);
    eax = esp + 0x48;
    std::swap(fpu[0], fpu[1]);
    push(c, eax);
    push(c, game::exe::var::text::CaptainCameraPos);  // "CaptainCameraPos"
    ecx = esp + 0xCC;
    memory<float>(esp + 0x20) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x100));
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3D88));
    memory<float>(esp + 0x34) = float(fpu.pop());
    fpu[0] = fpu.add(fpu[0], memory<float>(esi + 0x104));
    memory<float>(esp + 0x3C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x20));
    memory<float>(esp + 0x50) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x34));
    memory<float>(esp + 0x54) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x3C));
    memory<float>(esp + 0x58) = float(fpu.pop());
    enter(c, esp, game::exe::fn::other::BSP_ScenePosition_FromNamedEntity, game::exe::fn::planes::BSP_AirField_ReadHangarAndMarkerProperties + 0x6F0);  // ScenePosition_FromNamedEntity
    fpu.push(memory<float>(eax));
    memory<float>(esi + 0x8CC) = float(fpu.pop());
    fpu.push(memory<float>(eax + 4));
    memory<float>(esi + 0x8D0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    memory<float>(esi + 0x8D4) = float(fpu.pop());
    if (memory<u8>(esi + 0xC8) != 0) goto at6D593A;
    ecx = esi;
    enter(c, esp, game::exe::fn::entity::refreshWorld, game::exe::fn::planes::BSP_AirField_ReadHangarAndMarkerProperties + 0x71A);  // EntityPose_RefreshWorld
at6D593A:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CF8F3C); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x48) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CEB4D4); x0 = {}; x0.u[0] = bits; }
    edi = esi + 0xCC;
    push(c, edi);
    edx = esp + 0x40;
    memory<u32>(esp + 0x50) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE65D8); x0 = {}; x0.u[0] = bits; }
    push(c, edx);
    ecx = esp + 0x50;
    memory<u32>(esp + 0x58) = x0.u[0];
    enter(c, esp, game::exe::fn::ship::showImpact, game::exe::fn::planes::BSP_AirField_ReadHangarAndMarkerProperties + 0x759);  // Vector3f_TransformAffinePoint
    { const u32 bits = memory<u32>(esp + 0x3C); x0 = {}; x0.u[0] = bits; }
    ecx = memory<u32>(esi + 0xC0);
    edx = memory<u32>(ecx + 8);
    memory<u32>(esp + 0x48) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x40); x0 = {}; x0.u[0] = bits; }
    eax = esp + 0x48;
    push(c, eax);
    memory<u32>(esp + 0x50) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x48); x0 = {}; x0.u[0] = bits; }
    push(c, game::exe::var::text::AirBaseCameraPos);  // "AirBaseCameraPos"
    ecx = esp + 0x44;
    memory<u32>(esp + 0x58) = x0.u[0];
    enter(c, esp, game::exe::fn::other::BSP_ScenePosition_FromNamedEntity, game::exe::fn::planes::BSP_AirField_ReadHangarAndMarkerProperties + 0x799);  // ScenePosition_FromNamedEntity
    if (memory<u8>(esi + 0xC8) != 0) goto at6D59C9;
    ecx = esi;
    enter(c, esp, game::exe::fn::entity::refreshWorld, game::exe::fn::planes::BSP_AirField_ReadHangarAndMarkerProperties + 0x7A9);  // EntityPose_RefreshWorld
at6D59C9:
    x0 = {};
    push(c, edi);
    edx = esp + 0x8C;
    push(c, edx);
    ecx = esp + 0x50;
    memory<u32>(esp + 0x50) = x0.u[0];
    memory<u32>(esp + 0x54) = x0.u[0];
    memory<u32>(esp + 0x58) = x0.u[0];
    enter(c, esp, game::exe::fn::ship::showImpact, game::exe::fn::planes::BSP_AirField_ReadHangarAndMarkerProperties + 0x7D0);  // Vector3f_TransformAffinePoint
    { const u32 bits = memory<u32>(esp + 0x88); x0 = {}; x0.u[0] = bits; }
    ecx = memory<u32>(esi + 0xC0);
    edx = memory<u32>(ecx + 8);
    memory<u32>(esp + 0x18) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x8C); x0 = {}; x0.u[0] = bits; }
    eax = esp + 0x18;
    push(c, eax);
    memory<u32>(esp + 0x20) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x94); x0 = {}; x0.u[0] = bits; }
    push(c, game::exe::var::text::AirBaseLookAtPos);  // "AirBaseLookAtPos"
    ecx = esp + 0x50;
    memory<u32>(esp + 0x28) = x0.u[0];
    enter(c, esp, game::exe::fn::other::BSP_ScenePosition_FromNamedEntity, game::exe::fn::planes::BSP_AirField_ReadHangarAndMarkerProperties + 0x819);  // ScenePosition_FromNamedEntity
    fpu.push(memory<float>(esp + 0x3C));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x48));
    memory<float>(esp + 0x2C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x40));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x4C));
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x44));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x50));
    memory<float>(esp + 0x34) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    fpu.push(memory<float>(esp + 0x2C));
    fpu.push(memory<float>(esp + 0x34));
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    { const double copy = fpu[2]; fpu.push(copy); }
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    fpu.push(1.0);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at6D5A97;
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A210));
    memory<float>(esp + 0x3C) = float(fpu.pop());
    goto at6D5A99;
at6D5A97:
     fpu.drop();
at6D5A99:
    ecx = esi;
    enter(c, esp, game::exe::fn::entity::inverseOf, game::exe::fn::planes::BSP_AirField_ReadHangarAndMarkerProperties + 0x880);  // EntityPose_GetDerivedAffineInverse
    push(c, eax);
    edx = esp + 0x8C;
    push(c, edx);
    ecx = esp + 0x44;
    enter(c, esp, game::exe::fn::ship::showImpact, game::exe::fn::planes::BSP_AirField_ReadHangarAndMarkerProperties + 0x892);  // Vector3f_TransformAffinePoint
    ecx = esi;
    enter(c, esp, game::exe::fn::entity::inverseOf, game::exe::fn::planes::BSP_AirField_ReadHangarAndMarkerProperties + 0x899);  // EntityPose_GetDerivedAffineInverse
    push(c, eax);
    eax = esp + 0x40;
    push(c, eax);
    ecx = esp + 0x50;
    enter(c, esp, game::exe::fn::ship::showImpact, game::exe::fn::planes::BSP_AirField_ReadHangarAndMarkerProperties + 0x8A8);  // Vector3f_TransformAffinePoint
    x0 = {};
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x1 = {}; x1.u[0] = bits; }
    ecx = esp + 0x48;
    edi = esi + 0x888;
    push(c, ecx);
    ecx = edi;
    memory<u32>(esp + 0x4C) = x1.u[0];
    memory<u32>(esp + 0x50) = x0.u[0];
    memory<u32>(esp + 0x54) = x0.u[0];
    memory<u32>(esp + 0x58) = x0.u[0];
    memory<u32>(esp + 0x5C) = x0.u[0];
    memory<u32>(esp + 0x60) = x1.u[0];
    memory<u32>(esp + 0x64) = x0.u[0];
    memory<u32>(esp + 0x68) = x0.u[0];
    memory<u32>(esp + 0x6C) = x0.u[0];
    memory<u32>(esp + 0x70) = x0.u[0];
    memory<u32>(esp + 0x74) = x1.u[0];
    memory<u32>(esp + 0x78) = x0.u[0];
    memory<u32>(esp + 0x7C) = x0.u[0];
    memory<u32>(esp + 0x80) = x0.u[0];
    memory<u32>(esp + 0x84) = x0.u[0];
    memory<u32>(esp + 0x88) = x1.u[0];
    enter(c, esp, game::exe::fn::other::BSP_Matrix_Copy4x4X87, game::exe::fn::planes::BSP_AirField_ReadHangarAndMarkerProperties + 0x92E);  // Matrix_Copy4x4X87
    fpu.push(memory<float>(esp + 0x3C));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x88));
    x0 = {};
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x1 = {}; x1.u[0] = bits; }
    ecx = edi;
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x40));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x8C));
    memory<float>(esp + 0x2C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x44));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x90));
    memory<float>(esp + 0x34) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    memory<float>(esi + 0x8A8) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x2C));
    memory<float>(esi + 0x8AC) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x34));
    memory<float>(esi + 0x8B0) = float(fpu.pop());
    memory<u32>(esi + 0x898) = x0.u[0];
    memory<u32>(esi + 0x89C) = x1.u[0];
    memory<u32>(esi + 0x8A0) = x0.u[0];
    enter(c, esp, game::exe::fn::math::makeSquare, game::exe::fn::planes::BSP_AirField_ReadHangarAndMarkerProperties + 0x9A3);  // Matrix_OrthonormalizeBasisRows
    { const u32 bits = memory<u32>(esp + 0x88); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x8B8) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x8C); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x8BC) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x90); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x8C0) = x0.u[0];
    edi = 0;
at6D5BF8:
    eax = edi + 1;
    push(c, eax);
    edx = esp + 0x4C;
    push(c, game::exe::var::text::Hangar_d);  // "Hangar %d"
    push(c, edx);
    memory<u32>(esp + 0x38) = eax;
    enter(c, esp, game::exe::fn::other::BSP_FormatToBuffer32, game::exe::fn::planes::BSP_AirField_ReadHangarAndMarkerProperties + 0x9EF);  // FormatToBuffer32
    eax = memory<u32>(esi + 0xC0);
    ecx = memory<u32>(eax + 8);
    esp += 0xCu;
    edx = esp + 0x48;
    push(c, edx);
    enter(c, esp, game::exe::fn::scenePropertyBag::find, game::exe::fn::planes::BSP_AirField_ReadHangarAndMarkerProperties + 0xA05);  // ScenePropertyBag_Find
    if (eax == 0) goto at6D5DCC;
    if (memory<u32>(eax + 4) != 6) goto at6D5DCC;
    ebp = memory<u32>(eax + 0xC);
    if (ebp == 0) goto at6D5DCC;
    push(c, edi);
    ecx = esi;
    enter(c, esp, game::exe::fn::other::BSP_Entity_NthPartOfType0C, game::exe::fn::planes::BSP_AirField_ReadHangarAndMarkerProperties + 0xA2A);  // Entity_NthPartOfType0C
    push(c, game::exe::var::text::Object);  // "Object"
    ecx = ebp;
    memory<u32>(esp + 0x18) = eax;
    enter(c, esp, game::exe::fn::scenePropertyBag::find, game::exe::fn::planes::BSP_AirField_ReadHangarAndMarkerProperties + 0xA3A);  // ScenePropertyBag_Find
    ecx = eax;
    enter(c, esp, game::exe::fn::sceneProperty::getStringValue, game::exe::fn::planes::BSP_AirField_ReadHangarAndMarkerProperties + 0xA41);  // SceneProperty_GetStringValue
    if (eax == 0) goto at6D5DCC;
    if (memory<u8>(eax) == 0) goto at6D5DCC;
    ecx = memory<u32>(esi + 0x30);
    push(c, eax);
    enter(c, esp, game::exe::fn::other::BSP_EntityRegistry_FindEntityByName, game::exe::fn::planes::BSP_AirField_ReadHangarAndMarkerProperties + 0xA5B);  // EntityRegistry_FindEntityByName
    ebx = eax;
    { const u32 result = u32(ebx); zero = result == 0; }
    memory<u32>(esp + 0x18) = ebx;
    if (zero) goto at6D5DCC;
    eax = memory<u32>(ebx);
    edx = memory<u32>(eax + 0x5C);
    push(c, 0x1Bu);
    ecx = ebx;
    enter(c, esp, edx, game::exe::fn::planes::BSP_AirField_ReadHangarAndMarkerProperties + 0xA74);
    if (u8(eax) == 0) goto at6D5DCC;
    if (memory<u32>(esp + 0x14) == 0) goto at6D5DCC;
    eax = memory<u32>(esi + 0x838);
    if (memory<u32>(esi + 0x834) != eax) goto at6D5D30;
    eax = eax + eax + 2;
    memory<u32>(esi + 0x838) = eax;
    eax = eax + eax * 2;
    eax += eax;
    eax += eax;
    push(c, eax);
    enter(c, esp, game::exe::fn::memory::takeBytes, game::exe::fn::planes::BSP_AirField_ReadHangarAndMarkerProperties + 0xAAC);  // operator_new
    edx = 0;
    esp += 4;
    { const u32 left = memory<u32>(esi + 0x834), right = edx, result = u32(left - right); carry = left < right; zero = result == 0; }
    memory<u32>(esp + 0x24) = eax;
    if (carry || zero) goto at6D5D13;
    edi = 0;
    ecx = eax;
at6D5CE1:
    if (ecx == 0) goto at6D5D02;
    eax = memory<u32>(esi + 0x830);
    ebx = memory<u32>(eax + edi);
    eax += edi;
    memory<u32>(ecx) = ebx;
    ebx = memory<u32>(eax + 4);
    memory<u32>(ecx + 4) = ebx;
    eax = memory<u32>(eax + 8);
    ebx = memory<u32>(esp + 0x18);
    memory<u32>(ecx + 8) = eax;
at6D5D02:
    edx += 1;
    edi += 0xCu;
    ecx += 0xCu;
    if (edx < memory<u32>(esi + 0x834)) goto at6D5CE1;
at6D5D13:
    eax = memory<u32>(esi + 0x830);
    if (eax == 0) goto at6D5D26;
    push(c, eax);
    enter(c, esp, game::exe::fn::crt::free, game::exe::fn::planes::BSP_AirField_ReadHangarAndMarkerProperties + 0xB03);  // _free_00bf6989
    esp += 4;
at6D5D26:
    ecx = memory<u32>(esp + 0x24);
    memory<u32>(esi + 0x830) = ecx;
at6D5D30:
    eax = memory<u32>(esi + 0x834);
    edx = eax + eax * 2;
    eax = memory<u32>(esi + 0x830);
    eax = eax + edx * 4;
    if (eax == 0) goto at6D5D50;
    ecx = 0;
    memory<u32>(eax) = ecx;
    memory<u32>(eax + 4) = ecx;
    memory<u32>(eax + 8) = ecx;
at6D5D50:
    memory<u32>(esi + 0x834) += 1;
    eax = memory<u32>(esi + 0x834);
    edx = memory<u32>(esi + 0x830);
    ecx = eax + eax * 2;
    edi = edx + ecx * 4 - 0xC;
    ecx = ebx;
    enter(c, esp, game::exe::fn::models::BSP_Entity_AsKind1B, game::exe::fn::planes::BSP_AirField_ReadHangarAndMarkerProperties + 0xB51);  // Entity_AsKind1B
    push(c, game::exe::var::text::EntryPath);  // "EntryPath"
    ecx = ebp;
    memory<u32>(edi) = eax;
    enter(c, esp, game::exe::fn::scenePropertyBag::find, game::exe::fn::planes::BSP_AirField_ReadHangarAndMarkerProperties + 0xB5F);  // ScenePropertyBag_Find
    ecx = eax;
    enter(c, esp, game::exe::fn::sceneProperty::getStringValue, game::exe::fn::planes::BSP_AirField_ReadHangarAndMarkerProperties + 0xB66);  // SceneProperty_GetStringValue
    ecx = memory<u32>(esi + 0x30);
    push(c, eax);
    enter(c, esp, game::exe::fn::other::BSP_EntityRegistry_FindEntityByName, game::exe::fn::planes::BSP_AirField_ReadHangarAndMarkerProperties + 0xB6F);  // EntityRegistry_FindEntityByName
    ecx = eax;
    enter(c, esp, game::exe::fn::entity::pathOf, game::exe::fn::planes::BSP_AirField_ReadHangarAndMarkerProperties + 0xB76);  // Entity_PathInterfaceForKind
    push(c, game::exe::var::text::ExitPath);  // "ExitPath"
    ecx = ebp;
    memory<u32>(edi + 4) = eax;
    enter(c, esp, game::exe::fn::scenePropertyBag::find, game::exe::fn::planes::BSP_AirField_ReadHangarAndMarkerProperties + 0xB85);  // ScenePropertyBag_Find
    ecx = eax;
    enter(c, esp, game::exe::fn::sceneProperty::getStringValue, game::exe::fn::planes::BSP_AirField_ReadHangarAndMarkerProperties + 0xB8C);  // SceneProperty_GetStringValue
    ecx = memory<u32>(esi + 0x30);
    push(c, eax);
    enter(c, esp, game::exe::fn::other::BSP_EntityRegistry_FindEntityByName, game::exe::fn::planes::BSP_AirField_ReadHangarAndMarkerProperties + 0xB95);  // EntityRegistry_FindEntityByName
    ecx = eax;
    enter(c, esp, game::exe::fn::entity::pathOf, game::exe::fn::planes::BSP_AirField_ReadHangarAndMarkerProperties + 0xB9C);  // Entity_PathInterfaceForKind
    ecx = memory<u32>(edi);
    memory<u32>(edi + 8) = eax;
    eax = memory<u32>(esp + 0x14);
    push(c, eax);
    push(c, esi);
    enter(c, esp, game::exe::fn::other::BSP_LandFort_SetMaster, game::exe::fn::planes::BSP_AirField_ReadHangarAndMarkerProperties + 0xBAC);  // LandFort_SetMaster
at6D5DCC:
    edi = memory<u32>(esp + 0x2C);
    if (s32(edi) < 10) goto at6D5BF8;
    ebp = 0;
    setLow(ebx, 4);
    ecx = ecx;
at6D5DE0:
    ecx = memory<u32>(esi + 0x348);
    if (ecx == 0) goto at6D55B0;
    eax = memory<u32>(esi + 0x34C);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (ebp >= eax) goto at6D55B0;
    if (ecx == 0) goto at6D5E14;
    eax = memory<u32>(esi + 0x34C);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (ebp < eax) goto at6D5E19;
at6D5E14:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::planes::BSP_AirField_ReadHangarAndMarkerProperties + 0xBF9);  // LIBCRT_unmatched_00bf6713
at6D5E19:
    ecx = memory<u32>(esi + 0x348);
    edx = memory<u32>(ecx + ebp * 4);
    eax = memory<u32>(edx + 4);
    { const u32 left = eax, right = 0xBu, result = u32(left - right); zero = result == 0; }
    edi = ecx + ebp * 4;
    if (zero) goto at6D6007;
    if (eax == 0xCu) goto at6D6007;
    push(c, game::exe::var::rdata::rdata_CE7890);
    ecx = esp + 0x30;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::planes::BSP_AirField_ReadHangarAndMarkerProperties + 0xC28);  // NativeString_Assign
    eax = memory<u32>(edi);
    ecx = memory<u32>(eax + 4);
    eax = memory<u32>(ecx * 4 + game::exe::var::data::meshCategoryWords);
    push(c, eax);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0xE0) = 0;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::planes::BSP_AirField_ReadHangarAndMarkerProperties + 0xC49);  // NativeString_Assign
    push(c, game::exe::var::text::Section_CF8EDC);  // "Section_"
    ecx = esp + 0xAC;
    memory<u8>(esp + 0xE0) = u8(1);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::planes::BSP_AirField_ReadHangarAndMarkerProperties + 0xC62);  // NativeString_Assign
    edx = esp + 0x18;
    push(c, edx);
    ecx = esp + 0xA4;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xE4) = u8(2);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::planes::BSP_AirField_ReadHangarAndMarkerProperties + 0xC7E);  // NativeString_Concat
    edx = esp + 0x2C;
    push(c, edx);
    ecx = esp + 0x9C;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xE4) = u8(3);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::planes::BSP_AirField_ReadHangarAndMarkerProperties + 0xC9A);  // NativeString_Concat
    edx = memory<u32>(edi);
    ecx = memory<u32>(edx + 8);
    push(c, ecx);
    edx = esp + 0x38;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0xE4) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::other::BSP_NativeString_ConcatInt, game::exe::fn::planes::BSP_AirField_ReadHangarAndMarkerProperties + 0xCB3);  // NativeString_ConcatInt
    eax = memory<u32>(esp + 0x9C);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xDC) = u8(6);
    if (zero) goto at6D5F00;
    ecx = memory<u32>(esp + 0x98);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::planes::BSP_AirField_ReadHangarAndMarkerProperties + 0xCD9);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::planes::BSP_AirField_ReadHangarAndMarkerProperties + 0xCE0);  // SizedStoragePool_ReturnBlock
at6D5F00:
    ecx = memory<u32>(esp + 0xA4);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0xDC) = u8(7);
    if (zero) goto at6D5F2D;
    eax = memory<u32>(esp + 0xA0);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::planes::BSP_AirField_ReadHangarAndMarkerProperties + 0xD06);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::planes::BSP_AirField_ReadHangarAndMarkerProperties + 0xD0D);  // SizedStoragePool_ReturnBlock
at6D5F2D:
    ecx = memory<u32>(esp + 0xAC);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0xDC) = u8(8);
    if (zero) goto at6D5F5A;
    eax = memory<u32>(esp + 0xA8);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::planes::BSP_AirField_ReadHangarAndMarkerProperties + 0xD33);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::planes::BSP_AirField_ReadHangarAndMarkerProperties + 0xD3A);  // SizedStoragePool_ReturnBlock
at6D5F5A:
    ecx = memory<u32>(esp + 0x1C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0xDC) = u8(9);
    if (zero) goto at6D5F81;
    eax = memory<u32>(esp + 0x18);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::planes::BSP_AirField_ReadHangarAndMarkerProperties + 0xD5A);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::planes::BSP_AirField_ReadHangarAndMarkerProperties + 0xD61);  // SizedStoragePool_ReturnBlock
at6D5F81:
    ecx = memory<u32>(esp + 0x30);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0xDC) = u8(0xAu);
    if (zero) goto at6D5FA8;
    eax = memory<u32>(esp + 0x2C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::planes::BSP_AirField_ReadHangarAndMarkerProperties + 0xD81);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::planes::BSP_AirField_ReadHangarAndMarkerProperties + 0xD88);  // SizedStoragePool_ReturnBlock
at6D5FA8:
    eax = memory<u32>(esp + 0x38);
    if (eax != 0) goto at6D5FB5;
    eax = game::exe::var::data::data_E1996C;
at6D5FB5:
    ecx = memory<u32>(esi + 0xC0);
    ecx = memory<u32>(ecx + 8);
    push(c, eax);
    enter(c, esp, game::exe::fn::scenePropertyBag::find, game::exe::fn::planes::BSP_AirField_ReadHangarAndMarkerProperties + 0xDA4);  // ScenePropertyBag_Find
    ecx = eax;
    enter(c, esp, game::exe::fn::sceneProperty::getStringValue, game::exe::fn::planes::BSP_AirField_ReadHangarAndMarkerProperties + 0xDAB);  // SceneProperty_GetStringValue
    ecx = memory<u32>(esi + 0x30);
    push(c, eax);
    enter(c, esp, game::exe::fn::other::BSP_EntityRegistry_FindEntityByName, game::exe::fn::planes::BSP_AirField_ReadHangarAndMarkerProperties + 0xDB4);  // EntityRegistry_FindEntityByName
    push(c, edi);
    push(c, esi);
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_LandFort_SetMaster, game::exe::fn::planes::BSP_AirField_ReadHangarAndMarkerProperties + 0xDBD);  // LandFort_SetMaster
    eax = memory<u32>(esp + 0x38);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xDC) = 0xFFFFFFFFu;
    if (zero) goto at6D6007;
    ecx = memory<u32>(esp + 0x34);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::planes::BSP_AirField_ReadHangarAndMarkerProperties + 0xDE0);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::planes::BSP_AirField_ReadHangarAndMarkerProperties + 0xDE7);  // SizedStoragePool_ReturnBlock
at6D6007:
    ebp += 1;
    goto at6D5DE0;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::planes::BSP_AirField_ReadHangarAndMarkerProperties), "auto_planes", "AirField_ReadHangarAndMarkerProperties", enter_6D5220},
};
const bool installed = install(rows);
}  // namespace
}
