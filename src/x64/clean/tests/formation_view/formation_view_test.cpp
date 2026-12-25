// formation_view_test.cpp - offline test of the formation screen's view (own/menu/formation_view.h, B20.11 deployzoom). No game, no install.
//   formation_view_test [plant]   exit 0 = every check holds; a plant breaks one rule in formation_view.h on purpose and must exit 1
//   F1 fit: at zoom 1 the circle's diameter is 90 % of the visible height at 4:3, 5:4, 16:10, 16:9, 21:9, and fits the width   plants: oldbox, aspect
//   F2 zoom limits: no further out than 55 % of the height, no further in than 450 m visible (2x..8x)                          plant: noclamp
//   F3 drag at 2x with a pan: the place the pointer gives = the place the camera draws under the pointer (the camera is modelled
//      apart, as 535430 draws: orthographic box w x h around the leader-local centre) and the hand-computed numbers         plant: nopan
//   F4 zoom on the pointer: the place under the pointer stays under it                                                         plant: cursor
//   F5 pan by grabbing: the place under the pointer follows the pointer                                                        plant: sign
//   F6 pan limit: none at zoom 1 or below, at most the radius
//   F7 markers: never smaller on the screen than at zoom 1 (1.5 x true size), true size from 1.5x on                          plant: marker
//   F8 edge pan: a ship dragged to the right edge at 2x moves the view right; nothing at zoom 1
//   F9 zoom input: below 0 = in (as the map's IC_MAP_ZOOM)
#define FORMATION_VIEW_PLANTS
#include "../../own/menu/formation_view.h"
#include <cstdio>
#include <cstring>
#include <string>

static const char* g_plant = "";
namespace formation_view { bool planted(const char* name) { return std::strcmp(g_plant, name) == 0; } }
static int g_fail = 0;
static void fail(const char* what, const std::string& detail = "") { if (g_fail++ < 40) std::printf("FAIL %s %s\n", what, detail.c_str()); }
#include "../test_near.h"
static std::string num(float v) { char b[32]; std::snprintf(b, sizeof b, "%.4f", v); return b; }
using namespace formation_view;

struct Screen { const char* name; Frame f; };
// AA1FE0: (GUI aspect / (4/3), GUI aspect / screen aspect), GUI aspect 16:9 when the widescreen flag is on (wider than 4:3), else 4:3
static Frame frameOf(float aspect) { const float a = aspect > 1.34f ? 16.0f / 9.0f : 4.0f / 3.0f; return {a / (4.0f / 3.0f), a / aspect}; }
static const Screen kScreens[] = {{"4:3", frameOf(4.0f / 3.0f)}, {"5:4", frameOf(1.25f)}, {"16:10", frameOf(1.6f)}, {"16:9", frameOf(16.0f / 9.0f)}, {"21:9", frameOf(64.0f / 27.0f)}};

static void fit() {
    for (float r : {600.0f, 1000.0f, 1800.0f})
        for (const Screen& s : kScreens) {
            View v; v.radius = r;
            const Box b = box(v, s.f);
            const float share = 2.0f * r / (b.h * s.f.vf);                     // diameter / visible height
            if (!near(share, 0.90f, 0.002f)) fail("F1 circle not at 90 % of the height", std::string(s.name) + " r " + num(r) + " share " + num(share));
            if (2.0f * r > b.w * s.f.wf) fail("F1 circle wider than the screen", s.name);
        }
}
static void limits() {
    const Frame f = kScreens[3].f;
    for (float r : {300.0f, 1000.0f, 5000.0f}) {
        View v; v.radius = r;
        for (int i = 0; i < 40; ++i) zoomAt(v, f, 0.5f, 0.5f, kStep);
        const Box in = box(v, f);
        if (v.zoom < kZoomInLeast - 1e-4f || v.zoom > kZoomInMost + 1e-4f) fail("F2 zoom in beyond 2x..8x", num(v.zoom));
        if (in.h * f.vf < kNearest - 1.0f && v.zoom > kZoomInLeast + 1e-4f) fail("F2 zoomed in past 450 m visible", num(in.h * f.vf));
        for (int i = 0; i < 80; ++i) zoomAt(v, f, 0.5f, 0.5f, 1.0f / kStep);
        const float share = 2.0f * r / (box(v, f).h * f.vf);
        if (share < kFitOut - 0.002f) fail("F2 zoomed out past 55 %", num(share));
    }
}
// the camera as 535430 draws it: an orthographic box w x h around the leader-local centre; a slot of place (fx, fz) stands at (-fx, -fz)
static void cameraSees(const View& v, const Frame& f, float fx, float fz, float& sx, float& sy) {
    float lx0, lz0;
    centreLocal(v, lx0, lz0);
    const Box b = box(v, f);
    const float lx = -fx, lz = -fz;
    sx = 0.5f + (lx - lx0) / b.w;                                          // 53A8E0 before the change: place.x / w + 0.5, -place.z / h + 0.5
    sy = 0.5f - (lz - lz0) / b.h;
}
static void drag() {
    const Frame f = kScreens[3].f;
    View v; v.radius = 1000.0f; v.zoom = 2.0f; v.cx = 200.0f; v.cz = -150.0f;
    float fx, fz;
    toFormation(v, f, 0.7f, 0.3f, fx, fz);                                 // h = 2000 / 0.9 / 2 = 1111.11, w = 1481.48
    if (!near(fx, 200.0f - 0.2f * 1481.48f, 0.5f) || !near(fz, -150.0f - 0.2f * 1111.11f, 0.5f)) fail("F3 drag at 2x: wrong place", num(fx) + " " + num(fz));
    float sx, sy;
    cameraSees(v, f, fx, fz, sx, sy);
    if (!near(sx, 0.7f, 1e-4f) || !near(sy, 0.3f, 1e-4f)) fail("F3 drag at 2x: the camera draws the ship away from the pointer", num(sx) + " " + num(sy));
    for (const Screen& s : kScreens)
        for (float z : {0.62f, 1.0f, 1.7f, 3.3f}) {
            View w = v; w.zoom = z; clampPan(w);
            for (float px : {0.05f, 0.33f, 0.5f, 0.91f})
                for (float py : {0.1f, 0.5f, 0.77f}) {
                    toFormation(w, s.f, px, py, fx, fz);
                    float ax, ay, bx, by;
                    cameraSees(w, s.f, fx, fz, ax, ay);
                    toScreen(w, s.f, fx, fz, bx, by);
                    if (!near(ax, px, 1e-4f) || !near(ay, py, 1e-4f) || !near(bx, px, 1e-4f) || !near(by, py, 1e-4f))
                        { fail("F3 pointer, place and drawing disagree", std::string(s.name) + " zoom " + num(z)); return; }
                }
        }
}
static void zoomOnPointer() {
    const Frame f = kScreens[3].f;
    View v; v.radius = 1000.0f;
    float bx, bz, ax, az;
    toFormation(v, f, 0.8f, 0.25f, bx, bz);
    for (int i = 0; i < 3; ++i) zoomAt(v, f, 0.8f, 0.25f, kStep);
    toFormation(v, f, 0.8f, 0.25f, ax, az);
    if (!near(ax, bx, 0.5f) || !near(az, bz, 0.5f)) fail("F4 zoom moved the place under the pointer", num(bx) + "," + num(bz) + " -> " + num(ax) + "," + num(az));
    if (!(v.zoom > 1.9f)) fail("F4 zoom did not grow", num(v.zoom));
}
static void grabbing() {
    const Frame f = kScreens[3].f;
    View v; v.radius = 1000.0f; v.zoom = 3.0f;
    float bx, bz, ax, az;
    toFormation(v, f, 0.4f, 0.6f, bx, bz);
    grab(v, f, 0.1f, -0.05f);
    toFormation(v, f, 0.5f, 0.55f, ax, az);
    if (!near(ax, bx, 0.5f) || !near(az, bz, 0.5f)) fail("F5 grab: the place under the pointer did not follow it", num(bx) + "," + num(bz) + " -> " + num(ax) + "," + num(az));
}
static void panLimit() {
    const Frame f = kScreens[3].f;
    View v; v.radius = 1000.0f; v.zoom = 3.0f; v.cx = 5000.0f; v.cz = 5000.0f;
    clampPan(v);
    if (std::sqrt(v.cx * v.cx + v.cz * v.cz) > 1000.5f) fail("F6 pan beyond the radius");
    v.cx = 300.0f; v.cz = 0.0f;
    for (int i = 0; i < 30; ++i) zoomAt(v, f, 0.5f, 0.5f, 1.0f / kStep);
    if (v.cx != 0.0f || v.cz != 0.0f) fail("F6 zoomed out with the circle off centre", num(v.cx) + " " + num(v.cz));
}
static void markers() {
    const Frame f = kScreens[3].f;
    View v; v.radius = 1000.0f;
    const float at1 = markerScale(v) / box(v, f).h;                        // on-screen size at zoom 1 (true length cancels)
    if (!near(markerScale(v), kMarker, 1e-4f)) fail("F7 marker at zoom 1 not 1.5 x", num(markerScale(v)));
    for (float z = zoomOutMost(); z <= zoomInMost(v); z *= 1.07f) {
        View w = v; w.zoom = z;
        if (markerScale(w) / box(w, f).h < at1 * 0.999f) { fail("F7 marker smaller on the screen than at zoom 1", "zoom " + num(z)); return; }
        if (z >= kMarker && !near(markerScale(w), 1.0f, 1e-4f)) { fail("F7 marker not true size zoomed in", "zoom " + num(z)); return; }
    }
}
static void edge() {
    const Frame f = kScreens[3].f;
    View v; v.radius = 1000.0f; v.zoom = 2.0f;
    float s0x, s0y, s1x, s1y;
    toScreen(v, f, 0.0f, 0.0f, s0x, s0y);
    const float right = 0.5f + 0.5f * f.wf - 0.01f;
    for (int i = 0; i < 10; ++i) edgePan(v, f, right, 0.5f, 0.05f);
    toScreen(v, f, 0.0f, 0.0f, s1x, s1y);
    if (!(s1x < s0x - 0.05f) || !near(s1y, s0y, 1e-4f)) fail("F8 edge pan right did not move the view right", num(s0x) + " -> " + num(s1x));
    View one; one.radius = 1000.0f;
    if (edgePan(one, f, right, 0.5f, 0.5f)) fail("F8 edge pan at zoom 1");
}
int main(int argc, char** argv) {
    if (argc > 1) g_plant = argv[1];
    fit(); limits(); drag(); zoomOnPointer(); grabbing(); panLimit(); markers(); edge();
    if (!(zoomFactor(-1.0f) > 1.0f) || !(zoomFactor(1.0f) < 1.0f) || zoomFactor(0.0f) != 1.0f) fail("F9 zoom input sign");
    const Frame f = kScreens[3].f; View v; v.radius = 1000.0f;
    std::printf("formation_view: %s, 16:9 radius 1000 m: zoom %.2f..%.2f, box at 1 = %.0f x %.0f m%s\n", g_fail ? "FAIL" : "ok", zoomOutMost(), zoomInMost(v),
                box(v, f).w, box(v, f).h, *g_plant ? (std::string(" (plant ") + g_plant + ")").c_str() : "");
    return g_fail ? 1 : 0;
}
