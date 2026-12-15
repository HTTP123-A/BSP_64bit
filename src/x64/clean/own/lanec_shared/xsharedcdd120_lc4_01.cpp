// xsharedcdd120_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcdd120_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcdd120_lc4 {
namespace {
// CDD120
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CDD120(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    ecx = 0xE19ACCu;
    { leaveTo(c, entry, 0x7087F0u); return; }  // FishSchoolPool_Destruct
}

// CDD170
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CDD170(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    ecx = 0xE19B14u;
    { leaveTo(c, entry, 0x70AF40u); return; }  // FlagPool_Destruct
}

x32::Rep rows[] = {
    {0xCDD120, "lanec_shared", "sub_CDD120", enter_CDD120},
    {0xCDD170, "lanec_shared", "sub_CDD170", enter_CDD170},
};
const bool installed = install(rows);
}  // namespace
}
