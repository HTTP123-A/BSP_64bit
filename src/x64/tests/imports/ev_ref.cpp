// ev_ref.cpp - reference for the event player: the game's own 32-bit FMOD DLLs play one event of planes.fev into a WAV file (output "wav writer, not real time": no sound card, nothing heard).
// ev_ref.exe <out.wav> <updates> <distance> <event> [param=value ...] ["@n" = from update n on the following values] . Current folder: a copy of sound\events. DLL folder: env G64_FMOD.
#include <windows.h>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
typedef int(__stdcall* P0)(void*); typedef int(__stdcall* P1)(void*, void*); typedef int(__stdcall* P2)(void*, void*, void*); typedef int(__stdcall* P3)(void*, void*, int, void*); typedef int(__stdcall* P4)(void*, int, int, const char*, int); typedef int(__stdcall* PF)(void*, float); typedef int(__stdcall* PI)(void*, int);
typedef int(__stdcall* PL)(void*, int, float*, float*, float*, float*); typedef int(__stdcall* PV)(void*, float*, float*, float*); typedef int(__stdcall* PP)(void*, int, void**); typedef int(__stdcall* PN)(void*, const char*, void**); typedef int(__stdcall* PR)(void*, float*, float*); typedef int(__stdcall* PG)(void*, int*, char**);
#define CK(x) do { const int r_ = (x); if (r_) { printf("%s = %d\n", #x, r_); } } while (0)
int main(int argc, char** argv) {
    const std::string dir = getenv("G64_FMOD") ? getenv("G64_FMOD") : "C:\\BSP\\BSP_Source\\out\\game"; SetDllDirectoryA(dir.c_str());
    HMODULE x = LoadLibraryA("fmodex.dll"), e = LoadLibraryA("fmod_event.dll"); if (!x || !e || argc < 5) return printf("dll %p %p\n", x, e), 1;
    auto X = [&](const char* n) { auto p = GetProcAddress(x, n); if (!p) printf("no %s\n", n); return p; }; auto E = [&](const char* n) { auto p = GetProcAddress(e, n); if (!p) printf("no %s\n", n); return p; };
    void* es = nullptr; CK(((P0)E("_FMOD_EventSystem_Create@4"))(&es)); void** vt = *(void***)es; void* sys = nullptr; CK(((P1)vt[7])(es, &sys));
    CK(((PI)X("?setOutput@System@FMOD@@QAG?AW4FMOD_RESULT@@W4FMOD_OUTPUTTYPE@@@Z"))(sys, 5)); CK(((PI)X("?setSpeakerMode@System@FMOD@@QAG?AW4FMOD_RESULT@@W4FMOD_SPEAKERMODE@@@Z"))(sys, 2));
    CK(((P4)vt[0])(es, 64, 0, argv[1], 0)); void* proj = nullptr; CK(((P3)vt[9])(es, (void*)"planes.fev", 0, &proj));
    float zero[3] = {0, 0, 0}, fwd[3] = {0, 0, 1}, up[3] = {0, 1, 0}, pos[3] = {0, 0, (float)atof(argv[3])}; CK(((PL)vt[31])(es, 0, zero, zero, fwd, up));
    if (!strcmp(argv[4], "vt")) { void* g = nullptr; CK(((P3)(*(void***)proj)[2])(proj, (void*)"planes", 0, &g)); void* g2 = nullptr; CK(((P3)(*(void***)g)[3])(g, (void*)"engines", 0, &g2)); printf("base %p project %p group %p\n", e, *(void**)proj, *(void**)g2); int q = ((P3)(*(void***)proj)[2])(proj, (void*)"nope", 0, &g2); printf("unknown group %d\n", q); CK(((P3)(*(void***)g)[3])(g, (void*)"engines", 0, &g2)); q = ((P3)(*(void***)g2)[3])(g2, (void*)"zeroengine", 0, &g2); int n = ((P2)(*(void***)g2)[1])(g2, 0, 0); printf("zeroengine %d load %d\n", q, n); for (int m : {2, 0}) { void* x1 = nullptr; n = ((P3)vt[18])(es, (void*)"planes/planes/engines/zeroengine/zero", m, &x1); printf("mode %d: %d %p\n", m, n, x1); } return 0; }
    void* ev = nullptr; int r = ((P3)vt[18])(es, argv[4], getenv("EVMODE") ? atoi(getenv("EVMODE")) : 0, &ev); if (r) return printf("getEvent %d\n", r), 1;
    float vel[3] = {}; int np = 0; CK(((P1)E("?getNumParameters@Event@FMOD@@QAG?AW4FMOD_RESULT@@PAH@Z"))(ev, &np));
    for (int i = 0; i < np; ++i) { void* p = nullptr; CK(((PP)E("?getParameterByIndex@Event@FMOD@@QAG?AW4FMOD_RESULT@@HPAPAVEventParameter@2@@Z"))(ev, i, &p)); float a = 0, b = 0; CK(((PR)E("?getRange@EventParameter@FMOD@@QAG?AW4FMOD_RESULT@@PAM0@Z"))(p, &a, &b)); int ix = 0; char* nm = nullptr; CK(((PG)E("?getInfo@EventParameter@FMOD@@QAG?AW4FMOD_RESULT@@PAHPAPAD@Z"))(p, &ix, &nm)); printf("param %d %s %g..%g\n", ix, nm, a, b); }
    CK(((PV)E("?set3DAttributes@Event@FMOD@@QAG?AW4FMOD_RESULT@@PBUFMOD_VECTOR@@00@Z"))(ev, pos, zero, 0)); int at = 5, upd = atoi(argv[2]);
    auto vals = [&]() { for (; at < argc && argv[at][0] != '@'; ++at) { std::string s = argv[at]; const size_t q = s.find('='); const std::string n = s.substr(0, q); const float v = (float)atof(s.c_str() + q + 1); void* p = nullptr;
        if (n == "pitch") { typedef int(__stdcall* T)(void*, float, int); CK(((T)E("?setPitch@Event@FMOD@@QAG?AW4FMOD_RESULT@@MW4FMOD_EVENT_PITCHUNITS@@@Z"))(ev, v, 0)); } else if (n == "volume") CK(((PF)E("?setVolume@Event@FMOD@@QAG?AW4FMOD_RESULT@@M@Z"))(ev, v));
        else if (n == "stop") CK(((PI)E("?stop@Event@FMOD@@QAG?AW4FMOD_RESULT@@_N@Z"))(ev, (int)v)); else if (n == "vz") { vel[2] = v; CK(((PV)E("?set3DAttributes@Event@FMOD@@QAG?AW4FMOD_RESULT@@PBUFMOD_VECTOR@@00@Z"))(ev, pos, vel, 0)); } else if (n == "x") { pos[0] = v; CK(((PV)E("?set3DAttributes@Event@FMOD@@QAG?AW4FMOD_RESULT@@PBUFMOD_VECTOR@@00@Z"))(ev, pos, zero, 0)); } else if (n == "z") { pos[2] = v; CK(((PV)E("?set3DAttributes@Event@FMOD@@QAG?AW4FMOD_RESULT@@PBUFMOD_VECTOR@@00@Z"))(ev, pos, zero, 0)); }
        else { CK(((PN)E("?getParameter@Event@FMOD@@QAG?AW4FMOD_RESULT@@PBDPAPAVEventParameter@2@@Z"))(ev, n.c_str(), &p)); if (p && v == -99) CK(((P0)E("?keyOff@EventParameter@FMOD@@QAG?AW4FMOD_RESULT@@XZ"))(p)); else if (p) CK(((PF)E("?setValue@EventParameter@FMOD@@QAG?AW4FMOD_RESULT@@M@Z"))(p, v)); } } };
    vals(); CK(((P0)E("?start@Event@FMOD@@QAG?AW4FMOD_RESULT@@XZ"))(ev)); unsigned st = 0, last = 99;
    for (int i = 0; i < upd; ++i) { if (at < argc && argv[at][0] == '@' && atoi(argv[at] + 1) == i) { ++at; vals(); } if (getenv("PACE")) { static const DWORD t0 = GetTickCount(); while (GetTickCount() - t0 < i * 1024 / 48) Sleep(1); } CK(((P0)vt[2])(es)); int q = ((P1)E("?getState@Event@FMOD@@QAG?AW4FMOD_RESULT@@PAI@Z"))(ev, &st); if (st != last || q) { printf("update %d state %u (%d)\n", i, st, q); last = st; if (q) last = 98; if (q) break; } }
    ((P0)vt[1])(es); return 0;
}
