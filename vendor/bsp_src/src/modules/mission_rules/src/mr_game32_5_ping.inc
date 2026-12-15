// luot 5 part ping: x86 entries
extern "C" void __fastcall mr32_mpe_describe_8dc210(u32 s, u32, u32 w) { MR_ENTER(131); Game32Env e; mpe_describe_8dc210(e, s, w); }
extern "C" void __fastcall mr32_mp_send_local_8e2ee0(u32 kind, u32, u32 x, u32 y) { MR_ENTER(132); Game32Env e; mp_send_local_8e2ee0(e, kind, x, y); }
extern "C" void __fastcall mr32_pu_faction_dtor_8e6170(u32 s, u32) { MR_ENTER(133); Game32Env e; pu_faction_dtor_8e6170(e, s); }
extern "C" u32 __fastcall mr32_pick_bracket_8ec650(u32 s, u32, u32 out, u32 nlen, u32 nptr) { MR_ENTER(134); Game32Env e; return pick_bracket_8ec650(e, s, out, nlen, nptr); }
