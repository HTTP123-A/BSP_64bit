// Bo giai raw deflate (RFC 1951) tu viet: bang Huffman 2 tang (goc 10 bit + bang con), bit buffer 64 bit.
// Thay cho zlib 1.2.1 trong exe (inflateInit2(-15) tai 0xBC96A0, inflate 0xBC9890). Kiem bang tools\verify_exe.py.
#include "bspvfs.h"
#include <cstring>

namespace bspvfs {
namespace {

constexpr int kRootBits = 10;
constexpr uint32_t kSub = 0x80000000u;
constexpr uint32_t kBad = 0xFFFFFFFFu;

// Bang: entry = sym | (len << 16); entry con: kSub | (offset) | (subBits << 16)
struct Table {
    uint32_t e[(1u << kRootBits) + 32768];
};

const uint16_t kLenBase[29] = {3, 4, 5, 6, 7, 8, 9, 10, 11, 13, 15, 17, 19, 23, 27, 31,
                               35, 43, 51, 59, 67, 83, 99, 115, 131, 163, 195, 227, 258};
const uint8_t kLenExtra[29] = {0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 2, 2, 2, 2, 3, 3, 3, 3, 4, 4, 4, 4, 5, 5, 5, 5, 0};
const uint16_t kDistBase[30] = {1, 2, 3, 4, 5, 7, 9, 13, 17, 25, 33, 49, 65, 97, 129, 193, 257, 385, 513, 769,
                                1025, 1537, 2049, 3073, 4097, 6145, 8193, 12289, 16385, 24577};
const uint8_t kDistExtra[30] = {0, 0, 0, 0, 1, 1, 2, 2, 3, 3, 4, 4, 5, 5, 6, 6, 7, 7, 8, 8, 9, 9, 10, 10, 11, 11, 12, 12, 13, 13};

inline uint32_t Rev(uint32_t c, int len) {
    uint32_t r = 0;
    for (int i = 0; i < len; ++i) { r = (r << 1) | (c & 1); c >>= 1; }
    return r;
}

// Dung bang tu do dai ma. allowIncomplete: cho ma khoang cach chi co 1 ma (deflate cho phep).
bool Build(Table& t, const uint8_t* lens, int n, bool allowIncomplete) {
    int count[16] = {0};
    for (int i = 0; i < n; ++i) count[lens[i]]++;
    count[0] = 0;
    int left = 1;
    for (int l = 1; l < 16; ++l) { left <<= 1; left -= count[l]; if (left < 0) return false; }  // qua tai
    int used = 0; for (int l = 1; l < 16; ++l) used += count[l];
    if (left > 0 && used != 0 && !(allowIncomplete && used == 1)) return false;   // ma khong day du (nhu zlib: chi cho 1 ma)
    uint32_t next[16] = {0};
    { uint32_t c = 0; for (int l = 1; l < 16; ++l) { c = (c + (l > 1 ? count[l - 1] : 0)) << 1; next[l] = c; } }
    const uint32_t rootSize = 1u << kRootBits;
    for (uint32_t i = 0; i < rootSize; ++i) t.e[i] = kBad;
    // do dai lon nhat theo tung o goc (cho ma > kRootBits)
    uint8_t maxLen[1u << kRootBits]; std::memset(maxLen, 0, sizeof(maxLen));
    uint32_t codes[320];
    { uint32_t nx[16]; std::memcpy(nx, next, sizeof(nx));
      for (int s = 0; s < n; ++s) { int l = lens[s]; if (!l) continue; codes[s] = Rev(nx[l]++, l);
        if (l > kRootBits) { uint32_t r = codes[s] & (rootSize - 1); if (l > maxLen[r]) maxLen[r] = (uint8_t)l; } } }
    uint32_t off = rootSize;
    for (uint32_t r = 0; r < rootSize; ++r) {
        if (!maxLen[r]) continue;
        int sb = maxLen[r] - kRootBits;
        t.e[r] = kSub | off | ((uint32_t)sb << 16);
        for (uint32_t k = 0; k < (1u << sb); ++k) t.e[off + k] = kBad;
        off += 1u << sb;
    }
    for (int s = 0; s < n; ++s) {
        int l = lens[s]; if (!l) continue;
        uint32_t c = codes[s];
        if (l <= kRootBits) {
            for (uint32_t k = c; k < rootSize; k += 1u << l) t.e[k] = (uint32_t)s | ((uint32_t)l << 16);
        } else {
            uint32_t r = t.e[c & (rootSize - 1)];
            uint32_t so = r & 0xFFFF, sb = (r >> 16) & 0x1F;
            int l2 = l - kRootBits;
            for (uint32_t k = c >> kRootBits; k < (1u << sb); k += 1u << l2) t.e[so + k] = (uint32_t)s | ((uint32_t)l2 << 16);
        }
    }
    return true;
}

struct Bits {
    const uint8_t* p; const uint8_t* end;
    uint64_t buf = 0; int cnt = 0; size_t over = 0;
    inline void Fill() {
        while (cnt <= 56) {
            if (p < end) buf |= (uint64_t)*p++ << cnt; else ++over;
            cnt += 8;
        }
    }
    inline uint32_t Peek(int n) { return (uint32_t)(buf & ((1ull << n) - 1)); }
    inline void Drop(int n) { buf >>= n; cnt -= n; }
    inline uint32_t Get(int n) { if (cnt < n) Fill(); uint32_t v = Peek(n); Drop(n); return v; }
};

inline int Decode(Bits& b, const Table& t) {
    if (b.cnt < 15) b.Fill();
    uint32_t e = t.e[b.Peek(kRootBits)];
    if (e == kBad) return -1;
    if (e & kSub) {
        uint32_t sb = (e >> 16) & 0x1F, so = e & 0xFFFF;
        uint32_t e2 = t.e[so + ((uint32_t)(b.buf >> kRootBits) & ((1u << sb) - 1))];
        if (e2 == kBad) return -1;
        b.Drop(kRootBits + (int)(e2 >> 16));
        return (int)(e2 & 0xFFFF);
    }
    b.Drop((int)(e >> 16));
    return (int)(e & 0xFFFF);
}

struct Tables { Table lit, dist; };

}  // namespace

bool InflateRaw(const uint8_t* src, size_t srcLen, uint8_t* dst, size_t dstLen, size_t* produced, size_t* consumed) {
    std::unique_ptr<Tables> T(new Tables);
    Bits b{src, src + srcLen};
    size_t o = 0;
    bool ok = false;
    int final = 0;
    static Table* fixedLit = nullptr; static Table* fixedDist = nullptr;
    static std::once_flag once;
    std::call_once(once, [] {
        uint8_t l[320];
        for (int i = 0; i < 144; ++i) l[i] = 8;
        for (int i = 144; i < 256; ++i) l[i] = 9;
        for (int i = 256; i < 280; ++i) l[i] = 7;
        for (int i = 280; i < 288; ++i) l[i] = 8;
        fixedLit = new Table; Build(*fixedLit, l, 288, true);
        for (int i = 0; i < 32; ++i) l[i] = 5;   // 32 ma nhu zlib (30, 31 khong hop le)
        fixedDist = new Table; Build(*fixedDist, l, 32, true);
    });
    do {
        final = (int)b.Get(1);
        int type = (int)b.Get(2);
        if (type == 0) {
            // can byte: bo bit le, doc LEN/NLEN
            int drop = b.cnt & 7; b.Drop(drop);
            uint32_t len = b.Get(16), nlen = b.Get(16);
            if ((len ^ 0xFFFF) != nlen) goto done;
            // lay byte con trong bit buffer truoc
            while (len && b.cnt >= 8) { if (o >= dstLen) goto done; dst[o++] = (uint8_t)b.Get(8); --len; }
            // tra lai byte doc thua (cnt luon chia het cho 8 o day)
            if (len) {
                if ((size_t)(b.end - b.p) < len || dstLen - o < len) goto done;
                std::memcpy(dst + o, b.p, len); b.p += len; o += len;
            }
            continue;
        }
        const Table* lt; const Table* dt;
        if (type == 1) { lt = fixedLit; dt = fixedDist; }
        else if (type == 2) {
            int hlit = (int)b.Get(5) + 257, hdist = (int)b.Get(5) + 1, hclen = (int)b.Get(4) + 4;
            static const uint8_t ord[19] = {16, 17, 18, 0, 8, 7, 9, 6, 10, 5, 11, 4, 12, 3, 13, 2, 14, 1, 15};
            uint8_t cl[19] = {0};
            for (int i = 0; i < hclen; ++i) cl[ord[i]] = (uint8_t)b.Get(3);
            if (!Build(T->lit, cl, 19, false)) goto done;
            uint8_t lens[320] = {0};
            int n = 0;
            while (n < hlit + hdist) {
                int s = Decode(b, T->lit);
                if (s < 0) goto done;
                if (s < 16) lens[n++] = (uint8_t)s;
                else {
                    int rep, v = 0;
                    if (s == 16) { if (!n) goto done; v = lens[n - 1]; rep = 3 + (int)b.Get(2); }
                    else if (s == 17) rep = 3 + (int)b.Get(3);
                    else rep = 11 + (int)b.Get(7);
                    if (n + rep > hlit + hdist) goto done;
                    while (rep--) lens[n++] = (uint8_t)v;
                }
            }
            if (lens[256] == 0) goto done;
            if (!Build(T->lit, lens, hlit, true)) goto done;
            if (!Build(T->dist, lens + hlit, hdist, true)) goto done;
            lt = &T->lit; dt = &T->dist;
        } else goto done;
        for (;;) {
            int s = Decode(b, *lt);
            if (s < 0) goto done;
            if (s < 256) { if (o >= dstLen) goto done; dst[o++] = (uint8_t)s; continue; }
            if (s == 256) break;
            s -= 257; if (s >= 29) goto done;
            uint32_t len = kLenBase[s] + b.Get(kLenExtra[s]);
            int d = Decode(b, *dt);
            if (d < 0 || d >= 30) goto done;
            uint32_t dist = kDistBase[d] + b.Get(kDistExtra[d]);
            if (dist > o || len > dstLen - o) goto done;
            uint8_t* q = dst + o; const uint8_t* r = q - dist;
            if (dist >= 8 && dstLen - o >= len + 8) {
                for (uint32_t k = 0; k < len; k += 8) std::memcpy(q + k, r + k, 8);
            } else {
                for (uint32_t k = 0; k < len; ++k) q[k] = r[k];
            }
            o += len;
        }
    } while (!final);
    ok = (o == dstLen) && b.over * 8 <= (size_t)b.cnt;   // khong duoc tieu byte "ao" sau het input
done:
    if (produced) *produced = o;
    if (consumed) { size_t inBuf = (size_t)b.cnt / 8; *consumed = (size_t)(b.p - src) + b.over - (inBuf < (size_t)(b.p - src) + b.over ? inBuf : 0); }
    return ok;
}

}  // namespace bspvfs
