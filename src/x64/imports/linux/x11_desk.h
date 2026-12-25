// x11_desk.h - what SDL does not do on an X11 desktop, over a connection of our own (libX11, libXfixes, libXrandr at run time, no headers). Included by user_sdl.cpp only.
//   Pin     while the game has the mouse, the desktop's own pointer stays in a small box in the middle of the window. SDL's relative mode hides it and reads the raw motion, but the
//           pointer itself goes on moving behind the picture: it lies on the edge of the screen most of the time, where GNOME waits for it (dock, hot corners), and only the
//           confine_to of SDL's XGrabPointer keeps it in the window. X drops that limit as soon as another program asks for the mouse, even when it is refused (ProcGrabPointer): the
//           next look to the left went to the monitor beside it, into its hot corner; GNOME opened the overview, was refused the mouse and closed it: the game lost the keyboard for a
//           moment and the picture flickered (owner, 25.12, L20.13d). The box is made of pointer barriers (XFixes 5): the X server holds it, at every frame rate. The raw motion the
//           game looks around with does not pass there and is not changed. A pointer that is out all the same (a tablet, a remote desktop) is put back by hold().
//   sizes   the mode of the monitor, its place on the desktop and the window's picture (GNOME's fractional scaling: 3840x2160 shows 5120x2880; SDL knows only the first)
// On Wayland (XWayland) nothing is pinned: there the compositor holds the pointer.
#pragma once
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <dlfcn.h>
#include <string>

namespace usr::x11 {
using Id = unsigned long;
struct Mode { Id id; unsigned int w, h; unsigned long clock; unsigned int hs, he, ht, skew, vs, ve, vt; char* name; unsigned int nameLen; unsigned long flags; };          // XRRModeInfo
struct Res { unsigned long time, configTime; int ncrtc; Id* crtcs; int noutput; Id* outputs; int nmode; Mode* modes; };                                                 // XRRScreenResources
struct Crtc { unsigned long time; int x, y; unsigned int w, h; Id mode; uint16_t rotation; int noutput; Id* outputs; uint16_t rotations; int npossible; Id* possible; };   // XRRCrtcInfo
struct Rect { int x = 0, y = 0, w = 0, h = 0; };

struct Desk {
    void* d = nullptr; Id root = 0; bool tried = false, box = false; Id bar[4] = {0, 0, 0, 0}; Rect at; uint32_t looked = 0, measured = 0; int putBack = 0;
    void* (*Open)(const char*) = nullptr; Id (*Root)(void*) = nullptr; int (*Sync)(void*, int) = nullptr; int (*Warp)(void*, Id, Id, int, int, unsigned, unsigned, int, int) = nullptr;
    int (*Query)(void*, Id, Id*, Id*, int*, int*, int*, int*, unsigned*) = nullptr; int (*Geo)(void*, Id, Id*, int*, int*, unsigned*, unsigned*, unsigned*, unsigned*) = nullptr;
    int (*Translate)(void*, Id, Id, int, int, int*, int*, Id*) = nullptr; int (*Ext)(void*, const char*, int*, int*, int*) = nullptr;
    Id (*Barrier)(void*, Id, int, int, int, int, int, int, int*) = nullptr; void (*Unbar)(void*, Id) = nullptr; int (*FixesVersion)(void*, int*, int*) = nullptr;
    Res* (*Resources)(void*, Id) = nullptr; void (*FreeRes)(Res*) = nullptr; Crtc* (*CrtcInfo)(void*, Res*, Id) = nullptr; void (*FreeCrtc)(Crtc*) = nullptr; int (*Keymap)(void*, char*) = nullptr;
    static constexpr int kHalf = 32, kFar = 32767;                         // the box: 64 x 64. Its lines go over the whole desktop: a pointer that lies on one line and moves away at a slant is measured against the others from the place it would REACH (xibarriers.c input_constrain_cursor); a line as short as the box lets it out

    bool open() {
        if (tried) return d; tried = true;
        void *x = dlopen("libX11.so.6", RTLD_NOW), *f = dlopen("libXfixes.so.3", RTLD_NOW), *r = dlopen("libXrandr.so.2", RTLD_NOW); if (!x) return false;
        const auto get = [](void* l, auto& p, const char* n) { p = l ? reinterpret_cast<std::remove_reference_t<decltype(p)>>(dlsym(l, n)) : nullptr; return p != nullptr; };
        if (!get(x, Open, "XOpenDisplay") | !get(x, Root, "XDefaultRootWindow") | !get(x, Sync, "XSync") | !get(x, Warp, "XWarpPointer") | !get(x, Query, "XQueryPointer") | !get(x, Geo, "XGetGeometry")
            | !get(x, Translate, "XTranslateCoordinates") | !get(x, Ext, "XQueryExtension")) return false;
        get(x, Keymap, "XQueryKeymap"); get(f, Barrier, "XFixesCreatePointerBarrier"); get(f, Unbar, "XFixesDestroyPointerBarrier"); get(f, FixesVersion, "XFixesQueryVersion");
        get(r, Resources, "XRRGetScreenResourcesCurrent"); get(r, FreeRes, "XRRFreeScreenResources"); get(r, CrtcInfo, "XRRGetCrtcInfo"); get(r, FreeCrtc, "XRRFreeCrtcInfo");
        if (!(d = Open(nullptr))) return false;
        root = Root(d); int a, b, c, ma = 0, mi = 0;                       // the barriers only where SDL reads raw motion (XInput2): without it SDL measures the way the pointer goes
        if (!Barrier || !Unbar || !FixesVersion || !Ext(d, "XInputExtension", &a, &b, &c) || !Ext(d, "XFIXES", &a, &b, &c) || !FixesVersion(d, &ma, &mi) || ma < 5) Barrier = nullptr;
        return true;
    }
    bool rect(Id w, Rect& r) { Id q, c; int x, y; unsigned ww, h, b, dp; if (!Geo(d, w, &q, &x, &y, &ww, &h, &b, &dp) || !Translate(d, w, root, 0, 0, &x, &y, &c)) return false; r = {x, y, static_cast<int>(ww), static_cast<int>(h)}; return true; }
    void off() { if (!box) return; for (Id& b : bar) if (b) { Unbar(d, b); b = 0; } Sync(d, 0); box = false; }
    void put() {                                                           // to the middle of the window, then the box around it (a barrier does not stop a warp)
        const int x = at.x + at.w / 2, y = at.y + at.h / 2, l = x - kHalf, r = x + kHalf, t = y - kHalf, b = y + kHalf;
        Warp(d, 0, root, 0, 0, 0, 0, x, y); const int line[4][5] = {{l, 0, l, kFar, 1}, {r, 0, r, kFar, 4}, {0, t, kFar, t, 2}, {0, b, kFar, b, 8}};   // the last: the way that is free (+x, -x, +y, -y) = inward
        for (int i = 0; i < 4; ++i) bar[i] = Barrier(d, root, line[i][0], line[i][1], line[i][2], line[i][3], line[i][4], 0, nullptr);
        Sync(d, 0); box = true;
    }
    bool on(Id w, uint32_t now) { if (!open() || !Barrier || !rect(w, at)) return false; off(); put(); looked = measured = now; return true; }
    void hold(Id w, uint32_t now) {                                        // every pump: one question to the X server at most every 8 ms, the window's place twice a second
        if (!box || now - looked < 8) return; looked = now;
        Rect n; if (now - measured >= 500) { measured = now; if (rect(w, n) && std::memcmp(&n, &at, sizeof n)) { at = n; off(); put(); return; } }
        Id q, c; int x = 0, y = 0, wx, wy; unsigned m; const int cx = at.x + at.w / 2, cy = at.y + at.h / 2;
        if (Query(d, root, &q, &c, &x, &y, &wx, &wy, &m) && (std::abs(x - cx) > kHalf || std::abs(y - cy) > kHalf)) { ++putBack; Warp(d, 0, root, 0, 0, 0, 0, cx, cy); Sync(d, 0); }
    }
    bool desktopKeyDown() {                                                // Esc, Tab, Alt, AltGr, Win (evdev codes + 8) really down, whatever became of their events; no answer = yes
        char m[32] = {}; if (!open() || !Keymap) return true; Keymap(d, m); for (int c : {9, 23, 64, 108, 133, 134}) if (m[c >> 3] >> (c & 7) & 1) return true; return false;
    }
    // the monitor that shows the middle of r
    bool monitorOf(const Rect& r, Rect& desk, int& mw, int& mh) {
        if (!Resources || !CrtcInfo || !FreeRes || !FreeCrtc) return false; Res* s = Resources(d, root); if (!s) return false; bool ok = false;
        for (int i = 0; i < s->ncrtc && !ok; ++i) { Crtc* c = CrtcInfo(d, s, s->crtcs[i]); if (!c) continue; const int cx = r.x + r.w / 2, cy = r.y + r.h / 2;
            if (c->mode && cx >= c->x && cy >= c->y && cx < c->x + static_cast<int>(c->w) && cy < c->y + static_cast<int>(c->h)) for (int k = 0; k < s->nmode; ++k) if (s->modes[k].id == c->mode) {
                const bool turned = (c->rotation & 10) != 0; desk = {c->x, c->y, static_cast<int>(c->w), static_cast<int>(c->h)}; mw = static_cast<int>(turned ? s->modes[k].h : s->modes[k].w); mh = static_cast<int>(turned ? s->modes[k].w : s->modes[k].h); ok = true; }   // RR_Rotate_90 | 270
            FreeCrtc(c); }
        FreeRes(s); return ok;
    }
};
}  // namespace usr::x11
