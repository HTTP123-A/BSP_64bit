// weapon_thunks5_f.inc - luot 5 nhom f: thunk x86 fn 217..227 (include trong weapon_game32.cpp). CHUA THU TRONG GAME.
extern "C" void __fastcall weapon32_bullet_cls_read_lua_6e8770(u32 s, u32, u32 l) { CNT(217); Game32Env e; w5f::bullet_class_read_lua_6e8770(e, s, l); }
extern "C" void __fastcall weapon32_bullet_cls_destruct_6e9e80(u32 s, u32) { CNT(218); Game32Env e; w5f::bullet_class_destruct_6e9e80(e, s); }
extern "C" void __fastcall weapon32_bulletbase_read_state_6e7850(u32 s, u32, u32 r) { CNT(219); Game32Env e; w5f::bulletbase_read_state_6e7850(e, s, r); }
extern "C" void __fastcall weapon32_bulletbase_write_state_6e6e80(u32 s, u32, u32 w) { CNT(220); Game32Env e; w5f::bulletbase_write_state_6e6e80(e, s, w); }
extern "C" void __fastcall weapon32_bomb_proj_activate_6e2e10(u32 s, u32) { CNT(221); Game32Env e; w5f::bomb_projectile_activate_6e2e10(e, s); }
extern "C" void __fastcall weapon32_mbomb_plat_drop_6e4d50(u32 s, u32, u32 a1, u32 a2, u32 a3) { CNT(222); Game32Env e; w5f::mbomb_platform_drop_6e4d50(e, s, a1, a2, a3); }
extern "C" void __fastcall weapon32_mbomb_plat_tick_6e56f0(u32 s, u32, u32 dt) { CNT(223); Game32Env e; w5f::mbomb_platform_tick_6e56f0(e, s, dt); }
extern "C" void __fastcall weapon32_bombrack_drop_cone_6e1f00(u32 s, u32, u32 sc, u32 v) { CNT(224); Game32Env e; w5f::bombrack_drop_cone_6e1f00(e, s, sc, v); }
extern "C" void __fastcall weapon32_torpedo_proj_activate_857780(u32 s, u32) { CNT(225); Game32Env e; w5f::torpedo_projectile_activate_857780(e, s); }
extern "C" void __fastcall weapon32_convex_read_payload_6fad70(u32 s, u32, u32 nd) { CNT(226); Game32Env e; w5f::convex_read_payload_6fad70(e, s, nd); }
extern "C" u32 __fastcall weapon32_mst_ring_muzzle_6fe160(u32 s, u32, u32 o, u32 p) { CNT(227); Game32Env e; return w5f::mst_ring_muzzle_origin_6fe160(e, s, o, p); }
