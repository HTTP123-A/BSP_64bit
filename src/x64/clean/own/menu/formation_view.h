// formation_view.h - the view of the formation screen (HudFormationScreen, Orders > Formations: the top-down page where the player drags the
// ships of his formation inside the circle). How big the circle is on the screen, zoom and pan, the size of the ship markers, and the one
// mapping between the GUI cursor and a member's place in the formation that the drawing, the drag and the pick all use.
// Pure math, no game: own/menu/formation_view.cpp runs it in the game (B20.11 deployzoom), tests/formation_view checks it (plants).
//
// Why (owner, B20.11, D:\BSP_work\ops\deploy_small.webp: "the ships are tiny slivers"): the screen's orthographic box (+30h width, +34h
// height) came from Simple3dScene_Init 93CCC0 = E0CF40[2], the CLOSEST ZOOM LEVEL OF THE MAP screen (HudMapScreen_Register 5AB190: 1.1 x the
// map up to 8 km, 0.4 x up to 25 km, 0.166 x beyond), never from the circle (GameSettings +434h = +90h of the screen). So the circle's size on
// the screen depended on the map, and nothing could zoom. Now the box follows the circle and the player's zoom.
//
// Coordinates (as the game's own code of 53A8E0 / 535F50 uses them):
//   formation place (fx, fz) = member record +10h / +20h; the slot stands at leader-local (-fx, 0, -fz).
//   GUI cursor (sx, sy): 0..1 over the 4:3 frame (GuiManager +5Ch / +60h); on a wider screen x runs past 0..1 (Frame.wf), on a narrower
//   one y does (Frame.vf); the orthographic box w x h covers exactly the 0..1 frame (Camera_SetGuiOrthoProjection AA2020 scales by wf, vf).
//   Old mapping (centre = leader): sx = 0.5 - fx / w, sy = 0.5 + fz / h. With a pan the centre of the screen is the place (cx, cz).
#pragma once
#include <algorithm>
#include <cmath>

namespace formation_view {
#ifdef FORMATION_VIEW_PLANTS
bool planted(const char* name);                                          // tests/formation_view: a rule broken on purpose
#else
inline bool planted(const char*) { return false; }
#endif

inline constexpr float kFit = 0.90f;          // zoom 1: the circle's diameter is 90 % of the visible height
inline constexpr float kFitOut = 0.55f;       // zoomed out at most: the diameter is 55 % of it (the whole circle and its surroundings)
inline constexpr float kNearest = 450.0f;     // zoomed in at most: 450 m of visible height (two or three ships fill the screen) ...
inline constexpr float kZoomInLeast = 2.0f, kZoomInMost = 8.0f;   // ... but never less than 2x nor more than 8x
inline constexpr float kStep = 1.25f;         // one wheel notch / one press of a zoom key
inline constexpr float kMarker = 1.5f;        // a ship marker is never smaller on the screen than 1.5 x its true size at zoom 1
inline constexpr float kEdge = 0.035f;        // edge band (GUI units) that pans while a ship is dragged into it
inline constexpr float kEdgeSpeed = 0.7f;     // edge pan: visible heights per second
inline constexpr float kAspect = 0.75f;       // the GUI frame is 4:3: box height = 0.75 x box width

struct Frame { float wf = 1.0f, vf = 1.0f; };                            // visible GUI: x in 0.5 +- wf / 2, y in 0.5 +- vf / 2 (AA1FE0)
struct View { float radius = 1000.0f, zoom = 1.0f, cx = 0.0f, cz = 0.0f; };   // cx, cz: the formation place at the centre of the screen
struct Box { float w, h; };                                              // the orthographic box: screen +30h / +34h

// zoom 1: the visible height (h x vf) is the circle's diameter / kFit
inline float heightAtOne(const View& v, const Frame& f) {
    if (planted("oldbox")) return 9000.0f;                               // plant: a box that ignores the circle (the map's level, the old way)
    const float vf = planted("aspect") ? 1.0f : f.vf;
    return 2.0f * v.radius / (kFit * std::max(vf, 0.1f));
}
inline float zoomOutMost() { return kFitOut / kFit; }
inline float zoomInMost(const View& v) { return std::clamp(2.0f * v.radius / kFit / kNearest, kZoomInLeast, kZoomInMost); }
inline float clampZoom(const View& v, float z) { return planted("noclamp") ? z : std::clamp(z, zoomOutMost(), zoomInMost(v)); }
inline Box box(const View& v, const Frame& f) { const float h = heightAtOne(v, f) / v.zoom; return {h / kAspect, h}; }
// how far the centre may leave the leader: none at zoom 1 or below (the whole circle stays in view), up to the radius from zoom 2 on
inline float panMost(const View& v) { return v.radius * std::clamp(v.zoom - 1.0f, 0.0f, 1.0f); }
inline void clampPan(View& v) {
    const float most = panMost(v), d = std::sqrt(v.cx * v.cx + v.cz * v.cz);
    if (d <= most) return;
    const float k = d > 0.0f ? most / d : 0.0f;
    v.cx *= k; v.cz *= k;
}

// the one mapping (drawing, drag, pick, lines and the cursor that follows a ship all use it)
inline void toScreen(const View& v, const Frame& f, float fx, float fz, float& sx, float& sy) {
    const Box b = box(v, f);
    sx = 0.5f - (fx - v.cx) / b.w;
    sy = 0.5f + (fz - v.cz) / b.h;
}
inline void toFormation(const View& v, const Frame& f, float sx, float sy, float& fx, float& fz) {
    const Box b = box(v, f);
    const float cx = planted("nopan") ? 0.0f : v.cx, cz = planted("nopan") ? 0.0f : v.cz;
    fx = cx - (sx - 0.5f) * b.w;
    fz = cz + (sy - 0.5f) * b.h;
}
// the camera: leader-local point under the centre of the screen (the slot of place (fx, fz) stands at (-fx, -fz))
inline void centreLocal(const View& v, float& lx, float& lz) { lx = -v.cx; lz = -v.cz; }

// zoom by a factor and keep the place under the cursor where it is (then the pan limit)
inline void zoomAt(View& v, const Frame& f, float sx, float sy, float factor) {
    float fx, fz;
    toFormation(v, f, sx, sy, fx, fz);
    v.zoom = clampZoom(v, v.zoom * factor);
    const Box b = box(v, f);
    if (!planted("cursor")) { v.cx = fx + (sx - 0.5f) * b.w; v.cz = fz - (sy - 0.5f) * b.h; }
    clampPan(v);
}
// pan by grabbing: the place under the cursor follows the cursor (cursor moved by dsx, dsy)
inline void grab(View& v, const Frame& f, float dsx, float dsy) {
    const Box b = box(v, f);
    const float s = planted("sign") ? -1.0f : 1.0f;
    v.cx += s * dsx * b.w;
    v.cz -= s * dsy * b.h;
    clampPan(v);
}
// a ship dragged into the edge band: the view moves that way (dt seconds); returns true when it moved
inline bool edgePan(View& v, const Frame& f, float sx, float sy, float dt) {
    if (v.zoom <= 1.0f) return false;
    const float lo = 0.5f - 0.5f * f.wf, hi = 0.5f + 0.5f * f.wf, top = 0.5f - 0.5f * f.vf, bottom = 0.5f + 0.5f * f.vf;
    const float step = kEdgeSpeed * f.vf * dt;
    const float dx = sx < lo + kEdge ? -step : sx > hi - kEdge ? step : 0.0f;
    const float dy = sy < top + kEdge ? -step : sy > bottom - kEdge ? step : 0.0f;
    if (dx == 0.0f && dy == 0.0f) return false;
    const float ox = v.cx, oz = v.cz;
    toFormation(v, f, 0.5f + dx, 0.5f + dy, v.cx, v.cz);                 // the centre moves dx, dy screen units
    clampPan(v);
    return v.cx != ox || v.cz != oz;
}
// marker scale over the game's 0.5 (53A8E0): true size when zoomed in, never smaller on the screen than kMarker x true size at zoom 1
inline float markerScale(const View& v) { return planted("marker") ? 1.0f : std::max(1.0f, kMarker / v.zoom); }
// a zoom input (IC_FORM_ZOOM, as IC_MAP_ZOOM: below 0 = in) -> factor
inline float zoomFactor(float value) { return value < 0.0f ? kStep : value > 0.0f ? 1.0f / kStep : 1.0f; }

// ---- in the game (formation_view.cpp); screen = the HudFormationScreen. 53A8E0 (generated_ai/h53a8e0_01.cpp) calls these
void frame(void* screen, float dt);                                      // keys, then the box +30h / +34h; first thing of every update
void toScreen(void* screen, float fx, float fz, float& sx, float& sy);
void toFormation(void* screen, float sx, float sy, float& fx, float& fz);
void centreWorld(void* screen, const float* leader, float out[3]);       // leader = its world matrix (16 floats)
float markerScale(void* screen);
bool pickNearest(void* screen);                                          // 535F50 with this mapping
}  // namespace formation_view
