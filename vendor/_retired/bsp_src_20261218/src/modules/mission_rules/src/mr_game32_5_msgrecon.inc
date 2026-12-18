// luot 5 part msgrecon: x86 entries (fn 117..125). 706160 frame 14E0h (KeyLists 2 x 7D4h, LuaStateOwner 4C8h) -> Game32EnvT<0x1800>.
extern "C" void __fastcall mr32_msg_load_actors_706160(u32 s, u32, u32 full, u32 script, u32 vdirs, u32 index) { MR_ENTER(117); Game32EnvT<0x1800> e; msg_load_actors_706160(e, s, full, script, vdirs, index); }
extern "C" void __fastcall mr32_msg_unload_map_706fc0(u32 s, u32, u32 name, u32 index) { MR_ENTER(118); Game32Env e; msg_unload_map_706fc0(e, s, name, index); }
extern "C" void __fastcall mr32_narrative_entry_dtor_733dc0(u32 s, u32) { MR_ENTER(119); Game32Env e; narrative_entry_dtor_733dc0(e, s); }
extern "C" u32 __fastcall mr32_recon_scope_named_8037d0(u32 s, u32, u32 lm, u32 name) { MR_ENTER(120); Game32Env e; return recon_scope_named_8037d0(e, s, lm, name); }
extern "C" void __fastcall mr32_recon_destroy_slot_805240(u32 s, u32) { MR_ENTER(121); Game32Env e; recon_destroy_slot_805240(e, s); }
extern "C" void __fastcall mr32_recon_group_convoy_805680(u32 s, u32, u32 src, u32 dst) { MR_ENTER(122); Game32Env e; recon_group_convoy_805680(e, s, src, dst); }
extern "C" void __fastcall mr32_recon_publish_rel_805d90(u32, u32, u32 lm, u32 units, u32 /*unused*/) { MR_ENTER(123); Game32Env e; recon_publish_rel_805d90(e, lm, units); }
extern "C" u32 __fastcall mr32_recon_scan_ids_ctor_805f60(u32 s, u32) { MR_ENTER(124); Game32Env e; return recon_scan_ids_ctor_805f60(e, s); }
extern "C" u32 __fastcall mr32_recon_cat_from_name_85bd50(u32 s, u32) { MR_ENTER(125); Game32Env e; return recon_cat_from_name_85bd50(e, s); }
