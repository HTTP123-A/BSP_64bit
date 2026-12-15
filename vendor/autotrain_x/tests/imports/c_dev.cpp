// dinput8 (system DLL in the 32-bit program), xinput, dsound, fmod. FMOD's real DLL is not loaded: the 64-bit side checks itself and prints only deviations.
#include "t.h"
#include <string>
#include <vector>
static W vcall(W obj, int slot, std::initializer_list<W> a) { std::vector<W> v{obj}; v.insert(v.end(), a); const W f = P<W>(P<W>(obj)[0])[slot]; W r = 0; const W* p = v.data();
    switch (v.size()) { case 1: r = raw(f, {p[0]}); break; case 2: r = raw(f, {p[0], p[1]}); break; case 3: r = raw(f, {p[0], p[1], p[2]}); break; case 4: r = raw(f, {p[0], p[1], p[2], p[3]}); break; case 5: r = raw(f, {p[0], p[1], p[2], p[3], p[4]}); break; case 6: r = raw(f, {p[0], p[1], p[2], p[3], p[4], p[5]}); break; } return r; }
#define VS(what, o, slot, ...) do { const W r_ = vcall(o, slot, {__VA_ARGS__}); OUT("%s = %08X pop %u", what, r_, g_pop); } while (0)
static int g_kb, g_ms; static W g_ref;
static W enum_cb(W* a) { const W d = a[0]; if (P<W>(d)[0] != 0x244) OUT("size %X", P<W>(d)[0]); const W t = P<W>(d)[9] & 0xFF; if (t == 0x13) ++g_kb; if (t == 0x12) ++g_ms; g_ref = a[1]; return 1; }
#if defined(_WIN64)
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
static void fmod_checks() {
    const char* X = "fmodex.dll"; const W o = mem(64); W* q = P<W>(o); CK(FM("fmod_event.dll", "_FMOD_EventSystem_Create", {o}) == 0); const W es = q[0]; CK(es); CK(vcall(es, 7, {o}) == 0); CK(g_pop == 2); const W sys = q[0]; CK(sys);
    CK(FM(X, "?getNumDrivers@System@", {sys, o}) == 0 && q[0] == 0); CK(FM(X, "?setSpeakerMode@System@", {sys, 2}) == 0); CK(vcall(es, 0, {512, 16, 0, 0}) == 0 && g_pop == 5); CK(FM(X, "?getSpeakerMode@System@", {sys, o}) == 0 && q[0] == 2);
    const W cb[4] = {callback(f_open, 5), callback(f_close, 2), callback(f_read, 5), callback(f_seek, 3)}; CK(FM(X, "?setFileSystem@System@", {sys, cb[0], cb[1], cb[2], cb[3], 0}) == 0);
    q[0] = 5; CK(vcall(es, 9, {str("a.fev"), 0, o}) != 0 && q[0] == 0 && g_pop == 4); q[0] = 5; CK(vcall(es, 18, {str("e"), 0, o}) != 0 && q[0] == 0 && g_pop == 4); CK(vcall(es, 2, {}) == 0 && g_pop == 1); CK(vcall(es, 31, {0, o, o, o, o}) == 0 && g_pop == 6);
    // FSB4 bank with two PCM16 samples: 4410 frames 44100 Hz mono (0.1 s) and 22050 frames 22050 Hz (1 s)
    std::vector<unsigned char> b(48 + 160); auto w32 = [&](size_t at, W v) { memcpy(&b[at], &v, 4); }; memcpy(&b[0], "FSB4", 4); w32(4, 2); w32(8, 160); w32(12, 8820 + 44100 + 28); w32(16, 0x40000);
    for (int i = 0; i < 2; ++i) { const size_t s = 48 + 80 * i; b[s] = 80; strcpy((char*)&b[s + 2], i ? "two" : "one"); w32(s + 32, i ? 22050 : 4410); w32(s + 36, i ? 44100 : 8820); w32(s + 40, 0); w32(s + 44, (i ? 22050 : 4410) - 1); w32(s + 48, 0x10 | 0x20 | 0x40); w32(s + 52, i ? 22050 : 44100); b[s + 56] = 255; b[s + 58] = 128; b[s + 60] = 128; b[s + 62] = 1; const float mn = 2, mx = 300; memcpy(&b[s + 64], &mn, 4); memcpy(&b[s + 68], &mx, 4); }
    b.resize(48 + 160 + 8820 + 44100 + 64); const W data = mem((W)b.size()); memcpy(P(data), b.data(), b.size()); const W ex = mem(128); P<W>(ex)[0] = 112; P<W>(ex)[1] = (W)b.size();
    CK(FM(X, "?createSound@System@", {sys, data, 0x802 | 0xA4A, ex, o}) == 0); const W bank = q[0]; CK(FM(X, "?getNumSubSounds@Sound@", {bank, o}) == 0 && q[0] == 2); CK(FM(X, "?getSubSound@Sound@", {bank, 1, o}) == 0); const W two = q[0]; CK(FM(X, "?getSubSound@Sound@", {bank, 0, o}) == 0); const W one = q[0]; CK(FM(X, "?getSubSound@Sound@", {bank, 2, o}) == 37);
    CK(FM(X, "?getLength@Sound@", {two, o, 1}) == 0 && q[0] == 1000); CK(FM(X, "?getLength@Sound@", {one, o, 1}) == 0 && q[0] == 100); CK(FM(X, "?getFormat@Sound@", {two, o, o + 4, o + 8, o + 12}) == 0 && q[2] == 1 && q[3] == 16); CK(FM(X, "?getDefaults@Sound@", {two, o, o + 4, o + 8, o + 12}) == 0 && q[0] == F(22050) && q[1] == F(1)); CK(FM(X, "?getOpenState@Sound@", {two, o, o + 4, o + 8}) == 0 && q[0] == 0 && q[1] == 100);
    CK(FM(X, "?setMode@Sound@", {one, 0xA49}) == 0); CK(FM(X, "?playSound@System@", {sys, (W)-1, one, 1, o}) == 0); const W ch = q[0]; Sleep(150); CK(FM(X, "?isPlaying@Channel@", {ch, o}) == 0 && (q[0] & 255) == 1); CK(FM(X, "?getPosition@Channel@", {ch, o, 1}) == 0 && q[0] == 0); CK(FM(X, "?setPaused@Channel@", {ch, 0}) == 0); CK(FM(X, "?getChannelsPlaying@System@", {sys, o}) == 0 && q[0] == 1); Sleep(40); CK(FM(X, "?getPosition@Channel@", {ch, o, 1}) == 0 && q[0] >= 35 && q[0] < 95); Sleep(120); CK(FM(X, "?isPlaying@Channel@", {ch, o}) == 36 && (q[0] & 255) == 0); CK(FM(X, "?setVolume@Channel@", {ch, F(1)}) == 36);
    CK(FM(X, "?createChannelGroup@System@", {sys, str("g"), o}) == 0); const W g = q[0]; CK(FM(X, "?getMasterChannelGroup@System@", {sys, o}) == 0); const W ma = q[0]; CK(FM(X, "?getNumGroups@ChannelGroup@", {ma, o}) == 0 && q[0] == 1); CK(FM(X, "?setMode@Sound@", {one, 2}) == 0); CK(FM(X, "?playSound@System@", {sys, (W)-1, one, 0, o}) == 0); const W c2 = q[0]; CK(FM(X, "?setChannelGroup@Channel@", {c2, g}) == 0); CK(FM(X, "?getNumChannels@ChannelGroup@", {g, o}) == 0 && q[0] == 1); CK(FM(X, "?getChannel@ChannelGroup@", {g, 0, o}) == 0 && q[0] == c2); Sleep(250); CK(FM(X, "?isPlaying@Channel@", {c2, o}) == 0); CK(FM(X, "?release@ChannelGroup@", {g}) == 0); CK(FM(X, "?stop@Channel@", {c2}) == 0); CK(FM(X, "?stop@Channel@", {c2}) == 36);
    CK(FM(X, "?release@Sound@", {bank}) == 0); CK(FM(X, "?getMode@Sound@", {two, o}) == 36);
    // mp3 stream through the callbacks: 100 frames MPEG1 layer 3, 128 kbit/s, 44100 Hz, stereo (417 bytes, 1152 samples each) = 2612 ms
    for (int i = 0; i < 100; ++i) { const size_t at = g_file.size(); g_file.resize(at + 417); g_file[at] = 0xFF; g_file[at + 1] = 0xFB; g_file[at + 2] = 0x90; g_file[at + 3] = 0; } CK(FM(X, "?createStream@System@", {sys, str("m.mp3"), 0x100C0, 0, o}) == 0); const W st = q[0]; CK(g_opens == 1 && g_closes == 1); CK(FM(X, "?getLength@Sound@", {st, o, 1}) == 0 && q[0] > 2590 && q[0] < 2630); CK(FM(X, "?createStream@System@", {sys, str("none.mp3"), 0x100C0, 0, o}) == 0); CK(FM(X, "?getOpenState@Sound@", {q[0], o + 4, o + 8, o + 12}) == 23 && q[1] == 2); CK(FM(X, "?createStream@System@", {sys, str("none.mp3"), 0xC0, 0, o}) == 23);
    CK(FM(X, "?createDSPByType@System@", {sys, 3, o}) == 0); const W d = q[0]; CK(FM(X, "?addDSP@System@", {sys, d, o}) == 0); CK(FM(X, "?setParameter@DSP@", {d, 0, F(1)}) == 0); CK(FM(X, "?release@DSP@", {d}) == 0); CK(FM(X, "?remove@DSP@", {d}) == 36); call(X, "FMOD_Memory_GetStats", {o, o + 4}); CK(g_pop == 2);
    if (g_fail) OUT("FMOD: %d checks failed", g_fail);
}
#endif
void cases() {
    const W o = mem(64), b = mem(4096); static const GUID DI = {0xBF798030, 0x483A, 0x4DA2, {0xAA, 0x99, 0x5D, 0x64, 0xED, 0x36, 0x97, 0x00}}, KB = {0x6F1D2B61, 0xD5A0, 0x11CF, {0xBF, 0xC7, 0x44, 0x45, 0x53, 0x54, 0, 0}}, MS = {0x6F1D2B60, 0xD5A0, 0x11CF, {0xBF, 0xC7, 0x44, 0x45, 0x53, 0x54, 0, 0}};
    const W g = mem(64); memcpy(P(g), &DI, 16); memcpy(P(g + 16), &KB, 16); memcpy(P(g + 32), &MS, 16);
    const W r = call("dinput8.dll", "DirectInput8Create", {(W)0x400000, 0x800, g, o, 0}); OUT("DirectInput8Create = %08X pop %u", r, g_pop); const W di = *P<W>(o); if (!di) return;
    VS("EnumDevices", di, 4, 0, callback(enum_cb, 2), 0x1234, 1); OUT("keyboard %d mouse %d ref %X", g_kb > 0, g_ms > 0, g_ref); VS("GetDeviceStatus", di, 5, g + 16);
    for (int k = 0; k < 2; ++k) {
        VS("CreateDevice", di, 3, g + 16 + 16 * k, o, 0); const W d = *P<W>(o); P<W>(b)[0] = 0x244; VS("GetDeviceInfo", d, 15, b); OUT("  type %X", P<W>(b)[9] & 0xFF); dump("guid", b + 4, 16); P<W>(b)[0] = 44; VS("GetCapabilities", d, 3, b);
        // DIDATAFORMAT: 24 bytes {size, objsize, flags, datasize, count, objects}; keyboard 256 keys / mouse DIMOUSESTATE2
        const W f = mem(24), n = k ? 11 : 256, ob = mem(16 * 256), gx = mem(64); static const GUID AX[4] = {{0xA36D02E0, 0xC9F3, 0x11CF, {0xBF, 0xC7, 0x44, 0x45, 0x53, 0x54, 0, 0}}, {0xA36D02E1, 0xC9F3, 0x11CF, {0xBF, 0xC7, 0x44, 0x45, 0x53, 0x54, 0, 0}}, {0xA36D02E2, 0xC9F3, 0x11CF, {0xBF, 0xC7, 0x44, 0x45, 0x53, 0x54, 0, 0}}, {0x55728220, 0xD33C, 0x11CF, {0xBF, 0xC7, 0x44, 0x45, 0x53, 0x54, 0, 0}}}; memcpy(P(gx), AX, 64);
        for (W i = 0; i < n; ++i) { W* q = P<W>(ob + 16 * i); if (k) { q[0] = i < 3 ? gx + 16 * i : 0; q[1] = i < 3 ? 4 * i : 12 + i - 3; q[2] = (i < 3 ? 3 : 0xC) | 0xFFFF00 | (i > 1 ? 0x80000000 : 0); } else { q[0] = gx + 48; q[1] = i; q[2] = 0x80000000 | 0xC | (i << 8); } } W* q = P<W>(f); q[0] = 24; q[1] = 16; q[2] = k ? 2 : 1; q[3] = k ? 20 : 256; q[4] = n; q[5] = ob;
        VS("SetDataFormat", d, 11, f); memset(P(b), 0xCC, 256);
#if defined(_WIN64)
        if (vcall(d, 7, {}) || g_pop != 1) OUT("Acquire?");   // the real device is never acquired by a test: the owner works at this PC
#endif
        { vcall(d, 25, {}); OUT("Poll pop %u", g_pop); vcall(d, 9, {(W)(k ? 20 : 256), b}); OUT("GetDeviceState pop %u", g_pop); vcall(d, 13, {0, 5}); OUT("SetCooperativeLevel pop %u", g_pop); vcall(d, 8, {}); OUT("Unacquire pop %u", g_pop); }
        VS("AddRef", d, 1); VS("Release", d, 2); VS("Release", d, 2);
    }
    memset(P(g + 16), 7, 16); *P<W>(o) = 5; VS("CreateDevice unknown", di, 3, g + 16, o, 0); OUT("  out %X", *P<W>(o)); call("xinput1_3.dll", "#2", {3, b}); OUT("XInputGetState pop %u", g_pop); SHOWV("xinput1_3.dll", "#5", 1);
#if defined(_WIN64)
    fmod_checks();
#endif
}
