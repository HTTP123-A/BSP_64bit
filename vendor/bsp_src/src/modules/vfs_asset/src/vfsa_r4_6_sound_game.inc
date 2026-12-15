// vfsa_r4_6_sound_game.inc - luot 4 worker 6 (sound) x86 entries. CHUA THU trong game. One line per entry (run_vfsa --abi).
extern "C" void __fastcall vfsa32_sound_stream_update_a874d0(u32 s, u32, u32 dt) { VFSA_ENTER(140); Game32Env e; if (P53) w6::sound_stream_update_a874d0<double>(e, s, dt); else w6::sound_stream_update_a874d0<float>(e, s, dt); }
extern "C" void __fastcall vfsa32_sound_load_fsb_bank_a823f0(u32 s, u32, u32 cfg) { VFSA_ENTER(141); Game32Env e; if (P53) w6::sound_load_fsb_bank_a823f0<double>(e, s, cfg); else w6::sound_load_fsb_bank_a823f0<float>(e, s, cfg); }
extern "C" u32 __fastcall vfsa32_sound_resource_construct_a83450(u32 s, u32, u32 name, u32 cfg) { VFSA_ENTER(142); Game32Env e; return w6::sound_resource_construct_a83450(e, s, name, cfg); }
extern "C" void __fastcall vfsa32_dialog_manager_destroy_a78fb0(u32 s, u32) { VFSA_ENTER(143); Game32Env e; w6::dialog_manager_destroy_a78fb0(e, s); }
extern "C" void __fastcall vfsa32_profile_commit_content_7fae70(u32 s, u32) { VFSA_ENTER(145); Game32EnvLua e; w6::profile_commit_content_7fae70(e, s); }
extern "C" u32 __fastcall vfsa32_sound_resource_create_a835b0(u32 /*ecx unused*/, u32, u32 name, u32 cfg) { VFSA_ENTER(146); Game32Env e; return w6::sound_resource_create_a835b0(e, name, cfg); }
extern "C" void __fastcall vfsa32_sound_stream_stop_a86bf0(u32 s, u32) { VFSA_ENTER(148); Game32Env e; w6::sound_stream_stop_a86bf0(e, s); }
extern "C" void __fastcall vfsa32_profile_grant_bonus_7fc9f0(u32 s, u32, u32 name, u32 a, u32 b, u32 v) { VFSA_ENTER(150); Game32Env e; w6::profile_grant_bonus_7fc9f0(e, s, name, a, b, v); }
extern "C" u32 __fastcall vfsa32_sound_resolve_name_a82ea0(u32 /*ecx unused*/, u32, u32 out, u32 name, u32 /*unused, ret 0Ch*/) { VFSA_ENTER(151); Game32Env e; return w6::sound_resolve_name_a82ea0(e, out, name); }
extern "C" void __fastcall vfsa32_dialog_table_parse_a87060(u32 s, u32, u32 path) { VFSA_ENTER(152); Game32Env e; w6::dialog_table_parse_a87060(e, s, path); }
extern "C" void __fastcall vfsa32_sound_stream_destroy_a87390(u32 s, u32) { VFSA_ENTER(153); Game32Env e; w6::sound_stream_destroy_a87390(e, s); }
extern "C" void __fastcall vfsa32_gui_load_resources_aa5e20(u32 s, u32) { VFSA_ENTER(147); Game32Env e; w6::gui_load_resources_aa5e20(e, s); }
extern "C" void __fastcall vfsa32_profile_complete_read_7fefe0(u32 /*ecx unused*/, u32) { VFSA_ENTER(154); Game32Env e; w6::profile_complete_read_7fefe0(e); }
extern "C" u32 __fastcall vfsa32_water_tracer_init_badc70(u32 s, u32, u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11, u32 a12, u32 a13, u32 a14, u32 a15, u32 a16) { VFSA_ENTER(155); Game32Env e; const u32 a[17] = {a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16}; return P53 ? w6::water_tracer_init_badc70<double>(e, s, a) : w6::water_tracer_init_badc70<float>(e, s, a); }
extern "C" void __fastcall vfsa32_profile_collect_ids_7fb520(u32 s, u32, u32 out) { VFSA_ENTER(156); Game32Env e; w6::profile_collect_ids_7fb520(e, s, out); }
