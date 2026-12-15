// weapon_thunks5_c.inc - luot 5 nhom c: thunk x86 (DiveBomb, fn 194..198). Include trong weapon_game32.cpp. CHUA THU TRONG GAME.
extern "C" void __fastcall weapon32_dive_flyabove_tick_9c62b0(u32 s, u32, u32) { CNT(194); Game32Env e; w5c::dive_flyabove_tick_9c62b0(e, s); }
extern "C" float __fastcall weapon32_dive_aim_heading_9c4f80(u32 s, u32) { CNT(195); Game32Env e; return w5c::dive_aim_heading_9c4f80(e, s); }
extern "C" void __fastcall weapon32_dive_aimdive_tick_9c58d0(u32 s, u32, u32 dt) { CNT(196); Game32Env e; w5c::dive_aimdive_tick_9c58d0(e, s, F(dt)); }
extern "C" void __fastcall weapon32_dive_approach_update_9c7a80(u32 s, u32, u32 dt, u32 hold) { CNT(197); Game32Env e; w5c::dive_approach_update_9c7a80(e, s, F(dt), hold); }
extern "C" u32 __fastcall weapon32_dive_construct_appr_block_9c73a0(u32 s, u32, u32 a1, u32 a2) { CNT(198); Game32Env e; return w5c::dive_construct_approach_block_9c73a0(e, s, a1, a2); }
