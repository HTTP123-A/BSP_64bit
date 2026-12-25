// imp_films.cpp - binkw32 (Bink films). boot\live.ini films=1: films/film_play.h with FFmpeg's decoders (films/bink64: bink64.dll, LGPL, own folder); the sound goes to the mixer, so it needs sound=1 as well. films=2: without sound.
// A film that cannot be opened (no file, broken, no bink64.dll, films=0) is replaced by a black stand-in of two pictures: a cutscene is over after 0.1 s, a background (fe_bg_*) after 30 s.
// Not at once: the menu opens its next background when one ends, and the callback for the end of a film (005861A0) needs the menu to be there still.
// The real binkw32 answers 0 there and the exe (00AB0F00) then asks for the CD in an endless box. Compared with the real binkw32.dll: tests/imports/c_films.cpp (calls) and bink_cmp.cpp (every picture and sample).
#include "imp.h"
#include "live.h"
#include "films/film_play.h"
#include "audio/media_os.h"
#include <filesystem>
#include <map>
using namespace x32; using namespace films;
namespace {
struct BINK { u32 width, height, frames, frameNum, last, rate, rateDiv, rest[249]; };   // head of the real structure; the exe reads only the first four
std::mutex g_m; std::map<u32, std::unique_ptr<Film>> g_f; std::vector<int> g_tracks = {0}; Dll g_dll; int g_state; struct Blank { double t0, period; bool paused; }; std::map<u32, Blank> g_blank;   // the stand-ins
int on() { static const int v = live("films", 0); return v; }
bool start() {
    if (g_state) return g_state == 1; g_state = 2; namespace fs = std::filesystem; const fs::path d(x32::home());   // runtime/home.cpp
    for (const char* t : media::kBinkLib) { std::error_code e; const fs::path p = fs::absolute(d / t, e); if (e || !fs::is_regular_file(p, e)) continue; if (g_dll.load(p.c_str())) { g_state = 1; glog("films: %s", media::utf8(p.wstring()).c_str()); return true; } }
    if (media::kBinkByName && g_dll.load(media::kBinkByName)) { g_state = 1; glog("films: %s", media::kBinkByName); return true; }
    glog("films: %s is missing or not usable. It belongs beside boot.exe or in imports/films/bink64. All films are skipped", media::kBinkLib[0]); return false;
}
Film* film(Cpu& c, const char* what) { auto k = g_f.find(A(0)); if (k != g_f.end()) return k->second.get(); if (A(0)) gstop(&c, "Bink: %s without an open film", what); return nullptr; }
void head(u32 g, const Film& f) { BINK& b = *gp<BINK>(g); b.width = f.b.width; b.height = f.b.height; b.frames = f.b.frames; b.frameNum = f.frame; b.last = f.last; b.rate = f.b.rate; b.rateDiv = f.b.rateDiv; }
}
static u32 blank(const char* name, const char* why) { const u32 g = gmalloc(sizeof(BINK), true); BINK& b = *gp<BINK>(g); b.width = b.height = 16; b.frames = 2; b.frameNum = 1; b.rate = 30; b.rateDiv = 1; g_blank[g] = {films::now(), strstr(name, "fe_bg_") ? 30. : .1, false}; glog("BinkOpen %s: %s, skipped", name, why); return g; }
void x32::films_stop() { std::lock_guard l(g_m); g_f.clear(); }   // ends their threads and takes them out of the mixer
IMPN(binkw32, open, "_BinkOpen@8", 2) {
    if (!A(0) || (A(1) & 0x04800000)) { glog("BinkOpen (handle): not written"); RET32(0); }   // the exe opens by name only
    std::lock_guard l(g_m); if (!on()) RET32(blank(AP(char, 0), "films are off")); if (!start()) RET32(blank(AP(char, 0), "no bink64.dll"));
    const FileHandle h = media::open_film(mapped(file_in(A(0)), false)); if (h == kNoFile) RET32(blank(AP(char, 0), "no such file"));
    auto f = std::make_unique<Film>(g_dll); if (!f->open(h, g_tracks, on() == 2 ? nullptr : sound_engine())) RET32(blank(AP(char, 0), "not a film we can play"));
    const u32 g = gmalloc(sizeof(BINK), true); head(g, *f); glog("BinkOpen %s: %ux%u, %u frames, %s", AP(char, 0), f->b.width, f->b.height, f->b.frames, f->sndOk ? "with sound" : f->b.tracks.empty() ? "has no sound" : "sound off"); g_f[g] = std::move(f); RET32(g);
}
IMPN(binkw32, sys, "_BinkSetSoundSystem@8", 2) { RET32(1); }        // always the mixer
IMPN(binkw32, ds, "_BinkOpenDirectSound@4", 1) { RET32(0); }        // only ever passed to the call above
IMPN(binkw32, track, "_BinkSetSoundTrack@8", 2) { std::lock_guard l(g_m); g_tracks.clear(); for (u32 i = 0; i < A(0) && i < 32; ++i) g_tracks.push_back(AP(int, 1)[i]); RET32(1); }
// what a stand-in answers: picture 1 is due at once, picture 2 = the end after its period
static u32 blank_call(Cpu& c, Blank& k, const char* name) {
    BINK& b = *gp<BINK>(A(0)); const auto is = [&](const char* n) { return !strcmp(name, n); };
    if (is("_BinkWait@4")) return k.paused || (b.frameNum == 2 && films::now() - k.t0 < k.period);
    if (is("_BinkDoFrame@4")) b.last = b.frameNum; else if (is("_BinkNextFrame@4")) b.frameNum = b.frameNum == 1 ? 2 : 1; else if (is("_BinkPause@8")) return k.paused = A(1) != 0;
    else if (is("_BinkGoto@12")) { b.frameNum = std::clamp(A(1), 1u, 2u); k.t0 = films::now(); }
    else if (is("_BinkCopyToBuffer@28")) for (u32 y = 0; y < std::min(A(3), 16u); ++y) memset(AP(u8, 1) + (size_t)y * A(2), 0, std::min(A(2), 64u));
    else if (is("_BinkGetRealtime@12")) { u32* o = AP(u32, 1); memset(o, 0, 56); o[0] = 1; o[1] = 30; o[2] = 1; o[3] = A(2); }
    return 0;
}
#define BINK_(tag, name, n, ...) IMPN(binkw32, tag, name, n) { std::lock_guard l(g_m); if (const auto k = g_blank.find(A(0)); k != g_blank.end()) RET32(blank_call(c, k->second, name)); Film* f = film(c, name); if (!f) RET32(0); u32 r = 0; __VA_ARGS__ head(A(0), *f); RET32(r); }
BINK_(frame, "_BinkDoFrame@4", 1, f->do_frame();)
BINK_(next, "_BinkNextFrame@4", 1, f->next();)
BINK_(wait, "_BinkWait@4", 1, r = f->early();)
BINK_(go, "_BinkGoto@12", 3, f->go(A(1));)
BINK_(pause, "_BinkPause@8", 2, f->pause(A(1) != 0); r = f->paused;)
BINK_(vol, "_BinkSetVolume@12", 3, if (f->track >= 0 && f->b.tracks[f->track].id == A(1)) f->volume((int)A(2));)
BINK_(copy, "_BinkCopyToBuffer@28", 7,   // film, destination, bytes per line, lines, x, y, kind: 3 = B G R 0
    const u32 w = f->b.width * 4, n = std::min(A(3), f->b.height); if ((int)A(2) < (int)w || (A(6) & 15) != 3 || A(4) || A(5)) gstop(&c, "BinkCopyToBuffer: pitch %d, %u lines, at %u,%u, flags %X: not written", A(2), A(3), A(4), A(5), A(6)); if (f->last) for (u32 y = 0; y < n; ++y) memcpy(AP(u8, 1) + (size_t)y * A(2), f->pix[f->front].data() + (size_t)y * w, w);)
BINK_(real, "_BinkGetRealtime@12", 3, u32* o = AP(u32, 1); memset(o, 0, 56); o[0] = f->last ? f->last : 1; o[1] = f->b.rate; o[2] = f->b.rateDiv; o[3] = A(2);)   // BINKREALTIME, 14 words; the exe uses the first three
IMPN(binkw32, close, "_BinkClose@4", 1) { std::lock_guard l(g_m); if (g_blank.erase(A(0))) { gfree(A(0)); RET32(0); } Film* f = film(c, "_BinkClose@4"); if (!f) RET32(0); // The decoder may be finishing a picture. Copy its counters before logging or joining.
    uint32_t made; double sum, worst; bool failed;
    { std::lock_guard stats(f->m); made = f->made; sum = f->msSum; worst = f->msMax; failed = f->failed; }
    glog("BinkClose: %u pictures, %.1f ms mean, %.1f ms worst, on the film's thread%s", made, sum / std::max(1u, made), worst, failed ? ", BROKEN frames" : "");
    g_f.erase(A(0)); gfree(A(0)); RET32(0); }
