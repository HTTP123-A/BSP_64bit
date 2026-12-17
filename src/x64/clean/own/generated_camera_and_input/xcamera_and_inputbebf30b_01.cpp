// xcamera_and_inputbebf30b_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xcamera_and_inputbebf30b_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xcamera_and_inputbebf30b {
namespace {
// BEBF30
// to be polished: plain form, because: plain form asked for
void enter_BEBF30(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    eax = arg1;
    word4 = esi;
    eax = eax << 5;
    word8 = edi;
    esi = eax + ecx + 4;
    edi = 8;
atBEBF42:
    ecx = memory<u32>(esi);
    if (ecx == 0) goto atBEBF57;
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 4);
    wordC = 1;
    enter(c, entry - 0xC, eax, game::exe::fn::weapons::BSP_InputBackend_DeleteDeviceClass_Provisional + 0x21);
    memory<u32>(esi) = 0;
atBEBF57:
    esi += 4;
    edi -= 1;
    if (edi != 0) goto atBEBF42;
    edi = word8;
    esi = word4;
    c.esp = entry + 8; return;
}

// BEE8C0
// to be polished: plain form, because: plain form asked for
void enter_BEE8C0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    setLow(eax, memory<u8>(ecx + 0x803));
    memory<u8>(ecx + 0x802) = u8(u8(eax));
    memory<u8>(ecx + 0x804) = u8(0);
    { leaveTo(c, entry, game::exe::fn::hud::BSP_TextScanner_PeekByte); return; }  // TextScanner_PeekByte
}

x32::Rep rows[] = {
    {s32(game::exe::fn::weapons::BSP_InputBackend_DeleteDeviceClass_Provisional), "auto_camera_and_input", "InputBackend_DeleteDeviceClass_Provisional", enter_BEBF30},
    {s32(game::exe::fn::hud::BSP_TextScanner_AdvanceByte), "auto_camera_and_input", "TextScanner_AdvanceByte", enter_BEE8C0},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00BEBF30 = &::game::xcamera_and_inputbebf30b::enter_BEBF30; extern "C" void k3_00BEBF30(x32::Cpu& c) { k3a_00BEBF30(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00BEE8C0 = &::game::xcamera_and_inputbebf30b::enter_BEE8C0; extern "C" void k3_00BEE8C0(x32::Cpu& c) { k3a_00BEE8C0(c); }   // K3 direct target (batch 6: adapter of this module)
