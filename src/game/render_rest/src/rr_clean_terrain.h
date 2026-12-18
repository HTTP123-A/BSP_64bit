#pragma once
#include "../include/rr_types.h"
#include "rr_clean_quad.h"
namespace rr_clean {
// 00ADAC30, 00ADAC40
inline std::int32_t tile_width(const TileTable& table) {return table.width;}
inline std::int32_t tile_height(const TileTable& table) {return table.height;}
// 00AE9A00
inline int next_child(float x,float z,int cross_x,int cross_z) {return z>=x?cross_x:cross_z;}
// 00AE9BD0. Signed bounds checks in the exe only check the upper bound.
template<int PC,class Host> bool walk_leaf(Host& h,const TerrainTree& tree,int x,int z,
                                          const Vec3& start,const Vec3& end,Vec3& hit) {
    const auto& table=h.tiles(tree.landscape);
    if(x>=tile_width(table)||z>=tile_height(table))return false;
    const std::uint32_t index=static_cast<std::uint32_t>(z)*table.width+x;
    const GamePtr tile=h.tile(table.tiles,index);
    if(!tile)return false;
    const Vec3 delta{start.x-end.x,start.y-end.y,start.z-end.z};
    if(length_squared<PC>(delta)<1e-6)return false;
    return h.intersect_tile(tile,start,end,hit);
}
// 00AE9D80
template<int PC,class Host> int walk_node(Host& h,const TerrainTree& tree,int index,float x0,float z0,
                                         float x1,float z1,TerrainRay& ray) {
    if(x1<=0||z1<=0)return 0;
    float enter=x0>=z0?x0:z0;
    if(enter<0)enter=0;
    float leave=z1>=x1?x1:z1;
    if(leave>ray.limit)leave=ray.limit;
    if(enter>=leave)return -1;
    Vec3 origin=ray.origin,dir=ray.direction;
    auto reflect=[](float p,float lo,float hi){return static_cast<float>(rr::xsub<PC>(rr::xadd<PC>(hi,lo),p));};
    if(ray.reflection&4){origin.x=reflect(origin.x,tree.minimum.x,tree.maximum.x);dir.x=-0.0f-dir.x;}
    if(ray.reflection&2){origin.z=reflect(origin.z,tree.minimum.z,tree.maximum.z);dir.z=-0.0f-dir.z;}
    auto at=[](float p,float d,float t){
        const float offset=static_cast<float>(rr::xmul<PC>(d,t));
        return static_cast<float>(rr::xadd<PC>(p,offset));
    };
    const float y0=at(origin.y,dir.y,enter),y1=at(origin.y,dir.y,leave);
    const auto& node=h.node(tree.nodes,index);
    if((y0>y1?y1:y0)>node.high || node.low>(y0>y1?y0:y1))return 0;
    if(node.children==-1){
        const Vec3 a{at(origin.x,dir.x,enter),y0,at(origin.z,dir.z,enter)};
        const Vec3 b{at(origin.x,dir.x,leave),y1,at(origin.z,dir.z,leave)};
        return walk_leaf<PC>(h,tree,node.tile_x,node.tile_z,a,b,ray.hit)?1:0;
    }
    const auto mid=[](float a,float b){return static_cast<float>(rr::xmul<PC>(rr::xadd<PC>(a,b),0.5));};
    const float xm=mid(x0,x1),zm=mid(z0,z1);
    int quadrant=x0>=z0?(x0>zm?2:0):(z0>xm?4:0);
    while(quadrant<8){
        const auto reflected=static_cast<std::int32_t>(ray.reflection^quadrant);
        const auto child=static_cast<std::int32_t>(static_cast<std::uint32_t>(node.children)+(reflected>>1));
        const int result=walk_node<PC>(h,tree,child,(quadrant&4)?xm:x0,(quadrant&2)?zm:z0,
                                       (quadrant&4)?x1:xm,(quadrant&2)?z1:zm,ray);
        if(result || quadrant==6)return result;
        if(quadrant==0)quadrant=next_child(xm,zm,4,2);
        else if(quadrant==2)quadrant=next_child(xm,z1,6,8);
        else quadrant=next_child(x1,zm,8,6);
    }
    return 0;
}
}


