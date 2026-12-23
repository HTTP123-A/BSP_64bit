// au_engine.cpp - see au_engine.h
#define NOMINMAX
#define AU_FSB_MP3   // fsb.h decoders (needs miniaudio.h first: au_engine.h includes it before fsb.h)
#include "au_engine.h"
#include "aa_mix.h"
#include <chrono>      // late-callback meter (was QueryPerformanceCounter; steady_clock = QPC on Windows, CLOCK_MONOTONIC on Linux)
#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdio>
#include <cstring>
extern "C" {
#include "extras/nodes/ma_reverb_node/ma_reverb_node.h"
}

namespace au {

// ---------------------------------------------------------------- streamed MPEG data source (FSB streams, .mp3)
struct MpegSource {
    ma_data_source_base base;
    std::shared_ptr<MpegParts> src;
    std::vector<ma_decoder> dec;
    std::vector<uint32_t> pch;
    std::vector<float> tmp;
    uint32_t channels = 0, rate = 0;
    uint64_t cursor = 0;
};

static ma_result MsRead(ma_data_source* ds, void* out, ma_uint64 n, ma_uint64* got) {
    MpegSource* m = static_cast<MpegSource*>(ds);
    float* o = static_cast<float*>(out);
    ma_uint64 done = 0;
    if (m->dec.size() == 1) ma_decoder_read_pcm_frames(&m->dec[0], o, n, &done);
    else {
        // read every stream, interleave; the shortest stream sets the frame count
        done = n;
        uint32_t c0 = 0;
        for (size_t s = 0; s < m->dec.size(); ++s) {
            m->tmp.resize(size_t(n) * m->pch[s]);
            ma_uint64 r = 0;
            ma_decoder_read_pcm_frames(&m->dec[s], m->tmp.data(), n, &r);
            done = std::min(done, r);
            for (ma_uint64 f = 0; f < r; ++f)
                for (uint32_t j = 0; j < m->pch[s]; ++j) o[f * m->channels + c0 + j] = m->tmp[f * m->pch[s] + j];
            c0 += m->pch[s];
        }
    }
    m->cursor += done;
    if (got) *got = done;
    return done == 0 ? MA_AT_END : MA_SUCCESS;
}
static ma_result MsSeek(ma_data_source* ds, ma_uint64 frame) {
    MpegSource* m = static_cast<MpegSource*>(ds);
    for (auto& d : m->dec) ma_decoder_seek_to_pcm_frame(&d, frame);
    m->cursor = frame;
    return MA_SUCCESS;
}
static ma_result MsFormat(ma_data_source* ds, ma_format* f, ma_uint32* ch, ma_uint32* sr, ma_channel* map, size_t cap) {
    MpegSource* m = static_cast<MpegSource*>(ds);
    if (f) *f = ma_format_f32;
    if (ch) *ch = m->channels;
    if (sr) *sr = m->rate;
    if (map) ma_channel_map_init_standard(ma_standard_channel_map_default, map, cap, m->channels);
    return MA_SUCCESS;
}
static ma_result MsCursor(ma_data_source* ds, ma_uint64* c) { *c = static_cast<MpegSource*>(ds)->cursor; return MA_SUCCESS; }
static ma_result MsLength(ma_data_source* ds, ma_uint64* l) {
    MpegSource* m = static_cast<MpegSource*>(ds);
    *l = m->src->frames;
    return m->src->frames ? MA_SUCCESS : MA_NOT_IMPLEMENTED;
}
static ma_data_source_vtable g_msVtbl = {MsRead, MsSeek, MsFormat, MsCursor, MsLength, nullptr, 0};

static MpegSource* NewMpegSource(const std::shared_ptr<MpegParts>& p) {
    auto* m = new MpegSource();
    m->src = p;
    m->dec.resize(p->parts.size());
    for (size_t s = 0; s < p->parts.size(); ++s) {
        ma_decoder_config cfg = ma_decoder_config_init(ma_format_f32, 0, 0);
        cfg.encodingFormat = ma_encoding_format_mp3;
        if (ma_decoder_init_memory(p->parts[s].data(), p->parts[s].size(), &cfg, &m->dec[s]) != MA_SUCCESS) {
            for (size_t k = 0; k < s; ++k) ma_decoder_uninit(&m->dec[k]);
            delete m;
            return nullptr;
        }
        m->pch.push_back(m->dec[s].outputChannels);
        m->channels += m->dec[s].outputChannels;
        m->rate = m->dec[s].outputSampleRate;
    }
    ma_data_source_config cfg = ma_data_source_config_init();
    cfg.vtable = &g_msVtbl;
    ma_data_source_init(&cfg, &m->base);
    return m;
}
static void FreeMpegSource(MpegSource* m) {
    if (!m) return;
    ma_data_source_uninit(&m->base);
    for (auto& d : m->dec) ma_decoder_uninit(&d);
    delete m;
}

// ---------------------------------------------------------------- streamed Xbox IMA ADPCM (blocks are independent)
struct ImaSource {
    ma_data_source_base base;
    std::shared_ptr<std::vector<uint8_t>> file;
    const uint8_t* raw = nullptr;
    size_t bytes = 0;
    uint32_t channels = 1, rate = 44100, frames = 0;
    uint64_t cursor = 0;
    int64_t cached = -1;
    std::vector<int16_t> blk;
};
static ma_result IsRead(ma_data_source* ds, void* out, ma_uint64 n, ma_uint64* got) {
    ImaSource* m = static_cast<ImaSource*>(ds);
    float* o = static_cast<float*>(out);
    const size_t bsz = size_t(36) * m->channels;
    ma_uint64 done = 0;
    while (done < n && m->cursor < m->frames) {
        const int64_t b = int64_t(m->cursor / 64);
        if (b != m->cached) {
            if (size_t(b + 1) * bsz > m->bytes) break;
            fsb::ImaXbox(m->raw + size_t(b) * bsz, bsz, m->channels, 0, m->blk);
            m->cached = b;
        }
        const uint32_t in = uint32_t(m->cursor % 64);
        const ma_uint64 take = std::min<ma_uint64>(std::min<ma_uint64>(64 - in, n - done), m->frames - m->cursor);
        for (ma_uint64 f = 0; f < take; ++f)
            for (uint32_t c = 0; c < m->channels; ++c) o[(done + f) * m->channels + c] = m->blk[(in + f) * m->channels + c] / 32768.f;
        done += take; m->cursor += take;
    }
    if (got) *got = done;
    return done == 0 ? MA_AT_END : MA_SUCCESS;
}
static ma_result IsSeek(ma_data_source* ds, ma_uint64 frame) {
    ImaSource* m = static_cast<ImaSource*>(ds);
    m->cursor = std::min<ma_uint64>(frame, m->frames);
    return MA_SUCCESS;
}
static ma_result IsFormat(ma_data_source* ds, ma_format* f, ma_uint32* ch, ma_uint32* sr, ma_channel* map, size_t cap) {
    ImaSource* m = static_cast<ImaSource*>(ds);
    if (f) *f = ma_format_f32;
    if (ch) *ch = m->channels;
    if (sr) *sr = m->rate;
    if (map) ma_channel_map_init_standard(ma_standard_channel_map_default, map, cap, m->channels);
    return MA_SUCCESS;
}
static ma_result IsCursor(ma_data_source* ds, ma_uint64* c) { *c = static_cast<ImaSource*>(ds)->cursor; return MA_SUCCESS; }
static ma_result IsLength(ma_data_source* ds, ma_uint64* l) { *l = static_cast<ImaSource*>(ds)->frames; return MA_SUCCESS; }
static ma_data_source_vtable g_isVtbl = {IsRead, IsSeek, IsFormat, IsCursor, IsLength, nullptr, 0};
static ImaSource* NewImaSource(const SubSound& s) {
    auto* m = new ImaSource();
    m->file = s.imaFile; m->raw = s.imaFile->data() + s.imaOffset; m->bytes = s.imaBytes;
    m->channels = s.channels; m->rate = s.rate;
    m->frames = std::min<uint32_t>(s.frames ? s.frames : UINT32_MAX, uint32_t(s.imaBytes / (36u * s.channels) * 64));
    ma_data_source_config cfg = ma_data_source_config_init();
    cfg.vtable = &g_isVtbl;
    ma_data_source_init(&cfg, &m->base);
    return m;
}
static void FreeImaSource(ImaSource* m) { if (m) { ma_data_source_uninit(&m->base); delete m; } }

// ---------------------------------------------------------------- speaker matrix (Channel::setSpeakerLevels)
// The game's adaptive music is one 6 channel stream = three stereo layers (calm / tension / action); each tick
// BSP_SoundStream_UpdateLevels (0xA86150) writes, per output speaker, the gain of every input channel. This source wraps
// the stream and outputs stereo = matrix x input. Targets are written by the ring thread, read by the mixer thread; a
// change is ramped over one read so that the game's cross-fades do not click.
struct MatrixSource {
    ma_data_source_base base;
    ma_data_source* in = nullptr;
    uint32_t inCh = 2, rate = 48000;
    std::atomic<float> target[2][8];
    float cur[2][8] = {};               // mixer thread only
    bool primed = false;                // mixer thread only: first read takes the target without a ramp
    std::vector<float> tmp;
};
static ma_result MxRead(ma_data_source* ds, void* out, ma_uint64 n, ma_uint64* got) {
    MatrixSource* m = static_cast<MatrixSource*>(ds);
    float* o = static_cast<float*>(out);
    float to[2][8], step[2][8];
    const uint32_t ch = std::min<uint32_t>(m->inCh, 8);
    for (int s = 0; s < 2; ++s)
        for (uint32_t c = 0; c < ch; ++c) {
            to[s][c] = m->target[s][c].load(std::memory_order_relaxed);
            if (!m->primed) m->cur[s][c] = to[s][c];
            step[s][c] = n ? (to[s][c] - m->cur[s][c]) / float(n) : 0.f;
        }
    m->primed = true;
    const ma_uint64 chunk = m->tmp.size() / m->inCh;
    ma_uint64 done = 0;
    while (done < n) {
        ma_uint64 r = 0;
        ma_data_source_read_pcm_frames(m->in, m->tmp.data(), std::min(chunk, n - done), &r);
        if (!r) break;
        for (ma_uint64 f = 0; f < r; ++f) {
            const float* a = m->tmp.data() + f * m->inCh;
            float l = 0.f, rr = 0.f;
            for (uint32_t c = 0; c < ch; ++c) {
                m->cur[0][c] += step[0][c]; m->cur[1][c] += step[1][c];
                l += m->cur[0][c] * a[c]; rr += m->cur[1][c] * a[c];
            }
            o[(done + f) * 2] = l; o[(done + f) * 2 + 1] = rr;
        }
        done += r;
    }
    for (int s = 0; s < 2; ++s)
        for (uint32_t c = 0; c < ch; ++c) m->cur[s][c] = to[s][c];
    if (got) *got = done;
    return done == 0 ? MA_AT_END : MA_SUCCESS;
}
static ma_result MxSeek(ma_data_source* ds, ma_uint64 frame) { return ma_data_source_seek_to_pcm_frame(static_cast<MatrixSource*>(ds)->in, frame); }
static ma_result MxFormat(ma_data_source* ds, ma_format* f, ma_uint32* ch, ma_uint32* sr, ma_channel* map, size_t cap) {
    if (f) *f = ma_format_f32;
    if (ch) *ch = 2;
    if (sr) *sr = static_cast<MatrixSource*>(ds)->rate;
    if (map) ma_channel_map_init_standard(ma_standard_channel_map_default, map, cap, 2);
    return MA_SUCCESS;
}
static ma_result MxCursor(ma_data_source* ds, ma_uint64* c) { return ma_data_source_get_cursor_in_pcm_frames(static_cast<MatrixSource*>(ds)->in, c); }
static ma_result MxLength(ma_data_source* ds, ma_uint64* l) { return ma_data_source_get_length_in_pcm_frames(static_cast<MatrixSource*>(ds)->in, l); }
static ma_data_source_vtable g_mxVtbl = {MxRead, MxSeek, MxFormat, MxCursor, MxLength, nullptr, 0};
static MatrixSource* NewMatrixSource(ma_data_source* in, uint32_t inCh, uint32_t rate) {
    auto* m = new MatrixSource();
    m->in = in; m->inCh = std::max<uint32_t>(1, inCh); m->rate = rate;
    m->tmp.resize(size_t(1024) * m->inCh);
    for (int s = 0; s < 2; ++s) for (int c = 0; c < 8; ++c) m->target[s][c] = 0.f;
    // until the first setSpeakerLevels: the usual fold of the source layout (FL FR C LFE BL BR SL SR) to stereo
    if (m->inCh == 1) { m->target[0][0] = 1.f; m->target[1][0] = 1.f; }
    else {
        m->target[0][0] = 1.f; m->target[1][1] = 1.f;
        if (m->inCh > 2) { m->target[0][2] = 0.7071f; m->target[1][2] = 0.7071f; }
        for (int c = 4; c < 8; ++c) m->target[c & 1][c] = 1.f;
    }
    ma_data_source_config cfg = ma_data_source_config_init();
    cfg.vtable = &g_mxVtbl;
    ma_data_source_init(&cfg, &m->base);
    return m;
}
static void FreeMatrixSource(MatrixSource* m) { if (m) { ma_data_source_uninit(&m->base); delete m; } }

static ma_data_source* DataOf(Chan& c) {   // what the ma_sound reads
    if (c.mx) return reinterpret_cast<ma_data_source*>(c.mx);
    if (c.mpeg) return reinterpret_cast<ma_data_source*>(c.mpeg);
    if (c.ima) return reinterpret_cast<ma_data_source*>(c.ima);
    return &c.ref;
}

// ---------------------------------------------------------------- compressor / distortion / echo node
struct FxNode {
    ma_node_base base;
    uint32_t type = 0, channels = 2, rate = 48000;
    float p[16] = {};
    float env = 0.f;
    std::vector<float> delay;
    size_t dpos = 0;
    float lp[2] = {}, elp[2] = {}, duck = 1.f, pa[2] = {}, pb[2] = {};   // pa / pb: presence band (AA bus v2b)   // AA bus (type 1001): shelf low-pass state, echo low-pass state, duck gain now
};
static void FxProcess(ma_node* node, const float** in, ma_uint32* inCount, float** out, ma_uint32* outCount) {
    FxNode* x = reinterpret_cast<FxNode*>(node);
    const ma_uint32 n = std::min(*inCount, *outCount);
    const float* a = in[0];
    float* o = out[0];
    const uint32_t ch = x->channels;
    if (x->type == 17) {   // FMOD_DSP_TYPE_COMPRESSOR: 0 threshold dB, 1 attack ms, 2 release ms, 3 make-up gain dB
        const float thr = std::pow(10.f, x->p[0] / 20.f), gain = std::pow(10.f, x->p[3] / 20.f);
        const float at = std::exp(-1.f / (std::max(1.f, x->p[1]) * 0.001f * x->rate));
        const float rl = std::exp(-1.f / (std::max(1.f, x->p[2]) * 0.001f * x->rate));
        for (ma_uint32 f = 0; f < n; ++f) {
            float pk = 0.f;
            for (uint32_t c = 0; c < ch; ++c) pk = std::max(pk, std::fabs(a[f * ch + c]));
            x->env = pk > x->env ? at * x->env + (1 - at) * pk : rl * x->env + (1 - rl) * pk;
            const float g = (x->env > thr ? thr / x->env : 1.f) * gain;
            for (uint32_t c = 0; c < ch; ++c) o[f * ch + c] = a[f * ch + c] * g;
        }
    } else if (x->type == 8) {   // FMOD_DSP_TYPE_DISTORTION: 0 level 0..1 (soft clip)
        const float k = 1.f + 20.f * std::clamp(x->p[0], 0.f, 1.f);
        const float norm = 1.f / std::tanh(k);
        for (ma_uint32 i = 0; i < n * ch; ++i) o[i] = std::tanh(k * a[i]) * norm;
    } else if (x->type == 6) {   // FMOD_DSP_TYPE_ECHO: 0 delay ms, 1 decay ratio, 2 maxchannels, 3 drymix, 4 wetmix
        const size_t len = size_t(std::clamp(x->p[0], 10.f, 5000.f) * 0.001f * x->rate) * ch;
        if (x->delay.size() != len) { x->delay.assign(len, 0.f); x->dpos = 0; }
        for (ma_uint32 i = 0; i < n * ch; ++i) {
            const float d = x->delay[x->dpos];
            x->delay[x->dpos] = a[i] + d * x->p[1];
            x->dpos = (x->dpos + 1) % len;
            o[i] = a[i] * x->p[3] + d * x->p[4];
        }
    } else if (x->type == aamix::kAaBusDsp && ch <= 2) {   // AAMIX_1222 AA bus (aa_mix.h): 0 shelf Hz, 1 shelf dB, 2 echo wet, 3 tap 1 ms, 4 tap 2 ms, 5 echo low-pass Hz, 6 duck gain, 7 presence dB (2.2-7 kHz; v2b: the game's AA waves were softened 16.12 at 3.2 kHz, real fire keeps that crack)
        // first-order high shelf (x + (g - 1) * high part), a two-tap sea echo (sea surface / nearby hulls: 1/3 of a ship length to a few
        // hundred metres of path difference), low-passed and crossed L/R, and the ducking gain followed with 10 ms attack / 250 ms release
        const float pr = std::pow(10.f, x->p[7] / 20.f) - 1.f, ka = 1.f - std::exp(-6.2831853f * 7000.f / x->rate), kb = 1.f - std::exp(-6.2831853f * 2200.f / x->rate);
        const float sh = std::pow(10.f, x->p[1] / 20.f) - 1.f, k = 1.f - std::exp(-6.2831853f * std::clamp(x->p[0], 200.f, 20000.f) / x->rate);
        const float ke = 1.f - std::exp(-6.2831853f * std::clamp(x->p[5], 200.f, 20000.f) / x->rate), wet = std::clamp(x->p[2], 0.f, 1.f);
        const size_t t1 = size_t(std::clamp(x->p[3], 1.f, 900.f) * 0.001f * x->rate), t2 = size_t(std::clamp(x->p[4], 1.f, 900.f) * 0.001f * x->rate);
        const size_t len = (std::max(t1, t2) + 1) * ch; if (x->delay.size() != len) { x->delay.assign(len, 0.f); x->dpos = 0; }
        const float at = 1.f - std::exp(-1.f / (0.010f * x->rate)), rl = 1.f - std::exp(-1.f / (0.250f * x->rate)), want = std::clamp(x->p[6], 0.f, 1.f);
        for (ma_uint32 f = 0; f < n; ++f) {
            x->duck += (want - x->duck) * (want < x->duck ? at : rl);
            for (uint32_t c = 0; c < ch; ++c) {
                const float in0 = a[f * ch + c]; x->pa[c] += ka * (in0 - x->pa[c]); x->pb[c] += kb * (in0 - x->pb[c]); const float in = in0 + pr * (x->pa[c] - x->pb[c]);   // presence: 2.2-7 kHz band up p7 dB
                x->lp[c] += k * (in - x->lp[c]); const float dry = in + sh * (in - x->lp[c]);
                const uint32_t oc = ch == 2 ? 1 - c : c;
                const float d1 = x->delay[(x->dpos + len - t1 * ch + oc) % len], d2 = x->delay[(x->dpos + len - t2 * ch + c) % len];
                x->elp[c] += ke * ((0.6f * d1 + 0.4f * d2) - x->elp[c]);
                x->delay[x->dpos + c] = dry;
                o[f * ch + c] = (dry + wet * x->elp[c]) * x->duck;
            }
            x->dpos = (x->dpos + ch) % len;
        }
    } else std::memcpy(o, a, sizeof(float) * n * ch);
    *outCount = n;
}
static ma_node_vtable g_fxVtbl = {FxProcess, nullptr, 1, 1, 0};

// ---------------------------------------------------------------- engine
// output meter (L 09/12): miniaudio calls this at the end of every ma_engine_read_pcm_frames, on the mixer thread
static void MeterProcess(void* user, float* out, ma_uint64 frames) {
    Engine* e = static_cast<Engine*>(user);
    e->lim.process(out, frames, e->opts.channels);   // master limiter (au_limiter.h): untouched while the mix stays within full scale
    const ma_uint64 n = frames * e->opts.channels;
    double s = 0; float pk = e->outPeak;
    for (ma_uint64 i = 0; i < n; ++i) { const float v = out[i]; s += double(v) * v; const float a = v < 0 ? -v : v; if (a > pk) pk = a; }
    e->outSumSq = e->outSumSq + s; e->outSamples = e->outSamples + n; e->outPeak = pk;
    if (e->opts.output == 0 && e->opts.sampleRate) {   // device only: in nrt the caller paces the mixer
        const int64_t q = std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::steady_clock::now().time_since_epoch()).count();
        const int64_t last = e->lastProcQpc; e->lastProcQpc = q;   // nanoseconds
        if (last) {
            const float gap = float(double(q - last) * 1e-6);
            const float len = float(double(frames) * 1000.0 / e->opts.sampleRate);
            if (gap > 1.5f * len + 2.f) e->lateCallbacks = e->lateCallbacks + 1;
            if (gap > e->maxGapMs) e->maxGapMs = gap;
        }
    }
}
bool Engine::Start(const EngineOpts& o) {
    opts = o;
    ma_engine_config cfg = ma_engine_config_init();
    cfg.channels = o.channels;
    cfg.sampleRate = o.sampleRate;
    cfg.listenerCount = 1;
    cfg.noDevice = o.output != 0 ? MA_TRUE : MA_FALSE;
    cfg.onProcess = &MeterProcess; cfg.pProcessUserData = this;
    if (o.output == 0) { cfg.dataCallback = o.dataCallback; cfg.pContext = o.context; }   // both null = as always
    cfg.defaultVolumeSmoothTimeInPCMFrames = 256;   // L 09/12: volume changes ramp over 256 frames (FMOD ramps too): no zipper at x3
    if (ma_engine_init(&cfg, &eng) != MA_SUCCESS) { lastError = "ma_engine_init failed"; return false; }
    opts.sampleRate = ma_engine_get_sample_rate(&eng);
    opts.channels = ma_engine_get_channels(&eng);
    lim.init(opts.sampleRate);
    if (!o.wavPath.empty() && o.output != 0) {
        ma_encoder_config ec = ma_encoder_config_init(ma_encoding_format_wav, ma_format_f32, opts.channels, opts.sampleRate);
        wavOn_ = ma_encoder_init_file(o.wavPath.c_str(), &ec, &wav_) == MA_SUCCESS;
    }
    ResetState();
    ok = true;
    return true;
}

void Engine::Shutdown() {
    if (!ok) return;
    {
        std::lock_guard<std::mutex> lk(mu);
        for (auto& c : chans) FreeChan(*c.second);
        chans.clear();
    }
    ma_engine_uninit(&eng);
    if (wavOn_) ma_encoder_uninit(&wav_);
    wavOn_ = false;
    ok = false;
}

void Engine::ResetState() {
    for (auto& c : chans) FreeChan(*c.second);
    chans.clear();
    // groups: children first (uninit detaches); dsp nodes after
    std::vector<uint32_t> ids;
    for (auto& g : groups) if (g.first != kMasterGroup) ids.push_back(g.first);
    for (uint32_t id : ids) { if (groups[id]->inited) ma_sound_group_uninit(&groups[id]->g); }
    if (groups.count(kMasterGroup) && groups[kMasterGroup]->inited) ma_sound_group_uninit(&groups[kMasterGroup]->g);
    groups.clear();
    for (auto& d : dsps) {
        if (!d.second->node) continue;
        switch (d.second->kind) {
        case 1: ma_lpf_node_uninit(static_cast<ma_lpf_node*>(d.second->node), nullptr); delete static_cast<ma_lpf_node*>(d.second->node); break;
        case 2: ma_hpf_node_uninit(static_cast<ma_hpf_node*>(d.second->node), nullptr); delete static_cast<ma_hpf_node*>(d.second->node); break;
        case 3: ma_reverb_node_uninit(static_cast<ma_reverb_node*>(d.second->node), nullptr); delete static_cast<ma_reverb_node*>(d.second->node); break;
        case 4: ma_node_uninit(d.second->node, nullptr); delete static_cast<FxNode*>(d.second->node); break;
        }
    }
    dsps.clear();
    systemDsps.clear();
    sounds.clear();
    auto m = std::make_unique<Group>();
    m->id = kMasterGroup; m->parent = 0; m->name = "master";
    m->inited = ma_sound_group_init(&eng, 0, nullptr, &m->g) == MA_SUCCESS;
    groups[kMasterGroup] = std::move(m);
}

// ---- sounds
bool Engine::AddPcmSound(uint32_t id, std::vector<float> pcm, uint32_t channels, uint32_t rate, const char* name) {   // AAMIX_1222
    auto s = std::make_unique<Sound>(); s->id = id; s->mode = 0x2 | 0x10; s->name = name ? name : "";   // FMOD_LOOP_NORMAL | FMOD_3D
    SubSound sub; sub.channels = channels ? channels : 1; sub.rate = rate ? rate : 48000; sub.frames = uint32_t(pcm.size() / sub.channels);
    sub.mode = s->mode; sub.hasLoop = true; sub.loopStart = 0; sub.loopEnd = sub.frames;
    decodedBytes += pcm.size() * sizeof(float); sub.pcm = std::make_shared<std::vector<float>>(std::move(pcm));
    s->subs.push_back(std::move(sub)); sounds[id] = std::move(s); return true;
}

bool Engine::LoadSoundBytes(uint32_t id, uint32_t mode, bool stream, const uint8_t* data, size_t bytes, const char* name) {
    auto s = std::make_unique<Sound>();
    s->id = id; s->mode = mode; s->stream = stream; s->name = name ? name : "";
    fsb::Bank b;
    std::shared_ptr<std::vector<uint8_t>> keep;
    if (fsb::Parse(data, bytes, b)) {
        for (const fsb::Sample& smp : b.samples) {
            SubSound sub;
            sub.channels = smp.channels; sub.rate = smp.freq ? smp.freq : 44100; sub.frames = smp.frames;
            sub.mode = smp.mode; sub.minDist = smp.minDist; sub.maxDist = smp.maxDist;
            if (smp.loops() && smp.loopEnd > smp.loopStart) { sub.hasLoop = true; sub.loopStart = smp.loopStart; sub.loopEnd = smp.loopEnd + 1; }
            if (stream && smp.codec == fsb::C_MPEG) {
                auto mp = std::make_shared<MpegParts>();
                int ch0 = 2; size_t first = 0;
                const uint8_t* raw = data + smp.offset;
                while (first + 4 <= smp.csize && !fsb::MpegFrameLen(raw + first, smp.csize - first, &ch0)) ++first;
                const int streams = smp.channels > 2 ? (smp.channels + ch0 - 1) / ch0 : 1;
                fsb::MpegSplit(raw, smp.csize, streams, mp->parts);
                mp->channels = smp.channels; mp->rate = sub.rate; mp->frames = smp.frames;
                decodedBytes += smp.csize;
                sub.mpeg = mp;
            } else if (stream && smp.codec == fsb::C_IMA) {
                if (!keep) keep = std::make_shared<std::vector<uint8_t>>(data, data + bytes);
                sub.imaFile = keep; sub.imaOffset = smp.offset; sub.imaBytes = smp.csize;
                decodedBytes += smp.csize;
            } else {
                auto pcm = std::make_shared<std::vector<float>>();
                if (!fsb::Decode(data, bytes, b, smp, *pcm)) { std::lock_guard<std::mutex> lk(mu); ++loadErrors; lastError = "decode failed: " + s->name + "/" + smp.name; }
                sub.frames = uint32_t(pcm->size() / std::max<uint32_t>(1, sub.channels));
                decodedBytes += pcm->size() * sizeof(float);
                sub.pcm = pcm;
            }
            s->subs.push_back(std::move(sub));
        }
    } else if (bytes >= 4 && (!std::memcmp(data, "ID3", 3) || fsb::MpegFrameLen(data, bytes))) {   // plain .mp3 (music)
        SubSound sub;
        auto mp = std::make_shared<MpegParts>();
        mp->parts.emplace_back(data, data + bytes);
        ma_decoder probe;
        ma_decoder_config cfg = ma_decoder_config_init(ma_format_f32, 0, 0);
        cfg.encodingFormat = ma_encoding_format_mp3;
        if (ma_decoder_init_memory(mp->parts[0].data(), bytes, &cfg, &probe) != MA_SUCCESS) { std::lock_guard<std::mutex> lk(mu); ++loadErrors; lastError = "mp3 open failed"; return false; }
        mp->channels = probe.outputChannels; mp->rate = probe.outputSampleRate;
        ma_uint64 len = 0;
        if (!stream) ma_decoder_get_length_in_pcm_frames(&probe, &len);
        mp->frames = uint32_t(len);
        sub.channels = mp->channels; sub.rate = mp->rate; sub.frames = mp->frames;
        if (stream) sub.mpeg = mp;
        else {
            auto pcm = std::make_shared<std::vector<float>>(size_t(len) * mp->channels);
            ma_uint64 nf = 0;
            ma_decoder_read_pcm_frames(&probe, pcm->data(), len, &nf);
            pcm->resize(size_t(nf) * mp->channels);
            sub.frames = uint32_t(nf);
            sub.pcm = pcm;
        }
        ma_decoder_uninit(&probe);
        s->subs.push_back(std::move(sub));
    } else {
        std::lock_guard<std::mutex> lk(mu);
        ++loadErrors;
        lastError = std::string("unknown format: ") + (name ? name : "") + (b.error.empty() ? "" : " (" + b.error + ")");
        return false;
    }
    std::lock_guard<std::mutex> lk(mu);
    if (sounds.count(id)) ReleaseSound(id);   // same id again: stop the channels that read the old data first
    sounds[id] = std::move(s);
    return true;
}

bool Engine::LoadSound(const AuSoundLoad& r, const uint8_t* data, size_t bytes) {
    return LoadSoundBytes(r.soundId, r.mode, (r.flags & SL_STREAM) != 0, data, bytes, r.srcName);
}

void Engine::ReleaseSound(uint32_t id) {
    for (auto& c : chans) if (c.second->soundId == id && !c.second->ended) { FreeChan(*c.second); c.second->ended = true; }
    sounds.erase(id);
}

void Engine::SoundProps(const AuSoundProps& r) {
    auto it = sounds.find(r.soundId);
    if (it == sounds.end()) return;
    for (size_t i = 0; i < it->second->subs.size(); ++i) {
        if (r.sub != 0xFFFFFFFFu && r.sub != i) continue;
        SubSound& s = it->second->subs[i];
        if (r.mask & SP_MODE) s.mode = (s.mode & ~0x3Fu) | r.mode;   // only loop / 2D / 3D bits matter here
        if (r.mask & SP_MINMAX) { s.minDist = r.minDist; s.maxDist = r.maxDist; }
        if (r.mask & SP_LOOP) { s.hasLoop = r.loopEnd > r.loopStart; s.loopStart = r.loopStart; s.loopEnd = r.loopEnd + 1; }
    }
    if ((r.mask & SP_MODE) && r.sub == 0xFFFFFFFFu) it->second->mode = r.mode;
}

// ---- groups / DSP chains
Group* Engine::GetGroup(uint32_t id) { auto it = groups.find(id); return it == groups.end() ? nullptr : it->second.get(); }
ma_node* Engine::GroupNode(uint32_t id) {
    Group* g = GetGroup(id);
    return g && g->inited ? reinterpret_cast<ma_node*>(&g->g) : reinterpret_cast<ma_node*>(&groups[kMasterGroup]->g);
}
float Engine::GroupPitch(uint32_t id) const {
    float p = 1.f;
    for (int depth = 0; id && depth < 16; ++depth) {
        auto it = groups.find(id);
        if (it == groups.end()) break;
        p *= it->second->pitch; id = it->second->parent;
    }
    return p;
}
float Engine::GroupVolume(uint32_t id) const {
    float v = 1.f;
    for (int depth = 0; id && depth < 16; ++depth) {
        auto it = groups.find(id);
        if (it == groups.end()) break;
        v *= it->second->volume; id = it->second->parent;
    }
    return v;
}

// group output -> dsp[0] -> dsp[1] ... -> parent group (or the endpoint for master; master then -> system chain)
void Engine::RewireGroup(Group& g) {
    if (!g.inited) return;
    ma_node* gn = reinterpret_cast<ma_node*>(&g.g);
    ma_node* last = gn;
    for (uint32_t d : g.dsps) {
        auto it = dsps.find(d);
        if (it == dsps.end() || !it->second->node) continue;
        ma_node_attach_output_bus(last, 0, it->second->node, 0);
        last = static_cast<ma_node*>(it->second->node);
    }
    ma_node* target = nullptr;
    if (g.id == kMasterGroup) {
        target = ma_engine_get_endpoint(&eng);
        for (uint32_t d : systemDsps) {   // system chain sits between master and the endpoint
            auto it = dsps.find(d);
            if (it == dsps.end() || !it->second->node) continue;
            ma_node_attach_output_bus(last, 0, it->second->node, 0);
            last = static_cast<ma_node*>(it->second->node);
        }
    } else target = GroupNode(g.parent);
    ma_node_attach_output_bus(last, 0, target, 0);
}
void Engine::RewireSystem() { if (Group* m = GetGroup(kMasterGroup)) RewireGroup(*m); }

void Engine::OnGroup(const AuGroup& r) {
    if (r.op == GR_CREATE) {
        if (groups.count(r.groupId)) return;
        auto g = std::make_unique<Group>();
        g->id = r.groupId; g->parent = kMasterGroup; g->name = std::string(r.name, strnlen(r.name, sizeof r.name));
        g->volume = r.volume; g->pitch = r.pitch;
        g->inited = ma_sound_group_init(&eng, 0, &groups[kMasterGroup]->g, &g->g) == MA_SUCCESS;
        if (g->inited) ma_sound_group_set_volume(&g->g, g->volume);
        groups[r.groupId] = std::move(g);
        return;
    }
    Group* g = GetGroup(r.groupId);
    if (!g) return;
    if (r.op == GR_SET) {
        g->volume = r.volume; g->pitch = r.pitch;
        if (g->inited) ma_sound_group_set_volume(&g->g, g->volume);
        for (auto& c : chans) if (!c.second->ended) ApplyAll(*c.second);   // group pitch is applied per channel
    } else if (r.op == GR_PARENT) {   // ChannelGroup::addGroup: r.groupId becomes a child of r.parentId
        if (r.parentId == r.groupId) return;
        g->parent = r.parentId;
        RewireGroup(*g);
    } else if (r.op == GR_RELEASE && r.groupId != kMasterGroup) {
        for (auto& c : chans)
            if (c.second->group == r.groupId) {
                c.second->group = kMasterGroup;
                if (c.second->inited) ma_node_attach_output_bus(&c.second->snd, 0, GroupNode(kMasterGroup), 0);
            }
        for (auto& o : groups) if (o.second->parent == r.groupId) { o.second->parent = kMasterGroup; RewireGroup(*o.second); }
        if (g->inited) ma_sound_group_uninit(&g->g);
        groups.erase(r.groupId);
    }
}

void* Engine::MakeDspNode(Dsp& d) {
    ma_node_graph* graph = ma_engine_get_node_graph(&eng);
    const uint32_t ch = opts.channels, sr = opts.sampleRate;
    switch (d.type) {
    case 3: case 4: case 19: {   // LOWPASS, ITLOWPASS, LOWPASS_SIMPLE: param 0 = cutoff Hz
        auto* n = new ma_lpf_node();
        ma_lpf_node_config c = ma_lpf_node_config_init(ch, sr, 5000.0, 2);
        if (ma_lpf_node_init(graph, &c, nullptr, n) != MA_SUCCESS) { delete n; return nullptr; }
        d.kind = 1; d.params[0] = 5000.f;
        return n;
    }
    case 5: {
        auto* n = new ma_hpf_node();
        ma_hpf_node_config c = ma_hpf_node_config_init(ch, sr, 5000.0, 2);
        if (ma_hpf_node_init(graph, &c, nullptr, n) != MA_SUCCESS) { delete n; return nullptr; }
        d.kind = 2; d.params[0] = 5000.f;
        return n;
    }
    case 13: case 18: {   // REVERB, SFXREVERB (verblib, approximate mapping of the I3DL2 parameters)
        if (ch > 2) return nullptr;
        auto* n = new ma_reverb_node();
        ma_reverb_node_config c = ma_reverb_node_config_init(ch, sr);
        if (ma_reverb_node_init(graph, &c, nullptr, n) != MA_SUCCESS) { delete n; return nullptr; }
        d.kind = 3;
        // FMOD 4 SFXREVERB defaults: dry 0 mB, room -10000 mB, roomHF 0, rolloff 0, decay 1 s, decayHF 0.5,
        // reflections -10000, delay 0.02, reverb level 0, reverb delay 0.04, diffusion 100, density 100, HF ref 5000
        const float def[] = {0, -10000, 0, 0, 1, 0.5f, -10000, 0.02f, 0, 0.04f, 100, 100, 5000, 0, 250};
        std::memcpy(d.params, def, sizeof def);
        return n;
    }
    case 6: case 8: case 17: case aamix::kAaBusDsp: {   // ECHO, DISTORTION, COMPRESSOR; the AA bus of aa_mix.h
        auto* n = new FxNode();
        n->type = d.type; n->channels = ch; n->rate = sr;
        if (d.type == 17) { n->p[0] = 0; n->p[1] = 50; n->p[2] = 50; n->p[3] = 0; }
        if (d.type == 8) n->p[0] = 0.5f;
        if (d.type == 6) { n->p[0] = 500; n->p[1] = 0.5f; n->p[2] = 0; n->p[3] = 1; n->p[4] = 1; }
        if (d.type == aamix::kAaBusDsp) { n->p[7] = 6; n->p[0] = 6500; n->p[1] = -2; n->p[2] = 0.16f; n->p[3] = 95; n->p[4] = 230; n->p[5] = 1800; n->p[6] = 1; }
        ma_node_config c = ma_node_config_init();
        c.vtable = &g_fxVtbl;
        c.pInputChannels = &n->channels; c.pOutputChannels = &n->channels;
        if (ma_node_init(graph, &c, nullptr, n) != MA_SUCCESS) { delete n; return nullptr; }
        d.kind = 4;
        std::memcpy(d.params, n->p, sizeof n->p);
        return n;
    }
    default: return nullptr;   // other DSP types: not mixed (logged by the shim)
    }
}

void Engine::ApplyDspParams(Dsp& d) {
    if (!d.node) return;
    const uint32_t ch = opts.channels, sr = opts.sampleRate;
    if (d.kind == 1) {
        ma_lpf_config c = ma_lpf_config_init(ma_format_f32, ch, sr, std::clamp<double>(d.params[0], 10.0, sr * 0.45), 2);
        auto* ln = static_cast<ma_lpf_node*>(d.node); ma_lpf_node_reinit(&c, ln);
        if (d.type == 19 && ln->lpf.lpf2Count) {   // guest64: "simple" = twice y += k * (x - y), k = w / (1 + w), w = 2 pi f / rate; at 22000 Hz it lets everything through. Measured against fmodex 4.18 with tones (tests/imports/ev_filter.py)
            const double w = 6.283185307179586 * std::clamp<double>(d.params[0], 10.0, 22000.0) / sr, k = d.params[0] >= 21990.f ? 1.0 : w / (1 + w), r = 1 - k; const ma_biquad_config q = ma_biquad_config_init(ma_format_f32, ch, k * k, 0, 0, 1, -2 * r, r * r); ma_biquad_reinit(&q, &ln->lpf.pLPF2[0].bq);
        }
    } else if (d.kind == 2) {
        ma_hpf_config c = ma_hpf_config_init(ma_format_f32, ch, sr, std::clamp<double>(d.params[0], 10.0, sr * 0.45), 2);
        ma_hpf_node_reinit(&c, static_cast<ma_hpf_node*>(d.node));
    } else if (d.kind == 3) {
        auto* n = static_cast<ma_reverb_node*>(d.node);
        const float dry = std::pow(10.f, std::clamp(d.params[0], -10000.f, 0.f) / 2000.f);
        const float wetDb = std::clamp(d.params[1], -10000.f, 0.f) + std::clamp(d.params[8], -10000.f, 2000.f);
        const float wet = std::clamp(std::pow(10.f, wetDb / 2000.f), 0.f, 1.f);
        const float room = std::clamp(0.55f + 0.13f * std::log(std::max(0.1f, d.params[4])), 0.f, 0.98f);
        const float damp = std::clamp(-d.params[2] / 10000.f + (1.f - std::clamp(d.params[5], 0.1f, 2.f)) * 0.5f, 0.f, 1.f);
        verblib_set_dry(&n->reverb, dry / 2.f);   // verblib scales dry x2 and wet x3 internally: unity gain here
        verblib_set_wet(&n->reverb, wet / 3.f);
        verblib_set_room_size(&n->reverb, room);
        verblib_set_damping(&n->reverb, damp);
    } else if (d.kind == 4) std::memcpy(static_cast<FxNode*>(d.node)->p, d.params, sizeof d.params);
}

void Engine::OnDsp(const AuDsp& r) {
    if (r.op == DS_CREATE) {
        auto d = std::make_unique<Dsp>();
        d->id = r.dspId; d->type = r.type;
        d->node = MakeDspNode(*d);
        ApplyDspParams(*d);
        dsps[r.dspId] = std::move(d);
        return;
    }
    auto it = dsps.find(r.dspId);
    if (it == dsps.end()) return;
    Dsp& d = *it->second;
    auto detach = [&]() {
        if (!d.attachedGroup) return;
        if (d.attachedGroup == kSystemGroup) systemDsps.erase(std::remove(systemDsps.begin(), systemDsps.end(), d.id), systemDsps.end());
        else if (Group* g = GetGroup(d.attachedGroup)) g->dsps.erase(std::remove(g->dsps.begin(), g->dsps.end(), d.id), g->dsps.end());
        if (d.node) ma_node_detach_output_bus(d.node, 0);
        const uint32_t was = d.attachedGroup;
        d.attachedGroup = 0;
        if (was == kSystemGroup) RewireSystem(); else if (Group* g = GetGroup(was)) RewireGroup(*g);
    };
    switch (r.op) {
    case DS_PARAM:
        if (r.index < 16) { d.params[r.index] = r.value; ApplyDspParams(d); }
        break;
    case DS_ATTACH_GROUP:
        detach();
        if (Group* g = GetGroup(r.targetId)) {
            g->dsps.insert(g->dsps.begin(), d.id); d.attachedGroup = g->id; RewireGroup(*g);
        }
        break;
    case DS_ATTACH_SYSTEM:
        detach();
        systemDsps.insert(systemDsps.begin(), d.id); d.attachedGroup = kSystemGroup; RewireSystem();
        break;
    case DS_REMOVE: detach(); break;
    case DS_RELEASE:
        detach();
        if (d.node) {
            switch (d.kind) {
            case 1: ma_lpf_node_uninit(static_cast<ma_lpf_node*>(d.node), nullptr); delete static_cast<ma_lpf_node*>(d.node); break;
            case 2: ma_hpf_node_uninit(static_cast<ma_hpf_node*>(d.node), nullptr); delete static_cast<ma_hpf_node*>(d.node); break;
            case 3: ma_reverb_node_uninit(static_cast<ma_reverb_node*>(d.node), nullptr); delete static_cast<ma_reverb_node*>(d.node); break;
            case 4: ma_node_uninit(d.node, nullptr); delete static_cast<FxNode*>(d.node); break;
            }
        }
        dsps.erase(it);
        break;
    }
}

// ---- channels
void Engine::FreeChan(Chan& c) {
    if (c.inited) { ma_sound_uninit(&c.snd); c.inited = false; }
    if (c.mx) { FreeMatrixSource(c.mx); c.mx = nullptr; }
    if (c.mpeg) { FreeMpegSource(c.mpeg); c.mpeg = nullptr; }
    else if (c.ima) { FreeImaSource(c.ima); c.ima = nullptr; }
    else ma_audio_buffer_ref_uninit(&c.ref);
}

void Engine::Play(const AuPlay& r) {
    playReq = playReq + 1;
    auto old = chans.find(r.chId);
    if (old != chans.end()) { FreeChan(*old->second); chans.erase(old); }
    auto it = sounds.find(r.soundId);
    auto c = std::make_unique<Chan>();
    c->id = r.chId; c->soundId = r.soundId; c->group = r.groupId ? r.groupId : kMasterGroup; c->paused = r.paused != 0;
    if (it == sounds.end() || it->second->subs.empty()) { c->ended = true; chans[r.chId] = std::move(c); return; }
    Sound& s = *it->second;
    c->sub = r.sub == 0xFFFFFFFFu ? 0 : std::min<uint32_t>(r.sub, uint32_t(s.subs.size() - 1));
    const SubSound& sub = s.subs[c->sub];
    c->mode = s.mode; c->rate = sub.rate; c->frames = sub.frames; c->freq = float(sub.rate);
    c->minDist = sub.minDist; c->maxDist = sub.maxDist;
    c->is3d = (s.mode & 0x10) != 0;   // FMOD_3D from createSound/setMode
    ma_data_source* ds = nullptr;
    if (sub.mpeg) {
        c->mpeg = NewMpegSource(sub.mpeg);
        ds = c->mpeg ? reinterpret_cast<ma_data_source*>(c->mpeg) : nullptr;
    } else if (sub.imaFile) {
        c->ima = NewImaSource(sub);
        ds = reinterpret_cast<ma_data_source*>(c->ima);
    } else if (sub.pcm && !sub.pcm->empty()) {
        if (ma_audio_buffer_ref_init(ma_format_f32, sub.channels, sub.pcm->data(), sub.pcm->size() / sub.channels, &c->ref) == MA_SUCCESS) {
            c->ref.sampleRate = sub.rate;
            ds = &c->ref;
        }
    }
    if (!ds) { c->ended = true; chans[r.chId] = std::move(c); return; }
    if (s.stream && !c->is3d && opts.channels == 2) {   // setSpeakerLevels is only used on streams
        c->mx = NewMatrixSource(ds, sub.channels, sub.rate);
        ds = reinterpret_cast<ma_data_source*>(c->mx);
    }
    // loop points go on the source the sound reads (the MPEG stream loops as a whole)
    if (sub.hasLoop && !c->mpeg) ma_data_source_set_loop_point_in_pcm_frames(ds, sub.loopStart, std::min<uint64_t>(sub.loopEnd, c->ima ? c->ima->frames : sub.frames));
    const ma_uint32 flags = 0;
    Group* g = GetGroup(c->group);
    if (ma_sound_init_from_data_source(&eng, ds, flags, g && g->inited ? &g->g : &groups[kMasterGroup]->g, &c->snd) != MA_SUCCESS) {
        if (c->mx) { FreeMatrixSource(c->mx); c->mx = nullptr; }
        if (c->mpeg) { FreeMpegSource(c->mpeg); c->mpeg = nullptr; }
        if (c->ima) { FreeImaSource(c->ima); c->ima = nullptr; }
        c->ended = true; chans[r.chId] = std::move(c); return;
    }
    c->inited = true;
    playOk = playOk + 1;
    ApplyAll(*c);
    if (!c->paused) { ma_sound_start(&c->snd); c->started = true; }
    chans[r.chId] = std::move(c);
}

// distance gain like FMOD Ex: inverse (default) = min / (min + rolloff * (d - min)), linear = (max - d) / (max - min);
// d clamped to [min, max]. miniaudio implements the same models (ma_attenuation_model_inverse / _linear).
float Engine::Audibility(const Chan& c) const {
    float g = c.volume * GroupVolume(c.group) * c.levelsGain * c.mxGain;
    if (c.is3d && c.panLevel > 0.f) {
        // listener position from the engine (right-handed), channel position in FMOD space -> convert
        ma_vec3f lp = ma_engine_listener_get_position(&eng, 0);
        const float dx = c.pos[0] - lp.x, dy = c.pos[1] - lp.y, dz = -c.pos[2] - lp.z;
        float d = std::sqrt(dx * dx + dy * dy + dz * dz);
        d = std::clamp(d, c.minDist, std::max(c.minDist, c.maxDist));
        float a = 1.f;
        if (c.mode & 0x200000) a = c.maxDist > c.minDist ? (c.maxDist - d) / (c.maxDist - c.minDist) : 1.f;
        else a = c.minDist / (c.minDist + init.rolloffScale * (d - c.minDist));
        g *= 1.f - c.panLevel + c.panLevel * a;
    }
    return std::max(0.f, g);
}

// FMOD Ex 4.18 pan law, measured against fmodex.dll (MOD\agents\claude2\b18_audio_impl, test\fm_wavtest):
//   2D mono   : constant power, centre = 0.7071 per side (miniaudio duplicates at 1.0: +3 dB)
//   2D stereo : L -> L, R -> R at 1.0
//   3D        : distance attenuation (inverse / linear, d clamped to [min, max]) x pan p = x / (|x| + |z|) in listener
//               space (y ignored), L = sqrt((1 - p) / 2), R = sqrt((1 + p) / 2): front 0.7071 each, 90 deg = far side
//               silent (miniaudio's spatializer: front 0.5, far side 0.2). Matches 0, 30, 45, 90, 135 deg to 0.1 dB.
//   doppler   : linear, f' = f (1 + D (vl.u - vs.u) / c), u = listener -> source, c = 340 m/s x distance factor
//               (a source closing at 30 m/s plays 1 + 30/340 = 1.088 x faster in FMOD, not 340/310 = 1.097)
//   3D pan level blends 2D and 3D gains (and the attenuation, like Audibility()) linearly. NOT measured: setSpeakerMix
//   (fold as before), 3D stereo sources (mono law per channel), FMOD's SOFTWARE_HRTF lowpass behind the listener.
static void FmodGains(Engine& e, const Chan& c, uint32_t srcCh, float& gL, float& gR, float& dop) {
    dop = 1.f;
    if (c.hasMix) {
        gL = c.mix[0] + 0.7071f * c.mix[2] + c.mix[4] + c.mix[6];
        gR = c.mix[1] + 0.7071f * c.mix[2] + c.mix[5] + c.mix[7];
    } else gL = gR = srcCh == 1 ? 0.70710678f : 1.f;
    if (!c.is3d || c.panLevel <= 0.f) return;
    const float pl = std::min(1.f, c.panLevel);
    // listener basis in miniaudio space (right-handed, -Z forward); channel position is FMOD space (z negated)
    float rx, ry, rz, xl, zl;
    const bool headRel = (c.mode & 0x40000) != 0;
    if (headRel) { rx = c.pos[0]; ry = c.pos[1]; rz = c.pos[2]; xl = c.pos[0]; zl = c.pos[2]; }
    else {
        const ma_vec3f lp = ma_engine_listener_get_position(&e.eng, 0);
        ma_vec3f f = ma_engine_listener_get_direction(&e.eng, 0), u = ma_engine_listener_get_world_up(&e.eng, 0);
        rx = c.pos[0] - lp.x; ry = c.pos[1] - lp.y; rz = -c.pos[2] - lp.z;
        const float fl = std::sqrt(f.x * f.x + f.y * f.y + f.z * f.z);
        if (fl > 1e-9f) { f.x /= fl; f.y /= fl; f.z /= fl; } else { f.x = 0; f.y = 0; f.z = -1; }
        const float ul = std::sqrt(u.x * u.x + u.y * u.y + u.z * u.z);
        if (ul > 1e-9f) { u.x /= ul; u.y /= ul; u.z /= ul; } else { u.x = 0; u.y = 1; u.z = 0; }
        float rgx = f.y * u.z - f.z * u.y, rgy = f.z * u.x - f.x * u.z, rgz = f.x * u.y - f.y * u.x;   // right = f x up
        const float rl = std::sqrt(rgx * rgx + rgy * rgy + rgz * rgz);
        if (rl > 1e-9f) { rgx /= rl; rgy /= rl; rgz /= rl; } else { rgx = 1; rgy = 0; rgz = 0; }
        xl = rx * rgx + ry * rgy + rz * rgz;
        zl = rx * f.x + ry * f.y + rz * f.z;
    }
    const float dist = std::sqrt(rx * rx + ry * ry + rz * rz);
    const float mn = std::max(1e-4f, c.minDist), mx = std::max(mn, c.maxDist);
    const float d = std::clamp(dist, mn, mx);
    float att = (c.mode & 0x200000) ? (mx > mn ? (mx - d) / (mx - mn) : 1.f) : mn / (mn + e.init.rolloffScale * (d - mn));
    att = std::max(0.f, att);
    const float den = std::fabs(xl) + std::fabs(zl);
    const float p = den > 1e-6f ? std::clamp(xl / den, -1.f, 1.f) : 0.f;
    const float k = srcCh == 1 ? 1.f : 1.41421356f;   // keep a centred multichannel source at unity
    const float l3 = k * std::sqrt((1.f - p) * 0.5f), r3 = k * std::sqrt((1.f + p) * 0.5f);
    const float a = 1.f - pl + pl * att;
    gL = a * ((1.f - pl) * gL + pl * l3);
    gR = a * ((1.f - pl) * gR + pl * r3);
    if (headRel || dist < 1e-6f || e.init.doppler <= 0.f) return;
    const float ux = rx / dist, uy = ry / dist, uz = rz / dist;
    const ma_vec3f vl = ma_engine_listener_get_velocity(&e.eng, 0);
    const float cs = 340.f * (e.init.distanceFactor > 0.f ? e.init.distanceFactor : 1.f);
    const float vlu = vl.x * ux + vl.y * uy + vl.z * uz;
    const float vsu = c.vel[0] * ux + c.vel[1] * uy - c.vel[2] * uz;
    dop = std::clamp(1.f + e.init.doppler * (vlu - vsu) / cs, 0.1f, 10.f);
}

void Engine::ApplyAll(Chan& c) {
    if (!c.inited) return;
    ma_sound* s = &c.snd;
    ma_uint32 srcCh = 1;
    ma_data_source_get_data_format(DataOf(c), nullptr, &srcCh, nullptr, nullptr, 0);
    float gL = 1.f, gR = 1.f, dop = 1.f;
    FmodGains(*this, c, srcCh, gL, gR, dop);
    gL = std::min(gL, 4.f); gR = std::min(gR, 4.f);
    const float top = std::max(gL, gR);
    // balance mode on an (up-mixed) stereo signal: pan < 0 scales R by (1 + pan), pan > 0 scales L by (1 - pan)
    ma_sound_set_spatialization_enabled(s, MA_FALSE);
    ma_sound_set_volume(s, c.volume * c.levelsGain * top);
    ma_sound_set_pan_mode(s, ma_pan_mode_balance);
    ma_sound_set_pan(s, top > 1e-9f ? (gL >= gR ? gR / gL - 1.f : 1.f - gL / gR) : 0.f);
    const float pitch = (c.freq > 0.f && c.rate ? c.freq / float(c.rate) : 1.f) * GroupPitch(c.group) * dop;
    ma_sound_set_pitch(s, std::clamp(pitch, 0.01f, 16.f));
    const bool loopMode = (c.mode & (0x2 | 0x4)) != 0;
    // a finite loop count that has run out stays off (every later channel change used to switch it back on)
    c.looping = loopMode && c.loopCount != 0 && !(c.loopCount > 0 && c.loopsDone >= c.loopCount);
    ma_sound_set_looping(s, c.looping ? MA_TRUE : MA_FALSE);
}

void Engine::OnChan(const AuChan& r) {
    auto it = chans.find(r.chId);
    if (it == chans.end() || it->second->ended) return;
    Chan& c = *it->second;
    const uint32_t m = r.dirty;
    if (m & CH_VOLUME) c.volume = r.volume;
    if (m & CH_FREQ) c.freq = r.frequency;
    if (m & CH_MODE) { c.mode = r.mode; c.is3d = (r.mode & 0x10) != 0 || ((r.mode & 0x8) == 0 && c.is3d); }
    if (m & CH_LOOPCOUNT) { c.loopCount = r.loopCount; c.loopsDone = 0; }
    if (m & CH_MINMAX) { c.minDist = r.minDist; c.maxDist = r.maxDist; }
    if (m & CH_PANLEVEL) c.panLevel = r.panLevel;
    if (m & CH_3D) { std::memcpy(c.pos, r.pos, sizeof c.pos); std::memcpy(c.vel, r.vel, sizeof c.vel); }
    if (m & CH_MIX) { std::memcpy(c.mix, r.mix, sizeof c.mix); c.hasMix = true; }
    if ((m & CH_GROUP) && r.groupId != c.group && c.inited) {
        c.group = r.groupId ? r.groupId : kMasterGroup;
        ma_node_attach_output_bus(&c.snd, 0, GroupNode(c.group), 0);
    }
    if ((m & CH_LOOPPTS) && c.inited && !c.mpeg && r.loopEnd > r.loopStart)
        ma_data_source_set_loop_point_in_pcm_frames(DataOf(c), r.loopStart, std::min<uint64_t>(uint64_t(r.loopEnd) + 1, c.frames));
    if ((m & CH_POSITION) && c.inited) { ma_sound_seek_to_pcm_frame(&c.snd, r.positionPcm); c.lastCursor = r.positionPcm; }
    // L 09/12 (B13 click on main): a 3D channel that is already playing keeps its state here and is mixed with new gains /
    // pan / doppler only at the next update (Engine::Update, once per EventSystem::update), like FMOD's System::update.
    // Applying at every setter mixed the channel against the listener of the previous tick until the update fixed it:
    // a wrong / right alternation at the frame rate on the sounds next to the listener (the player's own unit), worse
    // at game speed x3. 2D channels and a channel not started yet (set up while paused) still apply at once.
    if (!c.is3d || !c.started) ApplyAll(c);
    else deferred3d = deferred3d + 1;
    if (m & CH_PAUSED) {
        const bool want = r.paused != 0;
        // L 09/12: act only on a real change, with a 2.5 ms fade (120 frames at 48 kHz). The game sets the pause state of
        // every channel every update; a hard stop/start of a loud loop at a fixed rate was the repeating click.
        const ma_uint64 fade = ma_uint64(opts.sampleRate ? opts.sampleRate / 400 : 120);
        if (c.inited && want != c.paused) {
            pauseFlips = pauseFlips + 1;
            if (want) ma_sound_stop_with_fade_in_pcm_frames(&c.snd, fade);
            else {
                ma_sound_reset_stop_time_and_fade(&c.snd);
                if (c.started) ma_sound_set_fade_in_pcm_frames(&c.snd, 0.f, 1.f, fade);   // first start: no fade (onset timing)
                ma_sound_start(&c.snd); c.started = true;
            }
        } else if (c.inited && !want && !c.started) { ma_sound_start(&c.snd); c.started = true; }
        c.paused = want;
    }
}

void Engine::OnLevels(const AuChanLevels& r) {
    auto it = chans.find(r.chId);
    if (it == chans.end() || it->second->ended) return;
    Chan& c = *it->second;
    const uint32_t n = std::min<uint32_t>(r.count, 8);
    if (c.mx) {
        if (r.speaker >= 8) return;
        for (uint32_t i = 0; i < 8; ++i) c.rows[r.speaker][i] = i < n ? r.levels[i] : 0.f;
        // fold the 8 output speakers (FL FR C LFE BL BR SL SR) to stereo. FMOD speaker mode 1 (mono): speaker 0 feeds
        // both; mode 2 (stereo): FMOD has only speakers 0 and 1, rows for other speakers do nothing
        const bool mono = init.speakerMode == 1, two = init.speakerMode == 2;
        float top = 0.f;
        for (uint32_t i = 0; i < 8; ++i) {
            const float cen = 0.7071f * c.rows[2][i];
            const float L = mono || two ? c.rows[0][i] : c.rows[0][i] + cen + c.rows[4][i] + c.rows[6][i];
            const float R = mono ? c.rows[0][i] : two ? c.rows[1][i] : c.rows[1][i] + cen + c.rows[5][i] + c.rows[7][i];
            c.mx->target[0][i].store(L, std::memory_order_relaxed);
            c.mx->target[1][i].store(R, std::memory_order_relaxed);
            top = std::max(top, std::max(L, R));
        }
        c.mxGain = top;
        return;
    }
    // not a 2D stream (the game does not do this): keep the loudest level as gain
    float top = 0.f;
    for (uint32_t i = 0; i < n; ++i) top = std::max(top, r.levels[i]);
    c.levelsGain = r.speaker == 0 ? top : std::max(c.levelsGain, top);
    ApplyAll(c);
}

void Engine::Stop(uint32_t id) {
    auto it = chans.find(id);
    if (it == chans.end()) return;
    FreeChan(*it->second);
    it->second->ended = true;
}

void Engine::Listener(const AuListener& r) {
    if (r.listener != 0) return;
    ma_engine_listener_set_position(&eng, 0, r.pos[0], r.pos[1], -r.pos[2]);
    ma_engine_listener_set_velocity(&eng, 0, r.vel[0], r.vel[1], -r.vel[2]);
    ma_engine_listener_set_direction(&eng, 0, r.fwd[0], r.fwd[1], -r.fwd[2]);
    ma_engine_listener_set_world_up(&eng, 0, r.up[0], r.up[1], -r.up[2]);
}

uint32_t Engine::Playing() const {
    uint32_t n = 0;
    for (auto& c : chans) if (!c.second->ended && c.second->inited && !c.second->paused) ++n;
    return n;
}

void Engine::Update(StatusView* sv) {
    std::vector<uint32_t> gone;
    for (auto& kv : chans) {
        Chan& c = *kv.second;
        uint32_t flags = 0, posPcm = 0;
        float aud = 0.f;
        if (!c.ended && c.inited && c.is3d) ApplyAll(c);
        if (!c.ended && c.inited) {
            ma_uint64 cursor = 0;
            ma_data_source_get_cursor_in_pcm_frames(DataOf(c), &cursor);
            if (c.looping && cursor + 64 < c.lastCursor) {   // wrapped: count loops (FMOD loop count n = n extra plays)
                ++c.loopsDone;
                if (c.loopCount > 0 && c.loopsDone >= c.loopCount) { ma_sound_set_looping(&c.snd, MA_FALSE); c.looping = false; }
            }
            c.lastCursor = cursor;
            posPcm = uint32_t(cursor);
            if (c.started && ma_sound_at_end(&c.snd)) c.ended = true;
            else {
                flags = CS_PLAYING | (c.paused ? CS_PAUSED : 0);
                aud = Audibility(c);
            }
        } else c.ended = true;
        if (c.ended) { flags = CS_ENDED; gone.push_back(c.id); }
        if (sv) {
            AuChStatus& e = sv->ch[c.id % kChSlots];
            e.flags = flags; e.positionPcm = posPcm; e.audibility = aud;
            lg::StoreRel(e.id, c.id);
        }
    }
    for (uint32_t id : gone) { auto it = chans.find(id); if (it != chans.end()) { FreeChan(*it->second); chans.erase(it); } }
    if (sv) {
        sv->head->channelsPlaying = Playing();
        sv->head->loadErrors = loadErrors;
        sv->head->loadedSounds = uint32_t(sounds.size());
        sv->head->decodedKB = uint32_t(decodedBytes >> 10);
        sv->head->framesLo = uint32_t(framesRendered); sv->head->framesHi = uint32_t(framesRendered >> 32);
        sv->head->sampleRate = opts.sampleRate;
    }
}

uint64_t Engine::Render(uint64_t frames) {
    std::vector<float> buf(size_t(frames) * opts.channels);
    ma_uint64 got = 0;
    {
        std::lock_guard<std::mutex> lk(mu);
        ma_engine_read_pcm_frames(&eng, buf.data(), frames, &got);
        framesRendered += got;
        if (wavOn_) ma_encoder_write_pcm_frames(&wav_, buf.data(), got, nullptr);
    }
    return got;
}

}  // namespace au
