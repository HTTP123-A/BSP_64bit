// weapon_thunks5_a.inc - luot 5 nhom a: thunk x86 fn 174..184 (include trong weapon_game32.cpp). CHUA THU TRONG GAME.
extern "C" void __fastcall weapon32_bomber_view_ensure_cam_5198f0(u32 s, u32) { CNT(174); Game32Env e; w5a::bomber_view_ensure_camera_5198f0(e, s); }
extern "C" void __fastcall weapon32_hud_support_sync_cursor_65efa0(u32 s, u32) { CNT(175); Game32Env e; w5a::hud_support_sync_weapon_cursor_65efa0(e, s); }
extern "C" void __fastcall weapon32_hud_wg_update_5484f0(u32 s, u32) { CNT(176); Game32Env e; w5a::hud_wg_update_5484f0(e, s); }
extern "C" void __fastcall weapon32_hud_wg_layout_546a20(u32 s, u32) { CNT(177); Game32Env e; w5a::hud_wg_layout_546a20(e, s); }
extern "C" u32 __stdcall weapon32_hud_payload_icon_frame_653200(u32 o) { CNT(178); Game32Env e; return w5a::hud_payload_icon_frame_653200(e, o); }
extern "C" void __fastcall weapon32_award_weapon_hints_6926f0(u32 s, u32) { CNT(179); Game32Env e; w5a::award_update_weapon_hints_6926f0(e, s); }
extern "C" void __fastcall weapon32_torpedo_view_cam_step_430020(u32 s, u32, u32 dt) { CNT(180); Game32Env e; w5a::torpedo_view_cam_step_430020(e, s, F(dt)); }
extern "C" void __fastcall weapon32_bomb_view_cam_step_430da0(u32 s, u32, u32 dt) { CNT(181); Game32Env e; w5a::bomb_view_cam_step_430da0(e, s, F(dt)); }
extern "C" void __fastcall weapon32_bomb_view_cam_velocity_430970(u32 s, u32, u32 a) { CNT(182); Game32Env e; w5a::bomb_view_cam_update_velocity_430970(e, s, a); }
extern "C" void __fastcall weapon32_game_enter_frontend_4e4000(u32 s, u32) { CNT(183); Game32Env e; w5a::game_enter_frontend_shell_4e4000(e, s); }
extern "C" void __fastcall weapon32_devclass_clear_lua_tables_4423a0(u32, u32) { CNT(184); Game32Env e; w5a::devclass_clear_lua_tables_4423a0(e); }
