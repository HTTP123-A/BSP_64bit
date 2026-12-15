// weapon_thunks5_g.inc - luot 5 nhom g: thunk x86 (include trong weapon_game32.cpp). fn 228..235 -> hi3.
extern "C" void __fastcall weapon32_gun_debug_dump_72adc0(u32 s, u32, u32 w) { CNT(228); Game32Env e; w5g::gun_debug_dump_72adc0(e, s, w); }
extern "C" void __fastcall weapon32_gun_setup_desc_72e6d0(u32 s, u32) { CNT(229); Game32Env e; w5g::gun_setup_from_descriptor_72e6d0(e, s); }
extern "C" void __fastcall weapon32_gun_destruct_72d950(u32 s, u32) { CNT(230); Game32Env e; w5g::gun_destruct_72d950(e, s); }
extern "C" void __fastcall weapon32_gun_load_saved_72f060(u32 s, u32) { CNT(231); Game32Env e; w5g::gun_load_saved_state_72f060(e, s); }
// 0x72C170: fastcall that (ecx = unit, edx = lop thiet bi), 5 doi so stack, ret 14h.
extern "C" void __fastcall weapon32_gun_compute_aim_72c170(u32 s, u32 d, u32 ent, u32 pa, u32 pb, u32 spd, u32 a5) {
    CNT(232); Game32Env e; (weapon_guns_clean_enabled ? clean_gun_compute_aim_72c170<Game32Env> : w5g::gun_compute_aim_72c170<Game32Env>)(e, s, d, ent, pa, pb, F(spd), a5);
}
extern "C" void __fastcall weapon32_gunclass_read_lua_7327b0(u32 s, u32, u32 l) { CNT(233); Game32Env e; w5g::gunclass_read_lua_7327b0(e, s, l); }
extern "C" void __fastcall weapon32_gunclass_fire_muzzles_7325a0(u32 s, u32) { CNT(234); Game32Env e; w5g::gunclass_load_fire_muzzles_7325a0(e, s); }
extern "C" void __fastcall weapon32_gunclass_read_bullet_7313e0(u32 s, u32, u32 l) { CNT(235); Game32Env e; w5g::gunclass_read_bullet_7313e0(e, s, l); }
