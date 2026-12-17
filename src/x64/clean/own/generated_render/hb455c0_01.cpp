// by hand: fix_scene, 15.12.2026; the judge: proven
#include "hb455c0_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::hb455c0 {
namespace {
// B455C0
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (B10.64 U3), kept below: still called in this file
void enter_B455C0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C);
    u32 &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C);
    u32 &word30 = memory<u32>(entry - 0x30), &word34 = memory<u32>(entry - 0x34);
    word4 = 0xFFFFFFFFu;
    eax = memory<u32>(x32::g_fs);
    word8 = game::exe::fn::eh::BSP_MaterialPass_CopyStateAndAppendBindings;
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word1C = ebx;
    word20 = ebp;
    word24 = esi;
    word28 = edi;
    edi = arg1;
    esi = ecx;
    eax = edi + 0x24;
    word2C = eax;
    ecx = esi + 0x24;
    enter(c, entry - 0x2C, game::exe::fn::render::BSP_MaterialPassPairs_Copy, game::exe::fn::render::BSP_MaterialPass_CopyStateAndAppendBindings + 0x2E);  // MaterialPassPairs_Copy
    ebx = memory<u32>(esi + 0x18);
    ebp = 0;
    if (ebx == ebp) goto atB45610;
    ecx = ebx + 4;
    word2C = ecx;
    enter(c, entry - 0x2C, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::render::BSP_MaterialPass_CopyStateAndAppendBindings + 0x41);
    if (eax != 0) goto atB4560D;
    edx = memory<u32>(ebx);
    eax = memory<u32>(edx);
    ecx = ebx;
    enter(c, entry - 0x28, eax, game::exe::fn::render::BSP_MaterialPass_CopyStateAndAppendBindings + 0x4D);
atB4560D:
    memory<u32>(esi + 0x18) = ebp;
atB45610:
    word2C = 0x14u;
    enter(c, entry - 0x2C, game::exe::fn::crt::newMemory, game::exe::fn::render::BSP_MaterialPass_CopyStateAndAppendBindings + 0x57);  // operator_new_00bf681b
    if (eax == ebp) goto atB4563C;
    memory<u32>(eax) = game::exe::vtable::EffectsCounted;
    memory<u32>(eax + 4) = 1;
    memory<u32>(eax) = game::exe::vtable::RenderStates;
    memory<u32>(eax + 8) = ebp;
    memory<u32>(eax + 0xC) = ebp;
    memory<u32>(eax + 0x10) = ebp;
    goto atB4563E;
atB4563C:
    eax = 0;
atB4563E:
    memory<u32>(esi + 0x18) = eax;
    ecx = memory<u32>(edi + 0x18);
    edx = memory<u32>(ecx + 4);
    ecx += 8;
    word2C = ecx;
    ecx = eax + 8;
    memory<u32>(eax + 4) = edx;
    enter(c, entry - 0x2C, game::exe::fn::render::BSP_MaterialRenderRows_Copy, game::exe::fn::render::BSP_MaterialPass_CopyStateAndAppendBindings + 0x96);  // MaterialRenderRows_Copy
    ebx = memory<u32>(esi + 0x20);
    if (ebx == ebp) goto atB45676;
    eax = ebx + 4;
    word2C = eax;
    enter(c, entry - 0x2C, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::render::BSP_MaterialPass_CopyStateAndAppendBindings + 0xA7);
    if (eax != 0) goto atB45673;
    edx = memory<u32>(ebx);
    eax = memory<u32>(edx);
    ecx = ebx;
    enter(c, entry - 0x28, eax, game::exe::fn::render::BSP_MaterialPass_CopyStateAndAppendBindings + 0xB3);
atB45673:
    memory<u32>(esi + 0x20) = ebp;
atB45676:
    word2C = 0x14u;
    enter(c, entry - 0x2C, game::exe::fn::crt::newMemory, game::exe::fn::render::BSP_MaterialPass_CopyStateAndAppendBindings + 0xBD);  // operator_new_00bf681b
    if (eax == ebp) goto atB456A2;
    memory<u32>(eax) = game::exe::vtable::EffectsCounted;
    memory<u32>(eax + 4) = 1;
    memory<u32>(eax) = game::exe::vtable::SamplerStates;
    memory<u32>(eax + 8) = ebp;
    memory<u32>(eax + 0xC) = ebp;
    memory<u32>(eax + 0x10) = ebp;
    goto atB456A4;
atB456A2:
    eax = 0;
atB456A4:
    memory<u32>(esi + 0x20) = eax;
    ecx = memory<u32>(edi + 0x20);
    edx = memory<u32>(ecx + 4);
    ecx += 8;
    word2C = ecx;
    ecx = eax + 8;
    memory<u32>(eax + 4) = edx;
    enter(c, entry - 0x2C, game::exe::fn::render::BSP_MaterialSamplerRows_Copy, game::exe::fn::render::BSP_MaterialPass_CopyStateAndAppendBindings + 0xFC);  // MaterialSamplerRows_Copy
    ebx = memory<u32>(esi + 0x1C);
    if (ebx == ebp) goto atB456DC;
    eax = ebx + 4;
    word2C = eax;
    enter(c, entry - 0x2C, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::render::BSP_MaterialPass_CopyStateAndAppendBindings + 0x10D);
    if (eax != 0) goto atB456D9;
    edx = memory<u32>(ebx);
    eax = memory<u32>(edx);
    ecx = ebx;
    enter(c, entry - 0x28, eax, game::exe::fn::render::BSP_MaterialPass_CopyStateAndAppendBindings + 0x119);
atB456D9:
    memory<u32>(esi + 0x1C) = ebp;
atB456DC:
    word2C = 0x14u;
    enter(c, entry - 0x2C, game::exe::fn::crt::newMemory, game::exe::fn::render::BSP_MaterialPass_CopyStateAndAppendBindings + 0x123);  // operator_new_00bf681b
    if (eax == ebp) goto atB45708;
    memory<u32>(eax) = game::exe::vtable::EffectsCounted;
    memory<u32>(eax + 4) = 1;
    memory<u32>(eax) = game::exe::vtable::ThirdStates;
    memory<u32>(eax + 8) = ebp;
    memory<u32>(eax + 0xC) = ebp;
    memory<u32>(eax + 0x10) = ebp;
    goto atB4570A;
atB45708:
    eax = 0;
atB4570A:
    memory<u32>(esi + 0x1C) = eax;
    ecx = memory<u32>(edi + 0x1C);
    edx = memory<u32>(ecx + 4);
    ecx += 8;
    word2C = ecx;
    ecx = eax + 8;
    memory<u32>(eax + 4) = edx;
    enter(c, entry - 0x2C, game::exe::fn::render::BSP_MaterialThirdRows_Copy_Provisional, game::exe::fn::render::BSP_MaterialPass_CopyStateAndAppendBindings + 0x162);  // MaterialThirdRows_Copy_Provisional
    ebx = memory<u32>(esi + 0x54);
    eax = memory<u32>(edi + 0x54);
    if (ebx == eax) goto atB45757;
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esi + 0x54) = eax;
    if (zero) goto atB4573D;
    eax += 4;
    word2C = eax;
    enter(c, entry - 0x2C, memory<u32>(game::exe::var::imports::interlockedIncrement), game::exe::fn::render::BSP_MaterialPass_CopyStateAndAppendBindings + 0x17D);
atB4573D:
    if (ebx == ebp) goto atB45757;
    eax = ebx + 4;
    word2C = eax;
    enter(c, entry - 0x2C, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::render::BSP_MaterialPass_CopyStateAndAppendBindings + 0x18B);
    if (eax != 0) goto atB45757;
    edx = memory<u32>(ebx);
    eax = memory<u32>(edx);
    ecx = ebx;
    enter(c, entry - 0x28, eax, game::exe::fn::render::BSP_MaterialPass_CopyStateAndAppendBindings + 0x197);
atB45757:
    ebx = memory<u32>(esi + 0x58);
    eax = memory<u32>(edi + 0x58);
    if (ebx == eax) goto atB4578C;
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esi + 0x58) = eax;
    if (zero) goto atB45772;
    eax += 4;
    word2C = eax;
    enter(c, entry - 0x2C, memory<u32>(game::exe::var::imports::interlockedIncrement), game::exe::fn::render::BSP_MaterialPass_CopyStateAndAppendBindings + 0x1B2);
atB45772:
    if (ebx == ebp) goto atB4578C;
    ecx = ebx + 4;
    word2C = ecx;
    enter(c, entry - 0x2C, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::render::BSP_MaterialPass_CopyStateAndAppendBindings + 0x1C0);
    if (eax != 0) goto atB4578C;
    edx = memory<u32>(ebx);
    eax = memory<u32>(edx);
    ecx = ebx;
    enter(c, entry - 0x28, eax, game::exe::fn::render::BSP_MaterialPass_CopyStateAndAppendBindings + 0x1CC);
atB4578C:
    ebx = memory<u32>(esi + 0x70);
    eax = memory<u32>(edi + 0x70);
    if (ebx == eax) goto atB457C1;
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esi + 0x70) = eax;
    if (zero) goto atB457A7;
    eax += 4;
    word2C = eax;
    enter(c, entry - 0x2C, memory<u32>(game::exe::var::imports::interlockedIncrement), game::exe::fn::render::BSP_MaterialPass_CopyStateAndAppendBindings + 0x1E7);
atB457A7:
    if (ebx == ebp) goto atB457C1;
    ecx = ebx + 4;
    word2C = ecx;
    enter(c, entry - 0x2C, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::render::BSP_MaterialPass_CopyStateAndAppendBindings + 0x1F5);
    if (eax != 0) goto atB457C1;
    edx = memory<u32>(ebx);
    eax = memory<u32>(edx);
    ecx = ebx;
    enter(c, entry - 0x28, eax, game::exe::fn::render::BSP_MaterialPass_CopyStateAndAppendBindings + 0x201);
atB457C1:
    ebx = memory<u32>(esi + 0x74);
    eax = memory<u32>(edi + 0x74);
    if (ebx == eax) goto atB457F6;
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esi + 0x74) = eax;
    if (zero) goto atB457DC;
    eax += 4;
    word2C = eax;
    enter(c, entry - 0x2C, memory<u32>(game::exe::var::imports::interlockedIncrement), game::exe::fn::render::BSP_MaterialPass_CopyStateAndAppendBindings + 0x21C);
atB457DC:
    if (ebx == ebp) goto atB457F6;
    ecx = ebx + 4;
    word2C = ecx;
    enter(c, entry - 0x2C, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::render::BSP_MaterialPass_CopyStateAndAppendBindings + 0x22A);
    if (eax != 0) goto atB457F6;
    edx = memory<u32>(ebx);
    eax = memory<u32>(edx);
    ecx = ebx;
    enter(c, entry - 0x28, eax, game::exe::fn::render::BSP_MaterialPass_CopyStateAndAppendBindings + 0x236);
atB457F6:
    ecx = memory<u32>(edi + 0x78);
    memory<u32>(esi + 0x78) = ecx;
    edx = memory<u32>(edi + 0x7C);
    memory<u32>(esi + 0x7C) = edx;
    { const u32 left = memory<u32>(edi + 0x6C), right = ebp, result = u32(left - right); carry = left < right; zero = result == 0; }
    word18 = ebp;
    if (carry || zero) goto atB45876;
    edi += 0x5Cu;
    edi = edi;
atB45810:
    eax = memory<u32>(edi);
    ebx = memory<u32>(eax + 4);
    ebp = memory<u32>(eax);
    eax += 8;
    word2C = 0x10u;
    word14 = eax;
    enter(c, entry - 0x2C, game::exe::fn::crt::newMemory, game::exe::fn::render::BSP_MaterialPass_CopyStateAndAppendBindings + 0x265);  // operator_new_00bf681b
    word10 = eax;
    { const u32 result = u32(eax); zero = result == 0; }
    word4 = 0;
    if (zero) goto atB45848;
    ecx = word14;
    word2C = ecx;
    word30 = ebx;
    word34 = ebp;
    ecx = eax;
    enter(c, entry - 0x34, game::exe::fn::render::BSP_MaterialPassBinding_Construct, game::exe::fn::render::BSP_MaterialPass_CopyStateAndAppendBindings + 0x286);  // MaterialPassBinding_Construct
    goto atB4584A;
atB45848:
    eax = 0;
atB4584A:
    edx = memory<u32>(esi + 0x6C);
    ecx = arg1;
    memory<u32>(esi + edx * 4 + 0x5C) = eax;
    eax = word18;
    memory<u32>(esi + 0x6C) += 1;
    eax += 1;
    edi += 4;
    { const u32 left = eax, right = memory<u32>(ecx + 0x6C), result = u32(left - right); carry = left < right; }
    word4 = 0xFFFFFFFFu;
    word18 = eax;
    if (carry) goto atB45810;
    edi = ecx;
atB45876:
    edx = memory<u32>(edi + 0x14);
    word2C = edx;
    ecx = esi;
    enter(c, entry - 0x2C, game::exe::fn::render::BSP_MaterialPass_SetEffectOwner, game::exe::fn::render::BSP_MaterialPass_CopyStateAndAppendBindings + 0x2C1);  // MaterialPass_SetEffectOwner
    ecx = wordC;
    edi = word28;
    esi = word24;
    ebp = word20;
    ebx = word1C;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 8; return;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::BSP_MaterialPass_CopyStateAndAppendBindings), "auto_render", "MaterialPass_CopyStateAndAppendBindings", enter_B455C0},
};
extern "C" const x32::Fn k3a_00B455C0 = enter_B455C0; extern "C" void k3_00B455C0(x32::Cpu& c) { k3a_00B455C0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
