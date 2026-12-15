// bsp_r4host_pt.inl (particles64_1412, 14/12/2026, CHUA THU in game) - included by bsp_r4host.cpp before routeRecInner.
// PARTICLE RECORDS (shared\particle_packet.h): OP_PT_DEF keeps a particle type; OP_PT_QUADS evaluates the particles and hands the vertices on as an ordinary
// OP_UPLOAD_BUF record (same buffer, same offset the game took), so batching, traces and buffer copies see what they always saw. Quads the game would leave out
// are skipped and the end of the range is filled with empty quads (all zero: no area).
namespace pthost {
static std::vector<std::vector<uint32_t>> g_defs;
static std::vector<uint64_t> g_rec;          // Rec + UploadBufRec + vertices
static unsigned long long g_ranges, g_parts, g_drawn, g_emptyRanges, g_noDef, g_badRec, g_defRecs;
static unsigned long long g_partsFloat, g_partsAlt;   // of the totals above
static long long g_ticks; static ULONGLONG g_lastLog; static uint32_t g_frame0; static bool g_seen;

static void logLine(bool force) {
    if (!g_seen) return;
    const ULONGLONG now = GetTickCount64();
    if (!force && now - g_lastLog < 10000) return;
    g_lastLog = now;
    LARGE_INTEGER f; QueryPerformanceFrequency(&f);
    const double frames = g_frame > g_frame0 ? g_frame - g_frame0 : 1;
    Log("pt: types %llu, ranges %llu, particles %llu, quads drawn %llu, ranges with nothing to draw %llu, unknown type %llu, bad records %llu, %.3f ms per frame on this thread",
        g_defRecs, g_ranges, g_parts, g_drawn, g_emptyRanges, g_noDef, g_badRec, g_ticks * 1000.0 / f.QuadPart / frames);
    Log("pt: of these, floating particles %llu, alternate stream %llu", g_partsFloat, g_partsAlt);
    Log("BSPCHECK pt_host_bad=%llu pt_host_drawn=%llu", g_noDef + g_badRec, g_drawn);
}
static void onRecord(const Rec* r) {
    const uint8_t* p = (const uint8_t*)(r + 1); const uint32_t n = r->size - (uint32_t)sizeof(Rec);
    if (!g_seen) { g_seen = true; g_frame0 = g_frame; g_lastLog = GetTickCount64(); Log("pt: first particle record (frame %u), CHUA THU", g_frame); }
    if (r->op == pt::OP_PT_DEF) {
        pt::DefRec d; if (n < sizeof d) { ++g_badRec; return; }
        memcpy(&d, p, sizeof d);
        if (d.id >= pt::kMaxDefs || d.bytes > n - sizeof d || !pt::Def::Check((const uint32_t*)(p + sizeof d), d.bytes)) { if (++g_badRec <= 20) Log("pt: type %u with %u bytes refused", d.id, d.bytes); return; }
        if (g_defs.size() <= d.id) g_defs.resize(d.id + 1);
        g_defs[d.id].assign((const uint32_t*)(p + sizeof d), (const uint32_t*)(p + sizeof d) + d.bytes / 4);
        ++g_defRecs; return;
    }
    LARGE_INTEGER q0, q1; QueryPerformanceCounter(&q0);
    pt::QuadsRec q; if (n < sizeof q) { ++g_badRec; return; }
    memcpy(&q, p, sizeof q);
    const uint64_t need = sizeof q + (uint64_t)q.count * sizeof(pt::Raw);
    if (q.count > pt::kChunk || need > n || !q.count) { if (++g_badRec <= 20) Log("pt: quads record of %u particles in %u bytes refused", q.count, n); return; }
    const pt::Raw* raw = (const pt::Raw*)(p + sizeof q);
    const bool flt = (q.flags & pt::QF_FLOAT) != 0;
    const uint32_t quad = flt ? pt::kFloatQuadBytes : pt::kQuadBytes;
    const uint32_t bytes = q.count * quad, recBytes = (uint32_t)(sizeof(Rec) + sizeof(UploadBufRec)) + bytes;
    g_rec.resize((recBytes + 7) / 8);
    Rec* up = (Rec*)g_rec.data(); UploadBufRec* ub = (UploadBufRec*)(up + 1); uint8_t* const out = (uint8_t*)(ub + 1);
    uint32_t drawn = 0;
    for (uint32_t i = 0; i < q.count; ++i) {
        const uint32_t id = raw[i].flags & pt::RF_DEF_MASK;
        if (id >= g_defs.size() || g_defs[id].empty()) { if (++g_noDef <= 20) Log("pt: particle of unknown type %u", id); continue; }
        const pt::Def d{g_defs[id].data(), (const pt::DefHead*)g_defs[id].data()};
        uint8_t* const dst = out + (size_t)quad * drawn;
        if ((d.h->floating != 0) != flt) { if (++g_badRec <= 20) Log("pt: type %u in a record of the other vertex kind", id); continue; }
        if (flt) { ++g_partsFloat; pt::ExpandFloat(d, q, raw[i], dst); ++drawn; continue; }
        g_partsAlt += d.h->alt;
        drawn += pt::Expand(d, q, raw[i], dst);
    }
    ++g_ranges; g_parts += q.count; g_drawn += drawn; if (!drawn) ++g_emptyRanges;
    memset(out + (size_t)quad * drawn, 0, (size_t)quad * (q.count - drawn));
    up->op = OP_UPLOAD_BUF; up->flags = 0; up->size = (recBytes + 7) & ~7u;
    *ub = {q.vb, q.offset, bytes, 0};
    QueryPerformanceCounter(&q1); g_ticks += q1.QuadPart - q0.QuadPart;
    routeRecInner(up);
    logLine(false);
}
}  // namespace pthost
