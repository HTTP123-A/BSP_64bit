// aa_mix.h - AA gunfire mix (AAMIX_1222, docs/proposals/aa_audio_1222.md): what the event system (fmod_events.h) does with the muzzle events of the
// light AA guns and the big guns, and the offline renderer (tools/aa_audio/aa_render.cpp) uses the same code. No FMOD, no engine in here: only
// decisions and numbers. The glue applies them: per instance a gain and a low-pass cutoff, per (gun family, ship) a looped "massed fire" bed.
// Why (measured with the renderer, see the proposal): every shot of every barrel was a full voice of the same few waves, 30 at a time per event,
// 3.6 s long each (Bofors), all full band at any distance; barrels firing in the same game step started on the same sample (+6 dB, comb), the
// sum ran into the system compressor and the master limiter (harsh pumping, "chaotic"). Now:
//   * voice pool per gun family per ship ("cluster": instances of a family within kClusterM of each other): at most cfg.voices audible
//     one-shots (the oldest hands over with a 70 ms fade), shots within kMergeS of the last one in the cluster merge into it (no comb);
//     loops: the nearest cfg.voices loops of a cluster sound, the rest are counted only;
//   * the bed: one looped channel per busy cluster, made at load from the game's own waves (SynthBed: many shots, varied pitch and level,
//     low-passed, seamless), level BedLevel(guns firing) - monotonic, smoothed;
//   * distance EQ: per voice a low-pass whose cutoff falls with distance (air absorption, DistCutoff);
//   * the AA bus (au_engine FxNode type kAaBusDsp): gentle high shelf on the cracks, a short sea echo, and ducking under big-gun booms;
//   * headroom: a trim on the AA families so the limiter rarely works.
// Keys (boot\live.ini, lines key=number, may stand under an [audio] header): aa_mix=0|1 (0 = the old mix, bit for bit), aa_voices (cap, 1..16),
// aa_bed=0|1, distance_eq=0|1. Environment G64_AA_MIX / G64_AA_VOICES / G64_AA_BED / G64_DISTANCE_EQ win (tests); G64_AA_PLANT=unlimited
// turns the cap off, =bed makes the bed fall with more guns, =hot puts the AA voices 12 dB up (the checks' plants).
#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <map>
#include <random>
#include <vector>

namespace aamix {

enum Kind : int { K_NONE = 0, K_SHOT = 1, K_LOOP = 2, K_BIG = 3 };
struct Cadence { float rof; int barrels, guns; float burst0, burst1, pause0, pause1, shotLen; int mag; float rel0, rel1; };
// the bed's virtual guns: rounds/s per barrel, barrels a mount, mounts; burst0/1 = an engagement window (a plane's run: the mounts open up
// together), pause0/1 = the silence between runs (all quiet), shot kept (s), mag = rounds a barrel before a reload (0 = belt), rel0/1 = reload gap
struct Family { const char* event; Kind kind; float gunRate; float bedShots; float bedLp; float trimDb; Cadence cad; };
// gunRate: shots a second of one gun as the game fires it (AA_RATES.md: Bofors 90 rpm, 25 mm single shots ~120 rpm); bedShots: shots a second in
// the bed wave; bedLp: its low-pass; trimDb: level of the family's voices in the new mix
inline const Family kFamilies[] = {
    // bed cadence (owner 22.12: the first bed was a "rain shower"): each family's real rhythm - Bofors ~2 rds/s a barrel, clips of 4;
    // Oerlikon ~7.5 rds/s in drum bursts; 25 mm single shots ~2-4/s; quad .50 ~12 rds/s
    {"muzzle_bofors", K_SHOT, 1.5f, 1.f, 9000.f, -4.f, {2.0f, 2, 3, 1.5f, 3.5f, 0.6f, 2.5f, 0.7f, 4, 0.3f, 0.6f}},     // 40 mm Bofors / pom-pom / 37 mm: one-shots of 2.7-3.6 s
    {"muzzle_50calAA", K_SHOT, 2.0f, 1.f, 9000.f, -4.f, {3.0f, 2, 3, 1.2f, 3.0f, 0.6f, 2.5f, 0.45f, 15, 2.0f, 3.0f}},   // 25 mm Type 96 land / 20 mm single shots, 1.5-2 s
    {"muzzle_quadgun", K_SHOT, 2.0f, 1.f, 9000.f, -4.f, {12.f, 1, 3, 1.0f, 3.0f, 0.5f, 2.0f, 0.2f, 0, 0.f, 0.f}},
    {"muzzle_oerlikon", K_LOOP, 0.f, 1.f, 9000.f, -5.f, {7.5f, 1, 4, 1.5f, 4.0f, 0.6f, 2.5f, 0.28f, 60, 3.0f, 5.0f}},   // 20 mm Oerlikon, 25 mm Type 96 ships, Flak 30: loop while firing + end
    {"muzzle_us_20mm", K_LOOP, 0.f, 1.f, 9000.f, -5.f, {7.5f, 1, 3, 1.5f, 4.0f, 0.6f, 2.5f, 0.28f, 60, 3.0f, 5.0f}},
    {"muzzle_jp_30mm", K_LOOP, 0.f, 1.f, 9000.f, -5.f, {6.0f, 1, 3, 1.5f, 4.0f, 0.6f, 2.5f, 0.32f, 0, 0.f, 0.f}},
    // big guns: pooled like the one-shots (a twin turret's two barrels in one step = one voice), no bed, they duck the AA bus
    {"muzzle_5_inch", K_BIG, 0.3f, 0.f, 0.f, -8.f, {}}, {"muzzle_8_inch", K_BIG, 0.2f, 0.f, 0.f, -4.f, {}}, {"muzzle_14_inch", K_BIG, 0.1f, 0.f, 0.f, -3.f, {}},
    {"muzzle_jamato", K_BIG, 0.1f, 0.f, 0.f, -3.f, {}}, {"muzzle_huge_battery_open", K_BIG, 0.1f, 0.f, 0.f, -3.f, {}}, {"muzzle_bombardment", K_BIG, 0.5f, 0.f, 0.f, -4.f, {}},
};
constexpr int kNumFamilies = int(sizeof kFamilies / sizeof kFamilies[0]);
// SFX_1223 (tools/sfx_layer): with the sound layer on, the waves of these families have longer natural tails (5" 6 s, 6-8" 5 s, 14-18" 8 s,
// Bofors 3-4 s) at the same loudness, so overlapping voices sum higher: extra trim per family, dB, only while the layer is on (off = the v3 numbers)
// GUNSND_1224 (owner 24.12: the 5" hardly audible, levels uneven): with the layer on the guns stand in the order of their calibres, measured near and at 300 m
// (tools/sfx_layer/loudness.py, tools/checks/gun_sound_ladder.py). Highest 400 ms at 60 m: 20-25 mm -21 ... -26, 40 mm -21, 3" -19, 5" -15.5, 6" -15, 8" -13.5, 12-18" -13.5 ... -11.5;
// the level of the whole ladder is what the Ten-Go barrage of aa_ab.py check leaves room for
inline const float kLayerTrimDb[] = {0.f, -5.f, 0.f, -6.5f, 4.f, 6.2f, -1.8f, -3.1f, -1.8f, -2.3f, 0.f, 0.f};
constexpr float kLayerDuckDb = -9.f;   // GUNSND_1224: the light AA steps back further under a big gun's shot (the v3 mix: -5): the 5" is heard through the barrage and the sum keeps its headroom
constexpr float kLayerBedDb = -6.f;    // GUNSND_1224: the massed-fire bed takes no family trim: at full level a destroyer's 40 mm barrage was as loud as its 5" at 150 m and 5 dB over it at 400 m (flight of 24.12, sound_mix.wav)
static_assert(sizeof kLayerTrimDb / sizeof kLayerTrimDb[0] == sizeof kFamilies / sizeof kFamilies[0], "one layer trim per family");
inline int Classify(const char* eventName) {
    if (!eventName) return -1;
    for (int i = 0; i < kNumFamilies; ++i) {
        const char *a = kFamilies[i].event, *b = eventName; while (*a && *b && (*a | 32) == (*b | 32)) ++a, ++b;
        if (!*a && !*b) return i;
    }
    return -1;
}

constexpr uint32_t kAaBusDsp = 1001;   // au_engine FxNode type of the AA bus: 0 shelf Hz, 1 shelf dB, 2 echo wet, 3 tap 1 ms, 4 tap 2 ms, 5 echo low-pass Hz, 6 duck gain (target, smoothed in the node), 7 presence dB
constexpr float kClusterM = 120.f, kMergeS = 0.025f, kReleaseS = 0.07f, kLoopFadeS = 0.08f, kMinStealAgeS = 0.10f;
constexpr float kBedBase = 1.0f;       // bed level at saturation, as a voice gain (the bed wave is normalised to -8 dBFS RMS: about one close gun firing; float, may peak over 1)

struct Cfg {
    int mix = 1, voices = 4, bed = 1, distEq = 1; bool layer = false /* SFX_1223: the sound layer is on (set by the glue, not by Load) */, unlimited = false, plantBed = false, plantHot = false, plantRain = false, plantContinuous = false, plantBedLoud = false;   // plants: the checks must catch them
    float duckDb = -5.f, shelfHz = 6500.f, shelfDb = -2.f, echoWet = 0.16f;   // v2b: shelf only on the top air (the 2-4 kHz crack is what real fire has)
    template <class Get> void Load(Get get) {   // get(key, default): the ini reader; the environment wins
        auto env = [](const char* k, int d) { const char* e = std::getenv(k); return e && *e ? std::atoi(e) : d; };
        mix = env("G64_AA_MIX", get("aa_mix", 1)); voices = std::clamp(env("G64_AA_VOICES", get("aa_voices", 4)), 1, 16);
        bed = env("G64_AA_BED", get("aa_bed", 1)); distEq = env("G64_DISTANCE_EQ", get("distance_eq", 1));
        const char* p = std::getenv("G64_AA_PLANT"); unlimited = p && !std::strcmp(p, "unlimited"); plantBed = p && !std::strcmp(p, "bed"); plantHot = p && !std::strcmp(p, "hot"); plantRain = p && !std::strcmp(p, "rain"); plantContinuous = p && !std::strcmp(p, "continuous"); plantBedLoud = p && !std::strcmp(p, "bedloud");
    }
};

// distance EQ: the -6 dB point of the "simple" low-pass (two one-poles, FMOD LowpassSimple) against distance in metres. Close guns (< 60 m)
// full band; (first version: 100 m 13 kHz, 300 m 5.5 kHz, 1 km 2.1 kHz, 2 km 1.2 kHz - too dull, read as rain) (air takes ~5 dB/km at 1 kHz, ~30 at 4 kHz, ~160 at 10 kHz, ISO 9613-1,
// plus the sea surface and the hull in between; tuned by ear, kept above 900 Hz so farV guns stay guns)
inline float DistCutoff(float d) { return std::clamp(22000.f * std::pow(60.f / std::max(d, 60.f), 0.5f), 2500.f, 22000.f); }   // v2b (22.12, against the Midway 1942 recordings: real fire keeps its 2-4 kHz crack far out): 300 m 9.8 kHz, 1 km 5.4 kHz, 2 km 3.8 kHz
// bed level against the number of guns of a cluster firing now: 0 for none, rising, saturating; never falls when guns are added
inline float BedLevel(float guns) { return guns <= 0.f ? 0.f : kBedBase * (1.f - std::exp(-guns / 4.f)); }
inline float DbToLin(float db) { return std::pow(10.f, db / 20.f); }
// background make-up (owner 22.12: background MGs too quiet): the events' own distance curves fall steeply (to ~1/3 at a fifth of their range);
// AA voices and beds get back up to +5 dB between 200 and 800 m, close guns are untouched (they set the limiter)
inline float BigMakeup(float d) { return DbToLin(4.f * std::clamp((d - 150.f) / 250.f, 0.f, 1.f)); }   // GUNSND_1224, layer on: big guns far off; the 2009 game had the 5" 15 dB over a 40 mm gun at 300 m
inline float DistMakeup(float d) { return DbToLin(5.f * std::clamp((d - 200.f) / 600.f, 0.f, 1.f)); }

struct Voice { uint32_t id = 0; int fam = -1, cl = -1; double t0 = 0; bool loop = false, releasing = false, muted = false; float gain = 1.f, fade = 1.f, d = 0.f; };
struct Cluster { int fam = -1; float c[3] = {}; double last = 0, lastShot = -1e9; std::deque<double> shots; int loops = 0; float guns = 0.f, bed = 0.f, target = 0.f, vol = 1.f /* the volume the game set on the events (EventVol) */; uint32_t bedCh = 0; bool alive = true; };
struct Stats { int maxAudible = 0, merged = 0, absorbed = 0, released = 0, starts = 0; };

class Mixer {
public:
    Cfg cfg;
    std::map<uint32_t, Voice> v;
    std::vector<Cluster> cl;
    Stats st;
    float duck = 1.f; double duckUntil = -1;

    bool Active() const { return cfg.mix != 0; }
    float Trim(int fam) const { return kFamilies[fam].trimDb + (cfg.layer ? kLayerTrimDb[fam] : 0.f); }
    // the first update of an instance of family fam (position known). Returns false = do not sound it (merged into a voice or the bed).
    // release: voices to fade out now (their ids)
    bool OnFirst(uint32_t id, int fam, const float pos[3], const float ear[3], double now, std::vector<uint32_t>& release) {
        const Family& F = kFamilies[fam]; ++st.starts;
        if (F.kind == K_BIG) { const float d = Dist(pos, ear); if (d < 2500.f) duckUntil = std::max(duckUntil, now + 0.25 + 0.15 * (1.f - d / 2500.f)); }
        const int c = ClusterOf(fam, pos, now); Cluster& K = cl[c]; K.last = now;
        Voice x; x.id = id; x.fam = fam; x.cl = c; x.t0 = now; x.loop = F.kind == K_LOOP; x.d = Dist(pos, ear); x.gain = DbToLin(Trim(fam) + (cfg.plantHot ? 12.f : 0.f));
        if (x.loop) { ++K.loops; v[id] = x; Relevel(c, ear); v[id].fade = v[id].muted ? 0.f : 1.f; Count(); return true; }   // loops always start (beyond the cap at gain 0): the game stops them
        K.shots.push_back(now); K.lastShot = now;
        if (!cfg.unlimited) {
            Voice* last = nullptr; int n = 0; Voice* oldest = nullptr;
            for (auto& [k, y] : v) if (y.cl == c && !y.loop && !y.releasing) { ++n; if (!last || y.t0 > last->t0) last = &y; if (!oldest || y.t0 < oldest->t0) oldest = &y; }
            if (last && now - last->t0 < kMergeS) { last->gain = std::min(last->gain * 1.12f, DbToLin(Trim(fam) + 3.f + (cfg.plantHot ? 12.f : 0.f))); ++st.merged; return false; }
            if (n >= cfg.voices) {
                if (!oldest || now - oldest->t0 < kMinStealAgeS) { ++st.absorbed; return false; }
                oldest->releasing = true; release.push_back(oldest->id); ++st.released;
            }
            // all clusters of the family together: at most 3 x the cap; the farthest settled one goes, or this one if it is the farthest
            int all = 0; Voice* farV = nullptr;
            for (auto& [k, y] : v) if (y.fam == fam && !y.loop && !y.releasing) { ++all; if (now - y.t0 >= kMinStealAgeS && (!farV || y.d > farV->d)) farV = &y; }
            if (all >= 3 * cfg.voices) {
                if (!farV || farV->d < x.d) { ++st.absorbed; return false; }
                farV->releasing = true; release.push_back(farV->id); ++st.released;
            }
        }
        v[id] = x; Count(); return true;
    }
    void OnEnd(uint32_t id) { auto k = v.find(id); if (k == v.end()) return; if (k->second.loop && k->second.cl >= 0) --cl[k->second.cl].loops; v.erase(k); }
    // once per update: fades, loop levels, bed targets, ducking. Returns voices whose fade reached 0 (stop them)
    void Tick(double now, double dt, const float ear[3], std::vector<uint32_t>& done) {
        const float relStep = float(dt / kReleaseS), loopStep = float(dt / kLoopFadeS);
        for (auto& [k, y] : v) {
            if (y.releasing) { y.fade -= relStep; if (y.fade <= 0.f) { y.fade = 0.f; done.push_back(k); } }
            else if (y.loop) y.fade = std::clamp(y.fade + (y.muted ? -loopStep : loopStep), 0.f, 1.f);
        }
        for (size_t c = 0; c < cl.size(); ++c) {
            Cluster& K = cl[c]; if (!K.alive) continue; const Family& F = kFamilies[K.fam];
            while (!K.shots.empty() && now - K.shots.front() > 1.2) K.shots.pop_front();
            K.guns = F.kind == K_LOOP ? float(K.loops) : float(K.shots.size()) / 1.2f / std::max(0.1f, F.gunRate);
            // v3 (owner 22.12: the real fire stops cleanly): the bed sounds only while guns of the family on this ship really fire now - a
            // loop running, or a shot within 1.5 shot intervals - and follows on/off quickly (60 ms up, 100 ms down): runs and silences of the game
            const bool firing = F.kind == K_LOOP ? K.loops > 0 : now - K.lastShot < 1.5 / std::max(0.1f, F.gunRate);
            K.target = !cfg.bed || F.bedShots <= 0.f || !(firing || cfg.plantContinuous) ? 0.f : cfg.plantBed ? kBedBase * std::exp(-K.guns / 4.f) * (K.guns > 0) : BedLevel(K.guns);
            if (cfg.layer && !cfg.plantBedLoud) K.target *= DbToLin(kLayerBedDb);
            const float tau = cfg.plantContinuous ? (K.target > K.bed ? 0.25f : 0.8f) : (K.target > K.bed ? 0.06f : 0.10f); K.bed += (K.target - K.bed) * float(1.0 - std::exp(-dt / tau));
            if (K.loops) Relevel(int(c), ear);
            if (K.bed < 1e-4f && K.target == 0.f && now - K.last > 3.0 && !K.loops) K.alive = false;   // the glue stops its bed channel
        }
        const float want = now < duckUntil ? DbToLin(cfg.layer ? kLayerDuckDb : cfg.duckDb) : 1.f; duck = want;   // smoothed in the AA bus node
        Count();
    }
    float Gain(uint32_t id) const { auto k = v.find(id); if (k == v.end()) return 1.f; const Voice& y = k->second; return y.gain * y.fade * (kFamilies[y.fam].kind == K_BIG ? (cfg.layer ? BigMakeup(y.d) : 1.f) : DistMakeup(y.d)); }
    // the volume the game set on this event (EventSetVolume, the effects slider: 0.5 on 24.12): the bed of its ship plays at it too; it did not before, so the barrage stood 6 dB too high over the guns
    void EventVol(uint32_t id, float x) { auto k = v.find(id); if (k != v.end() && k->second.cl >= 0) cl[k->second.cl].vol = x; }
    bool Muted(uint32_t id) const { auto k = v.find(id); return k != v.end() && k->second.fade <= 0.f && (k->second.muted || k->second.releasing); }
    static float Dist(const float a[3], const float b[3]) { const float x = a[0] - b[0], y = a[1] - b[1], z = a[2] - b[2]; return std::sqrt(x * x + y * y + z * z); }
    int Audible(int c) const { int n = 0; for (auto& [k, y] : v) if (y.cl == c && !y.releasing && !y.muted) ++n; return n; }

private:
    int ClusterOf(int fam, const float p[3], double now) {
        int best = -1; float bd = kClusterM;
        for (size_t i = 0; i < cl.size(); ++i) if (cl[i].alive && cl[i].fam == fam) { const float d = Dist(cl[i].c, p); if (d < bd) { bd = d; best = int(i); } }
        if (best >= 0) { float* c = cl[best].c; for (int k = 0; k < 3; ++k) c[k] += (p[k] - c[k]) * 0.1f; return best; }
        for (size_t i = 0; i < cl.size(); ++i) if (!cl[i].alive && !cl[i].bedCh && std::none_of(v.begin(), v.end(), [&](auto& y) { return y.second.cl == int(i); })) { cl[i] = Cluster{}; best = int(i); break; }   // not while a voice (a long tail) still belongs to it
        if (best < 0) { cl.emplace_back(); best = int(cl.size()) - 1; }
        Cluster& K = cl[best]; K.fam = fam; std::memcpy(K.c, p, 12); K.last = now; K.alive = true; return best;
    }
    void Relevel(int c, const float ear[3]) {   // the nearest cfg.voices loops of a cluster sound
        std::vector<Voice*> l; for (auto& [k, y] : v) if (y.cl == c && y.loop) l.push_back(&y);
        std::sort(l.begin(), l.end(), [](Voice* a, Voice* b) { return a->d < b->d; });
        for (size_t i = 0; i < l.size(); ++i) l[i]->muted = !cfg.unlimited && int(i) >= cfg.voices;
        if (cfg.unlimited || c < 0 || c >= int(cl.size())) return;
        l.clear(); for (auto& [k, y] : v) if (y.fam == cl[c].fam && y.loop && !y.muted) l.push_back(&y);   // all ships together: the nearest 3 x cap loops of the family
        std::sort(l.begin(), l.end(), [](Voice* a, Voice* b) { return a->d < b->d; });
        for (size_t i = size_t(3 * cfg.voices); i < l.size(); ++i) l[i]->muted = true;
        (void)ear;
    }
    void Count() { for (size_t c = 0; c < cl.size(); ++c) st.maxAudible = std::max(st.maxAudible, Audible(int(c))); }
};

// the first bed wave (kept as the plant "rain"): shots scattered at random (Poisson) over the loop, low-passed hard - it read as a rain shower
struct Src { const float* pcm; uint32_t frames, ch, rate; };
inline float SrcAt(const Src& w, double x) { const size_t k = size_t(x); if (k + 1 >= w.frames) return 0.f; const float f = float(x - k); float a = 0, b = 0;
    for (uint32_t c = 0; c < w.ch; ++c) { a += w.pcm[k * w.ch + c]; b += w.pcm[(k + 1) * w.ch + c]; } return (a + (b - a) * f) / float(w.ch); }
inline void LoopLowpass(std::vector<float>& out, uint32_t ch, uint32_t rate, float lp, int passes) {   // one-poles run twice round the loop (no seam)
    const size_t n = out.size() / ch; const float k = 1.f - std::exp(-6.2831853f * lp / rate);
    for (int pass = 0; pass < passes; ++pass) for (uint32_t c = 0; c < ch; ++c) { float y = 0; for (int lap = 0; lap < 2; ++lap) for (size_t i = 0; i < n; ++i) { y += k * (out[i * ch + c] - y); if (lap) out[i * ch + c] = y; } }
}
inline void Normalise(std::vector<float>& out, float db) { double e = 0; for (float x : out) e += double(x) * x; const float rms = float(std::sqrt(e / std::max<size_t>(1, out.size()))); if (rms > 1e-9f) { const float g = DbToLin(db) / rms; for (float& x : out) x *= g; } }
inline std::vector<float> SynthBedRain(const std::vector<Src>& src, uint32_t rate, float seconds, float shotsPerSec, float lp, uint32_t seed) {   // stereo (both sides the same)
    const size_t n = size_t(seconds * rate); std::vector<float> out(n * 2, 0.f); if (src.empty() || !n) return out;
    std::mt19937 r(seed); std::uniform_real_distribution<float> u(0.f, 1.f); const int shots = std::max(1, int(seconds * shotsPerSec + 0.5f));
    for (int s = 0; s < shots; ++s) { const Src& w = src[r() % src.size()]; const double step = double(w.rate) / rate * (0.93 + 0.14 * u(r)); const float g = DbToLin(-9.f * u(r)); const size_t at = size_t(u(r) * n), len = size_t(w.frames / step);
        for (size_t i = 0; i + 1 < len; ++i) { const float y = g * SrcAt(w, i * step); out[((at + i) % n) * 2] += y; out[((at + i) % n) * 2 + 1] += y; } }
    LoopLowpass(out, 2, rate, lp, 2); Normalise(out, -18.f); return out;
}
// the bed wave (22.12 rev): cad.guns virtual mounts of the family, each at its own place in the stereo field (pan -0.8..0.8) and distance
// (0-8 dB down, its own extra low-pass), firing BURSTS at the gun's real cadence (rof per barrel, barrels interleaved, +-3 % per mount,
// +-4 % shot to shot), pauses between bursts (clip / drum changes). Each shot = the family's wave cut to shotLen with a 35 % fade, so the
// tails do not wash into noise; light low-pass (lp, one pass). Seamless (wrapped). Stereo interleaved, -8 dBFS RMS.
inline std::vector<float> SynthBed(const std::vector<Src>& src, uint32_t rate, float seconds, const Family& F, uint32_t seed, bool continuous = false) {
    // v3: the mounts share ENGAGEMENT WINDOWS (a plane's run: they open up within 0.3 s of each other, stop within 0.25 s, 15 % sit a run out)
    // with real silences between runs; inside a run each mount fires at its rate and stops for its magazine / clip (mag rounds a barrel,
    // reload rel0-rel1 s). continuous = the v2 bed (no shared runs: the plant "continuous")
    const Cadence& c = F.cad; const size_t n = size_t(seconds * rate); std::vector<float> out(n * 2, 0.f); if (src.empty() || !n || c.rof <= 0.f) return out;
    std::mt19937 r(seed); std::uniform_real_distribution<float> u(0.f, 1.f);
    // transient shaping: the game's AA waves are flat (the tail as loud as the crack: 80-86 dB peaks for 0.3 s, AASOUND_1216 soft-knee),
    // so shots closer than their length ran together. Each shot of the bed decays with tau = shotLen / 5 (Bofors 140 ms, Oerlikon 56 ms)
    const float dec = std::max(0.01f, c.shotLen / 5.f) * float(rate);
    std::vector<std::pair<double, double>> runs;   // shared windows over the loop (seamless: the last run may wrap)
    if (continuous) runs.push_back({0.0, double(seconds)});
    else for (double t = u(r) * 0.5; t < seconds;) { const double len = c.burst0 + (c.burst1 - c.burst0) * u(r); runs.push_back({t, std::min(t + len, double(seconds) + 0.0)}); t += len + c.pause0 + (c.pause1 - c.pause0) * u(r); }
    for (int g = 0; g < std::max(1, c.guns); ++g) {
        const float pan = -0.8f + 1.6f * (c.guns > 1 ? float(g) / float(c.guns - 1) : 0.5f) + 0.1f * (u(r) - 0.5f), gl = std::sqrt(0.5f * (1 - pan)), gr = std::sqrt(0.5f * (1 + pan));
        const float farG = DbToLin(-8.f * u(r)), rof = c.rof * (0.97f + 0.06f * u(r)) * float(std::max(1, c.barrels));
        std::vector<float> one(n, 0.f); int left = c.mag > 0 ? int(u(r) * c.mag * std::max(1, c.barrels)) + 1 : 1 << 30; double busyUntil = 0;
        for (auto [a, b] : runs) {
            if (!continuous && u(r) < 0.15f) continue;   // this mount sits the run out
            double t = std::max(a + (continuous ? 0.0 : 0.3 * u(r)), busyUntil); const double stop = b - (continuous ? 0.0 : 0.25 * u(r));
            for (; t < stop; t += (1.0 / rof) * (0.96 + 0.08 * u(r))) {
                if (left <= 0) { t += c.rel0 + (c.rel1 - c.rel0) * u(r); left = c.mag * std::max(1, c.barrels); if (t >= stop) break; }
                --left; const Src& w = src[r() % src.size()]; const double step = double(w.rate) / rate * (0.97 + 0.06 * u(r)); const float gs = farG * DbToLin(-2.5f * u(r));
                const size_t at = size_t(t * rate) % n, len = std::min(size_t(w.frames / step), size_t(c.shotLen * rate)), fade0 = size_t(len * 0.65);
                for (size_t i = 0; i + 1 < len; ++i) { const float env = std::exp(-float(i) / dec) * (i < fade0 ? 1.f : 1.f - float(i - fade0) / float(len - fade0)); one[(at + i) % n] += gs * env * SrcAt(w, i * step); }
            }
            busyUntil = t;
        }
        LoopLowpass(one, 1, rate, F.bedLp * (0.55f + 0.45f * farG), 1);   // farther mounts duller
        for (size_t i = 0; i < n; ++i) { out[i * 2] += gl * one[i]; out[i * 2 + 1] += gr * one[i]; }
    }
    Normalise(out, -8.f); return out;
}
// cadence of a wave: the autocorrelation of its envelope (rectified, 40 Hz low-pass, 1 kHz, minus its average over 3 periods) at the period 1/rof and its best value
// between half the period and 1.2 s (shorter lags only see the shot's own smooth envelope). Used by the check: a rhythmic bed has a clear peak at the gun's period, the rain bed has none.
inline float CadencePeak(const std::vector<float>& st, uint32_t ch, uint32_t rate, float rof, float* best = nullptr) {
    const size_t n = st.size() / ch, dec = rate / 1000; std::vector<float> e; float y = 0; const float k = 1.f - std::exp(-6.2831853f * 40.f / rate);
    for (size_t i = 0; i < n; ++i) { float a = 0; for (uint32_t c = 0; c < ch; ++c) a += std::fabs(st[i * ch + c]); y += k * (a - y); if (i % dec == 0) e.push_back(y); }
    const size_t p0 = size_t(1000.f / rof + 0.5f);
    { const size_t w = std::max<size_t>(150, p0 * 3 / 2), N = e.size(); std::vector<float> h(N); double s = 0; for (size_t i = 0; i < 2 * w + 1; ++i) s += e[(i + N - w) % N];   // minus its moving average over 3 periods (at least 300 ms, circular):
      for (size_t i = 0; i < N; ++i) { h[i] = e[i] - float(s / (2 * w + 1)); s += e[(i + w + 1) % N] - e[(i + N - w) % N]; } e.swap(h); }   // the runs and silences (v3) are not the cadence
    auto ac = [&](size_t lag) { double s = 0, z = 0; for (size_t i = 0; i < e.size(); ++i) { s += double(e[i]) * e[(i + lag) % e.size()]; z += double(e[i]) * e[i]; } return z > 0 ? float(s / z) : 0.f; };
    float at = 0; for (size_t p : {p0, 2 * p0}) for (size_t l = size_t(p * 0.9f); l <= size_t(p * 1.1f) + 1; ++l) at = std::max(at, ac(l));   // the period or twice it (twin barrels, alternating waves)
    if (best) { float b = 0; size_t bl = 0; for (size_t l = std::max<size_t>(20, p0 / 2); l < 1200 && l < e.size(); l += 2) if (ac(l) > b) { b = ac(l); bl = l; } *best = b; if (std::getenv("AA_DEBUG")) std::printf("  (best lag %zu ms)\n", bl); }
    return at;
}

}  // namespace aamix
