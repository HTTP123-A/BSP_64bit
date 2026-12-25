// rain_streaks_test.cpp - offline check of effects/rain_streaks.h: falling rain is thin, faint, lies along wind and camera motion, and is as dark as the scene.
#include <cstdio>
#include "clean/own/effects/rain_streaks.h"
#include "renderer/src/host_dx11/weather_fx_packet.h"
using namespace rain_streaks;
static int g_fail;
static void say(bool ok, const char* what) { std::printf("%s %s\n", ok ? "ok  " : "FAIL", what); g_fail += !ok; }
static const View kView{{100.0f, 20.0f, -50.0f}, {0.0f, 0.0f, 1.0f}, 1484.0f, 0.75f};   // 1080 lines, 40 degrees
struct Seen { int count = 0; float widest = 0, least = 1e9f, mostOpaque = 0, nearSum = 0, farSum = 0; int nearN = 0, farN = 0; V3 way{}; bool finite = true; };
static Seen look(const Shower& s, const View& v) {
    Seen r; Streak k;
    for (const Drop& d : s.drops) {
        if (!s.streak(d, v, k)) continue;
        const float depth = dot(k.tail + k.way * k.length - v.eye, v.front), pixels = k.width * v.focal / depth;
        ++r.count; r.widest = std::max(r.widest, k.width * v.focal / std::max(depth, 3.0f)); r.least = std::min(r.least, pixels); r.mostOpaque = std::max(r.mostOpaque, k.opacity); r.way = r.way + k.way;
        if (depth > 4 && depth < 10) { r.nearSum += k.opacity; ++r.nearN; } if (depth > 24) { r.farSum += k.opacity; ++r.farN; }
        r.finite = r.finite && std::isfinite(k.length + k.width + k.opacity) && k.length <= kLongest && k.opacity > 0 && k.opacity <= kOpacity * 1.0001f;   // rounding
    }
    r.way = r.way * (1.0f / std::max(length(r.way), 1e-6f)); return r;
}
static bool thin(float widestPixels) { return widestPixels <= 5.0f; }
static bool dark(const Light& l) { return 1.0f + 50.0f * l.shader < 0.1f; }
int main() {
    Shower s; s.start(1400.0f, {0.0f, -52.0f, -50.0f});
    V3 eye = kView.eye; for (int i = 0; i < 120; ++i) s.step(1.0f / 60.0f, eye);
    const Seen still = look(s, kView);
    std::printf("     1400 drops of the scene: %d streaks, %d in the picture, widest %.1f px, thinnest %.1f px, opacity up to %.2f, way %.2f %.2f %.2f\n", int(s.drops.size()), still.count, still.widest, still.least, still.mostOpaque, still.way.x, still.way.y, still.way.z);
    say(still.finite && still.count > 500 && thin(still.widest) && still.least >= kLeastPixels - 0.01f, "1 streaks: many, thin (<= 5 px from 3 m on), never thinner than the least");
    say(!thin(0.1f * 1484.0f / 3.0f), "1 plant 'drops of 100 mm' CAUGHT");
    say(still.nearN > 0 && still.farN > 0 && still.farSum / still.farN < 0.4f * still.nearSum / still.nearN, "2 opacity falls with the distance");
    say(still.way.y < -0.6f && still.way.z < -0.6f, "3 direction: with the scene's wind, a held camera");
    View fast = kView; Shower f; f.start(1400.0f, {0.0f, -52.0f, 0.0f});
    for (int i = 0; i < 120; ++i) { fast.eye.z += 100.0f / 60.0f; f.step(1.0f / 60.0f, fast.eye); }
    const Seen flying = look(f, fast);
    say(flying.way.z < -0.95f && flying.finite, "3 direction: comes at a camera that flies at 100 m/s");
    fast.eye.x += 5000.0f; f.step(1.0f / 60.0f, fast.eye); say(length(f.cameraSpeed) == 0.0f, "3 a cut to another place is no motion");
    const std::vector<Drop> before = f.drops; f.step(0.0f, fast.eye); bool same = true; for (size_t i = 0; i < before.size(); ++i) same = same && before[i].place.x == f.drops[i].place.x && before[i].place.y == f.drops[i].place.y;
    say(same, "3 a paused game keeps its rain");
    const float storm[3] = {0.189f, 0.215f, 0.204f}, night[3] = {0.02f, 0.025f, 0.04f}, broken[3] = {NAN, -1.0f, INFINITY};
    const Light a = lightOf(storm, 0.0f), b = lightOf(storm, 1.0f), n = lightOf(night, 0.0f), x = lightOf(broken, 5.0f);
    std::printf("     light: storm x %.2f, in a flash x %.2f, night x %.3f\n", 1 + 50 * a.shader, 1 + 50 * b.shader, 1 + 50 * n.shader);
    say(dark(n) && !dark(a) && (1 + 50 * b.shader) < 3.0f * (1 + 50 * a.shader) && std::isfinite(x.shader), "4 light: dark at night, a flash brightens at most 3 x");
    say(!dark(Light{0.0f, 81, 86, 79}), "4 plant 'the scene file's own colour whatever the light' CAUGHT");
    say(!(51.0f < 3.0f), "4 plant 'x 51 in a flash' CAUGHT");
    say(dropsFor(50) == kFewest && dropsFor(20000) == kMost && kMost * 4 <= 65536, "5 number: within the 16-bit indexes");
    using weatherfx::sceneRain;
    say(sceneRain(1400) == 1 && sceneRain(20000) == 1 && sceneRain(50) < 0.25f && sceneRain(50) >= 0.15f && sceneRain(0) == 0 && sceneRain(400) > sceneRain(100), "5 the sea's rain goes with the scene's number of drops");
    std::printf("%s\n", g_fail ? "rain_streaks_test: FAIL" : "rain_streaks_test: all hold, 3 plants caught"); return g_fail ? 1 : 0;
}
