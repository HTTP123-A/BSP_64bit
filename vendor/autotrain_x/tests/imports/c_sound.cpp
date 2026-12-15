// FMOD on the 64-bit mixer without a sound card (sound=2): real banks of the game (read only) through the file callbacks, what the mixer plays is measured. Prints only deviations.
#include "t.h"
#include <string>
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
static W F(float v) { W u; memcpy(&u, &v, 4); return u; } static float fl(W u) { float v; memcpy(&v, &u, 4); return v; }
static FILE* g_f; static int g_read;
static W o2(W* a) { std::string p = "C:/BSP/BSP_Source/out/game/"; p += P<char>(a[0]); FILE* f = _fsopen(p.c_str(), "rb", 0x40); if (!f) return 23; g_f = f; fseek(f, 0, SEEK_END); *P<W>(a[2]) = ftell(f); fseek(f, 0, SEEK_SET); *P<W>(a[3]) = 0x777; *P<W>(a[4]) = 0; return 0; }
static W c2(W*) { fclose(g_f); return 0; }
static W r2(W* a) { const W n = (W)fread(P(a[1]), 1, a[2], g_f); g_read += n; *P<W>(a[3]) = n; return n == a[2] ? 0 : 16; }
#endif
void cases() {
#if defined(_WIN64)
    CreateDirectoryA("boot", nullptr); { FILE* f = fopen("boot\\live.ini", "w"); fputs("; test\nsound=2\n", f); fclose(f); }
    const char* X = "fmodex.dll"; const W o = mem(64); W* q = P<W>(o); CK(FM("fmod_event.dll", "_FMOD_EventSystem_Create", {o}) == 0); const W es = q[0]; vcall(es, 7, {o}); const W sys = q[0];
    auto up = [&](int ms) { for (int i = 0; i < ms / 10; ++i) { Sleep(10); vcall(es, 2, {}); } };
    CK(FM(X, "?getNumDrivers@System@", {sys, o}) == 0 && q[0] == 1); CK(FM(X, "?getDriverCaps@System@", {sys, 0, o, o + 4, o + 8, o + 12}) == 0 && q[3] == 2); CK(FM(X, "?setSpeakerMode@System@", {sys, 2}) == 0); vcall(es, 0, {512, 16, 0, 0});
    const W cb[4] = {callback(o2, 5), callback(c2, 2), callback(r2, 5), callback(f_seek, 3)}; FM(X, "?setFileSystem@System@", {sys, cb[0], cb[1], cb[2], cb[3], 0}); CK(FM(X, "?set3DSettings@System@", {sys, F(1), F(1), F(1)}) == 0);
    // a bank from memory, as the game loads it
    FILE* f = fopen("C:/BSP/BSP_Source/out/game/sound/gui/click_01.fsb", "rb"); CK(f); if (!f) return; fseek(f, 0, SEEK_END); const W n = ftell(f); fseek(f, 0, SEEK_SET); const W d = mem(n); fread(P(d), 1, n, f); fclose(f); const W ex = mem(128); P<W>(ex)[0] = 112; P<W>(ex)[1] = n;
    CK(FM(X, "?createSound@System@", {sys, d, 0x802 | 0xA4A, ex, o}) == 0); const W bank = q[0]; CK(FM(X, "?getSubSound@Sound@", {bank, 0, o}) == 0); const W s = q[0]; CK(FM(X, "?getLength@Sound@", {s, o, 1}) == 0); const W len = q[0]; CK(len > 10 && len < 5000); CK(FM(X, "?setMode@Sound@", {s, 0xA49}) == 0);
    CK(x32::sound_peak() == 0); CK(FM(X, "?playSound@System@", {sys, (W)-1, s, 1, o}) == 0); const W ch = q[0]; up(50); CK(FM(X, "?getPosition@Channel@", {ch, o, 1}) == 0 && q[0] == 0); CK(x32::sound_peak() == 0); CK(FM(X, "?setPaused@Channel@", {ch, 0}) == 0); up(len + 200);
    CK(x32::sound_peak() > 0.001f); CK(FM(X, "?isPlaying@Channel@", {ch, o}) == 36 && !(q[0] & 255)); const float p1 = x32::sound_peak();
    // looping 3D channel in a group with a DSP; distance changes what is heard
    CK(FM(X, "?createChannelGroup@System@", {sys, str("g"), o}) == 0); const W g = q[0]; CK(FM(X, "?getMasterChannelGroup@System@", {sys, o}) == 0); const W ma = q[0]; CK(FM(X, "?addGroup@ChannelGroup@", {ma, g}) == 0); CK(FM(X, "?createDSPByType@System@", {sys, 3, o}) == 0); const W dsp = q[0]; CK(FM(X, "?addDSP@ChannelGroup@", {g, dsp, o}) == 0); CK(FM(X, "?setParameter@DSP@", {dsp, 0, F(2000)}) == 0);
    CK(FM(X, "?setMode@Sound@", {s, 0xA52}) == 0); CK(FM(X, "?set3DMinMaxDistance@Sound@", {s, F(10), F(1000)}) == 0); CK(FM(X, "?playSound@System@", {sys, (W)-1, s, 1, o}) == 0); const W c3 = q[0]; CK(FM(X, "?setChannelGroup@Channel@", {c3, g}) == 0); const W v = mem(48); P<W>(v)[2] = F(1); P<W>(v)[4] = F(1);   // fwd (0,0,1), up at +12: (0,1,0)
    CK(vcall(es, 31, {0, v + 24, v + 24, v, v + 12}) == 0); P<W>(v)[6] = 0; const W pos = mem(12); P<W>(pos)[2] = F(10); CK(FM(X, "?set3DAttributes@Channel@", {c3, pos, 0}) == 0); CK(FM(X, "?setPaused@Channel@", {c3, 0}) == 0); up(60); CK(FM(X, "?getAudibility@Channel@", {c3, o}) == 0); const float a0 = fl(q[0]); P<W>(pos)[2] = F(100); FM(X, "?set3DAttributes@Channel@", {c3, pos, 0}); up(30); CK(FM(X, "?getAudibility@Channel@", {c3, o}) == 0); const float a1 = fl(q[0]); CK(a0 > 0.01f && a1 > a0 * 0.09f && a1 < a0 * 0.11f);
    CK(FM(X, "?setVolume@ChannelGroup@", {g, F(0.5f)}) == 0); CK(FM(X, "?getAudibility@Channel@", {c3, o}) == 0 && fl(q[0]) > a1 * 0.49f && fl(q[0]) < a1 * 0.51f); up(len + 100); CK(FM(X, "?isPlaying@Channel@", {c3, o}) == 0); CK(FM(X, "?release@ChannelGroup@", {g}) == 0); CK(FM(X, "?stop@Channel@", {c3}) == 0 && FM(X, "?stop@Channel@", {c3}) == 36); CK(FM(X, "?release@DSP@", {dsp}) == 0);
    // music stream, loaded by the loader thread through the callbacks; three stereo layers through setSpeakerLevels
    CK(FM(X, "?createStream@System@", {sys, str("sound/music/titlescreen.fsb"), 0x100C0, 0, o}) == 0); const W st = q[0]; int w = 0; do { Sleep(10); CK(FM(X, "?getOpenState@Sound@", {st, o, o + 4, o + 8}) == 0); } while (q[0] == 1 && ++w < 1000); CK(q[0] == 0); CK(g_read > 100000); CK(FM(X, "?getFormat@Sound@", {st, o, o + 4, o + 8, o + 12}) == 0); const W nc = q[2]; CK(nc == 2 || nc == 6); CK(FM(X, "?getLength@Sound@", {st, o, 1}) == 0 && q[0] > 5000);
    CK(FM(X, "?getSubSound@Sound@", {st, 0, o}) == 0); CK(FM(X, "?playSound@System@", {sys, (W)-1, q[0], 1, o}) == 0); const W mu = q[0]; CK(FM(X, "?setPosition@Channel@", {mu, 3000, 1}) == 0); const W lv = mem(32); P<W>(lv)[0] = F(1); CK(FM(X, "?setSpeakerLevels@Channel@", {mu, 0, lv, nc}) == 0); P<W>(lv)[0] = 0; P<W>(lv)[1] = F(1); CK(FM(X, "?setSpeakerLevels@Channel@", {mu, 1, lv, nc}) == 0); CK(FM(X, "?setPaused@Channel@", {mu, 0}) == 0); up(500); CK(FM(X, "?getPosition@Channel@", {mu, o, 1}) == 0 && q[0] > 3300 && q[0] < 4200); printf("[ peak click %.3f, after music %.3f, position %u, channels %u t]\n", p1, x32::sound_peak(), q[0], nc);
    CK(FM(X, "?createStream@System@", {sys, str("sound/none.fsb"), 0x100C0, 0, o}) == 0); const W no = q[0]; Sleep(100); CK(FM(X, "?getOpenState@Sound@", {no, o, o + 4, o + 8}) == 23 && q[0] == 2); CK(FM(X, "?release@Sound@", {st}) == 0); CK(FM(X, "?isPlaying@Channel@", {mu, o}) == 36); vcall(es, 1, {});
#endif
}
