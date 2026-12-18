#pragma once
#include "../include/rr_types.h"
#include "rr_env.h"
#include <algorithm>
#include <limits>
namespace rr_clean {
// x87 FISTP qword under truncate, then the original reads its low dword.
inline std::uint32_t truncated_index(double value) {
    if (!(value>=-0x1p63 && value<0x1p63)) return 0;
    return static_cast<std::uint32_t>(static_cast<std::int64_t>(value));
}
// 00B9CF50
template<int PC,class Host> float coverage_mask(Host& host,GamePtr field,float x,float z) {
    const auto& f=host.field(field);
    for (std::uint32_t i=0;i<f.count;++i) {
        const Region& r=host.region(f.regions,i);
        if (!(x>=r.x0 && z>=r.z0 && r.x1>=x && r.z1>=z)) continue;
        const double u=rr::xmul<PC>(rr::xsub<PC>(x,r.x0),r.scale_x);
        const double v=rr::xmul<PC>(rr::xsub<PC>(z,r.z0),r.scale_z);
        const float col=static_cast<float>(rr::xmul<PC>(u,r.width));
        const float row=static_cast<float>(rr::xmul<PC>(rr::xsub<PC>(1,v),r.height));
        const auto ix=(std::min)(truncated_index(col),truncated_index(rr::xsub<PC>(r.width,1)));
        const auto iz=(std::min)(truncated_index(row),truncated_index(rr::xsub<PC>(r.height,1)));
        return static_cast<float>(rr::xdiv<PC>(host.pixel(r.pixels+iz*truncated_index(r.width)+ix),255));
    }
    return 1;
}
template<class Host> inline float water_floor(Host&,float x) {return std::floor(x);}
inline int grid_index(float floor_value) {
    if (!(floor_value>=0 && floor_value<2147483648.0f)) return 0;
    return floor_value>63?63:static_cast<int>(floor_value);
}
// 00B960C0. floor_value has an integer value before the exe executes FISTP.
template<int PC,class Host> float sample_grid(Host& host,GamePtr grid,float x,float z) {
    const float sx=static_cast<float>(rr::xmul<PC>(63,x)), sz=static_cast<float>(rr::xmul<PC>(63,z));
    const float fx=water_floor(host,sx),fz=water_floor(host,sz);
    const float u=static_cast<float>(rr::xsub<PC>(sx,fx)), v=static_cast<float>(rr::xsub<PC>(sz,fz));
    const int ix=grid_index(fx), iz=grid_index(fz), nx=(ix+1)%64, nz=(iz+1)%64;
    auto sample=[&](int row,int col) {
        const auto index=static_cast<std::uint32_t>(64*row+col);
        const auto& g=host.grid(grid);
        if (!g.begin || index>=static_cast<std::uint32_t>(static_cast<std::int32_t>(g.end-g.begin)>>3))
            host.invalid_grid_index();
        return host.cell(host.grid(grid).begin,index).height;
    };
    const float a=-0.0f-sample(iz,ix),b=-0.0f-sample(iz,nx);
    const float c=-0.0f-sample(nz,ix),d=-sample(nz,nx);
    auto blend=[](float left,float right,float t) {
        return static_cast<float>(rr::xadd<PC>(left,rr::xmul<PC>(rr::xsub<PC>(right,left),t)));
    };
    return blend(blend(a,b,u),blend(c,d,u),v);
}
// 0078C890
template<int PC,class Host> float sample_height(Host& host,GamePtr field,float x,float z) {
    const auto& f=host.field(field);
    if (f.disabled) return 0;
    auto wrap=[&](float coord) {
        const float scaled=static_cast<float>(rr::xmul<PC>(f.frequency,coord));
        return static_cast<float>(rr::xsub<PC>(scaled,water_floor(host,scaled)));
    };
    const float v=wrap(z),u=wrap(x);
    const float height=sample_grid<PC>(host,f.spectrum,u,v);
    return static_cast<float>(rr::xmul<PC>(height,f.amplitude));
}
// 0078CF20. Both children return a reloaded binary32 in ST0.
template<int PC,class Host> float world_water_height(Host& host,GamePtr world,float x,float z) {
    const float height=sample_height<PC>(host,host.world(world).field,x,z);
    const float mask=coverage_mask<PC>(host,host.world(world).field,x,z);
    return static_cast<float>(rr::xmul<PC>(mask,height));
}
}



