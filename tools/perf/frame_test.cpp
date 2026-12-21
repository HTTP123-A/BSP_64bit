#define NOMINMAX
#include <windows.h>
#include "d3d9/frame_audit.h"
using namespace frameaudit;

int main() {
    SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);
    if (estimate(40,[](float x,float) { return x<0.25f; })!=10) return 7;
    Scene s;
    tiles[3]=&s;
    if (camera(&s,2)!=Shadow3 || camera(&tiles,2)!=Other) return 1;
    for (auto v:{Main,Main,Reflection}) s.submit(v,7,1,3,11,true);
    s.submit(Main,7,2,3,11,true);
    if (s.rows[Main].n[Repeats]!=1 || s.meshes[7].tris!=44 || s.rows[Main].n[Meshes]!=3) return 2;
    Row& r=s.rows[Main];
    r.draw(4,9,3);
    r.draw(2,15);
    if (r.n[Draws]!=2 || r.n[Triangles]!=27) return 3;
    for (float pixels:{0.5f,1.f,2.f,4.f}) {
        float c[8][4]{};
        for (int i=0;i<8;++i) {
            c[i][0]=(i&1 ? pixels : -pixels);
            c[i][1]=(i&2 ? pixels : -pixels);
            c[i][2]=1;
            c[i][3]=8;
        }
        r.draw(4,7);
        r.box(c,8,8,7,7);
    }
    if (r.n[Tiny1]!=1 || r.n[Tiny2]!=2 || r.n[Tiny4]!=3 || r.n[Tris4]!=21 || r.n[Fog]!=4) return 4;
    float c[8][4]{};
    for (auto& p:c) { p[0]=2; p[3]=1; }
    r.draw(4,5);
    r.box(c,8,8,0,5);
    c[0][0]=1;
    r.draw(4,5);
    r.box(c,8,8,0,5);
    if (r.n[Outside]!=1 || r.n[OutsideTris]!=5) return 5;
    FILE* f=nullptr;
    if (fopen_s(&f,"../../out/job/fixture.csv","wb")) return 6;
    fprintf(f,"frame,view,%s\n",columns);
    for (int i=0;i<Views;++i) {
        fprintf(f,"1,%s",names[i]);
        s.rows[i].print(f);
    }
    return fclose(f);
}
