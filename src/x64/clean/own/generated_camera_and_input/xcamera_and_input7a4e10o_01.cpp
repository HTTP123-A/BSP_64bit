// xcamera_and_input7a4e10o_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xcamera_and_input7a4e10o_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xcamera_and_input7a4e10o {
namespace {
// 7A4E10
// to be polished: plain form, because: plain form asked for
void enter_7A4E10(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word18 = memory<u32>(entry - 0x18), &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28);
    u32 &word2C = memory<u32>(entry - 0x2C), &word3C = memory<u32>(entry - 0x3C), &word40 = memory<u32>(entry - 0x40), &word44 = memory<u32>(entry - 0x44);
    u32 &word48 = memory<u32>(entry - 0x48), &word4C = memory<u32>(entry - 0x4C), &word50 = memory<u32>(entry - 0x50), &word54 = memory<u32>(entry - 0x54);
    eax = memory<u32>(x32::g_fs);
    edx = arg1;
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::fn_7A4E10;
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word3C = ebx;
    word40 = esi;
    esi = ecx;
    ecx = memory<u32>(esi + 4);
    eax = memory<u32>(ecx + 4);
    ebx = 0;
    { const u8 left = memory<u8>(eax + 0x21), right = u8(ebx), result = u8(left - right); zero = result == 0; }
    word44 = edi;
    if (!zero) goto at7A4E53;
    edi = memory<u32>(edx);
at7A4E40:
    if (memory<u32>(eax + 0xC) >= edi) goto at7A4E4A;
    eax = memory<u32>(eax + 8);
    goto at7A4E4E;
at7A4E4A:
    ecx = eax;
    eax = memory<u32>(eax);
at7A4E4E:
    if (memory<u8>(eax + 0x21) == u8(ebx)) goto at7A4E40;
at7A4E53:
    { const u32 left = ecx, right = memory<u32>(esi + 4), result = u32(left - right); zero = result == 0; }
    edi = ecx;
    if (zero) goto at7A4E61;
    eax = memory<u32>(edx);
    if (eax >= memory<u32>(ecx + 0xC)) goto at7A4EC4;
at7A4E61:
    word2C = ebx;
    word28 = ebx;
    word24 = ebx;
    ecx = memory<u32>(edx);
    edx = entry - 0x30;
    word20 = ecx;
    word48 = edx;
    ecx = entry - 0x1C;
    word4 = ebx;
    enter(c, entry - 0x48, game::exe::fn::menu::copyLineCall, game::exe::fn::camera_and_input::fn_7A4E10 + 0x75);
    eax = entry - 0x20;
    word48 = eax;
    word4C = edi;
    word50 = esi;
    ecx = entry - 0x38;
    word54 = ecx;
    ecx = esi;
    part<u8>(word4, 0) = u8(1);
    enter(c, entry - 0x54, game::exe::fn::other::fn_7A4C50, game::exe::fn::camera_and_input::fn_7A4E10 + 0x8D);
    esi = memory<u32>(eax);
    edi = memory<u32>(eax + 4);
    eax = word18;
    if (eax == ebx) goto at7A4EB3;
    word48 = eax;
    enter(c, entry - 0x48, game::exe::fn::ship::deleteSlot, game::exe::fn::camera_and_input::fn_7A4E10 + 0xA0);  // _free
at7A4EB3:
    eax = word2C;
    if (eax == ebx) goto at7A4EC4;
    word48 = eax;
    enter(c, entry - 0x48, game::exe::fn::ship::deleteSlot, game::exe::fn::camera_and_input::fn_7A4E10 + 0xB1);  // _free
at7A4EC4:
    if (esi != ebx) goto at7A4ECD;
    enter(c, entry - 0x44, game::exe::fn::crt::invalidParameter, game::exe::fn::camera_and_input::fn_7A4E10 + 0xBD);  // LIBCRT_unmatched_00bf6713
at7A4ECD:
    if (edi != memory<u32>(esi + 4)) goto at7A4ED7;
    enter(c, entry - 0x44, game::exe::fn::crt::invalidParameter, game::exe::fn::camera_and_input::fn_7A4E10 + 0xC7);  // LIBCRT_unmatched_00bf6713
at7A4ED7:
    ecx = wordC;
    eax = edi + 0x10;
    edi = word44;
    esi = word40;
    ebx = word3C;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 8; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::camera_and_input::fn_7A4E10), "auto_camera_and_input", "sub_7A4E10", enter_7A4E10},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_007A4E10 = &::game::xcamera_and_input7a4e10o::enter_7A4E10; extern "C" void k3_007A4E10(x32::Cpu& c) { k3a_007A4E10(c); }   // K3 direct target (batch 6: adapter of this module)
