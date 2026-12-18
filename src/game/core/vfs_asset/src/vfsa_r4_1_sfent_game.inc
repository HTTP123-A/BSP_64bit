// luot 4 worker 1 (sfent): 0046CF40 SceneFile_ReadEntityBlock, thiscall ret 58h (22 stack dwords; m = 4x4 matrix by
// value in a4..a19: ONE struct parameter, so its 64 bytes are one address-taken object on the caller's stack - the port
// reads it at &m like the exe reads [esp+1C0h]). Game32EnvT<0xA00>: frame block 9A0h (token room).
extern "C" void __fastcall vfsa32_scene_entity_block_46cf40(u32 s, u32, u32 a0, u32 a1, u32 a2, u32 a3, w1::Mat16 m, u32 a20, u32 a21) { VFSA_ENTER(112); Game32EnvT<0xA00> e; const u32 ra = (u32)(uintptr_t)_ReturnAddress(); const u32 pm = (u32)(uintptr_t)&m; if (P53) w1::scene_entity_block_46cf40<double>(e, s, a0, a1, a2, a3, pm, a20, a21, ra); else w1::scene_entity_block_46cf40<float>(e, s, a0, a1, a2, a3, pm, a20, a21, ra); }
