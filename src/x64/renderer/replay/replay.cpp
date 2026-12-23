// replay.cpp - plays recorded frames of the game through the same ring.cpp as boot.exe: renderer=1 (bsp_r4host.exe, shared memory) or renderer=2 (bsp_r4.dll, same process). Own window, Esc ends.
//   replay.exe file=<.bsptrace or .rec> renderer=1|2 [frames=N] [shot=N,png] [sync=0|1] [msaa=4] [options=<[v] keys>] [loops=N] [record=<file> record_from=N record_frames=M]
// Result: one line per 100 frames and a summary (frames a second, ms in our calls) in replay_<renderer>.txt, the picture of frame "shot" as PNG.
#include "../../d3d9/ring.h"
#define NOMINMAX
#include <windows.h>
#include <compressapi.h>
#include <wincodec.h>
#include <algorithm>
#include <cstdarg>
#include <cstdio>
#include <map>
#include <string>
#include <vector>
#include <atomic>
#include "prof.h"
#pragma comment(lib, "cabinet.lib")
#pragma comment(lib, "user32.lib")
#pragma comment(lib, "ole32.lib")
#pragma comment(lib, "windowscodecs.lib")
using namespace x32; using namespace r4;
static std::map<std::string, std::string> g_arg; static FILE* g_out; static bool g_quit;
namespace x32 {
void glog(const char* f, ...) { char b[4096]; va_list a; va_start(a, f); vsnprintf(b, sizeof b, f, a); va_end(a); for (FILE* o : {stdout, g_out}) if (o) { fprintf(o, "%s\n", b); fflush(o); } }
void quit_add(const char*, void (*)(), u32) {}                          // runtime/quit.cpp is not part of this program: it ends by itself
namespace gfx { std::string cfg_text(const char* k) { auto i = g_arg.find(k); return i == g_arg.end() ? "" : i->second; } int cfg(const char* k, int d) { const std::string s = cfg_text(k); return s.empty() ? d : atoi(s.c_str()); }
    int cfg_in(const char*, const char* k, int d) { return cfg(k, d); } }   // [perf] threads of ring.cpp perfStart: replay threads=1 = the helpers
}
static LRESULT CALLBACK proc(HWND w, UINT m, WPARAM a, LPARAM b) { if (m == WM_CLOSE || (m == WM_KEYDOWN && a == VK_ESCAPE)) { g_quit = true; return 0; } return DefWindowProcW(w, m, a, b); }
static void messages() { MSG m; while (PeekMessageW(&m, nullptr, 0, 0, PM_REMOVE)) { if (m.message == WM_KEYDOWN && m.wParam == VK_ESCAPE) g_quit = true; TranslateMessage(&m); DispatchMessageW(&m); } }
// ---- file: .rec = records one after another; .bsptrace = 64-byte header, then [raw size][packed size][XPRESS_HUFF data, or plain when packed size is 0]
struct Source {
    FILE* f; DECOMPRESSOR_HANDLE d = nullptr; bool packed = false; std::vector<u8> in;
    Source(const char* path) : f(_fsopen(path, "rb", 0x40)) { u32 h[16]{}; if (f && fread(h, 4, 16, f) == 16) packed = !memcmp(h, "BSPT", 4) || !memcmp(h, "TPSB", 4); if (f) _fseeki64(f, packed ? h[3] : 0, SEEK_SET); CreateDecompressor(COMPRESS_ALGORITHM_XPRESS_HUFF, nullptr, &d); }
    ~Source() { if (f) fclose(f); if (d) CloseDecompressor(d); }
    bool next(std::vector<u8>& out) {                              // the next piece, whole records; what is left over of a .rec piece stays for the next call
        if (packed) { u32 h[2]; if (fread(h, 4, 2, f) != 2) return false; out.resize(h[0]); if (!h[1]) return fread(out.data(), 1, h[0], f) == h[0]; in.resize(h[1]); SIZE_T n = 0; return fread(in.data(), 1, h[1], f) == h[1] && Decompress(d, in.data(), h[1], out.data(), h[0], &n) && n == h[0]; }
        out.clear(); Rec r; while (out.size() < (8u << 20) && fread(&r, 8, 1, f) == 1) { const size_t at = out.size(); if (r.size < 8) return false; out.resize(at + r.size); memcpy(&out[at], &r, 8); if (fread(&out[at + 8], 1, r.size - 8, f) != r.size - 8) return false; } return !out.empty();
    }
};
// the saved picture must show something: number of different colours (at 16 levels each of red, green, blue) and the share of the most common one
static bool picture(const std::string& png, u32& colours, double& most) {
    const std::wstring w(png.begin(), png.end()); colours = 0; most = 1; for (int i = 0; i < 50 && GetFileAttributesW(w.c_str()) == INVALID_FILE_ATTRIBUTES; ++i) Sleep(100); Sleep(300); (void)CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    IWICImagingFactory* f = nullptr; IWICBitmapDecoder* d = nullptr; IWICBitmapFrameDecode* fr = nullptr; IWICBitmapSource* c = nullptr; UINT x = 0, y = 0;
    if (FAILED(CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&f))) || FAILED(f->CreateDecoderFromFilename(w.c_str(), nullptr, GENERIC_READ, WICDecodeMetadataCacheOnDemand, &d)) || FAILED(d->GetFrame(0, &fr)) || FAILED(WICConvertBitmapSource(GUID_WICPixelFormat32bppBGR, fr, &c)) || FAILED(c->GetSize(&x, &y)) || !x || !y) return false;
    std::vector<u8> p((size_t)x * y * 4); if (FAILED(c->CopyPixels(nullptr, x * 4, (UINT)p.size(), p.data()))) return false; std::vector<u32> n(4096); for (size_t i = 0; i < p.size(); i += 4) ++n[p[i] >> 4 | (p[i + 1] >> 4) << 4 | (p[i + 2] >> 4) << 8];
    for (u32 v : n) if (v) { ++colours; } most = double(*std::max_element(n.begin(), n.end())) / ((double)x * y); return true;
}
static std::string png_of(const std::string& shot, const std::string& dir, int mode) { return shot.find(',') == std::string::npos ? dir + "shot_" + std::to_string(mode) + ".png" : shot.substr(shot.find(',') + 1); }
static void note(const std::string& t) { if (u8* p = ring::begin(OP_NOTE, (u32)t.size() + 1)) memcpy(p, t.c_str(), t.size() + 1); }
static double now() { static LARGE_INTEGER f; if (!f.QuadPart) QueryPerformanceFrequency(&f); LARGE_INTEGER t; QueryPerformanceCounter(&t); return double(t.QuadPart) / f.QuadPart; }
int main(int argc, char** argv) {
    for (int i = 1; i < argc; ++i) { const std::string a = argv[i]; const size_t e = a.find('='); if (e == std::string::npos) { printf("unknown: %s\n", argv[i]); return 1; } g_arg[a.substr(0, e)] = a.substr(e + 1); }
    char me[MAX_PATH]; GetModuleFileNameA(nullptr, me, MAX_PATH); const std::string dir = std::string(me, strrchr(me, '\\') + 1); auto def = [&](const char* k, const std::string& v) { if (gfx::cfg_text(k).empty()) g_arg[k] = v; };
    const int mode = gfx::cfg("renderer", 2); def("host", dir + "bsp_r4host.exe"); def("lib", dir + "bsp_r4.dll"); def("analysis", dir + "analysis"); def("sync", "0"); g_out = _fsopen((dir + "replay_" + std::to_string(mode) + ".txt").c_str(), "w", 0x20);
    const std::string file = gfx::cfg_text("file"); u32 w = 1280, h = 720; std::vector<u8> piece;
    { Source s(file.c_str()); if (!s.f) { glog("cannot open %s", file.c_str()); return 1; } bool found = false; if (s.next(piece)) for (size_t o = 0; o + 8 <= piece.size() && !found;) { const Rec* r = (const Rec*)&piece[o]; if (r->op == OP_RESET) { w = ((const u32*)(r + 1))[0]; h = ((const u32*)(r + 1))[1]; found = true; } if (r->size < 8) break; o += r->size; } if (!found) glog("no size record at the start of the file"); }
    WNDCLASSW c{}; c.lpfnWndProc = proc; c.hInstance = GetModuleHandleW(nullptr); c.lpszClassName = L"guest64replay"; c.hCursor = LoadCursorW(nullptr, (LPCWSTR)IDC_ARROW); RegisterClassW(&c); RECT q{0, 0, (LONG)w, (LONG)h}; const bool none = gfx::cfg("nowindow", 0) != 0;   // nowindow=1: protocol test with a stand-in renderer
    const DWORD style = WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN; AdjustWindowRect(&q, style, FALSE); HWND wnd = none ? nullptr : CreateWindowW(c.lpszClassName, mode == 2 ? L"renderer=2: same process" : L"renderer=1: bsp_r4host.exe", style, 0, 0, q.right - q.left, q.bottom - q.top, nullptr, nullptr, c.hInstance, nullptr); if (wnd && !gfx::cfg("hidden", 0)) ShowWindow(wnd, SW_SHOW); messages();
    if (!ring::start(h32(wnd), mode)) { glog("the renderer did not start"); return 2; }
    // record=<file> record_from=<frame> record_frames=<n> (tools/render_replay): the renderer writes a new trace from that frame of this one,
    // with its own state snapshot (host passes' foam histories, clocks): a short trace that starts mid-flight, or a round-trip test of the snapshot
    const std::string rec = gfx::cfg_text("record"); const u32 recFrom = (u32)gfx::cfg("record_from", 0); if (!rec.empty()) note("trace on " + std::to_string(gfx::cfg("record_frames", 300)) + " " + rec);
    const std::string look = gfx::cfg_text("prof"); if (!look.empty()) prof::start();   // prof=<file>: share of time per line of the renderer
    const u32 limit = (u32)gfx::cfg("frames", 0); std::string shot = gfx::cfg_text("shot"); const u32 shotAt = shot.empty() ? ~0u : (u32)atoi(shot.c_str()); const std::string png = shot.find(',') == std::string::npos ? dir + "shot_" + std::to_string(mode) + ".png" : shot.substr(shot.find(',') + 1);
    if (!shot.empty()) DeleteFileA(png.c_str());
    // shots=60,120 shots_to=<path without number>: more pictures; gpu=<csv>: GPU time stamps per pass from frame gpu_from (30) on, result in bsp_r4lib.log
    std::map<u32, int> more; { const std::string l = gfx::cfg_text("shots") + ","; for (size_t a = 0, e; (e = l.find(',', a)) != std::string::npos; a = e + 1) if (e > a) more[(u32)atoi(l.c_str() + a)] = 1; } const std::string gpu = gfx::cfg_text("gpu"); const u32 gpuFrom = (u32)gfx::cfg("gpu_from", 30);
    u32 frame = 0, draws = 0; unsigned long long records = 0, bytes = 0; double t0 = now(), last = t0, inside = 0, begun = 0, before = 0; std::vector<float> ms, calls;
    { Source s(file.c_str());
      while (!g_quit && s.next(piece)) for (size_t o = 0; o + 8 <= piece.size() && !g_quit;) {
        const Rec* r = (const Rec*)&piece[o]; if (r->size < 8 || (r->size & 7) || o + r->size > piece.size()) { glog("bad record at %zu: op %u size %u", o, r->op, r->size); g_quit = true; break; } o += r->size; ++records; bytes += r->size; const double a = now();
        if (r->op == OP_FRAME_END) {
            if (frame == shotAt || more.count(frame)) { const std::string png = frame == shotAt ? ::png_of(shot, dir, mode) : gfx::cfg_text("shots_to") + "_" + std::to_string(frame) + ".png"; DeleteFileA(png.c_str()); const std::string note = "capture " + png; if (u8* p = ring::begin(OP_NOTE, (u32)note.size() + 1)) memcpy(p, note.c_str(), note.size() + 1); }
            if (!rec.empty() && frame + 1 == recFrom) note("trace start");
            if (!gpu.empty() && frame == gpuFrom) note("gpuprof " + gpu); if (!gpu.empty() && limit && frame + 1 == limit) note("gpuprof end");
            if (frame > 10) prof::depth = 1; ring::frame_end(draws); prof::depth = 0; ring::pace(); messages(); ++frame; const double b = now(); inside += b - a; if (frame > 10) calls.push_back(float((inside - before) * 1000)); before = inside; if (frame > 1) ms.push_back(float((b - begun) * 1000)); begun = b; if (frame == 1) t0 = last = b;
            if (frame % 100 == 0) { glog("frame %u: %.1f frames a second, %u draws", frame, 100 / (b - last), draws); last = b; } draws = 0; if (limit && frame >= limit) g_quit = true; if (!ring::on) { glog("the renderer stopped"); break; } continue;
        }
        if (r->op == OP_WRAP) continue; if (r->op == OP_RESET) ring::reset_info(h32(wnd), 0); if (r->op == OP_DRAW || r->op == OP_DRAW_IDX || r->op == OP_DRAW_UP || r->op == OP_DRAW_IDX_UP) ++draws;
        if (frame > 10) prof::depth = 1; if (u8* p = ring::begin(r->op, r->size - 8, r->flags)) memcpy(p, r + 1, r->size - 8); prof::depth = 0; inside += now() - a;
      } }
    if (!look.empty()) prof::report(look.c_str());
    std::sort(ms.begin(), ms.end()); std::sort(calls.begin(), calls.end()); const float mid = calls.empty() ? 0 : calls[calls.size() / 2]; const double t = now() - t0; auto at = [&](double f) { return ms.empty() ? 0.f : ms[std::min(ms.size() - 1, (size_t)(ms.size() * f))]; };
    glog("SUMMARY renderer=%d frames=%u records=%llu MB=%llu seconds=%.2f fps=%.1f ms_median=%.2f ms_99=%.2f ms_in_our_calls=%.2f calls_median=%.2f", mode, frame, records, bytes >> 20, t, t > 0 ? (frame - 1) / t : 0, at(0.5), at(0.99), frame ? inside * 1000 / frame : 0, mid);
    if (mode == 2) { HMODULE m = GetModuleHandleW(L"bsp_r4.dll"); if (auto st = (void (*)(unsigned long long*))GetProcAddress(m, "r4_stats")) { unsigned long long v[5]; st(v); glog("renderer: %llu records, %llu bad batches, %llu frames, %llu draws, %llu skipped", v[0], v[1], v[2], v[3], v[4]); } if (auto e = (void (*)())GetProcAddress(m, "r4_shutdown")) e(); } else Sleep(500);
    if (shot.empty()) ring::close(5000);   // the renderer writes its summaries on the way out
    if (!shot.empty()) {
        u32 n; double most; if (!picture(png, n, most)) { glog("PICTURE renderer=%d MISSING: %s", mode, png.c_str()); return 3; } const bool ok = n >= 16 && most < 0.95; glog("PICTURE renderer=%d %s: %u colours, the most common one covers %.0f %%", mode, ok ? "ok" : "EMPTY", n, most * 100); return ok ? 0 : 3;
    }
    return 0;
}
