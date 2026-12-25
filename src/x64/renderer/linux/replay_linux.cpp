// replay_linux.cpp (linux_native R3, 21.12.2026) - the DX11 host (bsp_r4host.cpp as the in-process lib, BSP_R4_LIB) on Linux through
// DXVK-native, off screen: plays a recorded game (.rec = r4 records one after another; clean/linux/trace_unpack.py makes one from a
// .bsptrace) and saves the back buffer of chosen frames as PNG. The same record stream and the same frame numbers as Windows
// replay.exe (renderer=2, shots=...), so the pictures can be compared with its goldens.
//   replay_linux file=<.rec> analysis=<folder with shaders_sm5, shaders_bin, shader_cache> [frames=N] [shots=40,90] [shots_to=<prefix>]
//                [options=<[v] keys>] [msaa=1] [log=<file>] [loops=N loop_from=F loop_to=T]   frames F..T played N times (a long steady load: aa_replay.py)
// Result lines: "frame N: ...", "SHOT <png> ...", and "SUMMARY frames=... records=... seconds=... misses=..." ; exit 0 = every asked
// shot written and no shader cache miss. Needs a display for DXVK-native's WSI (run under Xvfb); DXVK_FILTER_DEVICE_NAME picks the GPU.
#include "lib/bsp_r4lib.h"
#include "shared/r4_ipc.h"
#include <chrono>
#include <dlfcn.h>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <set>
#include <string>
#include <vector>
using namespace r4;
unsigned bspShaderCacheMisses();
// the 2D layer list of boot.exe (r4dll.cpp UiSet / UiTake): a replay has none, as Windows replay.exe
namespace bsp_r4 { bool UiTake(std::vector<uint8_t>&, unsigned&) { return false; } }

static std::map<std::string, std::string> g_arg;
static std::string arg(const char* k, const char* d = "") { auto i = g_arg.find(k); return i == g_arg.end() ? d : i->second; }
static std::wstring wide(const std::string& s) { return std::wstring(s.begin(), s.end()); }

int main(int argc, char** argv) {
    for (int i = 1; i < argc; i++) { const std::string a = argv[i]; const size_t e = a.find('='); if (e == std::string::npos) { printf("unknown: %s\n", argv[i]); return 2; } g_arg[a.substr(0, e)] = a.substr(e + 1); }
    const std::string file = arg("file"); FILE* f = fopen(file.c_str(), "rb");
    if (!f) { printf("cannot open %s\n", file.c_str()); return 2; }
    const uint32_t limit = (uint32_t)atoi(arg("frames", "0").c_str());
    std::set<uint32_t> shots; { const std::string l = arg("shots") + ","; for (size_t a = 0, e; (e = l.find(',', a)) != std::string::npos; a = e + 1) if (e > a) shots.insert((uint32_t)atoi(l.c_str() + a)); }
    const std::string to = arg("shots_to", "shot"), opts = arg("options"), log = arg("log", "bsp_r4lib_linux.log");
    const std::wstring an = wide(arg("analysis")), lg = wide(log);
    // DXVK-native's SDL2 WSI needs SDL's video up before the first device (as dxvk_probe); no display -> SDL's "offscreen" driver
    setenv("DXVK_WSI_DRIVER", "SDL2", 0);
    if (void* sdl = dlopen("libSDL2-2.0.so.0", RTLD_NOW | RTLD_GLOBAL)) {
        auto init = (int (*)(uint32_t))dlsym(sdl, "SDL_Init"); auto drv = (const char* (*)())dlsym(sdl, "SDL_GetCurrentVideoDriver");
        if (init(0x20) != 0) { setenv("SDL_VIDEODRIVER", "offscreen", 1); if (init(0x20) != 0) { printf("SUMMARY no SDL video\n"); return 3; } }
        printf("replay_linux: SDL video driver %s\n", drv() ? drv() : "none");
    } else { printf("SUMMARY no libSDL2-2.0.so.0 (%s)\n", dlerror()); return 3; }
    bsp_r4::InitDesc d; d.analysisDir = an.c_str(); d.logPath = lg.c_str(); d.offscreen = d.replay = true; d.msaa = (uint32_t)atoi(arg("msaa", "1").c_str()); d.vOptions = opts.c_str();
    if (!bsp_r4::Init(d)) { printf("SUMMARY renderer did not start (see %s)\n", log.c_str()); return 3; }
    const auto t0 = std::chrono::steady_clock::now();
    uint32_t frame = 0; unsigned long long records = 0, bytes = 0; int written = 0; std::vector<uint64_t> buf;
    bool stop = false; int loops = atoi(arg("loops", "0").c_str()); const uint32_t from = (uint32_t)atoi(arg("loop_from", "0").c_str()), upTo = (uint32_t)atoi(arg("loop_to", "0").c_str());
    long long back = -1; uint32_t inFile = 0; auto tl = t0; uint32_t looped = 0;
    while (!stop) {
        Rec h; if (fread(&h, sizeof h, 1, f) != 1) break;
        if (h.size < sizeof h || (h.size & 7)) { printf("bad record at %llu: op %u size %u\n", bytes, h.op, h.size); break; }
        buf.assign((h.size + 7) / 8, 0); memcpy(buf.data(), &h, sizeof h);
        if (fread((uint8_t*)buf.data() + sizeof h, 1, h.size - sizeof h, f) != h.size - sizeof h) break;
        records++; bytes += h.size;
        if (h.op == OP_FRAME_END && shots.count(frame)) {
            const std::string png = to + "_" + std::to_string(frame) + ".png"; std::remove(png.c_str());
            if (bsp_r4::SavePNG(png.c_str())) { written++; printf("SHOT %s frame %u\n", png.c_str(), frame); } else printf("SHOT %s frame %u NOT WRITTEN\n", png.c_str(), frame);
        }
        if (h.op == OP_WRAP) continue;
        bsp_r4::Submit(buf.data(), h.size);
        if (h.op == OP_FRAME_END) {
            frame++; inFile++; if (back >= 0) looped++;
            if (loops > 0 && inFile == from && back < 0) { back = ftello(f); tl = std::chrono::steady_clock::now(); }
            if (back >= 0 && inFile == upTo) {
                if (--loops > 0) { fseeko(f, back, SEEK_SET); inFile = from; }
                else { const double ls = std::chrono::duration<double>(std::chrono::steady_clock::now() - tl).count(); printf("LOOP frames=%u seconds=%.3f ms=%.3f\n", looped, ls, 1000 * ls / looped); fflush(stdout); back = -1; }
            }
            if (frame % (loops > 0 ? 1000 : 50) == 0) { printf("frame %u: %llu records\n", frame, records); fflush(stdout); }
            if (limit && frame >= limit) stop = true;
        }
    }
    fclose(f);
    const double s = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
    const bsp_r4::Stats st = bsp_r4::GetStats();
    printf("SUMMARY frames=%u records=%llu MB=%llu seconds=%.2f renderer_frames=%u draws=%u skipped=%u bad_batches=%llu shots=%d/%zu shader_cache_misses=%u\n", frame, records, bytes >> 20, s,
           st.frames, st.draws, st.skipped, (unsigned long long)st.badBatches, written, shots.size(), bspShaderCacheMisses());
    bsp_r4::Shutdown();
    return written == (int)shots.size() && !bspShaderCacheMisses() ? 0 : 1;
}
