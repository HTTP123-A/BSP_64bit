// weapon_thunks5_d.inc - luot 5 nhom d: thunk x86 fn 199..203 (fn >= 192 -> replace_mask_hi3, bit fn-192). CHUA THU TRONG GAME.
extern "C" void __fastcall weapon32_torpedo_goaway_tick_9d0f10(u32 s, u32, u32 dt) { CNT(199); Game32Env e; w5d::torpedo_goaway_tick_9d0f10(e, s, dt); }
extern "C" void __fastcall weapon32_torpedo_aim_tick_9d15f0(u32 s, u32, u32 dt) { CNT(200); Game32Env e; w5d::torpedo_aim_tick_9d15f0(e, s, dt); }
extern "C" u32 __fastcall weapon32_torpedo_construct_states_9d2da0(u32 s, u32, u32 a1, u32 a2) { CNT(201); Game32Env e; return w5d::torpedo_construct_states_9d2da0(e, s, a1, a2); }
extern "C" void __fastcall weapon32_approach_torpedo_update_9d3420(u32 s, u32, u32 dt) { CNT(202); Game32Env e; w5d::approach_torpedo_update_9d3420(e, s, dt); }
extern "C" void __fastcall weapon32_torpedo_attackrun_tick_9d07b0(u32 s, u32, u32 dt) { CNT(203); Game32Env e; w5d::torpedo_attackrun_tick_9d07b0(e, s, dt); }
