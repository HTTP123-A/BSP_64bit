// DYNCAP B7 (08/12, collide-cpp): chup trang thai Dyn quanh 3 pha cua substep 0xC5BB30 -> dyncap.bin,
// de MOD\migrate\collide (C++ x64: SAP + narrowphase + LCP) chay lai va so contact / xung luc.
//   bsp_ultra.ini [dyncap] enabled=1 frames=1200 skip=200 only_contacts=1 file=dyncap.bin
//     frames        : so substep toi da ghi (moi substep 3 frame P0/P1/P2)
//     skip          : bo qua N substep dau (luc nap man)
//     only_contacts : chi ghi substep co manifold sau narrowphase (P1 > 0)
// Hook (thay lenh call rel32 tai cho goi trong 0xC5BB30, byte goc da kiem bang tools\exe.py, khong ai va):
//   0xC5BB66 call 0xC57070 (pha va cham)      -> P0 truoc, roi goi goc
//   0xC5BBBE call 0xC4B610 (CreateGroups)     -> P1 (manifold sau narrowphase), roi goi goc
//   0xC5C491 call 0xC5B1B0 (UpdatePosition)   -> P2 (sau solver: v/w/pv/pw + xung luc da ghi lai), roi goi goc
// Chi doc bo nho game, khong ghi gi; moi thanh ghi + co duoc giu (pushad/pushfd), x87 rong o ca 3 cho goi.
// Substep chay tren main thread (0x875E0C) -> khong can khoa. Doc mau dia hinh/hull qua __try (SEH).
// Layout: repo decompile DYN_BODY_CREATION, RIGID_BODY_INTEGRATION, DYN_COLLISION_PASS, DYN_CONTACT_SOLVER,
// NATIVE_DYN_TERRAIN_CONVEX_R145, NATIVE_DYN_PRIMITIVE_DISPATCH_R141. CHUA THU trong game.
#ifndef _CRT_SECURE_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS
#endif
#include "box_set.h"
#include "ultra.h"
#include "dyn_cap.h"
#include "dyncap_types.h"
#include "dyncap_layout.h"
#include "dyncap_sink.h"
#include <cstdio>
#include <cstring>
#include <emmintrin.h>
#include <set>
#include <vector>

namespace ultra::dyncap {
namespace {
static_assert(sizeof(void*) == 4, "exe structs exist only in the 32-bit DLL");

constexpr uintptr_t kSiteCollide = 0xC5BB66, kSiteGroups = 0xC5BBBE, kSitePosition = 0xC5C491;
constexpr uintptr_t kCollide = 0xC57070, kGroups = 0xC4B610, kPosition = 0xC5B1B0;
const uint8_t kOrigCollide[5] = {0xE8, 0x05, 0xB5, 0xFF, 0xFF};
const uint8_t kOrigGroups[5] = {0xE8, 0x4D, 0xFA, 0xFE, 0xFF};
const uint8_t kOrigPosition[5] = {0xE8, 0x1A, 0xED, 0xFF, 0xFF};
constexpr uintptr_t kGame = 0xE188A8;   // [[game]+18h] = Dyn world (0x875E0C)

uintptr_t g_fnCollide = kCollide, g_fnGroups = kGroups, g_fnPosition = kPosition;
uintptr_t g_backCollide = kSiteCollide + 5, g_backGroups = kSiteGroups + 5, g_backPosition = kSitePosition + 5;

FILE* g_file;
long g_frames, g_skip, g_onlyContacts;
long g_step, g_written, g_dropped, g_faults, g_worldMismatch;
float g_staticNear = 20.0f;                 // [dyncap] static_near (m): chi chup body tinh gan body dong; < 0 = tat ca
long long g_staticSeen, g_staticKept;
bool g_active;                               // substep hien tai dang duoc chup (file)
const Sink* g_sink;                          // module nhan them (adapter ring 64-bit), dyncap_sink.h
bool g_hooked;
std::vector<uint8_t> g_p0;                   // P0 giu trong bo nho cho toi P1 (only_contacts)
std::set<uint32_t> g_hullSeen, g_terrSeen;
LARGE_INTEGER g_freq;
double g_usTotal;

template <class T> void Put(std::vector<uint8_t>& b, const T& v) {
    const auto* p = reinterpret_cast<const uint8_t*>(&v);
    b.insert(b.end(), p, p + sizeof v);
}

// chunk hull / dia hinh: ra file (neu [dyncap] mo file) va ra sink
void EmitChunk(const Legacy32_DynCapChunk& c, const void* head, size_t headBytes, const void* data, size_t dataBytes) {
    if (g_file) { fwrite(&c, sizeof c, 1, g_file); fwrite(head, headBytes, 1, g_file); if (dataBytes) fwrite(data, dataBytes, 1, g_file); }
    if (g_sink && g_sink->lib) {
        std::vector<uint8_t> b;
        b.reserve(sizeof c + headBytes + dataBytes);
        Put(b, c);
        b.insert(b.end(), static_cast<const uint8_t*>(head), static_cast<const uint8_t*>(head) + headBytes);
        if (dataBytes) b.insert(b.end(), static_cast<const uint8_t*>(data), static_cast<const uint8_t*>(data) + dataBytes);
        g_sink->lib(b.data(), b.size());
    }
}

bool SafeCopy(void* dst, const void* src, size_t n) {
    __try { memcpy(dst, src, n); return true; }
    __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
}

void EmitHull(uint32_t key) {
    if (!key || g_hullSeen.count(key)) return;
    g_hullSeen.insert(key);
    const uint8_t* mesh = reinterpret_cast<const uint8_t*>(key);
    Legacy32_DynCapHull h = {};
    uint32_t vptr = 0, n = 0;
    if (!SafeCopy(&vptr, mesh, 4) || !SafeCopy(&n, mesh + 4, 4) || !SafeCopy(h.box, mesh + 0x18, 24) || n > 65536 || !Ptr(reinterpret_cast<void*>(vptr))) {
        ++g_faults; return;
    }
    std::vector<uint8_t> v(size_t(n) * 16);
    if (n && !SafeCopy(v.data(), reinterpret_cast<const void*>(vptr), v.size())) { ++g_faults; return; }
    h.key = key; h.n_vert = n;
    Legacy32_DynCapChunk c = {DC_HULL, uint32_t(sizeof h + v.size())};
    EmitChunk(c, &h, sizeof h, v.data(), v.size());
}

void EmitTerrain(const uint8_t* shape, uint32_t key) {
    if (!key || g_terrSeen.count(key)) return;
    g_terrSeen.insert(key);
    Legacy32_DynCapTerrain t = {};
    t.key = key;
    t.cols = Field<uint32_t>(shape, 0x214); t.rows = Field<uint32_t>(shape, 0x218); t.mode = Field<uint32_t>(shape, 0x22C);
    t.elem_bytes = t.mode == 1 ? 2 : 4;
    if (t.cols == 0 || t.rows == 0 || uint64_t(t.cols) * t.rows > (64u << 20) / t.elem_bytes) { ++g_faults; return; }
    t.dump_cols = t.cols;
    std::vector<uint8_t> d;
    // R145: kiem bien bao gom, lay mau ca o phai/duoi -> thu chep them 1 hang (+1 phan tu)
    for (uint32_t rows : {t.rows + 1, t.rows}) {
        d.resize((size_t(rows) * t.cols + (rows > t.rows ? 1 : 0)) * t.elem_bytes);
        if (SafeCopy(d.data(), reinterpret_cast<const void*>(key), d.size())) { t.dump_rows = rows; break; }
        d.clear();
    }
    if (d.empty()) { ++g_faults; return; }
    Legacy32_DynCapChunk c = {DC_TERRAIN, uint32_t(sizeof t + d.size())};
    EmitChunk(c, &t, sizeof t, d.data(), d.size());
    Log("dyncap: dia hinh %08X %ux%u mode %u, chep %u hang", key, t.cols, t.rows, t.mode, t.dump_rows);
}

void AddBody(const uint8_t* b, std::vector<Legacy32_DynCapBody>& bodies, std::vector<Legacy32_DynCapShape>& shapes) {
    Legacy32_DynCapBody o = {};
    o.key = uint32_t(reinterpret_cast<uintptr_t>(b));
    o.flags = Field<uint32_t>(b, 0x50);
    memcpy(o.xf, b + 0x08, 48);
    memcpy(o.box, b + 0x38, 24);
    const uint8_t* proxy = Field<uint8_t*>(b, 0x60);
    if (Ptr(proxy)) { memcpy(o.proxy, proxy + 0x04, 12); memcpy(o.proxy + 3, proxy + 0x10, 12); }
    const uint8_t* m = Field<uint8_t*>(b, 0x04);
    if (Ptr(m)) {
        memcpy(o.v, m + 0x00, 12); memcpy(o.w, m + 0x0C, 12);
        o.max_v = Field<float>(m, 0x18); o.max_w = Field<float>(m, 0x1C);
        memcpy(o.pv, m + 0x20, 12); memcpy(o.pw, m + 0x2C, 12);
        memcpy(o.force, m + 0x38, 12); memcpy(o.torque, m + 0x44, 12);
        o.inv_mass = Field<float>(m, 0x50);
        memcpy(o.inv_i_local, m + 0x54, 12); memcpy(o.inv_i_world, m + 0x60, 36);
        o.confine = Field<uint8_t>(m, 0xB4);
        o.lin_damp = Field<float>(m, 0xB8); o.ang_damp = Field<float>(m, 0xBC);
    }
    const uint8_t* cb = Field<uint8_t*>(b, 0x68);
    o.has_cb = Ptr(cb) ? 1 : 0;
    if (Ptr(cb)) o.cb_mask = Field<uint32_t>(cb, 4);
    o.first_shape = uint32_t(shapes.size());
    int n = 0;
    for (const uint8_t* s = Field<uint8_t*>(b, 0x70); Ptr(s) && n < 64; s = Field<uint8_t*>(s, 0x208), ++n) {
        Legacy32_DynCapShape sh = {};
        sh.body_key = o.key;
        sh.kind = Field<uint32_t>(s, 0x08);
        sh.restitution = Field<float>(s, 0x24); sh.friction = Field<float>(s, 0x28);
        sh.group = Field<uint32_t>(s, 0x2C); sh.mask = Field<uint32_t>(s, 0x30);
        memcpy(sh.xf, s + 0x34, 48);
        switch (sh.kind) {
        case DC_KIND_SPHERE: sh.p[0] = Field<float>(s, 0x210); break;
        case DC_KIND_BOX: memcpy(sh.p, s + 0x210, 12); break;
        case DC_KIND_CONVEX: sh.data_key = Field<uint32_t>(s, 0x210); EmitHull(sh.data_key); break;
        case DC_KIND_TERRAIN:
            sh.data_key = Field<uint32_t>(s, 0x210);
            sh.p[0] = float(Field<uint32_t>(s, 0x214)); sh.p[1] = float(Field<uint32_t>(s, 0x218));
            sh.p[2] = Field<float>(s, 0x21C); sh.p[3] = Field<float>(s, 0x220);
            sh.p[4] = Field<float>(s, 0x224); sh.p[5] = Field<float>(s, 0x228); sh.p[6] = float(Field<uint32_t>(s, 0x22C));
            EmitTerrain(s, sh.data_key);
            break;
        default: memcpy(sh.p, s + 0x210, 32); break;   // kind la: ghi tho de doc sau
        }
        shapes.push_back(sh);
    }
    o.n_shape = uint16_t(n);
    bodies.push_back(o);
}

// AABB the gioi tu hop local B+38h/+44h va xf B+08h (p' = px*r0 + py*r1 + pz*r2 + t): khong dua vao proxy SAP.
struct Aabb { float lo[3], hi[3]; };
Aabb BodyBox(const uint8_t* b, float margin) {
    float xf[12], bx[6];
    memcpy(xf, b + 0x08, 48); memcpy(bx, b + 0x38, 24);
    Aabb a;
    for (int k = 0; k < 3; ++k) {
        float c = xf[9 + k], h = margin;
        for (int i = 0; i < 3; ++i) {
            const float r = xf[i * 3 + k];
            c += 0.5f * (bx[i] + bx[3 + i]) * r;
            h += 0.5f * (bx[3 + i] - bx[i]) * (r < 0 ? -r : r);
        }
        a.lo[k] = c - h; a.hi[k] = c + h;
    }
    return a;
}
static bool g_cleanFrame, g_simdBoxes;   // [clean_cpp] dyncap / dyncap_simd
static unsigned long long g_cleanFrames;

template<bool Clean>
Aabb FrameBox(const uint8_t* body, float margin) {
    if constexpr (Clean) {
        clean::BodyGeometry geometry;
        memcpy(&geometry, body + 0x08, sizeof geometry);
        const auto bounds = clean::BodyBox(geometry, margin);
        // Preserve the legacy operand order when the NaN payload is observable.
        if (clean::HasNaN(bounds)) return BodyBox(body, margin);
        Aabb result;
        memcpy(&result, &bounds, sizeof result);
        return result;
    }
    return BodyBox(body, margin);
}

template<class T>
void AppendRecords(std::vector<uint8_t>& buf, const std::vector<T>& records) {
    if (records.empty()) return;
    const auto* begin = reinterpret_cast<const uint8_t*>(records.data());
    buf.insert(buf.end(), begin, begin + records.size() * sizeof(T));
}

bool Overlap(const Aabb& a, const Aabb& b) {
    return a.lo[0] <= b.hi[0] && b.lo[0] <= a.hi[0] && a.lo[1] <= b.hi[1] && b.lo[1] <= a.hi[1] && a.lo[2] <= b.hi[2] && b.lo[2] <= a.hi[2];
}

// Dung 1 frame vao buf (chunk header + payload). Tra so manifold.
// Body tinh: ban do co ~10 000 o dia hinh 33x33 (IJN01 08/12: 3,9 MB/frame) -> chi giu body tinh co AABB cham AABB
// (+static_near) cua mot body dong, hoac co trong manifold. Broadphase / narrowphase khong doi (cap xa bi SAP loai).
uint32_t BuildOriginalFrame(uint8_t* world, uint32_t phase, std::vector<uint8_t>& buf) {
    std::vector<Legacy32_DynCapBody> bodies;
    std::vector<Legacy32_DynCapShape> shapes;
    std::vector<Legacy32_DynCapManifold> man;
    // body dong: world+204h .. sentinel world+208h (next B+84h); body tinh: pool world+4Ch, head [world+E0h], sentinel world+E4h
    int guard = 0;
    const uint8_t* scene = Field<uint8_t*>(world, 0x444);
    const uint8_t* cont = Ptr(scene) ? Field<uint8_t*>(scene, 0xB0) : nullptr;
    std::vector<uint32_t> manKeys;
    if (Ptr(cont)) {
        int g = 0;
        for (const uint8_t* m = Field<uint8_t*>(cont, 0xEC); m != cont + 0xF0 && Ptr(m) && g < 40000; m = Field<uint8_t*>(m, 0xDC), ++g) {
            manKeys.push_back(Field<uint32_t>(m, 0xCC)); manKeys.push_back(Field<uint32_t>(m, 0xD0));
        }
    }
    std::vector<Aabb> dyn;
    for (uint8_t* b = Field<uint8_t*>(world, 0x204); b != world + 0x208 && Ptr(b) && guard < 20000; b = Field<uint8_t*>(b, 0x84), ++guard) {
        AddBody(b, bodies, shapes);
        if (g_staticNear >= 0) dyn.push_back(BodyBox(b, g_staticNear));
    }
    BoxSet moving;
    if (g_simdBoxes) for (const Aabb& d : dyn) moving.add(d.lo, d.hi);
    for (uint8_t* b = Field<uint8_t*>(world, 0xE0); b != world + 0xE4 && Ptr(b) && guard < 40000; b = Field<uint8_t*>(b, 0x84), ++guard) {
        ++g_staticSeen;
        bool keep = g_staticNear < 0;
        if (!keep) {
            const uint32_t key = uint32_t(reinterpret_cast<uintptr_t>(b));
            for (uint32_t k : manKeys) if (k == key) { keep = true; break; }
        }
        if (!keep) {
            const Aabb s = BodyBox(b, 0.0f);
            if (g_simdBoxes) keep = moving.touches(s.lo, s.hi);
            else for (const Aabb& d : dyn) if (Overlap(s, d)) { keep = true; break; }
        }
        if (!keep) continue;
        ++g_staticKept;
        AddBody(b, bodies, shapes);
    }
    if (Ptr(cont)) {
        int g = 0;
        for (const uint8_t* m = Field<uint8_t*>(cont, 0xEC); m != cont + 0xF0 && Ptr(m) && g < 40000; m = Field<uint8_t*>(m, 0xDC), ++g) {
            Legacy32_DynCapManifold o = {};
            o.a_key = Field<uint32_t>(m, 0xCC); o.b_key = Field<uint32_t>(m, 0xD0);
            o.friction = Field<float>(m, 0x00); o.restitution = Field<float>(m, 0x04);
            o.count = Field<int32_t>(m, 0xC8); o.mark = Field<int16_t>(m, 0xD4);
            memcpy(o.pt, m + 0x08, sizeof o.pt);
            man.push_back(o);
        }
    }
    Legacy32_DynCapWorld w = {};
    w.step = uint32_t(g_step); w.phase = phase;
    w.sim_count = Field<uint32_t>(world, 0x2C);
    w.dt = Field<float>(world, 0x00);
    memcpy(w.gravity, world + 0x04, 12);
    w.mode = Field<int32_t>(world, 0x10);
    w.w14 = Field<float>(world, 0x14); w.bias_frac = Field<float>(world, 0x18); w.w1C = Field<float>(world, 0x1C);
    w.warm = Field<float>(world, 0x20); w.max_depth = Field<float>(world, 0x28);
    w.iterations = Field<int32_t>(world, 0x38);
    w.n_body = uint32_t(bodies.size()); w.n_shape = uint32_t(shapes.size()); w.n_manifold = uint32_t(man.size());
    uint16_t cw; __asm fnstcw cw;
    w.x87_cw = cw; w.mxcsr = _mm_getcsr();
    Legacy32_DynCapChunk c = {DC_FRAME, uint32_t(sizeof w + bodies.size() * sizeof(Legacy32_DynCapBody) +
                                                 shapes.size() * sizeof(Legacy32_DynCapShape) + man.size() * sizeof(Legacy32_DynCapManifold))};
    buf.clear();
    buf.reserve(sizeof c + c.bytes);
    Put(buf, c); Put(buf, w);
    for (auto& b : bodies) Put(buf, b);
    for (auto& s : shapes) Put(buf, s);
    for (auto& m : man) Put(buf, m);
    return w.n_manifold;
}

void AddCleanBody(const uint8_t* b, std::vector<Legacy32_DynCapBody>& bodies, std::vector<Legacy32_DynCapShape>& shapes) {
    const auto& body = *reinterpret_cast<const clean::Body*>(b);
    Legacy32_DynCapBody o = {};
    o.key = uint32_t(reinterpret_cast<uintptr_t>(b));
    o.flags = clean::Read<uint32_t>(&body.flags);
    memcpy(o.xf, &body.transform, 48);
    memcpy(o.box, &body.box, 24);
    const uint8_t* proxy = clean::Decode(&body.proxy);
    if (Ptr(proxy)) { memcpy(o.proxy, &reinterpret_cast<const clean::Proxy*>(proxy)->low, 12); memcpy(o.proxy + 3, &reinterpret_cast<const clean::Proxy*>(proxy)->high, 12); }
    const uint8_t* m = clean::Decode(&body.motion);
    if (Ptr(m)) {
        const auto& motion = *reinterpret_cast<const clean::Motion*>(m);
        memcpy(o.v, &motion.v, 12); memcpy(o.w, &motion.w, 12);
        o.max_v = clean::Read<float>(&motion.maxV); o.max_w = clean::Read<float>(&motion.maxW);
        memcpy(o.pv, &motion.pv, 12); memcpy(o.pw, &motion.pw, 12);
        memcpy(o.force, &motion.force, 12); memcpy(o.torque, &motion.torque, 12);
        o.inv_mass = clean::Read<float>(&motion.invMass);
        memcpy(o.inv_i_local, &motion.invILocal, 12); memcpy(o.inv_i_world, &motion.invIWorld, 36);
        o.confine = clean::Read<uint8_t>(&motion.confine);
        o.lin_damp = clean::Read<float>(&motion.linDamp); o.ang_damp = clean::Read<float>(&motion.angDamp);
    }
    const uint8_t* cb = clean::Decode(&body.callback);
    o.has_cb = Ptr(cb) ? 1 : 0;
    if (Ptr(cb)) o.cb_mask = clean::Read<uint32_t>(&reinterpret_cast<const clean::Callback*>(cb)->mask);
    o.first_shape = uint32_t(shapes.size());
    int n = 0;
    for (const uint8_t* s = clean::Decode(&body.firstShape); Ptr(s) && n < 64; s = clean::Decode(&reinterpret_cast<const clean::Shape*>(s)->next), ++n) {
        const auto& shape = *reinterpret_cast<const clean::Shape*>(s);
        Legacy32_DynCapShape sh = {};
        sh.body_key = o.key;
        sh.kind = clean::Read<uint32_t>(&shape.kind);
        sh.restitution = clean::Read<float>(&shape.restitution); sh.friction = clean::Read<float>(&shape.friction);
        sh.group = clean::Read<uint32_t>(&shape.group); sh.mask = clean::Read<uint32_t>(&shape.mask);
        memcpy(sh.xf, &shape.transform, 48);
        switch (sh.kind) {
        case DC_KIND_SPHERE: sh.p[0] = clean::Read<float>(&shape.parameters); break;
        case DC_KIND_BOX: memcpy(sh.p, &shape.parameters, 12); break;
        case DC_KIND_CONVEX: sh.data_key = clean::Read<uint32_t>(&shape.parameters); EmitHull(sh.data_key); break;
        case DC_KIND_TERRAIN:
            sh.data_key = clean::Read<uint32_t>(&shape.parameters);
            sh.p[0] = float(clean::Read<uint32_t>(shape.parameters + 4)); sh.p[1] = float(clean::Read<uint32_t>(shape.parameters + 8));
            sh.p[2] = clean::Read<float>(shape.parameters + 12); sh.p[3] = clean::Read<float>(shape.parameters + 16);
            sh.p[4] = clean::Read<float>(shape.parameters + 20); sh.p[5] = clean::Read<float>(shape.parameters + 24); sh.p[6] = float(clean::Read<uint32_t>(shape.parameters + 28));
            EmitTerrain(s, sh.data_key);
            break;
        default: memcpy(sh.p, &shape.parameters, 32); break;   // kind la: ghi tho de doc sau
        }
        shapes.push_back(sh);
    }
    o.n_shape = uint16_t(n);
    bodies.push_back(o);
}

// Main-thread capture. Keep the geometry, shape head and floating-point mode
// with the result. An address disappearing for a capture expires its entry.
struct StaticBoxEntry {
    const uint8_t* body;
    clean::BodyGeometry geometry;
    uint32_t shape, csr;
    uint16_t cw;
    unsigned long long frame;
    Aabb bounds;
};
static StaticBoxEntry g_staticBoxes[2048]{};

Aabb StaticBox(const uint8_t* body, uint16_t cw) {
    auto& entry = g_staticBoxes[(uintptr_t(body) >> 4) % 2048];
    const uint32_t csr = _mm_getcsr();
    const uint32_t shape = clean::Read<uint32_t>(body + 0x70);
    // MXCSR is serialized. Only reuse when every previously observed sticky
    // flag is already set and all exception masks and arithmetic modes match.
    if (entry.body == body && g_cleanFrames - entry.frame <= 1 &&
        entry.cw == cw && (cw & 63) == 63 && (csr & 0x1f80) == 0x1f80 &&
        (csr & ~63u) == (entry.csr & ~63u) && (entry.csr & ~csr) == 0 &&
        entry.shape == shape && !memcmp(&entry.geometry, body + 8, sizeof entry.geometry)) {
        entry.frame = g_cleanFrames;
        return entry.bounds;
    }
    entry.bounds = FrameBox<true>(body, 0.0f);
    memcpy(&entry.geometry, body + 8, sizeof entry.geometry);
    entry.body = body;
    entry.shape = shape;
    entry.cw = cw;
    entry.csr = _mm_getcsr();
    entry.frame = g_cleanFrames;
    return entry.bounds;
}


// Overlap tests X first. If all X endpoints are normal numbers, integer
// comparisons can reject the same pairs without changing floating-point status.
struct DynamicRegion {
    uint32_t minimum = UINT32_MAX, maximum = 0;
    bool usable = true;
    static bool key(const float& value, uint32_t& result) {
        uint32_t bits;
        memcpy(&bits, &value, sizeof bits);
        const uint32_t exponent = bits & 0x7f800000u;
        if (!exponent || exponent == 0x7f800000u) return false;
        result = bits & 0x80000000u ? ~bits : bits ^ 0x80000000u;
        return true;
    }
    void include(const Aabb& box) {
        uint32_t lo, hi;
        if (!key(box.lo[0], lo) || !key(box.hi[0], hi)) {
            usable = false;
            return;
        }
        if (lo < minimum) minimum = lo;
        if (hi > maximum) maximum = hi;
    }
    bool outside(const Aabb& box) const {
        uint32_t lo, hi;
        return usable && key(box.lo[0], lo) && key(box.hi[0], hi) &&
               (lo > maximum || hi < minimum);
    }
};

uint32_t BuildCleanFrame(uint8_t* world, uint32_t phase, std::vector<uint8_t>& buf) {
    const auto& worldFields = *reinterpret_cast<const clean::World*>(world);
    std::vector<Legacy32_DynCapBody> bodies;
    std::vector<Legacy32_DynCapShape> shapes;
    std::vector<Legacy32_DynCapManifold> man;
    // body dong: world+204h .. sentinel world+208h (next B+84h); body tinh: pool world+4Ch, head [world+E0h], sentinel world+E4h
    int guard = 0;
    const uint8_t* scene = clean::Decode(&worldFields.scene);
    const uint8_t* cont = Ptr(scene) ? clean::Decode(&reinterpret_cast<const clean::Scene*>(scene)->contacts) : nullptr;
    std::vector<uint32_t> manKeys;
    if (Ptr(cont)) {
        int g = 0;
        for (const uint8_t* m = clean::Decode(&reinterpret_cast<const clean::Contacts*>(cont)->head); m != &reinterpret_cast<const clean::Contacts*>(cont)->end && Ptr(m) && g < 40000; m = clean::Decode(&reinterpret_cast<const clean::Manifold*>(m)->next), ++g) {
            manKeys.push_back(clean::Read<uint32_t>(&reinterpret_cast<const clean::Manifold*>(m)->bodyA)); manKeys.push_back(clean::Read<uint32_t>(&reinterpret_cast<const clean::Manifold*>(m)->bodyB));
        }
    }
    uint16_t cw; __asm fnstcw cw;
    DynamicRegion region;
    std::vector<Aabb> dyn;
    for (uint8_t* b = clean::Decode(&worldFields.dynamicHead); b != &worldFields.dynamicEnd && Ptr(b) && guard < 20000; b = clean::Decode(&reinterpret_cast<const clean::Body*>(b)->next), ++guard) {
        AddCleanBody(b, bodies, shapes);
        if (g_staticNear >= 0) dyn.push_back(FrameBox<true>(b, g_staticNear));
    }
    for (const auto& box : dyn) region.include(box);
    BoxSet moving;
    if (g_simdBoxes) for (const Aabb& d : dyn) moving.add(d.lo, d.hi);
    for (uint8_t* b = clean::Decode(&worldFields.staticHead); b != &worldFields.staticEnd && Ptr(b) && guard < 40000; b = clean::Decode(&reinterpret_cast<const clean::Body*>(b)->next), ++guard) {
        ++g_staticSeen;
        bool keep = g_staticNear < 0;
        if (!keep) {
            const uint32_t key = uint32_t(reinterpret_cast<uintptr_t>(b));
            for (uint32_t k : manKeys) if (k == key) { keep = true; break; }
        }
        if (!keep) {
            const Aabb s = StaticBox(b, cw);
            if (g_simdBoxes) keep = moving.touches(s.lo, s.hi);
            else if (region.outside(s)) continue;
            else for (const Aabb& d : dyn) if (Overlap(s, d)) { keep = true; break; }
        }
        if (!keep) continue;
        ++g_staticKept;
        AddCleanBody(b, bodies, shapes);
    }
    if (Ptr(cont)) {
        int g = 0;
        for (const uint8_t* m = clean::Decode(&reinterpret_cast<const clean::Contacts*>(cont)->head); m != &reinterpret_cast<const clean::Contacts*>(cont)->end && Ptr(m) && g < 40000; m = clean::Decode(&reinterpret_cast<const clean::Manifold*>(m)->next), ++g) {
            const auto& manifold = *reinterpret_cast<const clean::Manifold*>(m);
            Legacy32_DynCapManifold o = {};
            o.a_key = clean::Read<uint32_t>(&manifold.bodyA); o.b_key = clean::Read<uint32_t>(&manifold.bodyB);
            o.friction = clean::Read<float>(&manifold.friction); o.restitution = clean::Read<float>(&manifold.restitution);
            o.count = clean::Read<int32_t>(&manifold.count); o.mark = clean::Read<int16_t>(&manifold.mark);
            memcpy(o.pt, &manifold.points, sizeof o.pt);
            man.push_back(o);
        }
    }
    Legacy32_DynCapWorld w = {};
    w.step = uint32_t(g_step); w.phase = phase;
    w.sim_count = clean::Read<uint32_t>(&worldFields.simCount);
    w.dt = clean::Read<float>(&worldFields.dt);
    memcpy(w.gravity, &worldFields.gravity, 12);
    w.mode = clean::Read<int32_t>(&worldFields.mode);
    w.w14 = clean::Read<float>(&worldFields.w14); w.bias_frac = clean::Read<float>(&worldFields.biasFrac); w.w1C = clean::Read<float>(&worldFields.w1C);
    w.warm = clean::Read<float>(&worldFields.warm); w.max_depth = clean::Read<float>(&worldFields.maxDepth);
    w.iterations = clean::Read<int32_t>(&worldFields.iterations);
    w.n_body = uint32_t(bodies.size()); w.n_shape = uint32_t(shapes.size()); w.n_manifold = uint32_t(man.size());
    w.x87_cw = cw; w.mxcsr = _mm_getcsr();
    Legacy32_DynCapChunk c = {DC_FRAME, uint32_t(sizeof w + bodies.size() * sizeof(Legacy32_DynCapBody) +
                                                 shapes.size() * sizeof(Legacy32_DynCapShape) + man.size() * sizeof(Legacy32_DynCapManifold))};
    buf.clear();
    buf.reserve(sizeof c + c.bytes);
    Put(buf, c); Put(buf, w);
    AppendRecords(buf, bodies);
    AppendRecords(buf, shapes);
    AppendRecords(buf, man);
    return w.n_manifold;
}

uint32_t BuildFrame(uint8_t* world, uint32_t phase, std::vector<uint8_t>& buf) {
    if (g_cleanFrame) {
        ++g_cleanFrames;
        if (g_cleanFrames == 1) Log("clean_cpp: dyncap first frame, count=1");
        return BuildCleanFrame(world, phase, buf);
    }
    return BuildOriginalFrame(world, phase, buf);
}

void Flush(const std::vector<uint8_t>& b) { if (!b.empty() && g_file) fwrite(b.data(), b.size(), 1, g_file); }

uint8_t* World(uint8_t* reg) {
    uint8_t* game = At<uint8_t*>(kGame);
    uint8_t* w = Ptr(game) ? Field<uint8_t*>(game, 0x18) : nullptr;
    if (w != reg && InterlockedIncrement(&g_worldMismatch) <= 3) Log("dyncap: world thanh ghi %p != [[E188A8]+18h] %p", reg, w);
    return Ptr(w) ? w : reg;
}

void __cdecl Capture(uint32_t phase, uint8_t* reg) {
    if (!g_file && !g_sink) return;
    LARGE_INTEGER t0, t1;
    QueryPerformanceCounter(&t0);
    uint8_t* world = World(reg);
    if (!Ptr(world)) return;
    if (phase == DC_PHASE_PRE) {
        ++g_step;
        g_active = g_file && g_step > g_skip && g_written < g_frames;
        const bool toSink = g_sink && g_sink->pre;
        if (g_active || toSink) BuildFrame(world, phase, g_p0);
        if (toSink && g_p0.size() > sizeof(Legacy32_DynCapChunk))
            g_sink->pre(g_p0.data() + sizeof(Legacy32_DynCapChunk), g_p0.size() - sizeof(Legacy32_DynCapChunk), uint32_t(g_step));
    } else {
        std::vector<uint8_t> buf;
        const bool toSink = phase == DC_PHASE_SOLVED && g_sink && g_sink->solved && (!g_sink->want_solved || g_sink->want_solved(uint32_t(g_step)));
        const uint32_t nm = (g_active || toSink) ? BuildFrame(world, phase, buf) : 0;
        if (toSink && buf.size() > sizeof(Legacy32_DynCapChunk))
            g_sink->solved(buf.data() + sizeof(Legacy32_DynCapChunk), buf.size() - sizeof(Legacy32_DynCapChunk), uint32_t(g_step));
        if (phase == DC_PHASE_SOLVED && g_sink && g_sink->apply) g_sink->apply(uint32_t(g_step));   // sau khi da chup exe (doi chieu)
        if (!g_active) {
        } else if (phase == DC_PHASE_NARROW) {
            if (g_onlyContacts && nm == 0) { g_active = false; ++g_dropped; }
            else { Flush(g_p0); Flush(buf); }
        } else {
            Flush(buf);
            g_active = false;
            if (++g_written == g_frames) { fflush(g_file); Log("dyncap: du %ld substep (bo %ld khong co va cham), %.1f us chup/substep, %ld loi doc; body tinh giu %lld / %lld (static_near %.0f m)", g_written, g_dropped, g_usTotal / g_written, g_faults, g_staticKept, g_staticSeen, g_staticNear); }
            if (g_written % 20 == 0) fflush(g_file);   // Quit-Game -Hard giet tien trinh: mat toi da 19 substep
        }
    }
    QueryPerformanceCounter(&t1);
    if (phase == DC_PHASE_SOLVED || phase == DC_PHASE_NARROW) g_usTotal += double(t1.QuadPart - t0.QuadPart) * 1e6 / double(g_freq.QuadPart);
}

__declspec(naked) void ThunkCollide() {
    __asm {
        pushad
        pushfd
        push ebp
        push 0
        call Capture
        add esp, 8
        popfd
        popad
        call dword ptr [g_fnCollide]
        jmp dword ptr [g_backCollide]
    }
}
__declspec(naked) void ThunkGroups() {
    __asm {
        pushad
        pushfd
        push ebp
        push 1
        call Capture
        add esp, 8
        popfd
        popad
        call dword ptr [g_fnGroups]
        jmp dword ptr [g_backGroups]
    }
}
__declspec(naked) void ThunkPosition() {
    __asm {
        pushad
        pushfd
        push ebx
        push 2
        call Capture
        add esp, 8
        popfd
        popad
        call dword ptr [g_fnPosition]
        jmp dword ptr [g_backPosition]
    }
}
}  // namespace

void SetSink(const Sink* s) { g_sink = s; }

bool InstallHooks() {
    if (g_hooked) return true;
    g_cleanFrame = IniInt("clean_cpp", "dyncap", 0) != 0;
    g_simdBoxes = IniInt("clean_cpp", "dyncap_simd", 0) != 0;   // L 13/12: same kept bodies, box_set.h
    QueryPerformanceFrequency(&g_freq);
    g_staticNear = IniFloat("dyncap", "static_near", 20.0f);
    const bool a = HookJmp("dyncap collide", kSiteCollide, kOrigCollide, 5, reinterpret_cast<const void*>(&ThunkCollide));
    const bool b = a && HookJmp("dyncap groups", kSiteGroups, kOrigGroups, 5, reinterpret_cast<const void*>(&ThunkGroups));
    const bool c = b && HookJmp("dyncap position", kSitePosition, kOrigPosition, 5, reinterpret_cast<const void*>(&ThunkPosition));
    if (!c) {
        // HookJmp tu kiem byte goc; neu 1 cho hong thi cac cho da dat van an toan (chi chup), nhung bao ro
        Log("dyncap: hook khong du 3 cho (%d%d%d) - chup tat", a, b, c);
        g_frames = 0;
        g_sink = nullptr;
        return false;
    }
    g_hooked = true;
    return true;
}

void Install() {
    if (!IniInt("dyncap", "enabled", 0)) return;
    g_frames = IniInt("dyncap", "frames", 1200);
    g_skip = IniInt("dyncap", "skip", 200);
    g_onlyContacts = IniInt("dyncap", "only_contacts", 1);
    g_staticNear = IniFloat("dyncap", "static_near", 20.0f);
    char name[MAX_PATH];
    IniString("dyncap", "file", "dyncap.bin", name, sizeof name);
    g_file = fopen(name, "wb");
    if (!g_file) { Log("dyncap: khong mo duoc %s - NOT installed", name); return; }
    Legacy32_DynCapFileHeader h = {DYNCAP_MAGIC, DYNCAP_VERSION, sizeof(Legacy32_DynCapBody), sizeof(Legacy32_DynCapShape),
                                   sizeof(Legacy32_DynCapManifold), {0, 0, 0}};
    fwrite(&h, sizeof h, 1, g_file);
    if (!InstallHooks()) return;
    Log("dyncap: 0xC5BB66/0xC5BBBE/0xC5C491 -> P0/P1/P2, %ld substep (bo %ld dau, only_contacts %ld, static_near %.0f m) -> %s", g_frames, g_skip, g_onlyContacts, g_staticNear, name);
}
}  // namespace ultra::dyncap
