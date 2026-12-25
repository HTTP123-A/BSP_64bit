// [vdclass] replace=1: 0x443090 builds a device class from the Lua table (ecx = id, dl = add a reference; result eax, no stack arguments).
#include "x64/reg_common.inc"
#include "own/shared/stock.h"
namespace ultra::vdc64 {                                                  // the 64-bit helper process of the 32-bit game: not needed, the plan is made here
void Init() {} bool On() { return false; } void Report() {} void Counters(long long& a, long long& b) { a = b = 0; }
bool Plan(const std::vector<uint8_t>&, int32_t, bool, bool, int&, std::string&, std::vector<uint8_t>&) { return false; }
}
namespace ultra::vdclass {
void GuestResolve(x32::Cpu& c) {
    struct { uint8_t save[kSave]; Regs r; } s;                           // what the 32-bit entry saved; only these words are read
    memset(&s, 0, sizeof s); memcpy(s.save + 128, &c.cw, 2);
    s.r.ecx = c.ecx; s.r.edx = c.edx; s.r.eax = c.eax;
    const uint32_t sp = c.esp, cx = c.ecx, dx = c.edx, ax = c.eax;
    vdr_EntryC(&s.r);
    c.esp = sp; c.ecx = cx; c.edx = dx;
    if (s.r.word == uint32_t(uintptr_t(g_tramp))) { c.eax = ax; stock_00443090(c); return; }
    c.eax = s.r.eax; c.esp = sp + 4;
}
static const bool g_at = (x32::at_install([] { if (IniInt("vdclass", "enabled", 0) && IniInt("vdclass", "replace", 0)) InstallReplace(); }, 245), true);
}
