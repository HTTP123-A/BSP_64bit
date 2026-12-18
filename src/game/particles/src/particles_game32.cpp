#include "particles_model.h"
using namespace guns;
extern "C" {
u32 __fastcall particle_b06a90(u32 self, u32, u32 frame) {
    Game32Env e; return frame_index(e,self,frame);
}
#define CURVE_THUNK(name, fn) float __fastcall name(u32 self, u32, float t) { Game32Env e; return curve<fn>(e,self,t); }
CURVE_THUNK(particle_affd20, 2)
CURVE_THUNK(particle_affcb0, 3)
CURVE_THUNK(particle_affa70, 4)
CURVE_THUNK(particle_affae0, 5)
float __fastcall particle_b0c8b0_enabled(u32 self) { Game32Env e; return advance_frame(e,self); }
__declspec(naked) void __fastcall particle_b0c8b0(u32) {
    __asm { mov eax, [ecx+64h]
            cmp byte ptr [eax+4ch], 0
            je disabled
            jmp particle_b0c8b0_enabled
        disabled:
            ret }
}
u32 __fastcall particle_419510(u32 dst, u32 src) { Game32Env e; return normalize(e,dst,src); }
#define EMIT_THUNK(name, fn) u32 __fastcall name(u32 self, u32, u32 p, u32 t, u32 a, u32 b, u32 c) { \
    const u32 args[] = {p,t,a,b,c}; Game32Env e; return fn(e,self,args); }
void __fastcall particle_af63a0(u32 self, u32, u32 camera) { Game32Env e; build_frame_geometry(e,self,camera); }
EMIT_THUNK(particle_b09510, particle_sprite_emit_b09510)
EMIT_THUNK(particle_b06b10, particle_axial_emit_b06b10)
}


