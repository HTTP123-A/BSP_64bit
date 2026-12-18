#pragma once
#include "../include/rr_types.h"
#include "rr_env.h"
#include <cmath>
namespace rr_clean {
// 00B6D990. Read next after dispatch because a child can change the list.
template<int PC,class Host> void node_render_children(Host& host, GamePtr parent, GamePtr context,
                                              float first, float second, std::uint32_t flags) {
    if (!(host.node(parent).scale > host.scale_floor())) return;
    for (auto child=host.node(parent).first_child; child; child=host.node(child).next) {
        host.render(child,context,first,static_cast<float>(rr::xmul<PC>(second,host.node(parent).scale)),flags);
    }
}
// 00B8EF10. PC selects the precision of each original x87 operation.
template<int PC,class Host> void group_render(Host& host, GamePtr parent, GamePtr context,
                                                 float /*unused*/,float second,std::uint32_t flags) {
    const auto camera=host.context(context).camera;
    const auto view=host.context(context).view;
    if (!(host.node(parent).scale > host.scale_floor())) return;
    auto classification=flags;
    if ((flags & 0x555)!=0x555 && (host.group(parent).flags & 3))
        classification=host.classify(camera,host.bounds(parent));
    if (classification==0xaaa) return;
    const auto matrix=host.view_projection(view);
    Sphere sphere;
    host.transform(host.bounds(parent),sphere,matrix);
    const float depth=sphere.z>host.depth_floor()?sphere.z:host.depth_floor();
    const float ratio=static_cast<float>(rr::xdiv<PC>(sphere.radius,depth));
    const double scaled=rr::xmul<PC>(host.view_scale(view),std::fabs(ratio));
    float cutoff=static_cast<float>(rr::xsub<PC>(1,scaled));
    if (cutoff<0) cutoff=0;
    if (cutoff>host.cutoff_limit()) cutoff=host.cutoff_limit();
    if (!(host.group(parent).threshold>cutoff)) return;
    for (auto child=host.node(parent).first_child; child; child=host.node(child).next) {
        if(host.camera_mask(camera) & host.node(child).mask)
            host.render(child,context,cutoff,static_cast<float>(rr::xmul<PC>(second,host.node(parent).scale)),flags);
    }
}
}



