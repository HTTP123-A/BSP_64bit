// xai9b8b50b_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai9b8b50b_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xai9b8b50b {
namespace {
// 9B8B50
// to be polished: plain form, because: plain form asked for
void enter_9B8B50(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi;
    u32& esp = c.esp;
    const Fpu fpu{c};
    bool zero = false, less = false;
    push(c, ecx);
    fpu.push(memory<float>(esp + 8));
    push(c, esi);
    esi = ecx;
    push(c, ecx);
    ecx = esi + 0x3F8;
    memory<float>(esp) = float(fpu.pop());
    memory<u32>(esi + 0x4C0) = 0xFFu;
    enter(c, esp, game::exe::fn::weapons::BSP_BotApproachLevelBomb_Update, game::exe::fn::weapons::BSP_BotTaskLevelBomb_Tick + 0x21);  // BotApproachLevelBomb_Update
    fpu.push(memory<float>(esi + 0x4A8));
    memory<float>(esp + 4) = float(fpu.pop());
    esp -= 0xCu;
    fpu.push(memory<float>(esi + 0x4AC));
    ecx = esi + 0x4E8;
    memory<float>(esp + 8) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    memory<float>(esp + 4) = float(fpu[0]);
    fpu[0] = fpu.sub(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A220));
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::other::BSP_BotStateMoveTo_SetRanges, game::exe::fn::weapons::BSP_BotTaskLevelBomb_Tick + 0x5C);  // BotStateMoveTo_SetRanges
    fpu.push(memory<float>(esp + 0xC));
    push(c, ecx);
    ecx = esi;
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::weapons::BSP_BotTaskLevelBomb_UpdateState, game::exe::fn::weapons::BSP_BotTaskLevelBomb_Tick + 0x6B);  // BotTaskLevelBomb_UpdateState
    fpu.push(memory<float>(esp + 0xC));
    ecx = memory<u32>(esi + 0x310);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0xC);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, edx, game::exe::fn::weapons::BSP_BotTaskLevelBomb_Tick + 0x80);
    { const u32 left = memory<u32>(esi + 0x424), right = 0, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    eax = memory<u32>(esi + 0x4C0);
    memory<u32>(esi + 0x2E4) = eax;
    if (less || zero) goto at9B8C44;
    eax = memory<u32>(esi + 0x3FC);
    if (eax == 0) goto at9B8C44;
    edx = memory<u32>(eax + 0x72C);
    ecx = eax + 0x72C;
    eax = memory<u32>(edx + 0x38);
    enter(c, esp, eax, game::exe::fn::weapons::BSP_BotTaskLevelBomb_Tick + 0xB0);
    if (u8(eax) == 0) goto at9B8C44;
    eax = memory<u32>(esi + 0x310);
    ecx = esi + 0x5F4;
    if (eax == ecx) goto at9B8C44;
    edx = esi + 0x5CC;
    if (eax == edx) goto at9B8C44;
    ecx = esi + 0x6B4;
    if (eax == ecx) goto at9B8C44;
    edx = esi + 0x610;
    if (eax == edx) goto at9B8C44;
    ecx = memory<u32>(esi + 0x3FC);
    enter(c, esp, game::exe::fn::planes::releaseOrdnance, game::exe::fn::weapons::BSP_BotTaskLevelBomb_Tick + 0xED);  // Unit_RequestOrdnanceRelease
    memory<u32>(esi + 0x424) += 0xFFFFFFFFu;
at9B8C44:
    esi = pop(c);
    ecx = pop(c);
    c.esp = esp + 8; return;
}

// 9C1DC0
// to be polished: plain form, because: plain form asked for
void enter_9C1DC0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool zero = false;
    push(c, 0xFFFFFFFFu);
    push(c, game::exe::fn::eh::BSP_BotApproachMoveTo_ConstructFromStream);
    eax = memory<u32>(x32::g_fs);
    push(c, eax);
    memory<u32>(x32::g_fs) = esp;
    push(c, ecx);
    push(c, ebx);
    push(c, ebp);
    push(c, esi);
    push(c, edi);
    edi = ecx;
    memory<u32>(esp + 0x10) = edi;
    enter(c, esp, game::exe::fn::settings::tuning, game::exe::fn::files::BSP_BotApproachMoveTo_ConstructFromStream + 0x25);  // GameTuning_GetSingleton
    fpu.push(memory<float>(eax + 0x37C));
    eax = memory<u32>(esp + 0x24);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, eax);
    ecx = edi;
    enter(c, esp, game::exe::fn::other::BSP_BotApproach_ConstructSpeedReference, game::exe::fn::files::BSP_BotApproachMoveTo_ConstructFromStream + 0x3B);  // BotApproach_ConstructSpeedReference
    ebx = edi + 0x30;
    memory<u32>(edi) = game::exe::var::rdata::rdata_D209CC;
    esi = 0;
    memory<u32>(ebx + 4) = esi;
    memory<u32>(ebx + 8) = esi;
    memory<u32>(ebx + 0xC) = esi;
    ecx = 1;
    memory<u32>(ebx + 0x14) = esi;
    memory<u8>(ebx + 0x10) = u8(u8(ecx));
    memory<u32>(ebx) = game::exe::vtable::EntityWatcherC;
    fpu.push(1.0);
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    esp -= 8;
    memory<float>(esp + 4) = float(fpu.pop());
    ebp = edi + 0x54;
    fpu.push(0.0);
    memory<u32>(esp + 0x24) = esi;
    memory<float>(esp) = float(fpu.pop());
    memory<u32>(ebp) = x0.u[0];
    enter(c, esp, game::exe::fn::random::between, game::exe::fn::files::BSP_BotApproachMoveTo_ConstructFromStream + 0x87);  // Random_UniformFloatRange
    fpu[0] = -fpu[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CEB4D4); x0 = {}; x0.u[0] = bits; }
    memory<float>(ebp + 4) = float(fpu.pop());
    esp -= 8;
    memory<u32>(edi + 0x68) = x0.u[0];
    eax = esp;
    memory<u32>(eax) = 2;
    memory<u32>(esp + 0x2C) = esp;
    ecx = edi + 0x2C;
    memory<u32>(eax + 4) = ecx;
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = esi;
    esi = memory<u32>(esp + 0x38);
    memory<u32>(eax + 4) = game::exe::var::text::altOffset;  // "altOffset"
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x10);
    ecx = esi;
    memory<u32>(esp + 0x34) = esp;
    enter(c, esp, eax, game::exe::fn::files::BSP_BotApproachMoveTo_ConstructFromStream + 0xCD);
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 3;
    memory<u32>(esp + 0x2C) = esp;
    ecx = edi + 0x5C;
    memory<u32>(eax + 4) = ecx;
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::closingComplete;  // "closingComplete"
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x10);
    ecx = esi;
    memory<u32>(esp + 0x34) = esp;
    enter(c, esp, eax, game::exe::fn::files::BSP_BotApproachMoveTo_ConstructFromStream + 0x101);
    esp -= 0xCu;
    ecx = esp;
    memory<u32>(esp + 0x30) = esp;
    esp -= 8;
    eax = esp;
    memory<u32>(esp + 0x38) = esp;
    push(c, ecx);
    ecx = esi;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::updateTrgPosTimer;  // "_updateTrgPosTimer"
    enter(c, esp, game::exe::fn::files::BSP_ArchiveReaderRef_Open, game::exe::fn::files::BSP_BotApproachMoveTo_ConstructFromStream + 0x128);  // ArchiveReaderRef_Open
    ecx = ebp;
    enter(c, esp, game::exe::fn::other::BSP_TimeFreqPair_Read, game::exe::fn::files::BSP_BotApproachMoveTo_ConstructFromStream + 0x12F);  // TimeFreqPair_Read
    esp -= 8;
    eax = esp;
    memory<u32>(esp + 0x2C) = esp;
    memory<u32>(eax) = 2;
    edx = edi + 0x60;
    memory<u32>(eax + 4) = edx;
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::closingTime;  // "closingTime"
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x10);
    ecx = esi;
    memory<u32>(esp + 0x34) = esp;
    enter(c, esp, edx, game::exe::fn::files::BSP_BotApproachMoveTo_ConstructFromStream + 0x163);
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 5;
    memory<u32>(esp + 0x2C) = esp;
    ecx = edi + 0x48;
    memory<u32>(eax + 4) = ecx;
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::targetpos;  // "targetpos"
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x10);
    ecx = esi;
    memory<u32>(esp + 0x34) = esp;
    enter(c, esp, eax, game::exe::fn::files::BSP_BotApproachMoveTo_ConstructFromStream + 0x197);
    esp -= 8;
    eax = esp;
    memory<u32>(esp + 0x2C) = esp;
    edx = game::exe::var::text::targetentity;  // "targetentity"
    ecx = 0;
    ebp = esp + 0x2C;
    push(c, edx);
    memory<u32>(eax) = 4;
    memory<u32>(eax + 4) = ebp;
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x10);
    push(c, ecx);
    ecx = esi;
    enter(c, esp, edx, game::exe::fn::files::BSP_BotApproachMoveTo_ConstructFromStream + 0x1BF);
    ecx = memory<u32>(ebx + 0x14);
    esi = memory<u32>(esp + 0x24);
    if (ecx == esi) goto at9C1FA5;
    if (ecx == 0) goto at9C1F95;
    edx = ebx;
    enter(c, esp, game::exe::fn::entity::watchEnds, game::exe::fn::files::BSP_BotApproachMoveTo_ConstructFromStream + 0x1D5);  // Observer_UnregisterPair
at9C1F95:
    { const u32 result = u32(esi); zero = result == 0; }
    memory<u32>(ebx + 0x14) = esi;
    if (zero) goto at9C1FA5;
    edx = ebx;
    ecx = esi;
    enter(c, esp, game::exe::fn::entity::watch, game::exe::fn::files::BSP_BotApproachMoveTo_ConstructFromStream + 0x1E5);  // Observer_RegisterPair
at9C1FA5:
    ecx = edi;
    enter(c, esp, game::exe::fn::ai::BSP_BotApproach_RefreshTarget, game::exe::fn::files::BSP_BotApproachMoveTo_ConstructFromStream + 0x1EC);  // BotApproach_RefreshTarget
    ecx = memory<u32>(esp + 0x14);
    eax = edi;
    edi = pop(c);
    esi = pop(c);
    ebp = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    ebx = pop(c);
    esp += 0x10u;
    c.esp = esp + 0xC; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::weapons::BSP_BotTaskLevelBomb_Tick), "auto_ai", "BotTaskLevelBomb_Tick", enter_9B8B50},
    {s32(game::exe::fn::files::BSP_BotApproachMoveTo_ConstructFromStream), "auto_ai", "BotApproachMoveTo_ConstructFromStream", enter_9C1DC0},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_009C1DC0 = &::game::xai9b8b50b::enter_9C1DC0; extern "C" void k3_009C1DC0(x32::Cpu& c) { k3a_009C1DC0(c); }   // K3 direct target (batch 6: adapter of this module)
