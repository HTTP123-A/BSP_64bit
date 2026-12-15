// bink_ref.cpp (32 bits) - the game's binkw32.dll as reference: every frame of a film to stdout. bink_ref.exe <film> <every n-th RGB> <max frames>
// Stream: 6 words (width, height, frames, tracks, rate, div); per frame: Y, V, U (pitch = width rounded up to 16, height to 16), word "RGB follows" [BGRX width*4], per track: word bytes, PCM16.
#include <windows.h>
#include <cstdio>
#include <cstdlib>
#include <vector>
#include <io.h>
#include <fcntl.h>
#define F(ret, name, str, ...) ret(__stdcall* name)(__VA_ARGS__) = (decltype(name))GetProcAddress(d, str); if (!name) { fprintf(stderr, "no %s\n", str); return 2; }
int main(int c, char** v) {
    SetDllDirectoryA("C:\\BSP\\BSP_Source\\out\\game"); HMODULE d = LoadLibraryA("binkw32.dll"); if (!d || c < 4) return 1; _setmode(1, _O_BINARY);
    F(unsigned*, open, "_BinkOpen@8", const char*, unsigned) F(int, frame, "_BinkDoFrame@4", void*) F(int, copy, "_BinkCopyToBuffer@28", void*, void*, int, unsigned, unsigned, unsigned, unsigned) F(void, next, "_BinkNextFrame@4", void*) F(void, track, "_BinkSetSoundTrack@8", unsigned, void*)
    F(void*, topen, "_BinkOpenTrack@8", void*, unsigned) F(unsigned, tmax, "_BinkGetTrackMaxSize@8", void*, unsigned) F(unsigned, tget, "_BinkGetTrackData@8", void*, void*)
    unsigned none = 0; track(0, &none); unsigned* b = open(v[1], 0x4000); if (!b) return 3; const unsigned w = b[0], h = b[1], n = min(b[2], (unsigned)atoi(v[3])), every = atoi(v[2]), p = (w + 15) & ~15, q = (h + 15) & ~15; FILE* f = fopen(v[1], "rb"); unsigned hd[11]; fread(hd, 4, 11, f); fclose(f); const unsigned nt = hd[10];
    std::vector<void*> t; std::vector<char> s; for (unsigned i = 0; i < nt; ++i) { t.push_back(topen(b, i)); s.resize(max(s.size(), (size_t)tmax(b, i) + 65536)); if (!t[i]) fprintf(stderr, "track %u not opened\n", i); }
    unsigned out[6] = {w, h, n, nt, b[5], b[6]}; fwrite(out, 4, 6, stdout); std::vector<char> y(p * q * 3 / 2), r(w * h * 4);
    for (unsigned i = 0; i < n; ++i) {
        frame(b); memset(y.data(), 0, y.size()); copy(b, y.data(), p, q, 0, 0, 0x80000000 | 0x80000 | 15); fwrite(y.data(), 1, y.size(), stdout); unsigned k = every && i % every == 0; fwrite(&k, 4, 1, stdout); if (k) { copy(b, r.data(), w * 4, h, 0, 0, 0x80000000 | 0x80000 | 3); fwrite(r.data(), 1, r.size(), stdout); }
        for (unsigned j = 0; j < nt; ++j) { k = t[j] ? tget(t[j], s.data()) : 0; fwrite(&k, 4, 1, stdout); fwrite(s.data(), 1, k, stdout); } if (i + 1 < n) next(b);
    }
    fflush(stdout); return 0;
}
