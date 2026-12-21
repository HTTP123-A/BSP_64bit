// by hand: fix_ai, 15.12.2026; the judge: weak
#include "own/ships/role_state.h"   // the unit group of a unit lives in the owner of the role owner layer
#include "h70e620_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h70e620 {
namespace {
// 70E620
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list); moved to tools/_retired/laneF_gen
void enter_70E620(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    bool zero = false;
    esp -= 8;
    push(c, ebx);
    push(c, ebp);
    push(c, esi);
    push(c, edi);
    esp -= 8;
    eax = esp;
    memory<u32>(esp + 0x18) = esp;
    esi = esp + 0x18;
    memory<u32>(eax + 4) = esi;
    esi = memory<u32>(esp + 0x24);
    ebp = ecx;
    edx = game::exe::var::text::leader;  // "leader"
    ecx = 0;
    push(c, edx);
    memory<u32>(eax) = 4;
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x10);
    push(c, ecx);
    ecx = esi;
    edi = 0;
    enter(c, esp, edx, game::exe::fn::other::BSP_UnitGroup_ReadSceneFields + 0x37);
    eax = memory<u32>(esp + 0x10);
    memory<u32>(ebp + 0x14) = eax;
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 1;
    ecx = ebp + 0x4FC;
    memory<u32>(eax + 4) = ecx;
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = edi;
    memory<u32>(eax + 4) = game::exe::var::strings::type;  // "type"
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x10);
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::other::BSP_UnitGroup_ReadSceneFields + 0x69);
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 1;
    ecx = ebp + 0x500;
    memory<u32>(eax + 4) = ecx;
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = edi;
    memory<u32>(eax + 4) = game::exe::var::text::shape;  // "shape"
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x10);
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::other::BSP_UnitGroup_ReadSceneFields + 0x94);
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 2;
    ecx = ebp + 0x504;
    memory<u32>(eax + 4) = ecx;
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = edi;
    memory<u32>(eax + 4) = game::exe::var::text::maxSpeed;  // "maxSpeed"
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x10);
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::other::BSP_UnitGroup_ReadSceneFields + 0xBF);
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = edi;
    memory<u32>(eax + 4) = game::exe::var::text::unitList;  // "unitList"
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 4);
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::other::BSP_UnitGroup_ReadSceneFields + 0xD6);
    memory<u32>(ebp + 0x4F8) = edi;
    memory<u32>(esp + 0x1C) = edi;
at70E700:
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 1;
    memory<u32>(eax + 4) = edi;
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x14);
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::other::BSP_UnitGroup_ReadSceneFields + 0xF7);
    if (u8(eax) == 0) goto at70E87A;
    ecx = memory<u32>(ebp + 0x4F8);
    ecx = ecx * 0x34u;
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 1;
    memory<u32>(eax + 4) = edi;
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 4);
    ebx = ecx + ebp + 0x18;
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::other::BSP_UnitGroup_ReadSceneFields + 0x123);
    esp -= 8;
    eax = esp;
    edx = game::exe::var::text::unitID;  // "unitID"
    memory<u32>(esp + 0x1C) = esp;
    ecx = 0;
    edi = esp + 0x18;
    push(c, edx);
    memory<u32>(eax) = 4;
    memory<u32>(eax + 4) = edi;
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x10);
    push(c, ecx);
    ecx = esi;
    enter(c, esp, edx, game::exe::fn::other::BSP_UnitGroup_ReadSceneFields + 0x14B);
    ecx = memory<u32>(esp + 0x10);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(ebx) = ecx;
    if (zero) goto at70E782;
    edx = ebp;
    ::units::roleOf(ecx).group = ebp;                         // the member joins the group read from the scene
    enter(c, esp, game::exe::fn::entity::watch, game::exe::fn::other::BSP_UnitGroup_ReadSceneFields + 0x162);  // Observer_RegisterPair
at70E782:
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 5;
    ecx = ebx + 4;
    memory<u32>(eax + 4) = ecx;
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::relativePosition;  // "relativePosition"
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x10);
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::other::BSP_UnitGroup_ReadSceneFields + 0x18E);
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::dist;  // "dist"
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 4);
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::other::BSP_UnitGroup_ReadSceneFields + 0x1A9);
    edi = 0;
    ebx += 0x20u;
    edi = edi;
at70E7D0:
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 1;
    memory<u32>(eax + 4) = edi;
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 4);
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::other::BSP_UnitGroup_ReadSceneFields + 0x1C7);
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 2;
    ecx = ebx - 0x10;
    memory<u32>(eax + 4) = ecx;
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::rdata::rdata_CEB488;
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x10);
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::other::BSP_UnitGroup_ReadSceneFields + 0x1F3);
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 2;
    memory<u32>(eax + 4) = ebx;
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::rdata::rdata_CFD718;
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x10);
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::other::BSP_UnitGroup_ReadSceneFields + 0x21C);
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 8);
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::other::BSP_UnitGroup_ReadSceneFields + 0x225);
    edi += 1;
    ebx += 4;
    if (s32(edi) < 4) goto at70E7D0;
    edi = 1;
    memory<u32>(ebp + 0x4F8) += edi;
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 8);
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::other::BSP_UnitGroup_ReadSceneFields + 0x244);
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 8);
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::other::BSP_UnitGroup_ReadSceneFields + 0x24D);
    memory<u32>(esp + 0x1C) += edi;
    edi = memory<u32>(esp + 0x1C);
    goto at70E700;
at70E87A:
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 8);
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::other::BSP_UnitGroup_ReadSceneFields + 0x263);
    edi = pop(c);
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    esp += 8;
    c.esp = esp + 8; return;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_UnitGroup_ReadSceneFields), "auto_ai", "UnitGroup_ReadSceneFields", enter_70E620},
};
extern "C" const x32::Fn k3a_0070E620 = enter_70E620; extern "C" void k3_0070E620(x32::Cpu& c) { k3a_0070E620(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
