// xsharedccb620_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedccb620_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedccb620_lc4 {
namespace {
// CCB620
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CCB620(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    ecx = 0xE194E4u;
    enter(c, entry, 0x582580u, 0xCCB62Au);
    memory<u32>(0xE194E8u) = eax;
    memory<u8>(eax + 0x19) = u8(1);
    eax = memory<u32>(0xE194E8u);
    memory<u32>(eax + 4) = eax;
    eax = memory<u32>(0xE194E8u);
    memory<u32>(eax) = eax;
    eax = memory<u32>(0xE194E8u);
    memory<u32>(eax + 8) = eax;
    word4 = 0xCDAAC0u;
    memory<u32>(0xE194ECu) = 0;
    enter(c, entry - 4, 0xBF6FF5u, 0xCCB65Eu);
    ecx = word4;
    c.esp = entry + 4; return;
}

// CCBA80
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CCBA80(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    word4 = 0xCE3A0Cu;
    ecx = 0xE1953Cu;
    enter(c, entry - 4, 0x4C5E60u, 0xCCBA8Fu);  // WideString_ConstructFromCString
    word4 = 0xCDAD10u;
    enter(c, entry - 4, 0xBF6FF5u, 0xCCBA99u);
    ecx = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {0xCCB620, "lanec_shared", "sub_CCB620", enter_CCB620},
    {0xCCBA80, "lanec_shared", "sub_CCBA80", enter_CCBA80},
};
const bool installed = install(rows);
}  // namespace
}
