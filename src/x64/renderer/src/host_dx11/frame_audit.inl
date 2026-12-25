// Renderer thread. View marks and frame samples travel with their draws.
namespace audit {
using namespace frameaudit;
static decltype(g_vsRegs) regs;
static decltype(g_boxes) boxes;
static std::string base;
static unsigned samples, valid;
static double cpu[6];
static float fog;
static Row totals[Views];
static Sample sample;
static std::map<Count,MeshCost> costs;
static double replay;
static long long began;
static bool received;

static void open(const std::string& path) {
    base=path;
    fopen_s(&frames,(base+".csv").c_str(),"wb");
    if (!frames) { Log("frame audit: cannot open %s.csv",base.c_str()); return; }
    fprintf(frames,"frame,game_ms,lua_ms,walk_ms,build_ms,replay_ms,present_ms,view,%s\n",columns);
    framesTo=x32::alog::add_file(frames,"frame audit",x32::alog::Lf);
    began=gpuQpc();
    loadVsRegs(regs);
    gpuOpen(base+"_gpu.csv");
}
static void receive(const uint8_t* p,size_t size) {
    if (size<sizeof sample) return;
    memcpy(&sample,p,sizeof sample);
    if (sample.costs>(size-sizeof sample)/sizeof(MeshCost)) return;
    received=true;
    p+=sizeof sample;
    for (unsigned i=0;i<sample.costs;++i,p+=sizeof(MeshCost)) {
        MeshCost m;
        memcpy(&m,p,sizeof m);
        auto& total=costs[m.id];
        total.id=m.id;
        total.count+=m.count;
        total.tris+=m.tris;
    }
}
static void finish(unsigned frame) {
    const double ms=replay+gpuQpcMs(began,gpuQpc())-g_gpuPresentMs;
    if (!received) Log("frame audit: missing scene sample %u",frame);
    else {
        ++valid;
        for (int i=0;i<4;++i) cpu[i]+=sample.cpu[i];
        cpu[4]+=ms;
        cpu[5]+=g_gpuPresentMs;
    }
    for (int i=0;i<Views;++i) {
        if (received) rows[i].add(sample.rows[i]);
        totals[i].add(rows[i]);
        char line[1600];
        int n=snprintf(line,sizeof line,"%u",frame);
        for (double t:sample.cpu) n+=snprintf(line+n,sizeof line-n,",%.4f",received?t:-1);
        n+=snprintf(line+n,sizeof line-n,",%.4f,%.4f,%s",ms,g_gpuPresentMs,names[i]);
        n+=rows[i].text(line+n,sizeof line-n);
        x32::alog::put(framesTo,line,n);
        rows[i]={};
    }
    ++samples;
    received=false;
    view=Other;
    fog=0;
    replay=0;
    began=gpuQpc();
}
static void summary() {
    x32::alog::close_file(framesTo);
    fclose(frames);
    frames=nullptr;
    FILE* out=nullptr;
    fopen_s(&out,(base+"_summary.txt").c_str(),"wb");
    if (!out) { Log("frame audit: cannot write summary"); return; }
    fprintf(out,"frames,%u\ngpu_unavailable,%u\ngpu_overflow,%u\n",samples,g_gpuDisjoint,g_gpuOverflow);
    fprintf(out,"cpu_frames,%u\n",valid);
    if (valid) {
        fputs("mean_ms,game,lua,walk,build,replay,present\ncpu",out);
        for (double t:cpu) fprintf(out,",%.4f",t/valid);
        fputc('\n',out);
    }
    fprintf(out,"gpu_frames,%zu\npass,mean_gpu_ms\n",g_gpuRunFrameMs.size());
    for (int i=0;i<PG_COUNT;++i) {
        double sum=0;
        for (auto t:g_gpuRunMs[i]) sum+=t;
        if (sum>0) fprintf(out,"%s,%.4f\n",kGroupName[i],sum/g_gpuRunMs[i].size());
    }
    for (int i=0;i<Views;++i) {
        fprintf(out,"\n[%s]\nview,%s\n%s",names[i],columns,names[i]);
        totals[i].print(out);
    }
    std::vector<MeshCost> rank;
    for (auto& pair:costs) rank.push_back(pair.second);
    std::sort(rank.begin(),rank.end(),[](auto a,auto b) { return a.tris>b.tris || (a.tris==b.tris && a.id<b.id); });
    fputs("\nmesh,count,total_submitted_triangles\n",out);
    for (size_t i=0;i<rank.size() && i<10;++i)
        fprintf(out,"%llu,%llu,%llu\n",rank[i].id,rank[i].count,rank[i].tris);
    fclose(out);
}
static void indexed(const DrawIdxRec& d,unsigned copies) {
    auto& row=rows[view];
    row.draw(d.type,d.primCount,copies);
    if (copies!=1 || d.type<4 || d.type>6) return;
    for (auto f:FREQ) if (f&0xc0000000u) return;
    auto vs=g_shaders.find(curVS);
    if (vs==g_shaders.end() || camRelativeVs(vs->second.name)) return;
    auto rg=regs.find(vs->second.name);
    if (rg==regs.end()) return;
    const auto& r=rg->second;
    if (r.skinned || r.moved || r.vp<0 || r.vp>252 || r.world>252 || r.scale>255 || r.offset>255) return;
    float lo[4],hi[4],clip[8][4];
    if (d.baseVertex+int64_t(d.minIndex)<0 || !drawBox(d,r,lo,hi,boxes) || lo[3]!=hi[3]) return;
    for (int i=0;i<8;++i) cornerClip(r,lo,hi,i,clip[i]);
    row.box(clip,VP.Width,VP.Height,fog,d.primCount);
}
}
