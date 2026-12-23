// au_engine.h - the B18 audio engine of bsp_audio64.exe (x64): FMOD-like channels / sounds / channel groups / DSPs on
// miniaudio (ma_engine, public domain / MIT-0). Used by the ring ops (bsp_audio64.cpp) and by the offline tests.
// Thread model: ops and the status thread take `mu`; miniaudio mixes on its own thread (device) or on the render call
// (null / nrt). FMOD is left-handed (+Z forward), miniaudio right-handed (-Z forward): z is negated at the boundary.
#pragma once
#include <cstdint>
#include <memory>
#include <mutex>
#include <string>
#include <unordered_map>
#include <vector>
#include "miniaudio.h"
#include "au_ipc.h"
#include "fsb.h"
#include "au_limiter.h"

namespace au {

struct MpegParts {                       // one MPEG sample split in streams (FSB multichannel), shared by channels
    std::vector<std::vector<uint8_t>> parts;
    uint32_t channels = 0, rate = 0, frames = 0;
};

struct SubSound {                        // one playable sample (FSB subsound or the whole stream file)
    std::shared_ptr<std::vector<float>> pcm;   // decoded interleaved float (banks, non-MPEG streams)
    std::shared_ptr<MpegParts> mpeg;           // streamed MPEG (streams)
    std::shared_ptr<std::vector<uint8_t>> imaFile;   // streamed Xbox IMA (streams, e.g. 6 ch music): file bytes
    uint32_t imaOffset = 0, imaBytes = 0;
    uint32_t channels = 1, rate = 44100, frames = 0, mode = 0;
    float minDist = 1.f, maxDist = 10000.f;
    uint32_t loopStart = 0, loopEnd = 0;
    bool hasLoop = false;
};

struct Sound {
    uint32_t id = 0, mode = 0;
    bool stream = false;
    std::vector<SubSound> subs;
    std::vector<uint8_t> file;           // kept for streams only
    std::string name;
};

struct FxNode;
struct Dsp {
    uint32_t id = 0, type = 0;
    int kind = 0;                        // 0 passthrough (not wired), 1 lpf, 2 hpf, 3 reverb, 4 fx (compressor/distortion/echo)
    float params[16] = {};
    void* node = nullptr;                // ma_lpf_node / ma_hpf_node / ma_reverb_node / FxNode
    uint32_t attachedGroup = 0;          // 0 = none, kSystemGroup = system chain
};

struct Group {
    uint32_t id = 0, parent = kMasterGroup;
    float volume = 1.f, pitch = 1.f;
    ma_sound_group g{};
    bool inited = false;
    std::vector<uint32_t> dsps;          // head (output side) first, as FMOD addDSP
    std::string name;
};

struct Chan {
    uint32_t id = 0, soundId = 0, sub = 0, group = kMasterGroup;
    ma_sound snd{};
    ma_audio_buffer_ref ref{};
    struct MpegSource* mpeg = nullptr;
    struct ImaSource* ima = nullptr;
    struct MatrixSource* mx = nullptr;   // 2D streams: N channels -> stereo through the setSpeakerLevels matrix
    float rows[8][8] = {};               // last setSpeakerLevels row per output speaker (input channel gains)
    float mxGain = 1.f;                  // loudest matrix entry (audibility only, the matrix itself does the mixing)
    bool inited = false, started = false, paused = true, ended = false, is3d = false, looping = false;
    uint32_t mode = 0, rate = 44100, frames = 0;
    float volume = 1.f, freq = 0.f, panLevel = 1.f, minDist = 1.f, maxDist = 10000.f;
    float pos[3] = {}, vel[3] = {}, mix[8] = {1, 1, 1, 1, 1, 1, 1, 1};
    float levelsGain = 1.f;
    bool hasMix = false;
    int32_t loopCount = -1, loopsDone = 0;
    uint64_t lastCursor = 0;
};

constexpr uint32_t kSystemGroup = 0xFFFFFFFFu;

struct EngineOpts {
    int output = 0;                      // 0 device, 1 null (real time, no sound), 2 nrt (render on request)
    uint32_t sampleRate = 48000, channels = 2;
    std::string wavPath;                 // null/nrt: also write the mix to this WAV (float32)
    ma_device_data_proc dataCallback = nullptr;   // device: own callback (au_host.cpp inside BSP.exe); null = miniaudio's
    ma_context* context = nullptr;       // device: another backend (offline tests: the null backend); null = the default
};

class Engine {
public:
    std::mutex mu;
    ma_engine eng{};
    bool ok = false;
    EngineOpts opts;
    AuInit init{0, 0, 512, 1, 1.f, 1.f, 1.f, 0.f};
    std::unordered_map<uint32_t, std::unique_ptr<Sound>> sounds;
    std::unordered_map<uint32_t, std::unique_ptr<Group>> groups;
    std::unordered_map<uint32_t, std::unique_ptr<Dsp>> dsps;
    std::unordered_map<uint32_t, std::unique_ptr<Chan>> chans;
    std::vector<uint32_t> systemDsps;
    uint32_t loadErrors = 0;
    uint64_t decodedBytes = 0, framesRendered = 0;
    Limiter lim;   // master limiter on the mix (au_limiter.h), before the meter and the device
    // output meter (L 09/12, objective audio check): written by the mixer thread only (engine onProcess), read racy for stats
    volatile double outSumSq = 0; volatile uint64_t outSamples = 0; volatile float outPeak = 0;
    volatile uint32_t playReq = 0, playOk = 0;   // Play() calls / channels that really started (or were set up paused)
    // de-click diagnostics (L 09/12): real pause state changes; mixer callbacks that came late (gap > 1.5 x their own
    // length + 2 ms: the output device was starved = underrun click), the largest gap in ms
    volatile uint32_t pauseFlips = 0, lateCallbacks = 0; volatile float maxGapMs = 0; volatile int64_t lastProcQpc = 0;
    volatile uint32_t deferred3d = 0;   // 3D setter calls whose mix waits for the next update (L 09/12)
    std::string lastError;

    bool Start(const EngineOpts& o);
    void Shutdown();
    void ResetState();                   // OP_RESET: forget everything (shim re-sends)
    // ops (caller holds mu, except LoadSound/LoadSoundBytes: they decode without it and take it only to store)
    void OnInit(const AuInit& r) { init = r; }
    bool LoadSound(const AuSoundLoad& r, const uint8_t* data, size_t bytes);
    bool LoadSoundBytes(uint32_t id, uint32_t mode, bool stream, const uint8_t* data, size_t bytes, const char* name);
    bool AddPcmSound(uint32_t id, std::vector<float> pcm, uint32_t channels, uint32_t rate, const char* name);   // AAMIX_1222: a wave made here (the AA bed), looped; caller holds mu
    void ReleaseSound(uint32_t id);
    void SoundProps(const AuSoundProps& r);
    void OnGroup(const AuGroup& r);
    void OnDsp(const AuDsp& r);
    void Play(const AuPlay& r);
    void OnChan(const AuChan& r);
    void OnLevels(const AuChanLevels& r);
    void Stop(uint32_t id);
    void Listener(const AuListener& r);
    // status (caller holds mu): loop counts, ended channels, writes the status block
    void Update(StatusView* sv);
    // nrt / null: render frames (caller must NOT hold mu)
    uint64_t Render(uint64_t frames);
    float Audibility(const Chan& c) const;
    uint32_t Playing() const;

private:
    ma_encoder wav_{};
    bool wavOn_ = false;
    Group* GetGroup(uint32_t id);
    void RewireGroup(Group& g);
    void RewireSystem();
    ma_node* GroupNode(uint32_t id);
    float GroupPitch(uint32_t id) const;
    float GroupVolume(uint32_t id) const;
    void ApplyAll(Chan& c);
    void FreeChan(Chan& c);
    void* MakeDspNode(Dsp& d);
    void ApplyDspParams(Dsp& d);
};

}  // namespace au
