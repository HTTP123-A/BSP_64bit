// image info, constant table and numbers against the real d3dx9_40.dll; then (64 bits only) counts, layouts, locks and memory of our own objects
#include "../imports/t.h"
#include <vector>
static W vc(W o, int slot, std::initializer_list<W> a = {}) { std::vector<W> v{o}; v.insert(v.end(), a); const W f = P<W>(P<W>(o)[0])[slot]; const W* p = v.data();
    switch (v.size()) { case 1: return raw(f, {p[0]}); case 2: return raw(f, {p[0], p[1]}); case 3: return raw(f, {p[0], p[1], p[2]}); case 4: return raw(f, {p[0], p[1], p[2], p[3]}); case 5: return raw(f, {p[0], p[1], p[2], p[3], p[4]}); case 6: return raw(f, {p[0], p[1], p[2], p[3], p[4], p[5]}); case 7: return raw(f, {p[0], p[1], p[2], p[3], p[4], p[5], p[6]});
    case 8: return raw(f, {p[0], p[1], p[2], p[3], p[4], p[5], p[6], p[7]}); case 9: return raw(f, {p[0], p[1], p[2], p[3], p[4], p[5], p[6], p[7], p[8]}); case 10: return raw(f, {p[0], p[1], p[2], p[3], p[4], p[5], p[6], p[7], p[8], p[9]}); } abort(); }
static const char* X = "d3dx9_40.dll"; static const std::string G = "C:/BSP/BSP_Source/out/game/";
static W file(const char* name, W& n) { FILE* f = fopen((G + name).c_str(), "rb"); n = 0; if (!f) return 0; fseek(f, 0, SEEK_END); n = (W)ftell(f); rewind(f); const W m = mem(n + 16); n = (W)fread(P(m), 1, n, f); fclose(f); return m; }
static W fw(float f) { W u; memcpy(&u, &f, 4); return u; }
static const char* FILES[] = {"interface/textures/fe/achievement/coral_sea.dds", "interface/textures/fe/missions/ijn_20_fiji.dds", "interface/textures/fe/missions/ac_escape.dds", "interface/textures/ribbon_dod_dfc.tga", "effects/colourremap.dds", "effects/cubemap_041.dds", "effects/foam/waterfoam.dds",
                              "interface/textures/fe/missions/bsm01.dds", "models/textures/mapalaphdtv.dds", "interface/textures/fe/missions/alt_coral.dds"};
// vs_2_0 with a constant table of three constants, written by hand
static std::vector<W> shader() {
    std::vector<unsigned char> t(28 + 3 * 20 + 3 * 16); auto w = [&](size_t at, W v) { memcpy(&t[at], &v, 4); }; auto h = [&](size_t at, unsigned v) { t[at] = (unsigned char)v; t[at + 1] = (unsigned char)(v >> 8); }; auto s = [&](const char* z) { const W at = (W)t.size(); t.insert(t.end(), z, z + strlen(z) + 1); while (t.size() & 3) t.push_back(0xAB); return at; };
    const W creator = s("test compiler"), target = s("vs_2_0"), n0 = s("aColor"), n1 = s("mWorld"), n2 = s("sDiffuse"); w(0, 28); w(4, creator); w(8, 0xFFFE0200); w(12, 3); w(16, 28); w(20, 0); w(24, target);
    const unsigned c[3][10] = {{n0, 2, 4, 3, 1, 3, 1, 4, 3, 0}, {n1, 2, 0, 4, 3, 3, 4, 4, 1, 0}, {n2, 3, 1, 1, 4, 12, 1, 1, 1, 0}};
    for (int i = 0; i < 3; ++i) { const size_t e = 28 + 20 * i, y = 88 + 16 * i; w(e, c[i][0]); h(e + 4, c[i][1]); h(e + 6, c[i][2]); h(e + 8, c[i][3]); w(e + 12, (W)y); w(e + 16, 0); for (int k = 0; k < 6; ++k) h(y + 2 * k, c[i][4 + k]); w(y + 12, 0); }
    std::vector<W> o{0xFFFE0200, 0xFFFE | (W)(t.size() / 4 + 1) << 16, 0x42415443}; o.resize(3 + t.size() / 4); memcpy(&o[3], t.data(), t.size()); o.push_back(0x05000051); o.push_back(0xA00F0000); for (int i = 0; i < 4; ++i) o.push_back(0); o.push_back(0xFFFF); return o;
}
#if defined(_WIN64)
static int bad; 
#define CK(c) do { if (!(c)) { ++bad; OUT("object check failed, line %d: %s", __LINE__, #c); } } while (0)
static void objects() {
    const W o = mem(2048); W* q = P<W>(o); const W d3d = call("d3d9.dll", "Direct3DCreate9", {32}); CK(d3d && g_pop == 1); CK(vc(d3d, 4) == 1 && g_pop == 1); CK(vc(d3d, 14, {0, 1, o}) == 0 && g_pop == 4 && q[0] == 1); const W n = vc(d3d, 6, {0, 22}); CK(n > 0); CK(vc(d3d, 7, {0, 22, 0, o}) == 0 && g_pop == 5 && q[3] == 22);
    CK(vc(d3d, 5, {0, 0, o}) == 0 && g_pop == 4 && strstr(P<char>(o + 512), "NVIDIA")); for (W f : {21u, 22u, 0x31545844u, 0x35545844u}) CK(vc(d3d, 10, {0, 1, 22, 0, 3, f}) == 0 && g_pop == 7); CK(vc(d3d, 10, {0, 1, 22, 1, 3, 113}) == 0); CK(vc(d3d, 10, {0, 1, 22, 2, 1, 75}) == 0);
    const W pp = mem(64); const W v[14] = {1280, 720, 22, 1, 0, 0, 1, 0, 1, 1, 75, 0, 0, 0}; memcpy(P(pp), v, 56); CK(vc(d3d, 16, {0, 1, 0, 0x44, pp, o}) == 0 && g_pop == 7); const W dev = q[0]; CK(dev); CK(vc(dev, 1) == 2 && vc(dev, 2) == 1);
    // texture: level counts, pitch, level surface counts on the texture, container
    CK(vc(dev, 23, {100, 60, 0, 0, 0x31545844, 1, o, 0}) == 0 && g_pop == 9); const W t = q[0]; CK(vc(t, 13) == 7); CK(vc(t, 17, {1, o}) == 0 && q[0] == 0x31545844 && q[6] == 50 && q[7] == 30); CK(vc(t, 19, {0, o, 0, 0}) == 0 && g_pop == 5 && q[0] == 200 && q[1]); P<W>(q[1])[0] = 0x1234; CK(vc(t, 20, {0}) == 0);
    CK(vc(t, 18, {2, o}) == 0); const W s = q[0]; CK(vc(t, 1) == 3); CK(vc(s, 2) == 2); CK(vc(t, 2) == 1); CK(vc(s, 12, {o}) == 0 && g_pop == 2 && q[6] == 25 && q[7] == 15); CK(vc(dev, 65, {0, t}) == 0 && g_pop == 3); CK(vc(t, 2) == 0); CK(vc(dev, 64, {0, o}) == 0 && q[0] == t); CK(vc(t, 2) == 0); CK(vc(dev, 65, {0, 0}) == 0);
    // buffers: a lock returns the old bytes also after the bytes went above 4 GB
    CK(vc(dev, 26, {100000, 8, 0, 1, o, 0}) == 0 && g_pop == 7); const W vb = q[0]; CK(vc(vb, 11, {16, 0, o, 0}) == 0 && g_pop == 5); P<W>(q[0])[5] = 77; CK(vc(vb, 12) == 0); CK(vc(dev, 27, {6000, 0, 101, 1, o, 0}) == 0); const W ib = q[0]; CK(vc(ib, 13, {o}) == 0 && q[0] == 101 && q[4] == 6000); CK(vc(dev, 104, {ib}) == 0); CK(vc(ib, 2) == 0);
    CK(vc(dev, 23, {64, 64, 1, 0, 21, 1, o, 0}) == 0); const W t2 = q[0]; CK(vc(t2, 19, {0, o, 0, 0}) == 0); P<W>(q[1])[100] = 4711; vc(t2, 20, {0}); for (int i = 0; i < 700; ++i) CK(vc(dev, 17, {0, 0, 0, 0}) == 0); CK(vc(t2, 19, {0, o, 0, 0x10}) == 0 && P<W>(q[1])[100] == 4711); vc(t2, 20, {0}); CK(vc(vb, 11, {0, 0, o, 0}) == 0 && P<W>(q[0])[9] == 77); vc(vb, 12); CK(vc(vb, 2) == 0 && vc(t2, 2) == 0);
    // targets, reset
    CK(vc(dev, 38, {0, o}) == 0); const W bb = q[0]; CK(vc(dev, 18, {0, 0, 0, o}) == 0 && q[0] == bb && g_pop == 5); CK(vc(bb, 12, {o}) == 0 && q[6] == 1280); vc(bb, 2); vc(bb, 2); CK(vc(dev, 28, {64, 64, 21, 0, 0, 0, o, 0}) == 0 && g_pop == 9); const W rt = q[0]; CK(vc(dev, 37, {0, rt}) == 0 && vc(rt, 2) == 0); P<W>(pp)[0] = 800; CK(vc(dev, 16, {pp}) == 0); CK(vc(dev, 40, {o}) == 0 && q[0]); vc(q[0], 2);
    // loaders
    W len; for (const char* f : FILES) { const W m = file(f, len); if (!m) continue; CK(call(X, "D3DXGetImageInfoFromFileInMemory", {m, len, o}) == 0); const W w = q[0], kind = q[5], mips = q[3]; W r; if (kind == 3) r = call(X, "D3DXCreateTextureFromFileInMemoryEx", {dev, m, len, ~0u, ~0u, mips, 0, 0, 1, 0x70004, ~0u, 0, 0, 0, o}); else r = call(X, kind == 5 ? "D3DXCreateCubeTextureFromFileInMemory" : "D3DXCreateVolumeTextureFromFileInMemory", {dev, m, len, o});
        CK(r == 0 && q[0]); const W x = q[0]; CK(vc(x, 17, {0, o}) == 0 && q[kind == 4 ? 4 : 6] == w); if (kind == 3) { CK(vc(x, 13) == mips); CK(vc(x, 19, {0, o, 0, 0x10}) == 0); vc(x, 20, {0}); } CK(vc(x, 2) == 0); }
    // drawing calls; a 5 MB dynamic buffer each frame sends 200 MB through the 64 MB ring
    const std::vector<W> sc = shader(); memcpy(P(o), sc.data(), sc.size() * 4); CK(vc(dev, 91, {o, o + 1024}) == 0 && g_pop == 3); const W vs = q[256]; CK(vc(dev, 92, {vs}) == 0); const W el[4] = {0, 2, 0xFF, 17}; memcpy(P(o), el, 16); CK(vc(dev, 86, {o, o + 1024}) == 0); const W dc = q[256]; CK(vc(dev, 87, {dc}) == 0);
    CK(vc(dev, 26, {5000000, 0x208, 0, 0, o, 0}) == 0); const W db = q[0]; CK(vc(dev, 100, {0, db, 0, 12}) == 0 && g_pop == 5);
    for (W i = 0; i < 40; ++i) { CK(vc(db, 11, {0, 0, o, 0x2000}) == 0); P<W>(q[0])[0] = 0xC0DE0000 + i; vc(db, 12); vc(dev, 43, {0, 0, 7, 0xFF00FF00, fw(1), 0}); CK(g_pop == 7); vc(dev, 94, {0, o, 5}); CK(g_pop == 4); vc(dev, 57, {7, i}); vc(dev, 82, {4, 0, 0, 100, 0, 50}); CK(g_pop == 7); vc(dev, 83, {4, 3, o, 12}); CK(g_pop == 5); vc(dev, 84, {4, 0, 5, 1, o, 101, o + 64, 12}); CK(g_pop == 9); vc(dev, 17, {0, 0, 0, 0}); }
    CK(vc(db, 2) == 0); CK(vc(vs, 2) == 0); CK(vc(dc, 2) == 0);
    CK(vc(dev, 2) == 0); CK(vc(d3d, 2) == 0); fprintf(stderr, "object checks failed: %d\n", bad);
}
#endif
void cases() {
    const W o = mem(16384); W* q = P<W>(o); W n;
    for (const char* f : FILES) { const W m = file(f, n); if (!m) { OUT("no %s", f); continue; } memset(q, 0xEE, 32); const W r = call(X, "D3DXGetImageInfoFromFileInMemory", {m, n, o}); OUT("%s %08X pop %u: %u %u %u mips %u format %X type %u file %u", f, r, g_pop, q[0], q[1], q[2], q[3], q[4], q[5], q[6]); }
    const std::vector<W> c = shader(); const W code = mem((W)c.size() * 4); memcpy(P(code), c.data(), c.size() * 4); W r = call(X, "D3DXGetShaderConstantTable", {code, o}); OUT("table %08X pop %u", r, g_pop); const W t = q[0];
    if (t) { r = vc(t, 5, {o}); OUT("desc %08X pop %u %s %08X %u", r, g_pop, P<char>(q[0]), q[1], q[2]); const W k = q[2]; for (W i = 0; i < k; ++i) { const W hd = vc(t, 8, {0, i}); const W pop = g_pop; const W cnt = mem(4); P<W>(cnt)[0] = 256; r = vc(t, 6, {hd, o, cnt}); OUT("const %u %08X pop %u %u count %u: %s set %u reg %u n %u class %u type %u %ux%u el %u mem %u bytes %u def %u", i, r, pop, g_pop, P<W>(cnt)[0], P<char>(q[0]), q[1], q[2], q[3], q[4], q[5], q[6], q[7], q[8], q[9], q[10], q[11] != 0); }
        OUT("outside %u", vc(t, 8, {0, k})); const W a1 = vc(t, 1), a2 = vc(t, 2), a3 = vc(t, 2); OUT("addref %u release %u release %u", a1, a2, a3); }
    const float fl[] = {0, 1, -1, 0.1f, 65504, 65519, 65520, 65536, 1e6f, -1e9f, 6.1e-5f, 6e-8f, 2.9e-8f, 3.1e-8f, 1e-12f, 0.33333334f, 1.00048828f, 1.00146484f, -0.0f, 1234.5678f}; const W cnt = sizeof fl / 4; memcpy(P(o), fl, sizeof fl);
    r = call(X, "D3DXFloat32To16Array", {o + 4096, o, cnt}); OUT("to16 %d pop %u", r == o + 4096, g_pop); dump("half", o + 4096, cnt * 2); for (W i = 0; i < 64; ++i) P<unsigned short>(o)[i] = (unsigned short)(i * 1023 + 1); r = call(X, "D3DXFloat16To32Array", {o + 4096, o, 64}); OUT("to32 %d pop %u", r == o + 4096, g_pop); dump("float", o + 4096, 256);
    r = call(X, "D3DXMatrixRotationYawPitchRoll", {o, fw(0.3f), fw(-0.7f), fw(1.9f)}); OUT("ypr %d pop %u", r == o, g_pop); for (int i = 0; i < 16; ++i) OUT(" %.4f", P<float>(o)[i] + 0.0f);
#if defined(_WIN64)
    objects();
#endif
}
