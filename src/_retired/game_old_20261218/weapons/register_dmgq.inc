// [dmgq] replace=1: damage of one hit on a unit, 0x8777D0 (thiscall unit, hit record; ret 4; al = 1). The 64-bit helper process is not used here.
#include "../replace/x64/reg_common.inc"
namespace ultra::dmgq {
void GuestHit(x32::Cpu& c) {
    const uint32_t cx = c.ecx, dx = c.edx, ax = c.eax, sp = c.esp;
    if (!ReplaceEntry(reinterpret_cast<void*>(static_cast<uintptr_t>(cx)), x32::m32(sp + 4))) { c.eax = ax; c.ecx = cx; c.edx = dx; c.esp = sp; x32::core_fn(0x8777D0)(c); return; }
    c.eax = (ax & 0xFFFFFF00u) | 1u; c.ecx = cx; c.edx = dx; c.esp = sp + 8;
}
static const bool g_at = (x32::at_install([] { if (IniInt("dmgq", "replace", 0)) Install(); }, 246), true);
}
