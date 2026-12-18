// luot 5 part marker: x86 entries
extern "C" void __fastcall mr32_mk_instance_dtor_6d74d0(u32 s, u32) { MR_ENTER(83); Game32Env e; mk_instance_dtor_6d74d0(e, s); }
extern "C" void __fastcall mr32_mk_update_pose_6d7fc0(u32 s, u32) { MR_ENTER(84); Game32Env e; mk_update_pose_6d7fc0(e, s); }
extern "C" u32 __fastcall mr32_mk_instance_ctor_6d8750(u32 s, u32, u32 cls, u32 ent, u32 x, u32 y, u32 z) { MR_ENTER(85); Game32Env e; return mk_instance_ctor_6d8750(e, s, cls, ent, x, y, z); }
extern "C" u32 __fastcall mr32_mk_class_ctor_6d8fc0(u32 s, u32, u32 mesh, u32 anim, u32 a2, u32 a3) { MR_ENTER(86); Game32Env e; return mk_class_ctor_6d8fc0(e, s, mesh, anim, a2, a3); }
extern "C" void __fastcall mr32_mk_serialize_6d95d0(u32 s, u32, u32 w) { MR_ENTER(87); Game32Env e; mk_serialize_6d95d0(e, s, w); }
extern "C" void __fastcall mr32_mk_load_globals_6dbeb0(u32, u32) { MR_ENTER(88); Game32Env e; mk_load_globals_6dbeb0(e); }
extern "C" void __fastcall mr32_mk_forget_entity_6dda40(u32 s, u32, u32 id) { MR_ENTER(89); Game32Env e; mk_forget_entity_6dda40(e, s, id); }
extern "C" void __fastcall mr32_mk_deserialize_6de5c0(u32 s, u32, u32 rd) { MR_ENTER(90); Game32Env e; mk_deserialize_6de5c0(e, s, rd); }
