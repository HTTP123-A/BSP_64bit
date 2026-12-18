// weapon_thunks5_h.inc - luot 5 nhom h: thunk x86 fn 236..244 (mask replace_mask_hi3, bit fn - 192). CHUA THU TRONG GAME.
extern "C" u32 __fastcall weapon32_wd_target_still_valid_71edd0(u32 s, u32, u32 t, u32 a2) { CNT(236); Game32Env e; (void)a2; return w5h::wd_target_still_valid_71edd0(e, s, t); }
extern "C" void __fastcall weapon32_wd_internal_clear_primary_720850(u32 s, u32, u32 idx) { CNT(237); Game32Env e; w5h::wd_internal_clear_primary_720850(e, s, idx); }
extern "C" void __fastcall weapon32_wd_apply_game_unit_msg_721a40(u32 s, u32, u32 msg) { CNT(238); Game32Env e; w5h::wd_apply_game_unit_msg_721a40(e, s, msg); }
extern "C" void __fastcall weapon32_gunnery_record_update_862cd0(u32 s, u32) { CNT(239); Game32Env e; w5h::gunnery_record_update_862cd0(e, s); }
extern "C" void __fastcall weapon32_tgun_sync_write_859cc0(u32 s, u32, u32 c) { CNT(240); Game32Env e; w5h::tgun_turn_sync_write_859cc0(e, s, c); }
extern "C" void __fastcall weapon32_arc_routed_step_7f6530(u32 s, u32, u32 y0, u32 p0, u32 y1, u32 p1, u32 oy, u32 op) { CNT(241); Game32Env e; w5h::gun_platform_arc_routed_step_7f6530(e, s, F(y0), F(p0), F(y1), F(p1), oy, op); }
extern "C" void __fastcall weapon32_hit_accuracy_load_lua_836f80(u32 s, u32, u32 lua) { CNT(242); Game32Env e; w5h::hit_accuracy_load_lua_836f80(e, s, lua); }
extern "C" u32 __fastcall weapon32_ammo_record_assign_95cf80(u32 s, u32, u32 src) { CNT(243); Game32Env e; return w5h::ammo_record_assign_95cf80(e, s, src); }
extern "C" u32 __fastcall weapon32_unit_has_weapon_group_9542b0(u32 s, u32, u32 k) { CNT(244); Game32Env e; return w5h::unit_has_weapon_group_9542b0(e, s, k); }
