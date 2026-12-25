// rt_gather.h - the small tables of the RT geometry gathering (bsp_r4host_rt.inl, 24.12): what the worker does per record used to cost ~1 us
// (FNV over ~200 bytes one byte at a time, three node-based hash maps cleared and refilled every frame), so it fell behind the renderer and
// trace() had to finish its queue in 80-95 % of the frames. Tested against the std containers by rt_gather_check.py (with plants).
#pragma once
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <vector>
#include <array>
namespace rtgather {
// 64-bit hash, 8 bytes a step. Each step is a bijection of the running value for a given word and of the word for a given running value,
// so two inputs of one length that differ in a single word never collide.
inline uint64_t mix(uint64_t h, uint64_t v) { h = (h ^ v) * 0x9E3779B97F4A7C15ull; return h ^ (h >> 32); }
inline uint64_t hash(const void* p, size_t n, uint64_t h = 0x243F6A8885A308D3ull) {
    const uint8_t* b = (const uint8_t*)p; h = mix(h, n);
    for (; n >= 8; n -= 8, b += 8) { uint64_t v; std::memcpy(&v, b, 8); h = mix(h, v); }
    if (n) { uint64_t v = 0; std::memcpy(&v, b, n); h = mix(h, v); }
    return h;
}
// 64-bit key -> 32-bit value, emptied in O(1) (a slot counts only when its stamp is the current one); open addressing, at most half full
struct FlatMap {
    struct Slot { uint64_t key; uint32_t stamp, val; };
    std::vector<Slot> t; uint32_t stamp = 1, n = 0;
    explicit FlatMap(uint32_t cap = 4096) : t(cap) {}   // cap: a power of two
    void clear() { n = 0; if (!++stamp) { for (auto& s : t) s.stamp = 0; stamp = 1; } }
    uint32_t* find(uint64_t k) {
        for (size_t m = t.size() - 1, i = (size_t)k & m;; i = (i + 1) & m) { Slot& s = t[i]; if (s.stamp != stamp) return nullptr; if (s.key == k) return &s.val; } }
    bool insert(uint64_t k, uint32_t v) {   // false: the key is there already (its value stays)
        if ((n + 1) * 2 > t.size()) grow();
        for (size_t m = t.size() - 1, i = (size_t)k & m;; i = (i + 1) & m) { Slot& s = t[i];
            if (s.stamp != stamp) { s = {k, stamp, v}; n++; return true; } if (s.key == k) return false; } }
private:
    void grow() { std::vector<Slot> o(t.size() * 2); o.swap(t); const uint32_t was = stamp; stamp = 1; n = 0; for (auto& s : o) if (s.stamp == was) insert(s.key, s.val); }
};
// last frame's world matrix of an instance, by (mesh, n-th instance of the mesh in the frame)
struct Worlds {
    FlatMap at; std::vector<std::array<float, 16>> w;
    void clear() { at.clear(); w.clear(); }
    const float* find(uint64_t k) { const uint32_t* i = at.find(k); return i ? w[*i].data() : nullptr; }
    void add(uint64_t k, const float* m) { if (!at.insert(k, (uint32_t)w.size())) return; w.emplace_back(); std::memcpy(w.back().data(), m, 64); }
};
// n-th use of a small integer id this frame
struct Counter {
    std::vector<std::array<uint32_t, 2>> c; uint32_t stamp = 1;
    void clear() { if (!++stamp) { for (auto& x : c) x[0] = 0; stamp = 1; } }
    uint32_t next(uint32_t id) { if (id >= c.size()) c.resize(id + id / 2 + 256, {0, 0}); auto& x = c[id]; if (x[0] != stamp) x = {stamp, 0}; return x[1]++; }
};
// "this very draw was recorded already this frame": the four cascades and the collect pass draw the same caster again. The key holds every
// input the worker reads of a plain draw (static buffers, no skinning, no alpha test, no instancing), taken from the renderer's own state,
// so the test runs BEFORE any buffer object is touched (first version, 24.12: it compared the old record, whose cache lines the worker had
// taken, and cost more than it saved: snapshots 0.27 -> 0.32 ms a frame on an i7-9700).
// Written as whole 8-byte words: with 4-byte fields read back 8 bytes at a time every read waited for two stores (25 ns a draw).
struct DrawKey {
    uint64_t w[20];
    static uint64_t two(uint32_t a, uint32_t b) { return (uint64_t)a << 32 | b; }
    // draw: type, baseVertex, minIndex, numVertices, startIndex, primCount; pos: the position element's offset and type; frame; resGen: a buffer was
    // made or released; ups: a static buffer was written (its content, Res::uploads); S, O, W: scale, offset, world rows
    DrawKey(const void* draw, uint32_t vb, uint32_t off, uint32_t stride, uint32_t ib, uint32_t pos, uint32_t frame, uint32_t resGen, uint32_t ups, const float* S, const float* O, const float* W) {
        std::memcpy(w, draw, 24); w[3] = two(vb, off); w[4] = two(stride, ib); w[5] = two(pos, frame); w[6] = two(resGen, ups); std::memcpy(w + 7, S, 16); std::memcpy(w + 9, O, 16); std::memcpy(w + 11, W, 64); w[19] = 0; }
};
inline uint64_t hash(const DrawKey& k) {     // four independent lanes of 5 words (each step a bijection, as mix)
    const uint64_t* w = k.w; uint64_t a = 0x243F6A8885A308D3ull, b = 0x13198A2E03707344ull, c = 0xA4093822299F31D0ull, d = 0x082EFA98EC4E6C89ull;
    for (int i = 0; i < 20; i += 4) { a = mix(a, w[i]); b = mix(b, w[i + 1]); c = mix(c, w[i + 2]); d = mix(d, w[i + 3]); }
    // each lane is stirred once more on its way in: with a ^ b the sign bit of a float in one lane looked like the sign bit in its neighbour
    return mix(mix(mix(mix(0, a), b), c), d);
}
// one remembered 64-bit key per slot (frame and generations are in the key, so nothing is ever cleared). A slot shared by two draws only
// costs a missed saving; the worker removes repeats by a 64-bit hash of (mesh, matrix) in any case
struct Recent {
    std::array<uint64_t, 4096> t{};
    bool seen(uint64_t h) const { return t[h >> 52] == h; }
    void add(uint64_t h) { t[h >> 52] = h; }
};
}  // namespace rtgather
