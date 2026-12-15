// bsp_r4host_fp.inl (parallel_frame_1312, 13/12/2026, CHUA THU in game) - included by bsp_r4host.cpp after the r7g / wrg .inl.
// FRAME PACKET (work\FP_DESIGN.md "Host side", shared\frame_packet.h; v2 = render64_e2_1312\CONTRACT_V2.md): shadow atlas, depth
// pre-pass, scene and reflection ranges (RangeRec::pass, one code) and E2 cascades. The DLL ([frame_packet] section)
// makes "Local\bsp_fp_<game pid>"; the host opens it (at the caps site and then at every frame end until it exists), sets
// Header::hostOpen = 1 and the caps bit fp::kHostCapFramePacket. Ring records:
//   OP_FP_FRAME  slot `slot` holds frame `frame`
//   OP_FP_RANGE  MODE_COMPARE: the next old-way draws are compared with the packet objects (mesh, args, shaders, world,
//                order, the VS / PS constant registers + samplers the shaders read and state vs the template of (camera, passGroup)); counters in fp::Header
//                MODE_NEW: the objects are drawn here with the template's state + material + mesh + the object's constants
//                (world, element scale / offset, lights, visibility), through the host's normal draw functions; the state
//                mirror is restored afterwards
//   OP_FP_CASCADE  E2: the OF_MULTI objects one shadow camera sees, drawn (NEW) or looked up among the old-way draws (COMPARE)
// The decisions are in fp_host_core.h (tested offline); this file owns the mapping and the D3D11 side.
// An older DLL / [frame_packet] shadow=0 never makes the mapping: no caps bit, g_live stays false, nothing here runs per record.
#include "fp_host_core.h"

namespace fphost {
static fph::Session g_s;
static fph::NewDrawer g_drawer;
static bool g_live;                  // the mapping is open: dispatch() calls onDispatch for every record
static bool g_gaveUp;                // a mapping exists but is not usable (version / sizes): not tried again
static HANDLE g_map; static uint8_t* g_view;
static uint32_t g_tries;
static ULONGLONG g_lastLog;
static std::vector<fph::Job> g_jobs;
static fph::Mirror g_traced;         // trace recording: the state the .bsptrace has reached (EmitDiff)

static_assert(sizeof(STREAM) == sizeof(fph::Stream) * fph::kStreams, "STREAM layout = fph::Stream");
static_assert(sizeof(VP) == 6 * sizeof(float) && sizeof(SCISSOR) == 4 * sizeof(int32_t), "viewport / scissor layout");
static fph::StateRef liveRef() {     // the host's own D3D9 state mirror (globals of bsp_r4host.cpp)
    fph::StateRef r;
    r.rs = RS; r.ss = SS; r.tex = TEX; r.vsc = VSC; r.psc = PSC; r.clip = CLIPPLANE;
    r.vs = &curVS; r.ps = &curPS; r.decl = &curDecl; r.fvf = &curFVF; r.ib = &curIB;
    r.stream = reinterpret_cast<fph::Stream*>(STREAM); r.freq = FREQ; r.rt = RT; r.ds = &DS;
    r.vp = reinterpret_cast<float*>(&VP); r.scissor = reinterpret_cast<int32_t*>(&SCISSOR);
    return r;
}
// cWorldMat register of a vertex shader: vs_regs.tsv (loadVsRegs, the same table R7.1 / scene cull use); the core uses it only
// when the packet's material has no worldReg, or to check it. A VS whose cWorldMat nobody knows (or both differ): compare counts the draw as world-bad and marks its material bad; MODE_NEW does
// not draw it (newNoTemplate) and marks the material bad, so the DLL sends it the old way.
// Called for VS and PS ids: `read` = registers / samplers the DX9 bytecode reads (Shader::fpRead, scanned at OP_CREATE_SHADER);
// compare ignores differences elsewhere (stale values of other passes). Unknown bytecode (SM1, ...) = everything is read.
static fph::ShaderRegs regsOf(void*, uint32_t vsId) {
    static std::unordered_map<uint32_t, fph::ShaderRegs> cache; static uint32_t gen = ~0u;
    if (gen != g_shaderGen) { cache.clear(); gen = g_shaderGen; }   // ids are reused after OP_DESTROY / OP_CREATE_SHADER
    auto it = cache.find(vsId); if (it != cache.end()) return it->second;
    fph::ShaderRegs r;
    auto sh = g_shaders.find(vsId);
    if (sh != g_shaders.end()) {
        r.read = sh->second.fpRead;
        if (sh->second.stage == 0) { auto rg = g_vsRegs.find(sh->second.name); if (rg != g_vsRegs.end()) r.world = rg->second.world; }
    }
    cache.emplace(vsId, r);
    return r;
}
static const char* shaderName(uint32_t id) { auto it = g_shaders.find(id); return it != g_shaders.end() ? it->second.name.c_str() : "?"; }
static void logLine(void*, const char* s) { Log("%s", s); }
static void traceEmitCb(void*, uint16_t op, const void* payload, uint32_t bytes) { traceEmit(op, payload, bytes); }

// open the mapping if the DLL made it (caps sites, then every frame end; after 600 tries only every 60th frame end)
static void tryOpen() {
    if (g_live || g_gaveUp || !H) return;
    ++g_tries; if (g_tries > 600 && g_tries % 60) return;
    char nm[64]; sprintf_s(nm, "Local\\bsp_fp_%u", (unsigned)H->gamePid);
    HANDLE m = OpenFileMappingA(FILE_MAP_ALL_ACCESS, FALSE, nm);
    if (!m) return;
    uint8_t* v = (uint8_t*)MapViewOfFile(m, FILE_MAP_ALL_ACCESS, 0, 0, 0);
    MEMORY_BASIC_INFORMATION mi{}; const size_t bytes = v && VirtualQuery(v, &mi, sizeof mi) ? mi.RegionSize : 0;
    std::string why = "MapViewOfFile failed";
    g_s.regsOf = regsOf; g_s.log = logLine; g_s.nameOf = shaderName;
    if (!v || !g_s.Attach(v, bytes, H->gamePid, why)) {
        Log("fp: %s exists but is not used: %s (the DLL keeps drawing the shadow pass the old way)", nm, why.c_str());
        if (v) UnmapViewOfFile(v); CloseHandle(m); g_gaveUp = true; return;
    }
    g_map = m; g_view = v; g_live = true;
    if (g_vsRegs.empty()) loadVsRegs();   // cWorldMat registers (vs_regs.tsv); missing file = every material world-unknown
    H->reserved[r7s::kHostCapsIndex] |= fp::kHostCapFramePacket;   // after Header::hostOpen = 1 (Attach)
    const fp::Header& h = *g_s.pv.hdr();
    Log("fp: frame packet %s open (%zu bytes, generation %u, DLL mode %u, check frames %u, %zu vs_regs): caps bit %u set (untested)",
        nm, bytes, h.generation, h.mode, h.checkFrames, g_vsRegs.size(), fp::kHostCapFramePacket);
}

// MODE_NEW: draw the jobs of one range or cascade here, in ring order, through the host's normal draw functions
static void drawJobs() {
    // frames that will not be shown skip their GPU work like every other draw (dispatch: skip_hidden)
    if (g_v.skipHidden && H->presentEvery > 1 && H->hostPresenting && (g_frame % H->presentEvery) != 0 && g_capturePath.empty() && !g_dump) {
        bool snap = false; for (const fph::Job& j : g_jobs) snap |= j.snap;
        if (snap) { const fph::StateRef live = liveRef(); g_drawer.Begin(live); for (const fph::Job& j : g_jobs) { g_drawer.Set(live, j); if (j.snap) g_s.JobState(j, live); } g_drawer.End(live); }
        g_s.c.hidden += g_jobs.size(); return; }
    if (g_upMap) upFlush();                     // batched buffer uploads reach the GPU first (as dispatch does before a draw)
    if (r7gh::g_on) r7gh::boundary();           // an open B2 shadow run ends before draws it does not know
    const fph::StateRef live = liveRef();
    g_drawer.Begin(live);
    if (g_traceRec) fph::Capture(live, g_traced);
    for (const fph::Job& j : g_jobs) {
        const uint32_t ch = g_drawer.Set(live, j);
        if (j.snap) g_s.JobState(j, live);
        vscDirty = true; if (ch & fph::CH_PSC) pscDirty = true; if (ch & fph::CH_TEX) g_texDirty = true; g_rsGen++;
        const fp::MeshDesc& m = j.obj.md;
        if (j.obj.indexed()) {
            const DrawIdxRec d{m.prim, m.baseVertex, m.minIndex, m.numVertices, m.startIndex, m.primCount};
            if (g_traceRec) { fph::EmitDiff(g_traced, live, traceEmitCb, nullptr); traceEmit(OP_DRAW_IDX, &d, sizeof d); }
            execDrawIdx(d);
        } else {
            if (g_traceRec) { fph::EmitDiff(g_traced, live, traceEmitCb, nullptr); traceEmitU(OP_DRAW, {m.prim, m.startIndex, m.primCount}); }
            execDraw(m.prim, m.startIndex, m.primCount);
        }
        // what dispatch() does after a draw of the ring (diagnostics name the right draw; GUI objects come here since DRAFT_7)
        if (g_probePending) probeAfterDraw("packet draw");
        if (wrg::g_attrPending) wrg::attrAfterDraw();
    }
    g_drawer.End(live);
    vscDirty = pscDirty = g_texDirty = true; g_rsGen++;
    if (g_traceRec) fph::EmitDiff(g_traced, live, traceEmitCb, nullptr);   // the trace is back at the ring's state
}

// OP_FP_FRAME / OP_FP_RANGE / OP_FP_CASCADE (routeRecInner: ops >= OP_COUNT)
static void onRecord(const Rec* r) {
    if (!g_live) { WARN_ONCE("fpnomap", "fp: op 0x%X without an open frame packet (replay of a trace?): skipped", r->op); return; }
    const uint8_t* p = (const uint8_t*)(r + 1); const uint32_t n = r->size - (uint32_t)sizeof(Rec);
    if (r->op == fp::OP_FP_FRAME && n >= sizeof(fp::FrameRec)) { fp::FrameRec f; memcpy(&f, p, sizeof f); g_s.OnFrame(f); }
    else if (r->op == fp::OP_FP_RANGE && n >= sizeof(fp::RangeRec)) {
        fp::RangeRec rr; memcpy(&rr, p, sizeof rr);
        const fph::StateRef live = liveRef();
        g_s.OnRange(rr, g_jobs, &live);
        if (!g_jobs.empty()) drawJobs();
    } else if (r->op == fp::OP_FP_CASCADE && n >= sizeof(fp::CascadeRec)) {
        fp::CascadeRec cr; memcpy(&cr, p, sizeof cr);
        g_s.OnCascade(cr, g_jobs);
        if (!g_jobs.empty()) drawJobs();
    } else WARN_ONCE("fpsize" + std::to_string(r->op), "fp: op 0x%X with %u bytes payload: skipped", r->op, n);
}

static void logLine10s(bool force) {
    const ULONGLONG now = GetTickCount64();
    if (!force && now - g_lastLog < 10000) return;
    g_lastLog = now;
    const fph::Counters& c = g_s.c;
    Log("fp: frames %llu (packet %llu, bad %llu), ranges new %llu cmp %llu bad %llu (objects bad %llu, stale %llu/%llu, generations %llu)",
        c.frames, c.packetFrames, c.badFrames, c.rangesNew, c.rangesCmp, c.rangesBad, c.objectsBad, c.staleRanges, c.staleObjects, c.genChanges);
    Log("fp: new draws %u ranges %u no-template %u (no cWorldMat %llu), templates %llu (armed without draw %llu), order bad %llu, hidden %llu",
        c.newDraws, c.newRanges, c.newNoTemplate, c.newNoWorld, c.templates, c.templateNoDraw, c.newOrderBad, c.hidden);
    Log("fp: cmp frames %u draws %u matched %u bad %u (mesh %u args %u world %u order %u const %u shader %u; state %llu, no template %llu, world inexact %llu, no cWorldMat %llu) missing %u extra %u (other draws in window %llu), materials marked bad %llu, tried again %llu",
        c.cmpFrames, c.cmpDraws, c.cmpMatched, c.cmpBad, c.cmpBadMesh, c.cmpBadArgs, c.cmpBadWorld, c.cmpBadOrder, c.cmpBadConst, c.cmpBadShader,
        c.cmpState, c.cmpNoTemplate, c.cmpWorldInexact, c.cmpWorldNoReg, c.cmpMissing, c.cmpExtra, c.windowOther, c.materialsMarked, c.materialsForgiven);
    static const char* const kPass[8] = {"?", "shadow", "drsh", "scene", "reflection", "gui", "6", "7"};
    std::string passes;   // only the passes that had packet objects
    for (int p = 0; p < 8; p++) if (c.passBad[p] || c.passMatched[p] || c.passNew[p] || c.passNotDrawn[p]) {
        char b[128]; sprintf_s(b, " %s: matched %u bad %u new %u not drawn %u;", kPass[p], c.passMatched[p], c.passBad[p], c.passNew[p], c.passNotDrawn[p]); passes += b;
    }
    if (!passes.empty()) Log("fp: per pass:%s own constants (elements / lights / visibility) wrong in %llu draws, element registers past the mesh's count differing %llu, cWorldMat register conflicts %llu", passes.c_str(), c.cmpOwnConst, c.cmpElemPast, c.worldConflict);
    if (c.e2Ranges || c.e2CmpBad || c.e2NotDrawn)
        Log("fp: e2 cascades %u: cmp %u bad %u (only in another pass group %llu, old draw itself bad %llu; world inexact %llu), old-way draws without an E2 object %llu; new draws %u not drawn %u; not of that camera %llu",
            c.e2Ranges, c.e2Cmp, c.e2CmpBad, c.e2OtherGroup, c.e2OnlyBadDraw, c.e2Inexact, c.e2OldUnclaimed, c.e2Draws, c.e2NotDrawn, c.e2Masked);
    Log("fp: instancing candidates (same mesh + material) %llu groups / %llu objects per range, %llu / %llu per frame",
        c.rangeGroups, c.rangeGroupObjs, c.frameGroups, c.frameGroupObjs);
    std::string regs;   // registers that most often differed from the template (what a template + world misses)
    for (int f = 0; f < 2; f++) {
        std::vector<std::pair<uint64_t, uint32_t>> v;
        for (uint32_t r = 0; r < fph::kRegs; r++) if (c.constRegDiff[f][r]) v.push_back({c.constRegDiff[f][r], r});
        std::sort(v.rbegin(), v.rend());
        for (size_t i = 0; i < v.size() && i < 8; i++) { char b[48]; sprintf_s(b, " %s c%u x%llu", f ? "ps" : "vs", v[i].second, v[i].first); regs += b; }
    }
    if (!regs.empty()) Log("fp: constant registers differing from the template:%s", regs.c_str());
    Log("fp: stale (not read by the draw's shaders, not bad): %llu register / %llu sampler differences, %llu matched draws had only stale ones; %llu compares with a shader of unknown reads (all registers checked)",
        c.staleRegDiffs, c.staleSamplerDiffs, c.cmpStaleOnly, c.readUnknown);
}

// every record dispatch() executes while the mapping is open (before the skip of hidden frames: templates and compare
// still see every draw)
static void onDispatch(const Rec* rec) {
    const uint32_t* u = (const uint32_t*)(rec + 1);
    fph::DrawArgs a{};
    switch (rec->op) {
    case OP_DRAW: a = {fph::DK_SEQ, u[0], 0, 0, 0, u[1], u[2]}; break;
    case OP_DRAW_IDX: { const DrawIdxRec& d = *(const DrawIdxRec*)u; a = {fph::DK_INDEXED, d.type, d.baseVertex, d.minIndex, d.numVertices, d.startIndex, d.primCount}; } break;
    case OP_DRAW_UP: a = {fph::DK_UP, u[0], 0, 0, 0, 0, u[1]}; break;
    case OP_DRAW_IDX_UP: { const DrawIdxUpRec& d = *(const DrawIdxUpRec*)u; a = {fph::DK_UP, d.type, 0, d.minIndex, d.numVertices, 0, d.primCount}; } break;
    case OP_FRAME_END: g_s.OnFrameEnd(u[0]); logLine10s(false); return;
    default: return;
    }
    g_s.OnOldDraw(liveRef(), a);
}

// OP_FRAME_END while the mapping is not open (yet)
static inline void frameEndIdle() { if (!g_live) tryOpen(); }

// end of the session: summary + BSPCHECK line, hostOpen = 0, caps bit cleared (the DLL stops sending ranges)
static void exitSummary() {
    if (!g_live) return;
    logLine10s(true);
    const fph::Counters& c = g_s.c;
    Log("BSPCHECK fp_host_open=1 fp_host_new_draws=%u fp_host_new_no_template=%u fp_host_cmp_draws=%u fp_host_cmp_matched=%u fp_host_cmp_bad=%u fp_host_cmp_missing=%u fp_host_cmp_extra=%u fp_host_bad=%llu",
        c.newDraws, c.newNoTemplate, c.cmpDraws, c.cmpMatched, c.cmpBad, c.cmpMissing, c.cmpExtra, (unsigned long long)g_s.BadTotal());
    Log("BSPCHECK fp_host_shadow_bad=%u fp_host_shadow_matched=%u fp_host_shadow_not_drawn=%u fp_host_drsh_bad=%u fp_host_drsh_matched=%u fp_host_drsh_not_drawn=%u fp_host_scene_bad=%u fp_host_scene_matched=%u fp_host_scene_not_drawn=%u fp_host_refl_bad=%u fp_host_refl_matched=%u fp_host_refl_not_drawn=%u",
        c.passBad[fp::PASS_SHADOW], c.passMatched[fp::PASS_SHADOW], c.passNotDrawn[fp::PASS_SHADOW], c.passBad[fp::PASS_DRSH], c.passMatched[fp::PASS_DRSH], c.passNotDrawn[fp::PASS_DRSH],
        c.passBad[fp::PASS_SCNE], c.passMatched[fp::PASS_SCNE], c.passNotDrawn[fp::PASS_SCNE], c.passBad[fp::PASS_REFLECT], c.passMatched[fp::PASS_REFLECT], c.passNotDrawn[fp::PASS_REFLECT]);
    Log("BSPCHECK fp_host_e2_cmp=%u fp_host_e2_cmp_bad=%u fp_host_e2_old_unclaimed=%llu fp_host_e2_draws=%u fp_host_e2_not_drawn=%u fp_host_e2_ranges=%u",
        c.e2Cmp, c.e2CmpBad, (unsigned long long)c.e2OldUnclaimed, c.e2Draws, c.e2NotDrawn, c.e2Ranges);
    H->reserved[r7s::kHostCapsIndex] &= ~fp::kHostCapFramePacket;
    g_s.Detach();
    UnmapViewOfFile(g_view); CloseHandle(g_map); g_view = nullptr; g_map = nullptr; g_live = false;
}
}  // namespace fphost
