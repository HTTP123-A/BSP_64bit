// vfsa_r4_5_arch_game.inc - round 4 worker 5 (arch) x86 entries (vfsa_r4_5_arch.h). CHUA THU trong game.
// &a0 = address of the exe's by-value stack argument (scratch slot the exe reads into, see vfsa_r4_5_arch.h).
// 970FF0 / 9721C0 take EDX (owner) as the 2nd fastcall register argument. Game32EnvT<0x900>: 250-entry id array.
extern "C" u32 __fastcall vfsa32_voiceline_ctor_5baf30(u32 s, u32, u32 a0) { VFSA_ENTER(120); Game32Env e; return w5::voiceline_ctor_5baf30(e, s, a0); }
extern "C" u32 __fastcall vfsa32_botapproach_land_ctor_9afff0(u32 s, u32, u32 a0, u32 a1) { VFSA_ENTER(121); Game32Env e; const u32 slot = (u32)(uintptr_t)&a0; return P53 ? w5::botapproach_land_ctor_9afff0<double>(e, s, a0, a1, slot) : w5::botapproach_land_ctor_9afff0<float>(e, s, a0, a1, slot); }
extern "C" u32 __fastcall vfsa32_scene_tokenizer_ctor_8d9f20(u32 s, u32, u32 a0, u32 a1) { VFSA_ENTER(122); Game32Env e; return w5::scene_tokenizer_ctor_8d9f20(e, s, a0, a1); }
extern "C" u32 __fastcall vfsa32_warningmgr_save_96dd30(u32 s, u32, u32 a0) { VFSA_ENTER(123); Game32Env e; return w5::warningmgr_save_96dd30(e, s, a0); }
extern "C" u32 __fastcall vfsa32_vehicle_load_common_95bb10(u32 s, u32, u32 a0) { VFSA_ENTER(124); Game32Env e; return w5::vehicle_load_common_95bb10(e, s, a0); }
extern "C" u32 __fastcall vfsa32_pathsource_ref_load_7b3000(u32 s, u32, u32 a0) { VFSA_ENTER(125); Game32Env e; return w5::pathsource_ref_load_7b3000(e, s, a0, (u32)(uintptr_t)&a0); }
extern "C" u32 __fastcall vfsa32_load_string_set_970ff0(u32 s, u32 edx, u32 a0, u32 a1) { VFSA_ENTER(126); Game32EnvT<0x900> e; return w5::load_string_set_970ff0(e, s, edx, a0, a1); }
extern "C" u32 __fastcall vfsa32_dialog_command_create_44be50(u32 s, u32) { VFSA_ENTER(127); Game32Env e; return w5::dialog_command_create_44be50(e, s); }
extern "C" u32 __fastcall vfsa32_recon_detection_read_804f10(u32 s, u32, u32 a0) { VFSA_ENTER(128); Game32Env e; return w5::recon_detection_read_804f10(e, s, a0, (u32)(uintptr_t)&a0); }
extern "C" u32 __fastcall vfsa32_warning_save_96cf10(u32 s, u32, u32 a0) { VFSA_ENTER(129); Game32Env e; return w5::warning_save_96cf10(e, s, a0); }
extern "C" u32 __fastcall vfsa32_world_read_904f70(u32 s, u32, u32 a0) { VFSA_ENTER(131); Game32Env e; return w5::world_read_904f70(e, s, a0); }
extern "C" void __fastcall vfsa32_stationaries_read_84f080(u32 s, u32) { VFSA_ENTER(132); Game32Env e; if (P53) w5::stationaries_read_84f080<double>(e, s); else w5::stationaries_read_84f080<float>(e, s); }
extern "C" u32 __fastcall vfsa32_load_entity_set_9721c0(u32 s, u32 edx, u32 a0, u32 a1) { VFSA_ENTER(133); Game32EnvT<0x900> e; return w5::load_entity_set_9721c0(e, s, edx, a0, a1); }
extern "C" u32 __fastcall vfsa32_warning_load_9768f0(u32 s, u32, u32 a0) { VFSA_ENTER(134); Game32Env e; return w5::warning_load_9768f0(e, s, a0, (u32)(uintptr_t)&a0); }
extern "C" u32 __fastcall vfsa32_matrix_interp_read_903c60(u32 s, u32, u32 a0) { VFSA_ENTER(135); Game32Env e; return w5::matrix_interp_read_903c60(e, s, a0); }
extern "C" u32 __fastcall vfsa32_recon_warning_save_96d3e0(u32 s, u32, u32 a0) { VFSA_ENTER(136); Game32Env e; return w5::recon_warning_save_96d3e0(e, s, a0); }
extern "C" u32 __fastcall vfsa32_stringlist_warning_load_97b4d0(u32 s, u32, u32 a0) { VFSA_ENTER(137); Game32Env e; return w5::stringlist_warning_load_97b4d0(e, s, a0); }
extern "C" u32 __fastcall vfsa32_botapproach_dogfight_ctor_9a6d40(u32 s, u32, u32 a0, u32 a1) { VFSA_ENTER(138); Game32Env e; const u32 slot = (u32)(uintptr_t)&a0; return P53 ? w5::botapproach_dogfight_ctor_9a6d40<double>(e, s, a0, a1, slot) : w5::botapproach_dogfight_ctor_9a6d40<float>(e, s, a0, a1, slot); }
