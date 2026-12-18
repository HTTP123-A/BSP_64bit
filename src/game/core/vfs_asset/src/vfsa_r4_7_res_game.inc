// vfsa_r4_7_res_game.inc - worker 7 (res) x86 entries (luot 4). CHUA THU trong game. One line per entry.
extern "C" u32 __fastcall vfsa32_registry_insert_unique_b1af90(u32 s, u32, u32 a0, u32 a1) { VFSA_ENTER(162); Game32Env e; return w7::registry_insert_unique_b1af90(e, s, a0, a1); }
extern "C" void __fastcall vfsa32_resman_dispatch_items_b7e970(u32 s, u32, u32 a0) { VFSA_ENTER(163); Game32Env e; w7::resman_dispatch_items_b7e970(e, s, a0); }
extern "C" u32 __fastcall vfsa32_find_last_named_718000(u32 s, u32, u32 a0, u32 a1) { VFSA_ENTER(164); Game32Env e; return w7::find_last_named_718000(e, s, a0, a1); }
extern "C" void __fastcall vfsa32_type54_insert_copies_71a760(u32 s, u32, u32 /*a0 unused*/, u32 a1, u32 a2, u32 a3) { VFSA_ENTER(165); Game32Env e; w7::type54_insert_copies_71a760(e, s, a1, a2, a3); }
extern "C" void __fastcall vfsa32_zonedesc_read_item_719080(u32 s, u32, u32 a0) { VFSA_ENTER(167); Game32Env e; w7::zonedesc_read_item_719080(e, s, a0); }
extern "C" u32 __fastcall vfsa32_registry_erase_b19f90(u32 s, u32, u32 a0, u32 a1, u32 a2) { VFSA_ENTER(169); Game32Env e; return w7::registry_erase_b19f90(e, s, a0, a1, a2); }
extern "C" u32 __fastcall vfsa32_zonedesc_singleton_717250(u32, u32) { VFSA_ENTER(170); Game32Env e; return w7::singleton_get(e, ::game::exe::var::zoneDescResourceParser::keptAt, ::game::exe::var::rdata::rdata_CFD7F0, ::game::exe::var::text::dq, ::game::exe::var::rdata::rdata_CFD82C); }
extern "C" void __fastcall vfsa32_resman_dispatch_root_b7f430(u32 s, u32, u32 a0) { VFSA_ENTER(171); Game32Env e; w7::resman_dispatch_root_b7f430(e, s, a0); }
extern "C" void __fastcall vfsa32_gameres_read_points_71b3e0(u32 s, u32, u32 a0) { VFSA_ENTER(172); Game32Env e; w7::gameres_read_points_71b3e0(e, s, a0); }
extern "C" void __fastcall vfsa32_gameres_publish_item_71b710(u32 s, u32, u32 a0, u32 a1) { VFSA_ENTER(173); Game32Env e; w7::gameres_publish_item_71b710(e, s, a0, a1); }
extern "C" u32 __fastcall vfsa32_resinstance_destroy_b89db0(u32 s, u32) { VFSA_ENTER(174); Game32Env e; return w7::resinstance_destroy_b89db0(e, s); }
extern "C" u32 __fastcall vfsa32_gameres_factory_singleton_7175d0(u32, u32) { VFSA_ENTER(175); Game32Env e; return w7::singleton_get(e, ::game::exe::var::data::data_E19B90, ::game::exe::var::rdata::rdata_CFD7F8, ::game::exe::var::text::eq, ::game::exe::var::text::eq_CFD84C); }
extern "C" u32 __fastcall vfsa32_nametree_erase_range_b805d0(u32 s, u32, u32 a0, u32 a1, u32 a2, u32 a3, u32 a4) { VFSA_ENTER(176); Game32Env e; return w7::nametree_erase_range_b805d0(e, s, a0, a1, a2, a3, a4); }
extern "C" u32 __fastcall vfsa32_resman_load_and_cache_b80720(u32 s, u32, u32 a0, u32 a1) { VFSA_ENTER(166); Game32Env e; return w7::resman_load_and_cache_b80720(e, s, a0, a1); }
extern "C" void __fastcall vfsa32_cache_preload_8fafc0(u32 s, u32) { VFSA_ENTER(160); Game32Env e; if (P53) w7::cache_preload_8fafc0<double>(e, s); else w7::cache_preload_8fafc0<float>(e, s); }
extern "C" u32 __fastcall vfsa32_build_node_instance_graph_b891a0(u32 s, u32, u32 a0, u32 /*a1 float, unused*/) { VFSA_ENTER(161); Game32Env e; return w7::build_node_instance_graph_b891a0(e, s, a0); }
extern "C" void __fastcall vfsa32_resman_dump_csv_b811c0(u32 s, u32, u32 a0, u32 a1) { VFSA_ENTER(168); Game32EnvLua e; w7::resman_dump_csv_b811c0(e, s, a0, a1); }
