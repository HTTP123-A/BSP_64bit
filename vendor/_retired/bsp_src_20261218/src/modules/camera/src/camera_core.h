#pragma once
#include "guns_env.h"
#include <utility>
#if defined(_M_IX86) && (!defined(_M_IX86_FP) || _M_IX86_FP < 2)
#error "x87_pc24 / multiply_pc53 need SSE2 doubles (/arch:SSE2): x87 double ops would round at the game's PC24"
#endif

namespace camera {
using namespace guns;

template<class E> u32 copy(E& e, u32 dst, u32 src) {
    for (unsigned i = 0; i < 64; i += 4) e.w32(dst+i, e.r32(src+i));
    return dst;
}
inline float tangent(float x) { return float(std::tan(double(x))); }
inline float maximum(float a, float b) { return a > b ? a : b; }
inline float minimum(float a, float b) { return b > a ? a : b; }
inline float length2(float x, float y, float z) { return (x*x + y*y) + z*z; }
template<class E> u32 normalize(E& e, u32 dst, u32 src) {
    float len = std::sqrt(length2(e.rf(src), e.rf(src+4), e.rf(src+8)));
    float scale = len > 0 ? 1.0f/len : 0.0f;
    for (unsigned i=0; i<12; i+=4) e.wf(dst+i, e.rf(src+i)*scale);
    return dst;
}
template<class E> u32 perspective(E& e,u32 dst,float fov,float aspect,float nearZ,float farZ) {
    float height = 1.0f/tangent(fov*0.5f);
    float depth = farZ/(farZ-nearZ);
    for (unsigned i=0;i<64;i+=4) e.w32(dst+i,0);
    e.wf(dst,height/aspect);
    e.wf(dst+20,height);
    e.wf(dst+40,depth);
    e.wf(dst+44,1.0f);
    e.wf(dst+56,(-nearZ)*depth);
    return dst;
}
template<class E> u32 projection(E& e,u32 cam) {
    if (!(e.r8(cam+0x2f0)&8)) {
        perspective(e,cam+0x1e0,e.rf(cam+0x1c4),e.rf(cam+0x1c8),e.rf(cam+0x1d4),e.rf(cam+0x1d8));
        copy(e,cam+0x2a0,cam+0x1e0);
        e.w32(cam+0x2f0,e.r32(cam+0x2f0)|8);
    }
    return cam+0x2a0;
}
template<class E> u32 affine_inverse(E& e,u32 dst,u32 src) {
    for(unsigned i=0;i<64;i+=4) e.w32(dst+i,e.r32(src+i));
    float norms[3];
    for(unsigned r=0;r<3;r++) {
        u32 p=src+16*r;
        norms[r]=length2(e.rf(p),e.rf(p+4),e.rf(p+8));
    }
    for(unsigned r=0;r<3;r++)
        for(unsigned c=0;c<3;c++)
            e.wf(dst+16*c+4*r,e.rf(src+16*r+4*c)/norms[r]);
    float x=e.rf(dst+48),y=e.rf(dst+52),z=e.rf(dst+56);
    for(unsigned c=0;c<12;c+=4)
        e.wf(dst+48+c,-0.0f-((x*e.rf(dst+c)+y*e.rf(dst+16+c))+z*e.rf(dst+32+c)));
    return dst;
}
// b16_denorm (claude2, 08/12/2026): 0x413920 keeps the 4 products and 3 sums of an element in ST and stores once
// (fstp dword [eax+..]). At PC24 each x87 op rounds the significand to 24 bits but keeps the 15-bit exponent, so a
// value in the float denormal range is NOT denormalized until the final store (two roundings: 24-bit, then denormal).
// Float SSE ops denormalize every product/sum at once -> 1 ulp off on denormal results (in game: 0003C0BB/0003C0BA).
// x87_pc24(): round a double to a 24-bit significand, unbounded exponent (RNE). Products of two floats are exact in
// double; a sum of two 24-bit values rounded to 53 then to 24 bits equals one rounding to 24 (53 >= 2*24+2). The final
// float() of that 24-bit value = the x87 fstp dword. Same as float ops whenever nothing falls below 2^-126.
inline double x87_pc24(double x) {
    uint64_t b; std::memcpy(&b,&x,8);
    const uint64_t ex=(b>>52)&0x7FF;
    if(ex==0||ex==0x7FF) return x;                         // 0, inf, NaN (no double denormal from float products)
    b+=0x0FFFFFFFull+((b>>29)&1);                          // round to nearest even at bit 29
    b&=~0x1FFFFFFFull;
    std::memcpy(&x,&b,8);
    return x;
}
// review_b15b16_regs (09/12): operands are read in the exe's order, so dst == lhs / dst == rhs gives the exe's bytes:
// 0x413920 loads lhs row r just before writing dst row r, and each rhs column once, during row 0.
template<bool Pc53> double x87_round(double v) {
    if constexpr (Pc53) return v;
    else return x87_pc24(v);
}
template<bool Pc53,class E> u32 multiply_x87(E& e,u32 lhs,u32 dst,u32 rhs) {
    const auto q=[](double v){ return x87_round<Pc53>(v); };
    float col[4][4];
    for(unsigned r=0;r<4;r++) {
        float a[4];
        for(unsigned k=0;k<4;k++) a[k]=e.rf(lhs+16*r+4*k);
        for(unsigned c=0;c<4;c++) {
            if(r==0) for(unsigned k=0;k<4;k++) col[c][k]=e.rf(rhs+16*k+4*c);
            double v=q(q(double(a[0])*col[c][0])+q(double(a[1])*col[c][1]));
            v=q(v+q(double(a[2])*col[c][2]));
            e.wf(dst+16*r+4*c,float(q(v+q(double(a[3])*col[c][3]))));
        }
    }
    return dst;
}
template<class E> u32 multiply(E& e,u32 lhs,u32 dst,u32 rhs) { return multiply_x87<false>(e,lhs,dst,rhs); }
// The same at x87 PC53 (game worker threads, CW 027F): products exact in double, each sum rounds to 53 bits like the x87
// (= ..\..\flight\harness\ref\bsp_phys_ref.cpp bsp_mat4mul_413920_pc53), one rounding at the store.
template<class E> u32 multiply_pc53(E& e,u32 lhs,u32 dst,u32 rhs) { return multiply_x87<true>(e,lhs,dst,rhs); }
// review_b15b16_regs (09/12): 0xB642F0 / 0xB6FCF0 / 0xB63B30 as the x87 runs them, PC24 and PC53 (in game both; the
// float-per-step ports above differ from the exe at PC53: id 23 59711 of 71002 calls). q() = one x87 op; float() = fstp
// dword (the exe's own temporaries). Used by hook\camshadow.cpp.
template<bool Pc53,class E> u32 perspective_x87(E& e,u32 dst,float fov,float aspect,float nearZ,float farZ) {
    const auto q=[](double v){ return x87_round<Pc53>(v); };
    const float t=tangent(float(q(double(fov)*0.5)));
    const float height=float(q(1.0/double(t)));
    const float depth=float(q(double(farZ)/q(double(farZ)-double(nearZ))));
    for (unsigned i=0;i<64;i+=4) e.w32(dst+i,0);
    e.wf(dst+20,height);
    e.wf(dst+40,depth);
    e.wf(dst+44,1.0f);
    e.wf(dst,float(q(double(height)/double(aspect))));
    e.wf(dst+56,float(q(double(-nearZ)*double(depth))));
    return dst;
}
template<bool Pc53,class E> u32 projection_x87(E& e,u32 cam) {
    if (!(e.r8(cam+0x2f0)&8)) {
        perspective_x87<Pc53>(e,cam+0x1e0,e.rf(cam+0x1c4),e.rf(cam+0x1c8),e.rf(cam+0x1d4),e.rf(cam+0x1d8));
        copy(e,cam+0x2a0,cam+0x1e0);
        e.w32(cam+0x2f0,e.r32(cam+0x2f0)|8);
    }
    return cam+0x2a0;
}
template<bool Pc53,class E> u32 affine_inverse_x87(E& e,u32 dst,u32 src) {
    const auto q=[](double v){ return x87_round<Pc53>(v); };
    for(unsigned i=0;i<64;i+=4) e.w32(dst+i,e.r32(src+i));
    float norms[3];
    for(unsigned r=0;r<3;r++) {
        const u32 p=src+16*r;
        const float x=e.rf(p),y=e.rf(p+4),z=e.rf(p+8);
        const float xx=float(q(double(x)*x)),yy=float(q(double(y)*y)),zz=float(q(double(z)*z));
        norms[r]=float(q(q(double(xx)+double(yy))+double(zz)));
    }
    for(unsigned r=0;r<3;r++)
        for(unsigned c=0;c<3;c++)
            e.wf(dst+16*c+4*r,float(q(double(e.rf(src+16*r+4*c))/double(norms[r]))));
    const float x=e.rf(dst+48),y=e.rf(dst+52),z=e.rf(dst+56);
    for(unsigned c=0;c<12;c+=4) {
        double v=q(q(double(x)*e.rf(dst+c))+q(double(y)*e.rf(dst+16+c)));
        v=q(v+q(double(z)*e.rf(dst+32+c)));
        e.wf(dst+48+c,-0.0f-float(v));
    }
    return dst;
}
template<class E> u32 inverse(E& e,u32 dst,u32 src) {
    float rows[4][8];
    for(int r=0;r<4;r++)
        for(int c=0;c<4;c++) {
            rows[r][c]=e.rf(src+16*r+4*c);
            rows[r][4+c]=float(r==c);
        }
    for(int c=0;c<4;c++) {
        int pivot=c;
        for(int r=c+1;r<4;r++)
            if(std::fabs(rows[r][c])>std::fabs(rows[pivot][c])) pivot=r;
        std::swap(rows[pivot],rows[c]);
        float divisor=rows[c][c];
        for(float& v:rows[c]) v/=divisor;
        for(int r=0;r<4;r++) {
            float factor=rows[r][c];
            if(r!=c && factor!=0)
                for(int j=0;j<8;j++) rows[r][j]-=rows[c][j]*factor;
        }
    }
    for(int r=0;r<4;r++)
        for(int c=0;c<4;c++) e.wf(dst+16*r+4*c,rows[r][4+c]);
    return dst;
}
template<class E> u32 view_projection(E& e,u32 cam) {
    if(!(e.r8(cam+0x2f0)&16)) {
        if(!(e.r8(cam+0x5c)&8)) {
            if(!(e.r8(cam+0x5c)&2)) call_v(e,0xb6db70,cam,{});
            affine_inverse(e,cam+0x60,cam+0xf0);
            e.w32(cam+0x5c,e.r32(cam+0x5c)|8);
        }
        multiply(e,cam+0x60,cam+0x220,projection(e,cam));
        e.w32(cam+0x2f0,e.r32(cam+0x2f0)|16);
    }
    return cam+0x220;
}
template<class E> u32 inverse_view_projection(E& e,u32 cam) {
    if(!(e.r8(cam+0x2f0)&32)) {
        inverse(e,cam+0x260,view_projection(e,cam));
        e.w32(cam+0x2f0,e.r32(cam+0x2f0)|32);
    }
    return cam+0x260;
}
}

namespace camera {
// 0xb63f10 takes the eye in EDX and writes a matrix through ECX.
// The harness callback carries EDX after the four physical stack arguments.
inline void look_at(HarnessEnv& e,u32 dst,u32 eye,u32 target) {
    call_v(e,0xb63f10,dst,{target,0,bitsf(1),0,eye});
}
#if defined(_M_IX86)
inline void look_at(Game32Env&,u32 dst,u32 eye,u32 target) {
    using Fn=u32 (__fastcall*)(u32,u32,u32,float,float,float);
    reinterpret_cast<Fn>(0xb63f10)(dst,eye,target,0,1,0);
}
#endif
template<class E> void release_camera(E& e,u32 obj,u32 decrement) {
    if(obj && call_i(e,decrement,obj+4,{obj+4})==0)
        call_v(e,vfn(e,obj,0),obj,{});
}
template<class E> void shadow_update(E& e,u32 self,u32 camera) {
    for(unsigned m=0;m<8;m++)
        for(unsigned j=0;j<16;j++)
            e.wf(self+0x44+64*m+4*j,float(j%5==0));
    u32 settings=e.r32(0xf8bbf0);
    if(!e.r8(settings+12)||!e.r8(settings+13)) return;
    for(unsigned i=0;i<16;i+=4)
        call_v(e,0xb71990,e.r32(self+0x20+i),{e.r32(self+0x10+i)});
    u32 old=e.r32(self+0x30);
    u32 decrement=e.r32(0xce2220);
    if(old!=camera) {
        e.w32(self+0x30,camera);
        if(camera) call_i(e,e.r32(0xce221c),0,{camera+4});
        release_camera(e,old,decrement);
    }
    u32 light=e.r32(self+12);
    u32 table=e.r32(light);
    u32 type=call_i(e,0xb7aae0,light,{});
    u32 mark=e.local_mark(), scratch=e.local(192);
    if(call_i(e,e.r32(table+12),e.r32(self+12),{type})&255) {
        normalize(e,self+0x38,e.r32(self+12)+0x1e0);
        float y=e.rf(self+0x3c), limit=tangent(0.4363323450088501f);
        e.wf(self+0x3c,y>=0?maximum(y,limit):minimum(y,-limit));
        normalize(e,self+0x38,self+0x38);
    } else {
        e.wf(self+0x38,0); e.wf(self+0x3c,1); e.wf(self+0x40,0);
    }
    u32 active=e.r32(self+0x30);
    if(!(e.r8(active+0x5c)&2)) call_v(e,0xb6db70,active,{});
    u32 eye=scratch+128, target=eye+12;
    for(unsigned i=0;i<12;i+=4) {
        float origin=e.rf(active+0x120+i);
        e.wf(target+i,origin);
        e.wf(eye+i,e.rf(self+0x38+i)*100000.0f+origin);
    }
    look_at(e,scratch,eye,target);
    affine_inverse(e,scratch+64,scratch);
    call_v(e,0xad7a30,e.r32(0xf8c210),{camera,bitsf(1)});
    call_v(e,0xa8ea20,self,{});
    active=e.r32(self+0x30);
    if(active) {
        release_camera(e,active,decrement);
        e.w32(self+0x30,0);
    }
    e.local_release(mark);
}
}


namespace camera {
template<class E> u32 extract_planes(E& e,u32 out,u32 vp) {
    for(unsigned i=0;i<4;i++) {
        u32 row=vp+i*16, p=out+i*4;
        float x=e.rf(row),y=e.rf(row+4),z=e.rf(row+8),w=e.rf(row+12);
        e.wf(p,w+x); e.wf(p+16,w-x); e.wf(p+32,w-y);
        e.wf(p+48,w+y); e.wf(p+64,z+z); e.wf(p+80,w-z);
    }
    for(unsigned i=0;i<96;i+=16) {
        u32 p=out+i;
        float length=std::sqrt(length2(e.rf(p),e.rf(p+4),e.rf(p+8)));
        float scale=length>0?1.0f/length:0.0f;
        e.wf(p+12,-0.0f-e.rf(p+12));
        for(unsigned c=0;c<16;c+=4) e.wf(p+c,e.rf(p+c)*scale);
    }
    return out;
}
template<class E> u32 frustum(E& e,u32 cam) {
    if(!(e.r8(cam+0x2f0)&4)) {
        e.w32(cam+0x2f0,e.r32(cam+0x2f0)|4);
        u32 mark=e.local_mark(), planes=e.local(96);
        extract_planes(e,planes,view_projection(e,cam));
        for(unsigned i=0;i<6;i++) {
            u32 p=cam+0x2f4+20*i;
            for(unsigned c=0;c<16;c+=4) e.w32(p+c,e.r32(planes+16*i+c));
            e.w32(p+16,7);
        }
        e.local_release(mark);
    }
    return cam+0x2f4;
}
template<class E> void prepare_camera(E& e,u32 renderer,u32 cam) {
    call_v(e,0xb24460,renderer,{0x98,0});
    inverse_view_projection(e,cam);
    u32 src=frustum(e,cam), planes=renderer+0x17c0;
    for(unsigned i=0;i<=0x140;i+=4) e.w32(planes+i,e.r32(src+i));
    e.w32(renderer+0x19ec,0);
    e.w32(renderer+0x19f0,0);
    u32 mark=e.local_mark(), world=e.local(64), invP=e.local(64);
    u32 matrix=e.local(64), out=e.local(16);
    if(e.r8(renderer+0x1b51)) {
        for(u32 i=0;i<e.r32(planes+0x140);i++) {
            u32 p=planes+20*i;
            if((e.r8(p+16)&6)!=2) continue;
            if(!(e.r8(cam+0x5c)&8)) {
                if(!(e.r8(cam+0x5c)&2)) call_v(e,0xb6db70,cam,{});
                affine_inverse(e,cam+0x60,cam+0xf0);
                e.w32(cam+0x5c,e.r32(cam+0x5c)|8);
            }
            affine_inverse(e,world,cam+0x60);
            inverse(e,invP,projection(e,cam));
            multiply(e,invP,matrix,world);
            // Dot each row with the plane, equivalent to the EXE's
            // transpose followed by a row-vector transform.
            for(unsigned r=0;r<64;r+=16) {
                float v=e.rf(p)*e.rf(matrix+r)+e.rf(p+4)*e.rf(matrix+r+4);
                v+=e.rf(p+8)*e.rf(matrix+r+8);
                e.wf(out+r/4,v+e.rf(p+12)*e.rf(matrix+r+12));
            }
            call_v(e,0xb23e50,renderer,{e.r32(renderer+0x19f0),out});
            e.w32(renderer+0x19f0,e.r32(renderer+0x19f0)+1);
        }
        u32 count=e.r32(renderer+0x19f0);
        call_v(e,0xb24460,renderer,{0x98,(1u<<(count&31))-1});
        e.w32(renderer+0x19ec,e.r32(renderer+0x19f0));
    }
    u32 color=e.r32(cam+0x184);
    if(color) {
        u32 converted=call_i(e,0x4fb850,out,{color+8});
        call_v(e,0xb24460,renderer,{0x22,e.r32(converted)});
    }
    e.local_release(mark);
}
}
