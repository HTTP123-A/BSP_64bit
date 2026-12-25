#pragma once
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdint>

namespace frameaudit {
using Count = unsigned long long;
enum View { Main, Reflection, Shadow0, Shadow1, Shadow2, Shadow3, Depth, Other, Views };
constexpr const char* names[] = {"main","reflection","shadow0","shadow1","shadow2","shadow3","depth","other"};
enum Field {
    Nodes, Meshes, Sections, Submitted, Repeats, BushCells, BushTriangles, TreeCells, Trees,
    BushWaste, TreeWaste, FoliageTris, Particles, Offscreen, Draws, Triangles, Tested, Outside, OutsideTris, Tiny1, Tris1,
    Tiny2, Tris2, Tiny4, Tris4, Fog, FogTris,
    SceneTested, SceneOutside, SceneOutsideTris, Scene1, SceneTris1, Scene2, SceneTris2,
    Scene4, SceneTris4, SceneFog, SceneFogTris, Fields
};
constexpr char columns[] = "nodes,meshes,sections,submitted_tris,repeats,bush_cells,bush_tris_at_risk,tree_cells,trees_at_risk,"
    "est_bush_waste,est_tree_waste,est_foliage_tris,sprites,offscreen,draws,triangles,tested,outside,outside_tris,px1,px1_tris,px2,px2_tris,px4,px4_tris,fog,fog_tris,"
    "scene_tested,scene_outside,scene_outside_tris,scene_px1,scene_px1_tris,scene_px2,scene_px2_tris,"
    "scene_px4,scene_px4_tris,scene_fog,scene_fog_tris";
// Estimate coverage on the ground when the stream has no readable positions.
template<class OutsidePoint> Count estimate(Count count,OutsidePoint outside) {
    unsigned missed=0;
    for (int z=0;z<8;++z) for (int x=0;x<8;++x)
        missed+=outside((x+0.5f)/8,(z+0.5f)/8);
    return (count*missed+32)/64;
}
struct Row {
    Count n[Fields]{};
    void add(const Row& row) {
        for (int i=0; i<Fields; ++i) n[i] += row.n[i];
    }
    int text(char* line,size_t size) const {                               // without a line end; at most 1 + 20 digits a field
        int at=0;
        for (auto v : n) at+=snprintf(line+at,size-at,",%llu",v);
        return at;
    }
    void print(FILE* f) const {
        char line[Fields*21+1];
        text(line,sizeof line);
        fprintf(f,"%s\n",line);
    }
    void draw(unsigned type, unsigned count, unsigned copies=1) {
        ++n[Draws];
        if (type >= 4 && type <= 6) n[Triangles] += Count(count)*copies;
    }
    void box(const float clip[8][4], float width, float height, float fog, Count tris) {
        unsigned common = 63;
        float x0=1e30f, y0=x0, w0=x0, x1=-x0, y1=-x0;
        for (int i=0; i<8; ++i) {
            const float* c=clip[i];
            for (int j=0; j<4; ++j) if (!std::isfinite(c[j])) return;
            const float w=c[3];
            common &= (c[0]<-w) | ((c[0]>w)<<1) | ((c[1]<-w)<<2) | ((c[1]>w)<<3)
                | ((c[2]<0)<<4) | ((c[2]>w)<<5);
            w0=(std::min)(w0,w);
            if (w<=0) continue;
            x0=(std::min)(x0,c[0]/w); x1=(std::max)(x1,c[0]/w);
            y0=(std::min)(y0,c[1]/w); y1=(std::max)(y1,c[1]/w);
        }
        ++n[Tested];
        auto hit=[&](int field) { ++n[field]; n[field+1]+=tris; };
        if (common) hit(Outside);
        if (fog>0 && w0>fog) hit(Fog);
        if (w0<=0 || width<=0 || height<=0) return;
        float pixels=0.5f*(std::max)((x1-x0)*width,(y1-y0)*height);
        if (pixels<1) hit(Tiny1);
        if (pixels<2) hit(Tiny2);
        if (pixels<4) hit(Tiny4);
    }
};
struct Sample {
    char tag[8]="counts";
    double cpu[4]{};
    Row rows[Views];
    unsigned costs{};
};
struct MeshCost { Count id, count, tris; };
}
