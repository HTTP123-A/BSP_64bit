// rt_cover.h - which bytes of a mirrored DYNAMIC buffer are real (B20.10 review item 10). The mirror (Res::cpu) starts zero-filled; one bit
// per 256-byte block (Res::rtCov) is set by OP_UPLOAD_BUF once the block was written. No bits = a static buffer, whole from creation.
// Used by bsp_r4host_rt.inl (rtg::snap); tested by rt_cover_check.py together with the marking code of bsp_r4host.cpp.
#pragma once
#include <cstddef>
#include <cstdint>
#include <vector>
namespace rtcover {
// every block of [off, off + len) was written
inline bool covered(const std::vector<uint64_t>& cov, size_t off, size_t len) {
    if (cov.empty()) return true;
    if (!len) return false;
    for (size_t k = off / 256, e = (off + len - 1) / 256; k <= e; k++) if (k / 64 >= cov.size() || !(cov[k / 64] >> (k % 64) & 1)) return false;
    return true;
}
// the part of [off, off + len) inside a buffer of `size` bytes was written. The part past the end is not judged here: the decode's own range
// checks reject it ("ib-range", "skin-bones", ...). Nothing inside: true, for the same reason.
inline bool ready(const std::vector<uint64_t>& cov, size_t size, size_t off, size_t len) {
    if (cov.empty() || !len || off >= size) return true;
    return covered(cov, off, len < size - off ? len : size - off);
}
}  // namespace rtcover
