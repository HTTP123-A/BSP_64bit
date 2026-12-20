// xsound5b81b0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsound5b81b0e_calls.h"
#include "../auto/plain_support.h"
#include "own/auto/checked_iterators.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xsound5b81b0e {
namespace {
// 5B81B0
Object_2* function_5B81B0(Object_1* self, Object_2* object, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    checked::checkIteratorOwner(arg2, arg4);
    if (arg3 != arg5) self->field_8 = exe::function_5B6F00(arg5, self->field_8, arg3);
    object->field_4 = arg3;
    object->field_0 = arg2;
    return object;
}

// 5B82C0
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list); moved to tools/_retired/laneF_gen
void enter_5B82C0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const Fpu fpu{c};
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C);
    word4 = ebx;
    ebx = memory<u32>(game::exe::var::imports::interlockedIncrement);
    word8 = ebp;
    ebp = arg1;
    eax = memory<u32>(ebp);
    wordC = esi;
    esi = ecx;
    memory<u32>(esi) = eax;
    eax = memory<u32>(ebp + 4);
    word10 = edi;
    edi = memory<u32>(esi + 4);
    if (edi == eax) goto at5B8306;
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esi + 4) = eax;
    if (zero) goto at5B82EC;
    eax += 4;
    word14 = eax;
    enter(c, entry - 0x14, ebx, game::exe::fn::sound::BSP_VoiceSlot_Assign + 0x2C);
at5B82EC:
    if (edi == 0) goto at5B8306;
    ecx = edi + 4;
    word14 = ecx;
    enter(c, entry - 0x14, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::sound::BSP_VoiceSlot_Assign + 0x3A);
    if (eax != 0) goto at5B8306;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx);
    ecx = edi;
    enter(c, entry - 0x10, eax, game::exe::fn::sound::BSP_VoiceSlot_Assign + 0x46);
at5B8306:
    eax = memory<u32>(ebp + 8);
    edi = memory<u32>(esi + 8);
    if (edi == eax) goto at5B8337;
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esi + 8) = eax;
    if (zero) goto at5B831D;
    eax += 4;
    word14 = eax;
    enter(c, entry - 0x14, ebx, game::exe::fn::sound::BSP_VoiceSlot_Assign + 0x5D);
at5B831D:
    if (edi == 0) goto at5B8337;
    ecx = edi + 4;
    word14 = ecx;
    enter(c, entry - 0x14, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::sound::BSP_VoiceSlot_Assign + 0x6B);
    if (eax != 0) goto at5B8337;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx);
    ecx = edi;
    enter(c, entry - 0x10, eax, game::exe::fn::sound::BSP_VoiceSlot_Assign + 0x77);
at5B8337:
    edi = ebp + 0xC;
    ebx = esi + 0xC;
    if (ebx == edi) goto at5B8365;
    ecx = memory<u32>(edi);
    word14 = 1;
    word18 = ecx;
    ecx = ebx;
    enter(c, entry - 0x18, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::sound::BSP_VoiceSlot_Assign + 0x8D);  // NativeString_Resize
    if (memory<u32>(edi) == 0) goto at5B8365;
    edx = memory<u32>(ebx);
    eax = memory<u32>(edi + 4);
    ecx = memory<u32>(ebx + 4);
    word14 = edx;
    word18 = eax;
    word1C = ecx;
    enter(c, entry - 0x1C, game::exe::fn::other::memcpy, game::exe::fn::sound::BSP_VoiceSlot_Assign + 0xA2);  // _memcpy
at5B8365:
    fpu.push(memory<float>(ebp + 0x14));
    edi = word10;
    memory<float>(esi + 0x14) = float(fpu.pop());
    eax = esi;
    esi = wordC;
    ebp = word8;
    ebx = word4;
    c.esp = entry + 8; return;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::sound::fn_5B81B0), "auto_sound", "function_5B81B0", GAME_MEMBER(function_5B81B0)},
    {EXE_ROW(fn::sound::BSP_VoiceSlot_Assign), "auto_sound", "VoiceSlot_Assign", enter_5B82C0},
};
extern "C" const x32::Fn k3a_005B81B0 = GAME_MEMBER(function_5B81B0); extern "C" void k3_005B81B0(x32::Cpu& c) { k3a_005B81B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005B82C0 = enter_5B82C0; extern "C" void k3_005B82C0(x32::Cpu& c) { k3a_005B82C0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
