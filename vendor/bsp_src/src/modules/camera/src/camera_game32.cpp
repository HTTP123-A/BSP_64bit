#include "camera_core.h"
using namespace camera;
extern "C" {
u32 __fastcall camera_copy(u32 d,u32,u32 s){Game32Env e;return copy(e,d,s);}
float __fastcall camera_tangent(u32,u32,float x){return tangent(x);}
float __fastcall camera_max(u32 a,u32 b){Game32Env e;return maximum(e.rf(a),e.rf(b));}
float __fastcall camera_min(u32 a,u32 b){Game32Env e;return minimum(e.rf(a),e.rf(b));}
u32 __fastcall camera_normalize(u32 d,u32 s){Game32Env e;return normalize(e,d,s);}
u32 __fastcall camera_perspective(u32 d,u32,float f,float a,float n,float z){Game32Env e;return perspective(e,d,f,a,n,z);}
u32 __fastcall camera_projection(u32 c){Game32Env e;return projection(e,c);}
u32 __fastcall camera_affine_inverse(u32 d,u32 s){Game32Env e;return affine_inverse(e,d,s);}
u32 __fastcall camera_multiply(u32 l,u32,u32 d,u32 r){Game32Env e;return multiply(e,l,d,r);}
u32 __fastcall camera_multiply_pc53(u32 l,u32,u32 d,u32 r){Game32Env e;return multiply_pc53(e,l,d,r);}   // b16_denorm
u32 __fastcall camera_inverse(u32 d,u32 s){Game32Env e;return inverse(e,d,s);}
u32 __fastcall camera_view_projection(u32 c){Game32Env e;return view_projection(e,c);}
u32 __fastcall camera_inverse_view_projection(u32 c){Game32Env e;return inverse_view_projection(e,c);}
}
extern "C" void __fastcall camera_shadow_update(u32 s,u32,u32 c){Game32Env e;shadow_update(e,s,c);}
extern "C" u32 __fastcall camera_extract_planes(u32 p,u32,u32 m){Game32Env e;return extract_planes(e,p,m);}
extern "C" u32 __fastcall camera_frustum(u32 c){Game32Env e;return frustum(e,c);}
extern "C" void __fastcall camera_prepare(u32 r,u32,u32 c){Game32Env e;prepare_camera(e,r,c);}
