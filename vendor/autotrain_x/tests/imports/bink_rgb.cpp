// bink_rgb.cpp (32 bits) - the colour conversion of binkw32.dll (BinkCopyToBuffer, 32 bits): writes made-up pictures into its own frame memory and records what comes out. bink_rgb.exe <1280x720 film> <out>
#include <windows.h>
#include <cstdio>
#include <vector>
#define F(ret, name, str, ...) ret(__stdcall* name)(__VA_ARGS__) = (decltype(name))GetProcAddress(d, str);
static unsigned char* find(const unsigned char* k, int n, const void* a0, const void* a1) {   // anywhere but in [a0, a1)
    MEMORY_BASIC_INFORMATION m; for (char* a = nullptr; VirtualQuery(a, &m, sizeof m); a = (char*)m.BaseAddress + m.RegionSize) if (m.State == MEM_COMMIT && m.Protect == PAGE_READWRITE) for (char* p = (char*)m.BaseAddress, *e = p + m.RegionSize - n; p < e; ++p) if (*p == (char)k[0] && (p < a0 || p >= a1) && !memcmp(p, k, n)) return (unsigned char*)p;
    return nullptr;
}
int main(int c, char** v) {
    SetDllDirectoryA("C:\\BSP\\BSP_Source\\out\\game"); HMODULE d = LoadLibraryA("binkw32.dll"); F(unsigned*, open, "_BinkOpen@8", const char*, unsigned) F(int, frame, "_BinkDoFrame@4", void*) F(int, copy, "_BinkCopyToBuffer@28", void*, void*, int, unsigned, unsigned, unsigned, unsigned) F(void, next, "_BinkNextFrame@4", void*) F(void, track, "_BinkSetSoundTrack@8", unsigned, void*)
    unsigned none = 0; track(0, &none); unsigned* b = open(v[1], 0x4000); for (int i = 0; i < 400; ++i) { frame(b); next(b); } frame(b); const int w = 1280, h = 720; static unsigned char y[w * h * 3 / 2], z[w * h * 3 / 2], r[w * h * 4]; copy(b, y, w, h, 0, 0, 0x80080000 | 15);
    unsigned char* pl[3]; int pi[3]; const int off[3] = {0, w * h, w * h * 5 / 4}, W[3] = {w, w / 2, w / 2}, H[3] = {h, h / 2, h / 2};
    for (int k = 0; k < 3; ++k) { pl[k] = nullptr; for (int row = H[k] / 3; row < H[k] - 1 && !pl[k]; ++row) { const unsigned char* s = y + off[k] + row * W[k]; int dif = 0; for (int x = 1; x < W[k]; ++x) dif += s[x] != s[x - 1]; if (dif < 12) continue; unsigned char* a = find(s, W[k], y, y + sizeof y), *e = nullptr; for (int j = W[k]; a && j < W[k] + 512 && !e; ++j) if (!memcmp(a + j, s + W[k], W[k])) e = a + j; if (a && e) { pi[k] = e - a; pl[k] = a - row * pi[k]; } } printf("plane %d at %p pitch %d\n", k, pl[k], pi[k]); if (!pl[k]) return 1; }
    FILE* o = fopen(v[2], "wb"); static unsigned char in[3][w * h];
    for (int t = 0; t < 2; ++t) {   // picture 0: every Y with every U = V; every Y with other U, V. picture 1: every U with every V at four Y
        for (int cy = 0; cy < h / 2; ++cy) for (int cx = 0; cx < w / 2; ++cx) { const unsigned i = cy * (w / 2) + cx; unsigned char u, V, q[4]; if (t == 0) { u = (unsigned char)(i >> 6); V = (unsigned char)(i < 16384 ? u : u * 7 + (i >> 14) * 61); for (int j = 0; j < 4; ++j) q[j] = (unsigned char)((i & 63) * 4 + j); } else { u = (unsigned char)i; V = (unsigned char)(i >> 8); const unsigned g = i >> 16; for (int j = 0; j < 4; ++j) q[j] = (unsigned char)(60 + g * 13 + j * 37); }
            in[1][cy * w / 2 + cx] = V; in[2][cy * w / 2 + cx] = u; in[0][2 * cy * w + 2 * cx] = q[0]; in[0][2 * cy * w + 2 * cx + 1] = q[1]; in[0][(2 * cy + 1) * w + 2 * cx] = q[2]; in[0][(2 * cy + 1) * w + 2 * cx + 1] = q[3]; }
        for (int k = 0; k < 3; ++k) for (int yy = 0; yy < H[k]; ++yy) memcpy(pl[k] + yy * pi[k], in[k] + yy * W[k], W[k]); copy(b, z, w, h, 0, 0, 0x80080000 | 15); bool same = true; for (int k = 0; k < 3; ++k) same &= !memcmp(z + off[k], in[k], W[k] * H[k]); copy(b, r, w * 4, h, 0, 0, 0x80080000 | 3); printf("picture %d: own frame memory %s\n", t, same ? "used" : "NOT used"); fwrite(z, 1, sizeof z, o); fwrite(r, 1, sizeof r, o);
    } fclose(o); return 0;
}
