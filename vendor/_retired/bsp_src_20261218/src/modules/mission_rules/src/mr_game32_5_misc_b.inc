// luot 5 part misc_b: x86 entries
extern "C" void __fastcall mr32_mb_sites_rebuild_66e3c0(u32 side, u32 src, u32 out, u32 cls, u32 a2) { MR_ENTER(155); Game32Env e; mb_sites_rebuild_66e3c0(e, side, src, out, cls, a2); }
extern "C" void __fastcall mr32_mb_sites_collect_66e510(u32 side, u32 out, u32 a0) { MR_ENTER(156); Game32Env e; mb_sites_collect_66e510(e, side, out, a0); }
extern "C" u32 __fastcall mr32_mb_squad_size_84cf80(u32 s, u32, u32 a) { MR_ENTER(157); Game32Env e; return mb_squad_size_84cf80(e, s, a); }
extern "C" void __fastcall mr32_mb_cfg_vectors_destroy_431210(u32 s, u32) { MR_ENTER(158); Game32Env e; mb_cfg_vectors_destroy_431210(e, s); }
extern "C" void __fastcall mr32_mb_dialog_cmd_write_44c220(u32 s, u32, u32 st) { MR_ENTER(159); Game32Env e; mb_dialog_cmd_write_44c220(e, s, st); }
extern "C" u32 __fastcall mr32_mb_pa_ctor_49c000(u32 s, u32, u32 a0, u32 pos, u32 ofs, u32 tbl) { MR_ENTER(160); Game32Env e; return mb_pa_ctor_49c000(e, s, a0, pos, ofs, tbl); }
extern "C" u32 __fastcall mr32_mb_pick_weighted_4ab9a0(u32 s, u32) { MR_ENTER(161); Game32Env e; return mb_pick_weighted_4ab9a0(e, s); }
extern "C" void __fastcall mr32_mb_participant_dtor_4cb2f0(u32 s, u32) { MR_ENTER(162); Game32Env e; mb_participant_dtor_4cb2f0(e, s); }
extern "C" u32 __fastcall mr32_mb_spawnpoint_unregister_4f1940(u32 s, u32) { MR_ENTER(163); Game32Env e; return mb_spawnpoint_unregister_4f1940(e, s); }
extern "C" void __fastcall mr32_mb_proximity_dtor_750090(u32 s, u32) { MR_ENTER(164); Game32Env e; mb_proximity_dtor_750090(e, s); }
extern "C" u32 __fastcall mr32_mb_repairzone_create_809880(u32 owner, u32 a, u32 props) { MR_ENTER(165); Game32Env e; return mb_repairzone_create_809880(e, owner, a, props); }
extern "C" void __fastcall mr32_mb_score_sync_apply_91c650(u32 s, u32) { MR_ENTER(166); Game32Env e; mb_score_sync_apply_91c650(e, s); }
extern "C" u32 __fastcall mr32_mb_class_entry_new_958e90(u32, u32, u32 a0, u32 a1, u32 a2) { MR_ENTER(167); Game32Env e; return mb_class_entry_new_958e90(e, a0, a1, a2); }
// 73C3B0: frame 11070h like the exe (MSVC inserts __chkstk for this entry). Site row commented out in
// mr_sites5_misc_b.inc until the harness can hold the frame (STACK_SIZE / LOCALS_SIZE, see HOOK_NOTES misc_b).
extern "C" void __fastcall mr32_mb_probe_hw_73c3b0(u32, u32) { MR_ENTER(168); Game32EnvT<0x11100> e; mb_probe_hw_73c3b0(e); }
