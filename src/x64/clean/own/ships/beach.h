#pragma once
#include <algorithm>
#include <cmath>

namespace beach {
struct Point { float x, y, z; };
struct Hull {
    Point bottom[6];
    float halfWidth, rampWidth, stern, hinge, reach, draft;
};
// Main convex vertices and bow mesh extents, in model metres.
inline constexpr Hull higgins{{
    {-1.302f,-.428f,-4.891f}, {1.281f,-.428f,-4.891f}, {-.010f,-.93456f,-5.109f},
    {-1.313f,.136f,4.736f}, {1.292f,.136f,4.736f}, {-.010f,-.568f,2.972f}},
    1.30f,1.273f,-5.109f,5.029f,1.985f,.93456f};
inline constexpr Hull daihatsu{{
    {-1.623f,-1.037f,-5.956f}, {1.630f,-1.037f,-5.956f}, {-2.034f,-1.037f,.016f},
    {2.043f,-1.037f,.016f}, {-1.687f,-1.10762f,6.751f}, {1.697f,-1.10762f,6.751f}},
    2.034f,1.503f,-7.336f,7.261f,1.32f,1.10762f};

struct Angles { float yaw, pitch, roll; };
template<class M> Angles angles(const M& m) {
    return {std::atan2(m.forward[0],m.forward[2]), std::asin(std::clamp(m.forward[1],-1.f,1.f)),
            std::atan2(m.right[1],m.up[1])};
}
template<class M> void orient(M& m, Angles a) {
    const float x = std::sin(a.yaw), z = std::cos(a.yaw);
    const float p = std::sin(a.pitch), q = std::cos(a.pitch);
    const float r = std::sin(a.roll), s = std::cos(a.roll);
    m.right[0] = z*s-x*p*r; m.right[1] = q*r; m.right[2] = -x*s-z*p*r;
    m.up[0] = -z*r-x*p*s; m.up[1] = q*s; m.up[2] = x*r-z*p*s;
    m.forward[0] = x*q; m.forward[1] = p; m.forward[2] = z*q;
}
template<class M, class Ground> float gap(const M& m, const Hull& h, Ground ground) {
    float lowest = 1.e30f;
    for (auto v : h.bottom) {
        auto offset = [&](int i) { return v.x*m.right[i]+v.y*m.up[i]+v.z*m.forward[i]; };
        lowest = std::min(lowest, m.place.y+offset(1)-ground(m.place.x+offset(0),m.place.z+offset(2)));
    }
    return lowest;
}
template<class M, class Ground> M rest(M m, const Hull& h, Ground ground) {
    const float yaw = angles(m).yaw;
    orient(m,{yaw,0,0});
    float x=0,z=0,y=0,xx=0,zz=0,xz=0,xy=0,zy=0;
    for (auto v : h.bottom) {
        const float height = std::max(0.f,h.draft+ground(m.place.x+v.x*m.right[0]+v.z*m.forward[0],
                                                m.place.z+v.x*m.right[2]+v.z*m.forward[2]));
        x+=v.x; z+=v.z; y+=height;
        xx+=v.x*v.x; zz+=v.z*v.z; xz+=v.x*v.z; xy+=v.x*height; zy+=v.z*height;
    }
    // Fit the slope, then raise the trimmed hull to its first contact.
    xx-=x*x/6; zz-=z*z/6; xz-=x*z/6; xy-=x*y/6; zy-=z*y/6;
    const float d=xx*zz-xz*xz, limit=.20943951f;
    const float pitch=std::clamp(std::atan((zy*xx-xy*xz)/d),-limit,limit);
    const float roll=std::clamp(std::atan((xy*zz-zy*xz)/d*std::cos(pitch)),-limit,limit);
    orient(m,{yaw,pitch,roll});
    m.place.y=0;
    m.place.y=std::max(0.f,-gap(m,h,ground));
    return m;
}
template<class M> M interpolate(const M& start, const M& end, float elapsed) {
    if (elapsed>=1.5f) return end;
    if (elapsed<=0) return start;
    float t=elapsed/1.5f;
    t=t*t*(3-2*t);
    auto a=angles(start), b=angles(end);
    M m=start;
    orient(m,{a.yaw,a.pitch+t*(b.pitch-a.pitch),a.roll+t*std::remainder(b.roll-a.roll,6.28318531f)});
    m.place.y+=t*(end.place.y-start.place.y);
    return m;
}

// Project the walking surface vertically onto the path, including crossfall.
template<class M> float feet(const M& m, const Hull& h, float deck, float hinge, float angle,
                             float x, float z, float ground) {
    const float dx=x-m.place.x-deck*m.up[0], dz=z-m.place.z-deck*m.up[2];
    const float det=m.up[1];
    if (det<.001f) return ground;
    const float along=(dz*m.right[0]-dx*m.right[2])/det;
    float across=(dx*m.forward[2]-dz*m.forward[0])/det;
    float y=m.place.y+deck*m.up[1]+along*m.forward[1]+across*m.right[1];
    float edge=std::min(h.halfWidth-std::abs(across),along-h.stern);
    if (along>hinge) {
        // Intersect the vertical line with the rotated ramp, measured from its hinge.
        const float c=std::cos(angle), s=std::sin(-angle);
        const float span=s*det-c*m.forward[1];
        if (span<=.001f) return ground;
        const float distance=(along-hinge)*det/span;
        across+=distance*c*m.right[1]/det;
        y+=distance*c/det;
        edge=std::min(h.rampWidth-std::abs(across),h.reach-distance);
    } else {
        const float neck=std::max(0.f,1.f-(hinge-along));
        edge=std::min(edge,h.halfWidth+neck*(h.rampWidth-h.halfWidth)-std::abs(across));
    }
    if (edge<=0) return ground;
    // A short step off the lip joins a raised toe to the sand.
    return ground+std::max(0.f,y-ground)*std::min(1.f,edge/.35f);
}
}
