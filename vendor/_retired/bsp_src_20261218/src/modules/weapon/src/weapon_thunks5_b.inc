// weapon_thunks5_b.inc - luot 5 nhom b: thunk x86 (LevelBomb, Ai accuracy, AvoidGunfire; fn 185..193). Include trong weapon_game32.cpp. CHUA THU TRONG GAME.
extern "C" void __fastcall weapon32_lb_aim_tick_9b5c80(u32 s, u32, u32 dt) { CNT(185); Game32Env e; w5b::lb_aim_tick_9b5c80(e, s, F(dt)); }
extern "C" void __fastcall weapon32_lb_approach_update_9b7c90(u32 s, u32, u32 dt) { CNT(186); Game32Env e; w5b::lb_approach_update_9b7c90(e, s, F(dt)); }
extern "C" void __fastcall weapon32_lb_moveto_tick_9b6d20(u32 s, u32, u32 dt) { CNT(187); Game32Env e; w5b::lb_moveto_tick_9b6d20(e, s, F(dt)); }
extern "C" u32 __fastcall weapon32_lb_ctor_stream_9b4690(u32 s, u32, u32 a1, u32 ar) { CNT(188); Game32Env e; return w5b::lb_approach_ctor_stream_9b4690(e, s, a1, ar); }
extern "C" void __fastcall weapon32_lb_attackrun_tick_9b4d00(u32 s, u32, u32 dt) { CNT(189); Game32Env e; w5b::lb_attackrun_tick_9b4d00(e, s, F(dt)); }
extern "C" void __fastcall weapon32_lb_goaway_tick_9b5760(u32 s, u32, u32 dt) { CNT(190); Game32Env e; w5b::lb_goaway_tick_9b5760(e, s, F(dt)); }
extern "C" void __fastcall weapon32_lb_approach_save_9b84e0(u32 s, u32, u32 w) { CNT(191); Game32Env e; w5b::lb_approach_save_9b84e0(e, s, w); }
extern "C" float __fastcall weapon32_ai_bullet_accuracy_9fe270(u32 c, u32 d, u32 a1) { CNT(192); Game32Env e; return w5b::ai_bullet_accuracy_9fe270(e, c, d, a1); }
extern "C" void __fastcall weapon32_pilot_avoid_gunfire_99ec40(u32 s, u32) { CNT(193); Game32Env e; w5b::pilot_avoid_gunfire_99ec40(e, s); }
