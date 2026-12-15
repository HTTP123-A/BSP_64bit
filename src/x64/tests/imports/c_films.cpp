// Films: 32 bits = the game's binkw32.dll itself, 64 bits = imp_films + bink64.dll. Pictures, film data and frame counts must be the same. Films without sound.
#include "t.h"
#if defined(_WIN64)
namespace x32 { void paths_init(const wchar_t*, const wchar_t*); }
#endif
static char g_tmp[MAX_PATH];
static W crc(W p, W n) { W h = 2166136261u; for (W i = 0; i < n; ++i) h = (h ^ P<unsigned char>(p)[i]) * 16777619u; return h; }
// ours: a film that cannot be opened is a stand-in, two black pictures, the second due after 0.1 s. 0 = so it is (the real library answers 0)
static W refused(W f) {
#if defined(_WIN64)
    const char* B = "binkw32.dll"; if (!f) return 1; W* q = P<W>(f); if (q[2] != 2 || q[3] != 1 || q[0] != 16 || q[1] != 16) return 2; const W px = mem(64 * 16); memset(P<char>(px), 7, 64 * 16); W t = mem(56);
    if (call(B, "_BinkWait@4", {f})) return 3; call(B, "_BinkDoFrame@4", {f}); call(B, "_BinkCopyToBuffer@28", {f, px, 64, 16, 0, 0, 3}); for (int i = 0; i < 64 * 16; ++i) if (P<char>(px)[i]) return 4;
    call(B, "_BinkGetRealtime@12", {f, t, 1}); if (P<W>(t)[0] != 1) return 5; call(B, "_BinkGoto@12", {f, 1, 0}); call(B, "_BinkNextFrame@4", {f}); if (q[3] != 2 || !call(B, "_BinkWait@4", {f})) return 6; Sleep(150); if (call(B, "_BinkWait@4", {f})) return 7;
    call(B, "_BinkPause@8", {f, 1}); if (!call(B, "_BinkWait@4", {f})) return 8; call(B, "_BinkClose@4", {f}); return 0;
#else
    return f;
#endif
}
void cases() {
    GetCurrentDirectoryA(MAX_PATH, g_tmp); const char* B = "binkw32.dll"; W none = mem(4);
#if defined(_WIN64)
    CreateDirectoryA("boot", nullptr); { FILE* f = fopen("boot\\live.ini", "w"); fputs("films=2\n", f); fclose(f); } const std::string dir = "C:\\BSP\\BSP_Source\\out\\game\\"; wchar_t ov[MAX_PATH]; GetFullPathNameW(L"over", MAX_PATH, ov, nullptr);
#else
    const std::string dir = "C:\\BSP\\BSP_Source\\out\\game\\"; SetDllDirectoryA(dir.c_str());
#endif
#if defined(_WIN64)
    call(B, "_BinkOpen@8", {0, 0x4000}); x32::paths_init(L"C:\\BSP\\BSP_Source\\out\\game", ov);   // the switches are read by the first call
#endif
    call(B, "_BinkSetSoundTrack@8", {0, none}); OUT("track pop %u", g_pop); { const W f = call(B, "_BinkOpen@8", {str((dir + "movies\\nope.bik").c_str()), 0x4000}); const int pop = g_pop; OUT("none %u", refused(f)); OUT("pop %u", pop); }
    for (const char* n : {"movies\\BSM_Theme.bik", "movies\\campaigns\\BSM\\m0101.bik"}) {
        const W f = call(B, "_BinkOpen@8", {str((dir + n).c_str()), 0x4000}); if (!f) { OUT("not opened"); return; } W* q = P<W>(f); OUT("%ux%u frames %u at %u", q[0], q[1], q[2], q[3]); const W pitch = q[0] * 4 + 64, h = q[1], px = mem(pitch * h);
        for (int i = 0; i < 12; ++i) { if (i == 6) { call(B, "_BinkGoto@12", {f, 40, 0}); OUT("goto pop %u", g_pop); } const W r = call(B, "_BinkDoFrame@4", {f}), p1 = g_pop, s = call(B, "_BinkCopyToBuffer@28", {f, px, pitch, h, 0, 0, 3}), p2 = g_pop; OUT("frame %u: %u %u pop %u %u picture %08X", q[3], r, s, p1, p2, crc(px, pitch * h)); call(B, "_BinkNextFrame@4", {f}); }
        call(B, "_BinkSetVolume@12", {f, 0, 100}); OUT("vol pop %u", g_pop); OUT("pause %u", call(B, "_BinkPause@8", {f, 1})); OUT("wait paused %u", call(B, "_BinkWait@4", {f})); call(B, "_BinkPause@8", {f, 0}); const W rt = mem(64); call(B, "_BinkGetRealtime@12", {f, rt, 1}); OUT("realtime pop %u: frame %u rate %u / %u", g_pop, P<W>(rt)[0], P<W>(rt)[1], P<W>(rt)[2]);
        int ready = 0; for (int i = 0; i < 100 && ready < 3; ++i) { if (!call(B, "_BinkWait@4", {f})) { ++ready; call(B, "_BinkDoFrame@4", {f}); call(B, "_BinkNextFrame@4", {f}); } Sleep(10); } OUT("ready %d at %u", ready, q[3]); call(B, "_BinkClose@4", {f}); OUT("close pop %u", g_pop);
    }
    // end of the film, both ways round; jump to a frame between key frames and back; pause; speed of the clock
    { const W f = call(B, "_BinkOpen@8", {str((dir + "movies\\legalpceu.bik").c_str()), 0x4000}); W* q = P<W>(f); const W h = q[1], px = mem(q[0] * 4 * h); const auto pic = [&] { call(B, "_BinkDoFrame@4", {f}); call(B, "_BinkCopyToBuffer@28", {f, px, q[0] * 4, h, 0, 0, 3}); OUT("at %u: %08X", q[3], crc(px, q[0] * 4 * h)); };
        for (W g : {1u, 2u, 77u, 30u, 31u, 31u, 150u, 151u, 0u, 5u}) { call(B, "_BinkGoto@12", {f, g, 0}); pic(); } call(B, "_BinkGoto@12", {f, 149, 0}); for (int i = 0; i < 5; ++i) { pic(); call(B, "_BinkNextFrame@4", {f}); }
        call(B, "_BinkGoto@12", {f, 0, 0}); const DWORD t = GetTickCount(); int n = 0; while (n < 60) if (!call(B, "_BinkWait@4", {f})) { call(B, "_BinkDoFrame@4", {f}); call(B, "_BinkNextFrame@4", {f}); ++n; } else Sleep(1); const DWORD e = GetTickCount() - t; OUT("60 pictures at 30 per second in about 2 s: %d", e > 1850 && e < 2700); OUT("[ t %lu ms]", e);
        call(B, "_BinkPause@8", {f, 1}); Sleep(300); OUT("paused: wait %u", call(B, "_BinkWait@4", {f})); call(B, "_BinkPause@8", {f, 0}); n = 0; const DWORD t2 = GetTickCount(); while (GetTickCount() - t2 < 200) if (!call(B, "_BinkWait@4", {f})) { call(B, "_BinkDoFrame@4", {f}); call(B, "_BinkNextFrame@4", {f}); ++n; } else Sleep(1); OUT("after the pause no rush: %d", n >= 2 && n <= 8); OUT("[ t %d pictures]", n); call(B, "_BinkClose@4", {f}); }
    { const std::string tp = std::string(g_tmp) + "\\text.bik"; FILE* o = fopen(tp.c_str(), "wb"); for (int i = 0; i < 9999; ++i) fputs("no film ", o); fclose(o); char p[MAX_PATH]; strcpy_s(p, tp.c_str());   // never by a short name: the current folder is the game folder here
#if defined(_WIN64)
        strcpy_s(p, (std::string(g_tmp) + "\\text.bik").c_str()); SetCurrentDirectoryA(g_tmp); { FILE* o2 = fopen(p, "wb"); for (int i = 0; i < 9999; ++i) fputs("no film ", o2); fclose(o2); }
#endif
        OUT("wrong file: %u", refused(call(B, "_BinkOpen@8", {str(p), 0x4000}))); FILE* a = fopen((dir + "movies\\fe_eidos.bik").c_str(), "rb"); std::string d(600000, 0); fread(&d[0], 1, d.size(), a); fclose(a); for (W cut : {20u, 400u, 600000u}) { o = fopen(p, "wb"); fwrite(d.data(), 1, cut, o); fclose(o); W f = call(B, "_BinkOpen@8", {str(p), 0x4000}); if (f && P<W>(f)[2] == 2) f = refused(f); OUT("cut at %u: %s", cut, f ? "opened" : "0"); if (f) { W* q = P<W>(f); for (int i = 0; i < 60; ++i) { call(B, "_BinkDoFrame@4", {f}); call(B, "_BinkNextFrame@4", {f}); } OUT("  %u frames, at %u", q[2], q[3]); call(B, "_BinkClose@4", {f}); } } }
}
