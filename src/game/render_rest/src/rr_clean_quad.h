#pragma once
#include "../include/rr_types.h"
#include "rr_env.h"
namespace rr_clean {
// 004193E0. Only the first addition retains the working precision.
template<int PC> float length_squared(Vec3 v) {
    const float xx=static_cast<float>(rr::xmul<PC>(v.x,v.x));
    const float yy=static_cast<float>(rr::xmul<PC>(v.y,v.y));
    const float zz=static_cast<float>(rr::xmul<PC>(v.z,v.z));
    return static_cast<float>(rr::xadd<PC>(rr::xadd<PC>(xx,yy),zz));
}
// 00419440
template<int PC> float vector_length(Vec3 v) { return std::sqrt(length_squared<PC>(v)); }
// 005803E0. Each component difference and product is stored as a float.
template<int PC> Vec3 lerp_rounded(Vec3 a,Vec3 b,float t) {
    auto lerp=[t](float x,float y){
        const float diff=static_cast<float>(rr::xsub<PC>(y,x));
        const float offset=static_cast<float>(rr::xmul<PC>(t,diff));
        return static_cast<float>(rr::xadd<PC>(x,offset));
    };
    return {lerp(a.x,b.x),lerp(a.y,b.y),lerp(a.z,b.z)};
}
// 00B9A990. Write position before reading normals, as in the original.
template<int PC,class Length=float(*)(Vec3)> void average_quad(OceanVertex& out,const OceanVertex& a,const OceanVertex& b,
                                   const OceanVertex& c,const OceanVertex& d,float weight,Length length=vector_length<PC>) {
    auto sum=[](Vec3 a,Vec3 b){return Vec3{a.x+b.x,a.y+b.y,a.z+b.z};};
    auto scale=[](Vec3 a,float factor){return Vec3{a.x*factor,a.y*factor,a.z*factor};};
    out.position=scale(sum(d.position,sum(c.position,sum(a.position,b.position))),0.25f);
    const Vec3 total=sum(d.normal,sum(c.normal,sum(b.normal,a.normal)));
    const Vec3 mixed=lerp_rounded<PC>(total,{0,4,0},weight);
    const float len=length(mixed);
    out.normal=scale(mixed,len>0?static_cast<float>(rr::xdiv<PC>(1,len)):0.0f);
}
}
