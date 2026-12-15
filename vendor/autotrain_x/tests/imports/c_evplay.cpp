// The event player against the real fmod_event.dll: plays the scenarios of env G64_EV (one per line: wav|updates|z|event|name=value ...) like ev_ref.cpp, on the mixer without sound card, into WAV files.
// Compared by ev_cmp.py. 64-bit side only. Files: env G64_EVDIR = the folder with the tone banks.
#include "t.h"
#include <string>
#include <sstream>
#include <vector>
static W vcall(W obj, int slot, std::initializer_list<W> a) { std::vector<W> v{obj}; v.insert(v.end(), a); const W f = P<W>(P<W>(obj)[0])[slot]; W r = 0; const W* p = v.data();
    switch (v.size()) { case 1: r = raw(f, {p[0]}); break; case 2: r = raw(f, {p[0], p[1]}); break; case 3: r = raw(f, {p[0], p[1], p[2]}); break; case 4: r = raw(f, {p[0], p[1], p[2], p[3]}); break; case 5: r = raw(f, {p[0], p[1], p[2], p[3], p[4]}); break; case 6: r = raw(f, {p[0], p[1], p[2], p[3], p[4], p[5]}); break; } return r; }
#if defined(_WIN64)
#include "../../imports/live.h"
static int g_fail;
#define CK(c) do { if (!(c)) { ++g_fail; OUT("FMOD check failed, line %d: %s", __LINE__, #c); } } while (0)
static std::vector<unsigned char> g_file; static int g_opens, g_closes; static W g_at;
static W f_open(W* a) { if (strcmp(P<char>(a[0]), "m.mp3")) return 23; ++g_opens; g_at = 0; *P<W>(a[2]) = (W)g_file.size(); *P<W>(a[3]) = 0x777; *P<W>(a[4]) = 0x55; return 0; }
static W f_close(W* a) { if (a[0] == 0x777 && a[1] == 0x55) ++g_closes; return 0; }
static W f_read(W* a) { W n = a[2]; if (g_at + n > g_file.size()) n = (W)g_file.size() - g_at; memcpy(P(a[1]), &g_file[g_at], n); g_at += n; *P<W>(a[3]) = n; return n == a[2] ? 0 : 16; }
static W f_seek(W* a) { g_at = a[1]; return 0; }
static W FM(const char* dll, const char* start, std::initializer_list<W> a) {   // find by the beginning of the decorated name
    static std::vector<std::string> all; if (all.empty()) { FILE* f = fopen("C:/BSP/Battlestation Pacifics/MOD/agents/sub/guest64/imports/IMPORTS.tsv", "r"); char l[2000]; while (f && fgets(l, sizeof l, f)) { char* p = strchr(l, '\t'); if (!p) continue; p = strchr(p + 1, '\t'); if (!p) continue; char* e = strchr(++p, '\t'); if (e) all.push_back(std::string(p, e)); } if (f) fclose(f); }
    for (auto& s : all) if (!s.compare(0, strlen(start), start)) { const W r = call(dll, s.c_str(), a); if (g_pop != a.size()) OUT("%s pops %u of %u", start, g_pop, (W)a.size()); return r; } OUT("no %s", start); return 999;
}
static W F(float v) { W u; memcpy(&u, &v, 4); return u; }
static FILE* g_f;
static W o2(W* a) { std::string p = std::string(getenv("G64_EVDIR")) + "/" + P<char>(a[0]); FILE* f = _fsopen(p.c_str(), "rb", 0x40); if (!f) return 23; g_f = f; fseek(f, 0, SEEK_END); *P<W>(a[2]) = ftell(f); fseek(f, 0, SEEK_SET); *P<W>(a[3]) = 0x777; *P<W>(a[4]) = 0; return 0; }
static W c2(W*) { fclose(g_f); return 0; }
static W r2(W* a) { const W n = (W)fread(P(a[1]), 1, a[2], g_f); *P<W>(a[3]) = n; return n == a[2] ? 0 : 16; }
namespace x32 { bool sound_record(const char* wav); }   // tests: null = end of the file
static const char* E_ = "fmod_event.dll";
#endif
void cases() {
#if defined(_WIN64)
    if (!getenv("G64_EV") && !getenv("G64_FILM")) return; CreateDirectoryA("boot", nullptr); { FILE* f = fopen("boot\\live.ini", "w"); fputs("sound=3\nfilms=1\n", f); fclose(f); }
    const char* X = "fmodex.dll"; const W o = mem(64); W* q = P<W>(o); FM(E_, "_FMOD_EventSystem_Create", {o}); const W es = q[0]; vcall(es, 7, {o}); const W sys = q[0]; FM(X, "?setSpeakerMode@System@", {sys, 2}); vcall(es, 0, {64, 0, 0, 0});
    const W cb[4] = {callback(o2, 5), callback(c2, 2), callback(r2, 5), callback(f_seek, 3)}; FM(X, "?setFileSystem@System@", {sys, cb[0], cb[1], cb[2], cb[3], 0});
    if (const char* film = getenv("G64_FILM")) {   // sound of a film through the mixer: 5 s, then a jump to frame 40 and 1 s, a pause, 1 s. film_sound.py compares
        const char* B = "binkw32.dll"; const W tr = mem(4); call(B, "_BinkSetSoundTrack@8", {1, tr}); x32::sound_record((std::string(getenv("G64_EVDIR")) + "/film.raw").c_str()); const W f = call(B, "_BinkOpen@8", {str(film), 0x4000}); CK(f); int shown = 0; LARGE_INTEGER q0, q1, fr; QueryPerformanceFrequency(&fr); QueryPerformanceCounter(&q0); int64_t n = 0;
        const auto run = [&](double s) { for (const int64_t e = n + (int64_t)(s * 48000); n < e; n += 1024) { if (!call(B, "_BinkWait@4", {f}) && P<W>(f)[3] < P<W>(f)[2]) { call(B, "_BinkDoFrame@4", {f}); call(B, "_BinkNextFrame@4", {f}); ++shown; } vcall(es, 2, {}); do { Sleep(1); QueryPerformanceCounter(&q1); } while ((q1.QuadPart - q0.QuadPart) * 48000.0 / fr.QuadPart < n + 1024); } };
        run(2.8); OUT("[ t film: %d pictures in 2.8 s]", shown); call(B, "_BinkGoto@12", {f, 40, 0}); shown = 0; run(1); OUT("[ t after the jump %d in 1 s, at frame %u]", shown, P<W>(f)[3]); call(B, "_BinkPause@8", {f, 1}); run(0.3); call(B, "_BinkPause@8", {f, 0}); shown = 0; run(0.4); OUT("[ t after the pause %d in 0.4 s]", shown); call(B, "_BinkClose@4", {f}); x32::sound_record(nullptr); return;
    }
    CK(vcall(es, 9, {str("planes.fev"), 0, o}) == 0); const W proj = q[0]; CK(g_pop == 4 && proj); CK(vcall(es, 18, {str("planes/planes/engines/zeroengine/zero"), 2, o}) == 24 && !q[0]); CK(vcall(proj, 2, {str("planes"), 0, o}) == 0 && g_pop == 4); CK(vcall(q[0], 3, {str("engines"), 0, o}) == 0 && g_pop == 4); CK(vcall(q[0], 3, {str("zeroengine"), 0, o}) == 0); CK(vcall(q[0], 1, {0, 0}) == 0 && g_pop == 3); CK(vcall(proj, 2, {str("nope"), 0, o}) == 88);
    CK(vcall(es, 18, {str("planes/planes/engines/zeroengine/zero"), 2, o}) == 0 && q[0]); CK(vcall(es, 18, {str("planes/nope/x"), 0, o}) == 88); CK(vcall(es, 18, {str("planes/impact/impactbigwater/impact_big_water"), 0, o}) == 23); CK(vcall(es, 18, {str("planes/impact/impactbigwater/impact_big_water"), 4, o}) == 0); const W inf = q[0]; CK(FM(E_, "?start@Event@", {inf}) == 83); CK(FM(E_, "?getState@Event@", {inf, o}) == 0 && q[0] == 32);
    CK(FM(E_, "?getNumParameters@Event@", {inf, o}) == 0 && q[0] == 2); CK(FM(E_, "?getParameterByIndex@Event@", {inf, 1, o}) == 0); const W pp = q[0]; CK(FM(E_, "?getRange@EventParameter@", {pp, o, o + 4}) == 0 && q[0] == 0 && q[1] == F(3000)); CK(FM(E_, "?getInfo@EventParameter@", {pp, o, o + 4}) == 0 && q[0] == 1 && !strcmp(P<char>(q[1]), "(distance)")); CK(FM(E_, "?getInfo@Event@", {inf, 0, o, 0}) == 0 && !strcmp(P<char>(q[0]), "impact_big_water"));
    std::istringstream all(getenv("G64_EV")); std::string line; while (std::getline(all, line)) {
        std::vector<std::string> a; std::istringstream l(line); std::string s; std::getline(l, s, '|'); const std::string wav = s; std::getline(l, s, '|'); const int upd = atoi(s.c_str()); const W pos = mem(12), zero = mem(12), dir = mem(24); std::getline(l, s, '|'); P<W>(pos)[2] = F((float)atof(s.c_str())); std::getline(l, s, '|'); const std::string ev = s; while (l >> s) a.push_back(s);
        P<W>(dir)[2] = F(1); P<W>(dir)[4] = F(1); CK(vcall(es, 31, {0, zero, zero, dir, dir + 12}) == 0); CK(vcall(es, 18, {str(ev.c_str()), 0, o}) == 0); const W e = q[0]; CK(FM(E_, "?set3DAttributes@Event@", {e, pos, zero, 0}) == 0); size_t at = 0;
        auto vals = [&] { for (; at < a.size() && a[at][0] != '@'; ++at) { const size_t k = a[at].find('='); const std::string n = a[at].substr(0, k); const W v = F((float)atof(a[at].c_str() + k + 1));
            if (n == "pitch") CK(FM(E_, "?setPitch@Event@", {e, v, 0}) == 0); else if (n == "volume") CK(FM(E_, "?setVolume@Event@", {e, v}) == 0); else if (n == "stop") CK(FM(E_, "?stop@Event@", {e, 1}) == 0); else if (n == "vz") { const W vv = mem(12); P<W>(vv)[2] = v; CK(FM(E_, "?set3DAttributes@Event@", {e, pos, vv, 0}) == 0); } else if (n == "x" || n == "z") { P<W>(pos)[n == "z" ? 2 : 0] = v; CK(FM(E_, "?set3DAttributes@Event@", {e, pos, zero, 0}) == 0); }
            else { CK(FM(E_, "?getParameter@Event@", {e, str(n.c_str()), o}) == 0); const W pr = q[0]; if (v == F(-99)) CK(FM(E_, "?keyOff@EventParameter@", {pr}) == 0); else CK(FM(E_, "?setValue@EventParameter@", {pr, v}) == 0); } } };
        vals(); CK(FM(E_, "?start@Event@", {e}) == 0); CK(x32::sound_record(wav.c_str())); const DWORD tick = GetTickCount(); W state = 99; for (int i = 0; i < upd; ++i) { if (at < a.size() && a[at][0] == '@' && atoi(a[at].c_str() + 1) == i) { ++at; vals(); } if (getenv("PACE")) while ((GetTickCount() - tick) < (DWORD)i * 1024 / 48) Sleep(1); CK(FM(E_, "?setPaused@Event@", {e, 0}) == 0); CK(vcall(es, 2, {}) == 0); FM(E_, "?getState@Event@", {e, o}); if (q[0] != state) { state = q[0]; printf("[ t update %d state %u %s]\n", i, state, ev.c_str()); } } x32::sound_record(nullptr);
        CK(FM(E_, "?getChannelGroup@Event@", {e, o}) == 0); CK(FM(X, "?getNumChannels@ChannelGroup@", {q[0], o}) == 0); CK(FM(E_, "?stop@Event@", {e, 1}) == 0); CK(FM(E_, "?getState@Event@", {e, o}) == 0 && q[0] == 1); vcall(es, 2, {});
    }
#endif
}
