// worker 2 (sfread): 0046DF00 SceneFile_Read - frame 1060h + 2 argument slots -> Game32EnvT<0x1100> (4.25 KB on stack)
extern "C" u32 __fastcall vfsa32_scene_file_read_46df00(u32 s, u32, u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) { VFSA_ENTER(113); Game32EnvT<0x1100> e; return w2::scene_file_read_46df00(e, s, a0, a1, a2, a3, a4, a5, (u32)(uintptr_t)_ReturnAddress()); }
