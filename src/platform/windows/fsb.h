// fsb.h - read-only FMOD sound bank reader (FSB3, FSB4, FSB5) + decoders (PCM8/16, Xbox IMA ADPCM, MPEG frame split).
// Header only, no WinAPI, works in the x86 shim (headers only: subsound count, lengths, defaults) and in the x64 host and
// converter (decode). MPEG decoding needs miniaudio (ma_decoder, its built-in dr_mp3): define AU_FSB_MP3 after including miniaudio.h.
// Layouts (checked against the game's files by convert\au_convert --check, see REPORT.md):
//   FSB3: 24 B header "FSB3", n, shdrsize, datasize, version, mode; sample headers; data (no padding)
//   FSB4: 48 B header "FSB4", n, shdrsize, datasize, version, mode, zero[8], hash[16]; data padded to 32 B unless BASIC
//   FSB5: "FSB5", ver, n, shdrsize, namesize, datasize, codec, then 0x3C (ver 1) / 0x40 (ver 0) header; packed
//         64-bit sample headers + extra chunks; name table; data (offsets x32)
#pragma once
#include <cstdint>
#include <algorithm>
#include <cstring>
#include <string>
#include <vector>

namespace fsb {

enum Codec : uint8_t { C_PCM8, C_PCM16, C_IMA, C_MPEG, C_OTHER };
inline const char* CodecName(Codec c) {
    static const char* n[] = {"pcm8", "pcm16", "ima", "mpeg", "other"};
    return n[c];
}

// FSB3/FSB4 sample mode flags (FSOUND_*)
enum : uint32_t { S_LOOP_OFF = 0x1, S_LOOP_NORMAL = 0x2, S_LOOP_BIDI = 0x4, S_8BITS = 0x8, S_16BITS = 0x10,
                  S_MONO = 0x20, S_STEREO = 0x40, S_UNSIGNED = 0x80, S_SIGNED = 0x100, S_MPEG = 0x200,
                  S_HW3D = 0x1000, S_2D = 0x2000, S_3D = 0x100000, S_IMAADPCM = 0x400000, S_VAG = 0x800000,
                  S_XMA = 0x1000000, S_GCADPCM = 0x2000000, S_MULTICH = 0x4000000, S_OGG = 0x8000000 };
// bank mode flags
enum : uint32_t { B_BASICHEADERS = 0x2, B_ENCRYPTED = 0x4, B_BIGENDIANPCM = 0x8, B_MPEG_PADDED = 0x20,
                  B_MPEG_PADDED4 = 0x40 };

struct Sample {
    std::string name;
    uint32_t frames = 0, csize = 0, loopStart = 0, loopEnd = 0, mode = 0, freq = 0, offset = 0;
    uint16_t vol = 255, pri = 128, channels = 1;
    int16_t pan = 128;
    float minDist = 1.f, maxDist = 10000.f;
    Codec codec = C_OTHER;
    bool loops() const { return (mode & (S_LOOP_NORMAL | S_LOOP_BIDI)) != 0; }
    bool is3d() const { return (mode & (S_3D | S_HW3D)) != 0; }
};

struct Bank {
    int version = 0;          // 3, 4, 5
    uint32_t bankMode = 0;
    uint32_t dataEnd = 0;     // computed end of sample data (== file size for a sound bank without trailing data)
    std::vector<Sample> samples;
    std::string error;
};

inline uint32_t Rd32(const uint8_t* p) { uint32_t v; std::memcpy(&v, p, 4); return v; }
inline uint16_t Rd16(const uint8_t* p) { uint16_t v; std::memcpy(&v, p, 2); return v; }
inline uint64_t Rd64(const uint8_t* p) { uint64_t v; std::memcpy(&v, p, 8); return v; }

inline Codec CodecOf34(uint32_t m) {
    if (m & S_MPEG) return C_MPEG;
    if (m & S_IMAADPCM) return C_IMA;
    if (m & (S_XMA | S_VAG | S_GCADPCM | S_OGG)) return C_OTHER;
    if (m & S_8BITS) return C_PCM8;
    return C_PCM16;
}

// FSB3 / FSB4 full sample header (80 B in FSB4, >= 64 B in FSB3): size, name[30], frames, csize, loopstart, loopend,
// mode, deffreq, defvol, defpan, defpri, numchannels, mindist, maxdist (+ varfreq, varvol, varpan in FSB4)
inline bool Parse34(const uint8_t* d, size_t n, Bank& b) {
    const bool v4 = b.version == 4;
    const uint32_t hdr = v4 ? 48 : 24;
    if (n < hdr) { b.error = "short header"; return false; }
    const uint32_t num = Rd32(d + 4), shdr = Rd32(d + 8);
    b.bankMode = Rd32(d + 20);
    if (b.bankMode & B_ENCRYPTED) { b.error = "encrypted"; return false; }
    if (num > 100000 || uint64_t(hdr) + shdr > n) { b.error = "bad header sizes"; return false; }
    size_t pos = hdr;
    const Sample* first = nullptr;
    b.samples.reserve(num);
    for (uint32_t i = 0; i < num; ++i) {
        Sample s;
        if ((b.bankMode & B_BASICHEADERS) && i > 0) {
            if (pos + 8 > hdr + shdr) { b.error = "basic header overrun"; return false; }
            s = *first;
            s.frames = Rd32(d + pos); s.csize = Rd32(d + pos + 4);
            s.loopStart = 0; s.loopEnd = s.frames ? s.frames - 1 : 0;
            s.name = first->name + "_" + std::to_string(i);
            pos += 8;
        } else {
            if (pos + 64 > hdr + shdr) { b.error = "sample header overrun"; return false; }
            const uint16_t size = Rd16(d + pos);
            const char* nm = reinterpret_cast<const char*>(d + pos + 2);
            s.name.assign(nm, strnlen(nm, 30));
            const uint8_t* q = d + pos + 32;
            s.frames = Rd32(q); s.csize = Rd32(q + 4); s.loopStart = Rd32(q + 8); s.loopEnd = Rd32(q + 12);
            s.mode = Rd32(q + 16); s.freq = Rd32(q + 20); s.vol = Rd16(q + 24); s.pan = int16_t(Rd16(q + 26));
            s.pri = Rd16(q + 28); s.channels = Rd16(q + 30);
            std::memcpy(&s.minDist, q + 32, 4); std::memcpy(&s.maxDist, q + 36, 4);
            if (size < 64) { b.error = "sample header size"; return false; }
            pos += size;
        }
        s.codec = CodecOf34(s.mode);
        if (s.channels == 0) s.channels = 1;
        b.samples.push_back(std::move(s));
        if (!first) first = &b.samples[0];
    }
    uint64_t off = uint64_t(hdr) + shdr;
    for (Sample& s : b.samples) {
        s.offset = uint32_t(off);
        off += s.csize;
        if (v4 && !(b.bankMode & B_BASICHEADERS)) off = (off + 31) & ~uint64_t(31);
    }
    b.dataEnd = uint32_t(off);
    for (const Sample& s : b.samples)
        if (uint64_t(s.offset) + s.csize > n) { b.error = "sample data past end of file"; return false; }
    return true;
}

inline bool Parse5(const uint8_t* d, size_t n, Bank& b) {
    if (n < 0x3C) { b.error = "short header"; return false; }
    const uint32_t ver = Rd32(d + 4), num = Rd32(d + 8), shdr = Rd32(d + 12), names = Rd32(d + 16),
                   dsize = Rd32(d + 20), codec = Rd32(d + 24);
    const uint32_t hdr = ver == 0 ? 0x40 : 0x3C;
    b.bankMode = codec;
    if (num > 100000 || uint64_t(hdr) + shdr + names > n) { b.error = "bad header sizes"; return false; }
    static const uint32_t kFreq[] = {4000, 8000, 11000, 11025, 16000, 22050, 24000, 32000, 44100, 48000, 96000};
    Codec c = C_OTHER;
    switch (codec) { case 1: c = C_PCM8; break; case 2: c = C_PCM16; break; case 7: c = C_IMA; break;
                     case 11: c = C_MPEG; break; default: break; }
    size_t pos = hdr;
    const uint32_t dataBase = hdr + shdr + names;
    for (uint32_t i = 0; i < num; ++i) {
        if (pos + 8 > hdr + shdr) { b.error = "sample header overrun"; return false; }
        const uint64_t h = Rd64(d + pos); pos += 8;
        Sample s;
        s.codec = c;
        const uint32_t fi = uint32_t(h >> 1) & 0xF;
        s.freq = fi < 11 ? kFreq[fi] : 44100;
        static const uint16_t kCh[] = {1, 2, 6, 8};
        s.channels = kCh[(h >> 5) & 3];
        s.offset = dataBase + uint32_t(((h >> 7) & 0x7FFFFFF) * 32);
        s.frames = uint32_t(h >> 34);
        bool more = h & 1;
        while (more) {
            if (pos + 4 > hdr + shdr) { b.error = "chunk overrun"; return false; }
            const uint32_t ch = Rd32(d + pos);
            more = ch & 1;
            const uint32_t sz = (ch >> 1) & 0xFFFFFF, type = ch >> 25;
            const uint8_t* q = d + pos + 4;
            if (type == 1 && sz >= 1) s.channels = q[0];
            else if (type == 2 && sz >= 4) s.freq = Rd32(q);
            else if (type == 3 && sz >= 8) { s.loopStart = Rd32(q); s.loopEnd = Rd32(q + 4); s.mode |= S_LOOP_NORMAL; }
            pos += 4 + sz;
        }
        if (names && i < num) {
            const uint32_t no = Rd32(d + hdr + shdr + 4 * i);
            if (hdr + shdr + no < n) {
                const char* nm = reinterpret_cast<const char*>(d + hdr + shdr + no);
                s.name.assign(nm, strnlen(nm, std::min<size_t>(256, n - (hdr + shdr + no))));
            }
        }
        b.samples.push_back(std::move(s));
    }
    for (size_t i = 0; i < b.samples.size(); ++i) {
        const uint32_t end = i + 1 < b.samples.size() ? b.samples[i + 1].offset : dataBase + dsize;
        b.samples[i].csize = end > b.samples[i].offset ? end - b.samples[i].offset : 0;
        if (uint64_t(b.samples[i].offset) + b.samples[i].csize > n) { b.error = "sample data past end of file"; return false; }
    }
    b.dataEnd = dataBase + dsize;
    return true;
}

inline bool Parse(const uint8_t* d, size_t n, Bank& b) {
    b = Bank{};
    if (n < 8) { b.error = "too small"; return false; }
    if (!std::memcmp(d, "FSB4", 4)) { b.version = 4; return Parse34(d, n, b); }
    if (!std::memcmp(d, "FSB3", 4)) { b.version = 3; return Parse34(d, n, b); }
    if (!std::memcmp(d, "FSB5", 4)) { b.version = 5; return Parse5(d, n, b); }
    b.error = "not an FSB";
    return false;
}

// ---- Xbox IMA ADPCM (FSB3/4 S_IMAADPCM): blocks of 36 B per channel: 4 B header (int16 predictor, u8 index, u8 pad)
// and 32 B of nibbles; 64 samples per block = the header predictor + the first 63 nibbles (the 64th is not used).
// Mono / stereo: all headers, then 4 B words of each channel in turn (the Xbox layout).
// More than 2 channels (S_MULTICH, the layered music): the whole block (headers too) is the channels' 36 B mono blocks
// interleaved in 2 B units. Both checked sample by sample against the game's FMOD 4.18 (test\au_decode_test.cpp).
// Stereo banks without FSOUND_IMAADPCMSTEREO (0x20000000; 17 FSB3 files, all mod / legacy) hold the Xbox layout, but
// FMOD 4.18 reads them as 2 B interleaved (noise on the right channel); here they are decoded as they were encoded.
inline void ImaXbox(const uint8_t* raw, size_t bytes, int ch, uint32_t frames, std::vector<int16_t>& out) {
    static const int16_t kStep[89] = {7, 8, 9, 10, 11, 12, 13, 14, 16, 17, 19, 21, 23, 25, 28, 31, 34, 37, 41, 45, 50, 55,
        60, 66, 73, 80, 88, 97, 107, 118, 130, 143, 157, 173, 190, 209, 230, 253, 279, 307, 337, 371, 408, 449, 494, 544,
        598, 658, 724, 796, 876, 963, 1060, 1166, 1282, 1411, 1552, 1707, 1878, 2066, 2272, 2499, 2749, 3024, 3327, 3660,
        4026, 4428, 4871, 5358, 5894, 6484, 7132, 7845, 8630, 9493, 10442, 11487, 12635, 13899, 15289, 16818, 18500,
        20350, 22385, 24623, 27086, 29794, 32767};
    static const int8_t kIdx[16] = {-1, -1, -1, -1, 2, 4, 6, 8, -1, -1, -1, -1, 2, 4, 6, 8};
    const size_t blk = size_t(36) * ch, nb = bytes / blk;
    out.assign(nb * 64 * ch, 0);
    for (size_t b = 0; b < nb; ++b) {
        const uint8_t* base = raw + b * blk;
        for (int c = 0; c < ch; ++c) {
            uint8_t mono[36];   // this channel's block: header + 32 B of nibbles
            if (ch > 2)
                for (int u = 0; u < 18; ++u) std::memcpy(mono + 2 * u, base + (size_t(u) * ch + c) * 2, 2);
            else {
                std::memcpy(mono, base + 4 * c, 4);
                for (int k = 0; k < 8; ++k) std::memcpy(mono + 4 + 4 * k, base + 4 * ch + (size_t(k) * ch + c) * 4, 4);
            }
            int pred = int16_t(Rd16(mono)), idx = mono[2];
            if (idx > 88) idx = 88;
            int16_t* o = out.data() + (b * 64) * ch + c;
            *o = int16_t(pred); o += ch;
            for (int k = 0; k < 8; ++k) {
                const uint8_t* w = mono + 4 + 4 * k;
                for (int j = 0; j < 8; ++j) {
                    if (k == 7 && j == 7) break;   // 64th nibble: the next block starts from its own header
                    const int nib = (w[j >> 1] >> ((j & 1) * 4)) & 15;
                    const int step = kStep[idx];
                    int diff = step >> 3;
                    if (nib & 1) diff += step >> 2;
                    if (nib & 2) diff += step >> 1;
                    if (nib & 4) diff += step;
                    pred += (nib & 8) ? -diff : diff;
                    pred = pred > 32767 ? 32767 : pred < -32768 ? -32768 : pred;
                    idx += kIdx[nib]; idx = idx < 0 ? 0 : idx > 88 ? 88 : idx;
                    *o = int16_t(pred); o += ch;
                }
            }
        }
    }
    if (frames && out.size() > size_t(frames) * ch) out.resize(size_t(frames) * ch);
}

// ---- MPEG audio frame walker: FSB stores bare MPEG frames, padded with zeros (B_MPEG_PADDED*). Multichannel FSB
// samples (4/6/8 ch) interleave one frame of each stereo (or mono) stream in turn.
inline uint32_t MpegFrameLen(const uint8_t* p, size_t avail, int* chOut = nullptr) {
    if (avail < 4 || p[0] != 0xFF || (p[1] & 0xE0) != 0xE0) return 0;
    const int ver = (p[1] >> 3) & 3, layer = (p[1] >> 1) & 3, bri = p[2] >> 4, sri = (p[2] >> 2) & 3, pad = (p[2] >> 1) & 1;
    if (ver == 1 || layer == 0 || bri == 0 || bri == 15 || sri == 3) return 0;
    static const uint16_t kBr[2][3][16] = {
        {{0, 32, 64, 96, 128, 160, 192, 224, 256, 288, 320, 352, 384, 416, 448, 0},    // MPEG1 L1
         {0, 32, 48, 56, 64, 80, 96, 112, 128, 160, 192, 224, 256, 320, 384, 0},       // MPEG1 L2
         {0, 32, 40, 48, 56, 64, 80, 96, 112, 128, 160, 192, 224, 256, 320, 0}},       // MPEG1 L3
        {{0, 32, 48, 56, 64, 80, 96, 112, 128, 144, 160, 176, 192, 224, 256, 0},       // MPEG2/2.5 L1
         {0, 8, 16, 24, 32, 40, 48, 56, 64, 80, 96, 112, 128, 144, 160, 0},             // L2
         {0, 8, 16, 24, 32, 40, 48, 56, 64, 80, 96, 112, 128, 144, 160, 0}}};           // L3
    static const uint32_t kSr[3] = {44100, 48000, 32000};
    const bool v1 = ver == 3;
    const uint32_t sr = kSr[sri] >> (ver == 3 ? 0 : ver == 2 ? 1 : 2);
    const uint32_t br = kBr[v1 ? 0 : 1][3 - layer][bri] * 1000u;
    if (chOut) *chOut = ((p[3] >> 6) == 3) ? 1 : 2;
    if (layer == 3) return (12 * br / sr + pad) * 4;                   // layer I
    if (layer == 1 && !v1) return 72 * br / sr + pad;                 // layer III, MPEG2/2.5
    return 144 * br / sr + pad;
}

// Sample rate and channel count of a plain .mp3 file: the first frame after the ID3v2 tag (the tag may hold anything,
// cover art included). False if there is no frame.
inline bool MpegInfo(const uint8_t* d, size_t n, uint32_t& rate, uint32_t& channels) {
    size_t p = 0;
    if (n > 10 && !std::memcmp(d, "ID3", 3)) p = 10 + ((size_t(d[6] & 0x7F) << 21) | (size_t(d[7] & 0x7F) << 14) | (size_t(d[8] & 0x7F) << 7) | (d[9] & 0x7F));
    for (; p + 4 <= n; ++p) {
        int ch = 2;
        if (!MpegFrameLen(d + p, n - p, &ch)) continue;
        static const uint32_t kSr[3] = {44100, 48000, 32000};
        const int ver = (d[p + 1] >> 3) & 3, sri = (d[p + 2] >> 2) & 3;
        rate = kSr[sri] >> (ver == 3 ? 0 : ver == 2 ? 1 : 2);
        channels = uint32_t(ch);
        return true;
    }
    return false;
}

// Splits `raw` into `streams` byte streams of whole frames (frame k -> stream k % streams), skipping padding/garbage.
inline void MpegSplit(const uint8_t* raw, size_t n, int streams, std::vector<std::vector<uint8_t>>& out) {
    out.assign(streams, {});
    size_t p = 0; int k = 0;
    while (p + 4 <= n) {
        const uint32_t len = MpegFrameLen(raw + p, n - p);
        if (!len || p + len > n) { ++p; continue; }
        auto& o = out[k % streams];
        o.insert(o.end(), raw + p, raw + p + len);
        p += len; ++k;
    }
}

#ifdef AU_FSB_MP3
// Decodes an MPEG FSB sample to interleaved float (channels of the sample). Multichannel: one decoder per stream.
inline bool DecodeMpeg(const uint8_t* raw, size_t n, int channels, uint32_t frames, std::vector<float>& out) {
    int ch0 = 2;
    size_t first = 0;
    while (first + 4 <= n && !MpegFrameLen(raw + first, n - first, &ch0)) ++first;
    const int streams = channels > 2 ? (channels + ch0 - 1) / ch0 : 1;
    std::vector<std::vector<uint8_t>> parts;
    MpegSplit(raw, n, streams, parts);
    std::vector<std::vector<float>> pcm(streams);
    std::vector<int> pch(streams, 1);
    size_t minFrames = SIZE_MAX;
    for (int s = 0; s < streams; ++s) {
        ma_decoder dec;
        ma_decoder_config cfg = ma_decoder_config_init(ma_format_f32, 0, 0);
        cfg.encodingFormat = ma_encoding_format_mp3;
        if (parts[s].empty() || ma_decoder_init_memory(parts[s].data(), parts[s].size(), &cfg, &dec) != MA_SUCCESS) return false;
        pch[s] = int(dec.outputChannels);
        std::vector<float> buf(size_t(4096) * pch[s]);
        for (;;) {
            ma_uint64 got = 0;
            ma_decoder_read_pcm_frames(&dec, buf.data(), 4096, &got);
            if (!got) break;
            pcm[s].insert(pcm[s].end(), buf.begin(), buf.begin() + size_t(got) * pch[s]);
        }
        ma_decoder_uninit(&dec);
        minFrames = std::min(minFrames, pcm[s].size() / pch[s]);
    }
    int total = 0;
    for (int s = 0; s < streams; ++s) total += pch[s];
    if (streams == 1) { out.swap(pcm[0]); channels = total; }
    else {
        out.assign(minFrames * total, 0.f);
        for (size_t f = 0; f < minFrames; ++f) {
            int c = 0;
            for (int s = 0; s < streams; ++s)
                for (int j = 0; j < pch[s]; ++j) out[f * total + c++] = pcm[s][f * pch[s] + j];
        }
    }
    if (total != channels) {   // header says mono but frames are stereo (or the opposite): keep the header's count
        const size_t nf = out.size() / total;
        std::vector<float> o2(nf * channels);
        for (size_t f = 0; f < nf; ++f)
            for (int c = 0; c < channels; ++c) o2[f * channels + c] = out[f * total + (c < total ? c : total - 1)];
        out.swap(o2);
    }
    if (frames && out.size() > size_t(frames) * channels) out.resize(size_t(frames) * channels);
    return !out.empty();
}
#endif

// Decodes any supported sample to interleaved float. Returns false for codecs not supported (XMA, VAG, ...).
#ifdef AU_FSB_MP3
inline bool Decode(const uint8_t* file, size_t n, const Bank& b, const Sample& s, std::vector<float>& out) {
    if (uint64_t(s.offset) + s.csize > n) return false;
    const uint8_t* raw = file + s.offset;
    switch (s.codec) {
    case C_PCM16: {
        const size_t cnt = std::min<size_t>(s.csize / 2, size_t(s.frames ? s.frames : UINT32_MAX) * s.channels);
        out.resize(cnt);
        const bool be = b.version != 5 && (b.bankMode & B_BIGENDIANPCM);
        for (size_t i = 0; i < cnt; ++i) {
            uint16_t v = Rd16(raw + 2 * i);
            if (be) v = uint16_t((v >> 8) | (v << 8));
            out[i] = int16_t(v) / 32768.f;
        }
        return true;
    }
    case C_PCM8: {
        const size_t cnt = std::min<size_t>(s.csize, size_t(s.frames ? s.frames : UINT32_MAX) * s.channels);
        out.resize(cnt);
        for (size_t i = 0; i < cnt; ++i)
            out[i] = (s.mode & S_UNSIGNED) ? (int(raw[i]) - 128) / 128.f : int8_t(raw[i]) / 128.f;
        return true;
    }
    case C_IMA: {
        std::vector<int16_t> pcm;
        ImaXbox(raw, s.csize, s.channels, s.frames, pcm);
        out.resize(pcm.size());
        for (size_t i = 0; i < pcm.size(); ++i) out[i] = pcm[i] / 32768.f;
        return !out.empty();
    }
    case C_MPEG: return DecodeMpeg(raw, s.csize, s.channels, s.frames, out);
    default: return false;
    }
}
#endif

}  // namespace fsb
