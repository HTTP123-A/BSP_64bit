// au_limiter.h - the master limiter of the 64-bit mixer (plan M4, 22.12): one path for Windows and Linux, on the mix as it leaves the engine
// (Engine's onProcess, after every ma_engine_read_pcm_frames: the device callback, au_host's callback and the no-card thread all pass there).
// Why: miniaudio's engine opens its device with noClip = true and does not clip itself, so the mix went to the device as it was - peaks of 2.6 in
// IJN11's night battle (FMOD Ex clipped hard when it converted its float mix to 16 bit; WASAPI / Pulse would clip as well, but harshly).
// What: a peak limiter with instant attack and 150 ms release. While every sample is within [-1, 1] and the gain is back at 1, the samples are not
// touched (no multiply): a mix that never goes above full scale is bit for bit the old one. Above: the frame is scaled to full scale, the gain then
// comes back to 1 over the release; the result is clamped to [-1, 1]. G64_SOUND_LIMITER=0 turns it off (the check's plant).
#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdlib>

namespace au {
struct Limiter {
    bool on = true;
    double gain = 1.0, release = 0.0;   // double: in float the last steps of the release (1e-8) vanish under its spacing and the gain stalls below 1
    float inPeak = 0.f;   // highest |sample| before the limiter since the last read (the meter resets it)
    uint64_t hits = 0;    // frames whose peak pulled the gain down
    uint64_t reduced = 0, hard = 0; double grDbSum = 0.0, grDbMax = 0.0;   // AAMIX_1222 meter: frames below unity gain, of them more than 1 dB down, the reduction (dB) summed / largest
    void init(uint32_t sampleRate) {
        release = 1.0 - std::exp(-1.0 / (0.150 * double(sampleRate ? sampleRate : 48000)));
        const char* e = std::getenv("G64_SOUND_LIMITER"); on = !(e && e[0] == '0');
    }
    void process(float* x, uint64_t frames, uint32_t ch) {
        for (uint64_t f = 0; f < frames; ++f) {
            float* s = x + f * ch; float pk = 0.f;
            for (uint32_t c = 0; c < ch; ++c) pk = std::max(pk, std::fabs(s[c]));
            if (pk > inPeak) inPeak = pk;
            if (!on) continue;
            if (pk > 1.f && 1.0 / pk < gain) { gain = 1.0 / pk; ++hits; }
            if (gain >= 1.0) continue;   // the untouched path
            { const double db = -20.0 * std::log10(gain); ++reduced; hard += db > 1.0; grDbSum += db; if (db > grDbMax) grDbMax = db; }
            for (uint32_t c = 0; c < ch; ++c) s[c] = std::clamp(float(s[c] * gain), -1.f, 1.f);
            gain += (1.0 - gain) * release; if (gain > 0.9999) gain = 1.0;   // within 0.001 dB: back to the untouched path (about 1.3 s after a 2.6 peak)
        }
    }
};
}  // namespace au
