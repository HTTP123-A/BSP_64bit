// xscriptb66bd0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscriptb66bd0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xscriptb66bd0e {
namespace {
// B66BD0
// to be polished: plain form, because: a value of a register nobody set
void patch122F4BE_B66BD0(Cpu& c);
// a patch of ours
void patch122F4BE_B66BD0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    if (memory<u32>(ecx + 0x28) != 0x51A7B10Cu) goto at122F4F4;
    word4 = eax;
    eax = memory<u32>(ecx + 0x14);
    eax -= game::exe::var::ultra::ultra_1231000;
    if (eax >= 0x20000u) goto at122F4F3;
    if ((eax & 0x1FFFu) != 0) goto at122F4F3;
    eax += game::exe::var::ultra::ultra_1231000;
    if (memory<u32>(eax) != ecx) goto at122F4F3;
    memory<u32>(eax) = 0;
    ++memory<u32>(game::exe::var::ultra::ultra_1230010);
at122F4F3:
    eax = word4;
at122F4F4:
    c.esp = entry + 4; return;
}
void enter_B66BD0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    goto at122F742;
atB66BD5:
    memory<u8>(eax) = u8(u8(ebx));
    memory<u32>(eax + 4) = ebx;
    memory<u32>(eax + 0xC) = ebx;
    memory<u32>(eax + 0x10) = ebx;
    ecx = 0x31u;
    edx = eax + 0x28;
atB66BE8:
    memory<u32>(edx) = ebx;
    edx += 0x18u;
    ecx -= 1;
    if (s32(ecx) >= 0) goto atB66BE8;
    memory<u32>(eax + 0x4C4) = ebx;
    ebx = word4;
    c.esp = entry + 4; return;
at122F742:
    enterPatch(c, entry, patch122F4BE_B66BD0, 0x122F747u);
    eax = ecx;
    word4 = ebx;
    ebx = 0;
    goto atB66BD5;
}

// B66C60
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (B10.64 U3); moved to tools/_retired/laneF_gen
void enter_B66C60(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    eax = arg1;
    eax = memory<u32>(eax + 4);
    { const u32 result = u32(eax); zero = result == 0; }
    word4 = esi;
    esi = ecx;
    if (!zero) goto atB66C73;
    eax = game::exe::var::data::data_108FF2C;
atB66C73:
    ecx = memory<u32>(esi + 4);
    edx = eax;
    enter(c, entry - 4, game::exe::fn::other::fn_A6A190, game::exe::fn::script::BSP_LuaStateOwner_ExecuteString + 0x1D);
    if (eax != 0) goto atB66C8E;
    ecx = memory<u32>(esi + 4);
    word8 = eax;
    wordC = 0xFFFFFFFFu;
    edx = 0;
    enter(c, entry - 0xC, game::exe::fn::other::fn_A680E0, game::exe::fn::script::BSP_LuaStateOwner_ExecuteString + 0x2E);
atB66C8E:
    esi = word4;
    c.esp = entry + 8; return;
}

// B66CA0
// to be polished: plain form, because: instruction rol
void enter_B66CA0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    bool carry = false, zero = false;
    esp -= 8;
    edx = memory<u32>(esp + 0xC);
    push(c, ebp);
    ebp = ecx;
    ecx = memory<u32>(game::exe::var::mission::fileSystem);
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax + 4);
    push(c, esi);
    push(c, 2);
    push(c, edx);
    memory<u32>(esp + 0x10) = ebp;
    enter(c, esp, eax, game::exe::fn::models::BSP_LuaStateOwner_LoadAndCallChunk + 0x1F);
    esi = eax;
    if (esi == 0) goto atB66DD4;
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x18);
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::models::BSP_LuaStateOwner_LoadAndCallChunk + 0x32);
    if (u8(eax) == 0) goto atB66DD4;
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x30);
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::models::BSP_LuaStateOwner_LoadAndCallChunk + 0x43);
    eax |= edx;
    if (eax == 0) goto atB66DD4;
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x30);
    push(c, ebx);
    push(c, edi);
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::models::BSP_LuaStateOwner_LoadAndCallChunk + 0x56);
    push(c, eax);
    enter(c, esp, game::exe::fn::memory::takeBytes, game::exe::fn::models::BSP_LuaStateOwner_LoadAndCallChunk + 0x5C);  // operator_new
    edi = memory<u32>(esi);
    edx = memory<u32>(edi + 0x30);
    esp += 4;
    ecx = esp + 0x14;
    push(c, ecx);
    ecx = esi;
    ebx = eax;
    enter(c, esp, edx, game::exe::fn::models::BSP_LuaStateOwner_LoadAndCallChunk + 0x6F);
    push(c, eax);
    eax = memory<u32>(edi + 0x24);
    push(c, ebx);
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::models::BSP_LuaStateOwner_LoadAndCallChunk + 0x78);
    if (memory<u8>(esp + 0x20) == 0) goto atB66D82;
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x30);
    ecx = esi;
    memory<u8>(esp + 0x20) = u8(1);
    edi = 0;
    enter(c, esp, eax, game::exe::fn::models::BSP_LuaStateOwner_LoadAndCallChunk + 0x8F);
    { const u32 result = u32(edx); carry = false; zero = result == 0; }
    if (carry) goto atB66D82;
    if (!carry && !zero) goto atB66D40;
    { const u32 result = u32(eax); carry = false; zero = result == 0; }
    if (carry || zero) goto atB66D82;
    esp = esp;
atB66D40:
    if (memory<u8>(esp + 0x20) == 0) goto atB66D58;
    if (memory<u8>(edi + ebx) != 1) goto atB66D52;
    memory<u8>(esp + 0x20) = u8(0);
atB66D52:
    memory<u8>(edi + ebx) = u8(0x20u);
    goto atB66D61;
atB66D58:
    setLow(ecx, memory<u8>(edi + ebx));
    setLow(ecx, x32::rotl<u8>(u8(ecx), 4));
    memory<u8>(edi + ebx) = u8(u8(ecx));
atB66D61:
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x30);
    ecx = esi;
    edi += 1;
    enter(c, esp, eax, game::exe::fn::models::BSP_LuaStateOwner_LoadAndCallChunk + 0xCD);
    ebp = eax;
    ecx = edx;
    eax = edi;
    edx = u32(s32(eax) >> 31);
    { const u32 left = edx, right = ecx, result = u32(left - right); carry = left < right; zero = result == 0; }
    if (carry) goto atB66D40;
    if (!carry && !zero) goto atB66D7E;
    if (eax < ebp) goto atB66D40;
atB66D7E:
    ebp = memory<u32>(esp + 0x10);
atB66D82:
    ecx = memory<u32>(esp + 0x1C);
    eax = memory<u32>(ecx + 4);
    if (eax != 0) goto atB66D92;
    eax = game::exe::var::data::data_108FF2C;
atB66D92:
    edx = memory<u32>(esi);
    push(c, eax);
    eax = memory<u32>(edx + 0x30);
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::models::BSP_LuaStateOwner_LoadAndCallChunk + 0xFC);
    ecx = memory<u32>(ebp + 4);
    push(c, eax);
    edx = ebx;
    enter(c, esp, game::exe::fn::other::fn_A6A160, game::exe::fn::models::BSP_LuaStateOwner_LoadAndCallChunk + 0x107);
    ecx = esi + 4;
    push(c, ecx);
    enter(c, esp, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::models::BSP_LuaStateOwner_LoadAndCallChunk + 0x111);
    if (eax != 0) goto atB66DBD;
    edx = memory<u32>(esi);
    eax = memory<u32>(edx);
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::models::BSP_LuaStateOwner_LoadAndCallChunk + 0x11D);
atB66DBD:
    ecx = memory<u32>(ebp + 4);
    push(c, 0xFFFFFFFFu);
    edx = 0;
    enter(c, esp, game::exe::fn::other::fn_A68090, game::exe::fn::models::BSP_LuaStateOwner_LoadAndCallChunk + 0x129);
    push(c, ebx);
    enter(c, esp, game::exe::fn::crt::free, game::exe::fn::models::BSP_LuaStateOwner_LoadAndCallChunk + 0x12F);  // _free_00bf6989
    esp += 4;
    edi = pop(c);
    ebx = pop(c);
atB66DD4:
    esi = pop(c);
    ebp = pop(c);
    esp += 8;
    c.esp = esp + 0xC; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::mission::constructScripts), "auto_script", "LuaStateOwner_Construct", enter_B66BD0},
    {EXE_ROW(fn::script::BSP_LuaStateOwner_ExecuteString), "auto_script", "LuaStateOwner_ExecuteString", enter_B66C60},
    {s32(game::exe::fn::models::BSP_LuaStateOwner_LoadAndCallChunk), "auto_script", "LuaStateOwner_LoadAndCallChunk", enter_B66CA0},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00B66BD0 = &::game::xscriptb66bd0e::enter_B66BD0; extern "C" void k3_00B66BD0(x32::Cpu& c) { k3a_00B66BD0(c); }   // K3 direct target (batch 6: adapter of this module)
