// luot 5 part misc_a: x86 entries
extern "C" u32 __fastcall mr32_ma_variant_ctor_string_884fc0(u32 s, u32, u32 src) { MR_ENTER(139); Game32Env e; return ma_variant_ctor_string_884fc0(e, s, src); }
extern "C" void __fastcall mr32_ma_variant_store_885a70(u32 s, u32, u32 key, u32 table) { MR_ENTER(140); Game32EnvT<0x1000> e; ma_variant_store_885a70(e, s, key, table); }
extern "C" u32 __fastcall mr32_ma_variant_ctor_map_886840(u32 s, u32, u32 src) { MR_ENTER(141); Game32Env e; return ma_variant_ctor_map_886840(e, s, src); }
extern "C" u32 __fastcall mr32_ma_position_msg_ctor_888f30(u32 s, u32, u32 pos, u32 f, u32 d) { MR_ENTER(142); Game32Env e; return ma_position_msg_ctor_888f30(e, s, pos, f, d); }
extern "C" u32 __fastcall mr32_ma_race_find_7ffb50(u32 s, u32) { MR_ENTER(143); Game32Env e; return ma_race_find_7ffb50(e, s); }
extern "C" void __fastcall mr32_ma_race_config_load_800160(u32, u32) { MR_ENTER(144); Game32EnvT<0x600> e; ma_race_config_load_800160(e); }
extern "C" void __fastcall mr32_ma_settings_dtor_83b120(u32 s, u32) { MR_ENTER(145); Game32Env e; ma_settings_dtor_83b120(e, s); }
extern "C" void __fastcall mr32_ma_settings_destroy_8d78d0(u32 s, u32) { MR_ENTER(146); Game32Env e; ma_settings_destroy_8d78d0(e, s); }
extern "C" void __fastcall mr32_ma_settings_destroy_static_cdeec0(u32, u32) { MR_ENTER(147); Game32Env e; ma_settings_destroy_static_cdeec0(e); }
extern "C" u32 __fastcall mr32_ma_dialog_record_ctor_a77f80(u32 s, u32) { MR_ENTER(148); Game32Env e; return ma_dialog_record_ctor_a77f80(e, s); }
