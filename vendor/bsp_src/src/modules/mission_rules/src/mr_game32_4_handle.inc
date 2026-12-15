// ---- turn 4 part handle (fn 72..73): thiscall -> __fastcall(self, edx junk, stack args)
extern "C" void __fastcall mr32_spawn_handle_msg_94b600(u32 s, u32, u32 msg, u32 a2) { MR_ENTER(72); Game32EnvT<0x400> e; spawn_handle_msg_94b600(e, s, msg, a2); }
extern "C" void __fastcall mr32_powerup_spawn_request_94bff0(u32 s, u32, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9) { MR_ENTER(73); Game32EnvT<0x400> e; powerup_spawn_request_94bff0(e, s, a1, a2, a3, a4, a5, a6, a7, a8, a9); }
