// dyn_collide.h - Dyn toi gian bang C++ x64 (B7 S0, 08/12): broadphase SAP + narrowphase + LCP mode 0.
// Doc anh chup dyncap.bin (include\dyn_cap.h), chay lai mot substep, so voi exe. LCP khong can khop bit.
// Nguon thuat toan: repo decompile docs DYN_COLLISION_PASS, DYN_CONTACT_SOLVER, DYN_LCP_IMPULSE_MATH,
// NATIVE_DYN_TERRAIN_CONVEX_R145, NATIVE_DYN_GENERAL_CONVEX_R140; ManifoldUpdate 0xC4B9B0 doc tu byte exe.
#pragma once
#include "dyn_cap.h"
#include <cstdint>
#include <cstdio>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace dync {

struct V3 { double x = 0, y = 0, z = 0; };
inline V3 v3(const float* f) { return {f[0], f[1], f[2]}; }
inline V3 operator+(V3 a, V3 b) { return {a.x + b.x, a.y + b.y, a.z + b.z}; }
inline V3 operator-(V3 a, V3 b) { return {a.x - b.x, a.y - b.y, a.z - b.z}; }
inline V3 operator-(V3 a) { return {-a.x, -a.y, -a.z}; }
inline V3 operator*(V3 a, double s) { return {a.x * s, a.y * s, a.z * s}; }
inline double dot(V3 a, V3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
inline V3 cross(V3 a, V3 b) { return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x}; }
inline double len2(V3 a) { return dot(a, a); }
V3 normalize(V3 a);
inline void store(float* f, V3 a) { f[0] = float(a.x); f[1] = float(a.y); f[2] = float(a.z); }

// 3x4 cua engine: p' = px*r[0] + py*r[1] + pz*r[2] + t (hang = truc co so).
struct Xf {
    V3 r[3], t;
    static Xf from(const float* f12);
    V3 point(V3 p) const { return r[0] * p.x + r[1] * p.y + r[2] * p.z + t; }
    V3 dir(V3 d) const { return r[0] * d.x + r[1] * d.y + r[2] * d.z; }
    Xf then(const Xf& outer) const;     // (this roi outer): shape -> body -> the gioi
    Xf inverse() const;                 // nghich dao tong quat (co the co ti le)
};

struct Hull { std::vector<V3> v; float box[6] = {}; };
struct Terrain {
    uint32_t cols = 0, rows = 0, mode = 0, elem = 0, dump_cols = 0, dump_rows = 0;
    std::vector<uint8_t> data;
    bool sample(int i, int j, float mult, float bias, double& h) const;
};
struct Library {                        // du lieu dung chung giua cac frame (theo key)
    std::unordered_map<uint32_t, Hull> hulls;
    std::unordered_map<uint32_t, Terrain> terrains;
};

struct Shape { Legacy32_DynCapShape c; const Hull* hull = nullptr; const Terrain* terr = nullptr; };
struct Body {
    Legacy32_DynCapBody c;
    std::vector<int> shapes;
    std::vector<int> man;               // chi so manifold co body nay (B+74h)
    int mark = -1, solver = -1;
    bool is_static() const { return c.flags & 1; }
};
struct Manifold {
    int a = -1, b = -1;
    float friction = 0, restitution = 0;
    int count = 0;
    int mark = -1;
    Legacy32_DynCapPoint pt[4] = {};
};

struct Scene {
    Legacy32_DynCapWorld w = {};
    std::vector<Body> bodies;
    std::vector<Shape> shapes;
    std::vector<Manifold> man;
    std::unordered_map<uint32_t, int> index;     // key -> body
    int find(uint32_t key) const { auto it = index.find(key); return it == index.end() ? -1 : it->second; }
    void relink();                               // dung lai Body::man
};

struct Stats {
    int pairs = 0, shape_tests = 0, hits = 0, points_new = 0, points_kept = 0, points_dropped = 0, reduced = 0;
    int unsupported = 0, groups = 0, rows = 0;
    double us_update = 0, us_broad = 0, us_narrow = 0, us_solve = 0;
};

struct Options {
    bool use_proxy_for_sleeping = true;
    double hit_margin = 0.02;           // so an toan cua tim kiem convex (~0.02, C53010)
};

// Mot frame doc tu file
struct Frame {
    Legacy32_DynCapWorld w = {};
    std::vector<Legacy32_DynCapBody> bodies;
    std::vector<Legacy32_DynCapShape> shapes;
    std::vector<Legacy32_DynCapManifold> man;
};

// doc ca file: frames theo thu tu, thu vien hull/terrain
bool read_capture(const char* path, std::vector<Frame>& frames, Library& lib, std::string& err);
bool write_header(FILE* f);
void write_frame(FILE* f, const Frame& fr);
void write_hull(FILE* f, uint32_t key, const Hull& h);
void write_terrain(FILE* f, uint32_t key, const Terrain& t);

Scene make_scene(const Frame& fr, const Library& lib);
Frame to_frame(const Scene& s, uint32_t phase);

void manifold_update(Scene& s, Stats& st);                                       // 0xC549D0 + 0xC4B9B0
void broadphase(Scene& s, std::vector<std::pair<int, int>>& pairs, Stats& st, const Options& o);   // AABB + SAP
void narrowphase(Scene& s, const std::vector<std::pair<int, int>>& pairs, Stats& st, const Options& o);
void solve(Scene& s, Stats& st);                                                  // CreateGroups + LCPSolverTask
void collide(Scene& s, Stats& st, const Options& o);                              // update + broad + narrow

}  // namespace dync
