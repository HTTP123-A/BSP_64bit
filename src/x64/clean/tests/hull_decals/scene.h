// scene.h - what the tests of this folder draw: a ship under way, a camera, a hull with a turret and its two guns.
#pragma once
#include "../../../renderer/src/host_dx11/hull_decal_packet.h"
#ifdef HULL_DECALS_SCENE_PARTS
#include "../../../renderer/src/host_dx11/hull_decal_parts.h"
#endif
#include <cmath>
#include <vector>

namespace scene {
using namespace hulldecal;
// a body: yaw about y, pitch about x, roll about z, then position. Rows right, up, forward (unit), position
inline void pose(float yaw, float pitch, float roll, float px, float py, float pz, float m[12]) {
    const double cy = std::cos(yaw), sy = std::sin(yaw), cp = std::cos(pitch), sp = std::sin(pitch), cr = std::cos(roll), sr = std::sin(roll);
    // R = Ry * Rx * Rz applied to the local axes
    const double R[3][3] = {{cy * cr + sy * sp * sr, -cy * sr + sy * sp * cr, sy * cp}, {cp * sr, cp * cr, -sp}, {-sy * cr + cy * sp * sr, sy * sr + cy * sp * cr, cy * cp}};
    for (int a = 0; a < 3; ++a) for (int i = 0; i < 3; ++i) m[3 * a + i] = (float)R[i][a];   // axis a = column a of R
    m[9] = px; m[10] = py; m[11] = pz;
}
// a camera: perspective, looking from eye at target (D3D style: clip z 0..1, row i of vp = output component i)
inline void camera(const float eye[3], const float at[3], float vp[4][4]) {
    double f[3] = {at[0] - eye[0], at[1] - eye[1], at[2] - eye[2]}; double l = std::sqrt(f[0] * f[0] + f[1] * f[1] + f[2] * f[2]); for (double& v : f) v /= l;
    double r[3] = {f[2], 0, -f[0]}; l = std::sqrt(r[0] * r[0] + r[2] * r[2]); r[0] /= l; r[2] /= l;
    const double u[3] = {f[1] * r[2] - f[2] * r[1], f[2] * r[0] - f[0] * r[2], f[0] * r[1] - f[1] * r[0]};
    const double n = 1.0, fa = 30000.0, t = 1.0 / std::tan(0.5 * 60.0 * 3.14159265 / 180.0), asp = 16.0 / 9.0;
    M4 view{}; for (int i = 0; i < 3; ++i) { view.a[0][i] = r[i]; view.a[1][i] = u[i]; view.a[2][i] = f[i]; }
    view.a[0][3] = -(r[0] * eye[0] + r[1] * eye[1] + r[2] * eye[2]); view.a[1][3] = -(u[0] * eye[0] + u[1] * eye[1] + u[2] * eye[2]); view.a[2][3] = -(f[0] * eye[0] + f[1] * eye[1] + f[2] * eye[2]); view.a[3][3] = 1;
    M4 proj{}; proj.a[0][0] = t / asp; proj.a[1][1] = t; proj.a[2][2] = fa / (fa - n); proj.a[2][3] = -n * fa / (fa - n); proj.a[3][2] = 1;
    const M4 v = mul(proj, view); for (int i = 0; i < 4; ++i) for (int j = 0; j < 4; ++j) vp[i][j] = (float)v.a[i][j];
}
#ifdef HULL_DECALS_SCENE_PARTS
// ---- a ship under way in a swell at `far_` metres from the map's centre
inline void sail(double t, double far_, float m[12]) { pose((float)(0.4 + 0.01 * t), (float)(0.02 * std::sin(0.7 * t)), (float)(0.06 * std::sin(0.9 * t + 1.0)), (float)(0.6 * far_ + 15.0 * t * std::sin(0.4)), (float)(0.8 * std::sin(0.8 * t)), (float)(-far_ + 15.0 * t * std::cos(0.4)), m); }
struct At { double x, y, z; };
inline Pose still() { return Pose{{{1, 0, 0, 0}, {0, 1, 0, 0}, {0, 0, 1, 0}}}; }
inline Pose turret(At a, double degrees) { const double r = degrees * 3.14159265358979 / 180; const float c = (float)std::cos(r), s = (float)std::sin(r); return Pose{{{c, 0, s, (float)a.x}, {0, 1, 0, (float)a.y}, {-s, 0, c, (float)a.z}}}; }
inline Pose guns(const Pose& base, double degrees) {                        // trunnions 4 m before the turret's axis, 1.5 m up; the guns point along z and rise
    const double r = degrees * 3.14159265358979 / 180, c = std::cos(r), s = std::sin(r); const double up[3][4] = {{1, 0, 0, 0}, {0, c, s, 1.5}, {0, -s, c, 4}}; Pose p;
    for (int i = 0; i < 3; ++i) for (int k = 0; k < 4; ++k) { double v = k == 3 ? base.r[i][3] : 0; for (int j = 0; j < 3; ++j) v += base.r[i][j] * up[j][k]; p.r[i][k] = (float)v; }
    return p;
}
inline void toRegs(const float ship[12], const Pose& part, float (*w)[4]) {   // the part's world matrix in float, as the game makes it
    for (int i = 0; i < 3; ++i) for (int k = 0; k < 4; ++k) { double v = k == 3 ? ship[9 + i] : 0; for (int j = 0; j < 3; ++j) v += (double)ship[3 * j + i] * part.r[j][k]; w[i][k] = (float)v; }
}
struct Mesh { std::vector<float> pos; std::vector<uint8_t> bone; std::vector<uint32_t> idx; };
inline void box(Mesh& m, uint8_t bone, float x0, float y0, float z0, float x1, float y1, float z1) {
    const uint32_t s = (uint32_t)(m.pos.size() / 3); const float p[8][3] = {{x0, y0, z0}, {x1, y0, z0}, {x1, y1, z0}, {x0, y1, z0}, {x0, y0, z1}, {x1, y0, z1}, {x1, y1, z1}, {x0, y1, z1}};
    for (auto& q : p) { m.pos.insert(m.pos.end(), q, q + 3); m.bone.push_back(bone); }
    const int f[6][4] = {{0, 1, 2, 3}, {5, 4, 7, 6}, {4, 0, 3, 7}, {1, 5, 6, 2}, {3, 2, 6, 7}, {4, 5, 1, 0}}; for (auto& q : f) for (int k : {0, 1, 2, 0, 2, 3}) m.idx.push_back(s + q[k]);
}
inline Mesh shipShape(bool withHull) {                                       // bone 0 the hull, 1 a turret 9 x 3 x 10 m, 2 its two guns
    Mesh m; if (withHull) box(m, 0, -12, -8, -100, 12, 10, 100);
    box(m, 1, -4.5f, 0, -5, 4.5f, 3, 5); box(m, 2, -0.4f, -0.4f, 0, 0.4f, 0.4f, 12); box(m, 2, 1.6f, -0.4f, 0, 2.4f, 0.4f, 12); return m;
}
inline bool shipMesh(Geo& g, bool withHull) { const Mesh m = shipShape(withHull); return buildGeo(g, m.pos, m.bone.data(), m.idx.data(), (uint32_t)m.idx.size(), false); }
#endif
}  // namespace scene
