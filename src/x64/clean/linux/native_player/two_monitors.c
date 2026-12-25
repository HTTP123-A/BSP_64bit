/* two_monitors.c - libXrandr.so.2 stand-in for a test display (Xvfb of 2000 x 1152), as on the owner's machine (L20.13, 25.12): two monitors on one virtual screen. Output/crtc 1 = portrait 720x1152 at 0,0 (listed first), 2 = PRIMARY 1280x720 at 720,193. env TWO_SCALED=1: the main one is a 960x540 panel that shows 1280x720 of the desktop (GNOME's fractional scaling; the owner's: 3840x2160 shows 5120x2880) */
#include <X11/Xlib.h>
#include <X11/extensions/Xrandr.h>
#include <stdlib.h>
#include <string.h>
static struct { int x, y, w, h; const char *n; } M[2] = {{0, 0, 720, 1152, "SIDE"}, {720, 193, 1280, 720, "MAIN"}};
Bool XRRQueryExtension(Display *d, int *e, int *r) { *e = 90; *r = 150; return True; }
Status XRRQueryVersion(Display *d, int *a, int *b) { *a = 1; *b = 5; return 1; }
XRRScreenResources *XRRGetScreenResources(Display *d, Window w) { XRRScreenResources *r = calloc(1, sizeof *r); r->ncrtc = r->noutput = r->nmode = 2; r->crtcs = calloc(2, sizeof(RRCrtc)); r->outputs = calloc(2, sizeof(RROutput)); r->modes = calloc(2, sizeof(XRRModeInfo));
  for (int i = 0; i < 2; i++) { r->crtcs[i] = 11 + i; r->outputs[i] = 21 + i; r->modes[i].id = 31 + i; const int s = i && getenv("TWO_SCALED"); r->modes[i].width = s ? 960 : M[i].w; r->modes[i].height = s ? 540 : M[i].h; r->modes[i].hTotal = M[i].w; r->modes[i].vTotal = M[i].h; r->modes[i].dotClock = 60ul * M[i].w * M[i].h; r->modes[i].name = (char *)M[i].n; r->modes[i].nameLength = 4; } return r; }
XRRScreenResources *XRRGetScreenResourcesCurrent(Display *d, Window w) { return XRRGetScreenResources(d, w); }
void XRRFreeScreenResources(XRRScreenResources *r) {}
XRROutputInfo *XRRGetOutputInfo(Display *d, XRRScreenResources *r, RROutput o) { int i = (int)o - 21; XRROutputInfo *q = calloc(1, sizeof *q); q->crtc = 11 + i; q->name = strdup(M[i].n); q->nameLen = 4; q->mm_width = M[i].w / 4; q->mm_height = M[i].h / 4; q->connection = RR_Connected; q->ncrtc = 1; q->crtcs = calloc(1, sizeof(RRCrtc)); q->crtcs[0] = 11 + i; q->nmode = 1; q->npreferred = 1; q->modes = calloc(1, sizeof(RRMode)); q->modes[0] = 31 + i; return q; }
void XRRFreeOutputInfo(XRROutputInfo *q) {}
XRRCrtcInfo *XRRGetCrtcInfo(Display *d, XRRScreenResources *r, RRCrtc c) { int i = (int)c - 11; XRRCrtcInfo *q = calloc(1, sizeof *q); q->x = M[i].x; q->y = M[i].y; q->width = M[i].w; q->height = M[i].h; q->mode = 31 + i; q->rotation = RR_Rotate_0; q->rotations = RR_Rotate_0; q->noutput = 1; q->outputs = calloc(1, sizeof(RROutput)); q->outputs[0] = 21 + i; return q; }
void XRRFreeCrtcInfo(XRRCrtcInfo *q) {}
RROutput XRRGetOutputPrimary(Display *d, Window w) { return 22; }
Atom *XRRListOutputProperties(Display *d, RROutput o, int *n) { *n = 0; return 0; }
XRRPropertyInfo *XRRQueryOutputProperty(Display *d, RROutput o, Atom p) { return 0; }
int XRRGetOutputProperty(Display *d, RROutput o, Atom p, long a, long b, Bool c, Bool e, Atom t, Atom *at, int *f, unsigned long *n, unsigned long *l, unsigned char **v) { *n = 0; *v = 0; return 1; }
void XRRSelectInput(Display *d, Window w, int m) {}
Status XRRSetCrtcConfig(Display *d, XRRScreenResources *r, RRCrtc c, Time t, int x, int y, RRMode m, Rotation q, RROutput *o, int n) { return 0; }
XRRScreenConfiguration *XRRGetScreenInfo(Display *d, Window w) { return 0; }
void XRRFreeScreenConfigInfo(XRRScreenConfiguration *c) {}
void XRRFreeGamma(XRRCrtcGamma *g) {} int XRRGetCrtcGammaSize(Display *d, RRCrtc c) { return 0; } XRRCrtcGamma *XRRAllocGamma(int s) { return 0; } void XRRSetCrtcGamma(Display *d, RRCrtc c, XRRCrtcGamma *g) {} XRRCrtcGamma *XRRGetCrtcGamma(Display *d, RRCrtc c) { return 0; }
int XRRUpdateConfiguration(XEvent *e) { return 1; } void XRRSetScreenSize(Display *d, Window w, int a, int b, int c, int e) {}
