// the 133 hand-written functions of [physics_port] through phy::dispatch, as the 32-bit stubs call them (phy_game32.cpp: EntryI / EntryF / Reg*)
#include "../replace/x64/reg_common.inc"
namespace ultra::physport {
template <size_t K> void Guest(x32::Cpu& c) {
    const Hook& h = kHooks[K];
    x64::Keep keep(c, h.pop);
    const u32* st = reinterpret_cast<const u32*>(static_cast<uintptr_t>(c.esp + 4));
    u32 a[kPhyMaxArgs] = {}; const u32* args = a;
    switch (h.kind) {
    case PHY_I: case PHY_F: args = st; break;
    case PHY_REG_C48170: a[0] = c.eax; a[1] = c.edx; a[2] = c.esi; break;
    case PHY_REG_C51740: a[0] = c.edx; a[1] = c.ebx; a[2] = st[0]; break;
    case PHY_REG_6F2C30: a[0] = c.edx; a[1] = st[0]; a[2] = st[1]; break;
    case PHY_REG_C35E80: for (int i = 0; i < 6; ++i) a[i] = st[i]; a[6] = c.edx; break;
    }
    if (h.kind == PHY_F) x64::push_st0(c, EntryF(h.va, args, c.ecx));
    else c.eax = EntryI(h.va, args, c.ecx);
}
template <size_t... K> x32::Fn Pick(size_t k, std::index_sequence<K...>) { static const x32::Fn t[] = {&Guest<K>...}; return t[k]; }
x32::Fn GuestOf(size_t k) { return Pick(k, std::make_index_sequence<kN>()); }
static const bool g_at = (x32::at_install([] {
    if (!IniInt("physics_port", "replace", 0)) return;
    Install();
    if (phy::g_phyc_mode == 0) phy::g_phyc_mode = 1;   // x64: always the 10 entries that equal the exe at 24 and 53 bits (ini [physics] phyc=0 is the 32-bit default)
}, 216), true);
}
// dyn_physics: two triplets equal up to rotation, 0xC39040 (eax, edx = the triplets; result eax)
extern "C" int dyn_cyclic_equal(const uint32_t* a, const uint32_t* b);
static void Triplet(x32::Cpu& c) { c.eax = (uint32_t)dyn_cyclic_equal(reinterpret_cast<const uint32_t*>((uintptr_t)c.eax), reinterpret_cast<const uint32_t*>((uintptr_t)c.edx)); c.esp += 4; }
static const bool g_at_triplet = (x32::at_install([] { if (::liftlab::Has(0x00C39040)) ultra::HookFn("dyn_physics triplet", 0xC39040, nullptr, 0, &Triplet); }, 230), true);
