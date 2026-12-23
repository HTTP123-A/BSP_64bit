// bik_file.h - the container of a Bink film (BIKf..i, k): head, frame table, packets. Ours; decoding is in bink64.dll.
// Windows: a HANDLE and ReadFile at an offset; Linux (linux_p P4): a file descriptor and pread. FileHandle / kNoFile / file_open name both.
#pragma once
#ifdef _WIN32
#include <windows.h>
#else
#include <fcntl.h>
#include <unistd.h>
#endif
#include <cstdint>
#include <cstring>
#include <vector>
namespace films {
#ifdef _WIN32
using FileHandle = HANDLE;
inline const FileHandle kNoFile = INVALID_HANDLE_VALUE;
static inline FileHandle file_open(const char* path) { return CreateFileA(path, GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING, 0, nullptr); }
static inline void file_close(FileHandle f) { CloseHandle(f); }
static inline bool file_read_at(FileHandle f, uint64_t pos, void* d, uint32_t n) { OVERLAPPED o{}; o.Offset = (DWORD)pos; o.OffsetHigh = (DWORD)(pos >> 32); DWORD k = 0; return ReadFile(f, d, n, &k, &o) && k == n; }
#else
using FileHandle = int;
constexpr FileHandle kNoFile = -1;
static inline FileHandle file_open(const char* path) { return ::open(path, O_RDONLY | O_CLOEXEC); }
static inline void file_close(FileHandle f) { ::close(f); }
static inline bool file_read_at(FileHandle f, uint64_t pos, void* d, uint32_t n) { uint32_t k = 0; while (k < n) { const ssize_t r = ::pread(f, (char*)d + k, n - k, (off_t)(pos + k)); if (r <= 0) return false; k += (uint32_t)r; } return true; }
#endif
struct BikTrack { uint32_t rate, flags, id, maxOut; bool dct() const { return flags & 0x1000; } int channels() const { return flags & 0x2000 ? 2 : 1; } };
struct BikPacket { const uint8_t* p; uint32_t size; };                                   // followed by at least 64 readable bytes
struct BikFile {
    FileHandle f = kNoFile; uint32_t tag = 0, frames = 0, width = 0, height = 0, rate = 0, rateDiv = 0, flags = 0, largest = 0; std::vector<BikTrack> tracks; std::vector<uint32_t> at;   // at[n]: offset of frame n (0-based), bit 0 = key frame
    std::vector<uint8_t> buf; std::vector<BikPacket> sound; BikPacket picture{};
    ~BikFile() { if (f != kNoFile) file_close(f); }
    bool get(uint64_t pos, void* d, uint32_t n) { return file_read_at(f, pos, d, n); }
    bool open(FileHandle file) {   // owns the handle from now on
        f = file; uint32_t h[11]; if (!get(0, h, 44) || (h[0] & 0xFFFFFF) != 0x4B4942) return false; tag = h[0]; frames = h[2]; largest = h[3]; width = h[5]; height = h[6]; rate = h[7]; rateDiv = h[8]; flags = h[9]; const uint32_t n = h[10]; const uint64_t size = (uint64_t)h[1] + 8;
        if (!frames || frames > 1000000 || !width || !height || width > 7680 || height > 4800 || !rate || !rateDiv || n > 256 ) return false;   // a file that was cut short is opened, as by Bink; the missing pictures stay away
        uint64_t pos = 44 + ((tag >> 24) == 'k' ? 4 : 0); std::vector<uint32_t> a(n * 3); if (n && !get(pos, a.data(), n * 12)) return false; for (uint32_t i = 0; i < n; ++i) tracks.push_back({a[n + i] & 0xFFFF, a[n + i] >> 16, a[2 * n + i], a[i]}); pos += n * 12;
        at.resize(frames + 1); if (!get(pos, at.data(), (frames + 1) * 4)) return false; at[frames] = (uint32_t)size; for (uint32_t i = 0; i < frames; ++i) if ((at[i] & ~1u) >= (at[i + 1] & ~1u) || (at[i + 1] & ~1u) > size) return false; return true;
    }
    bool key(uint32_t n) const { return n == 0 || at[n] & 1; }
    bool read(uint32_t n) {     // frame n (0-based) -> sound[], picture
        const uint32_t a = at[n] & ~1u, size = (at[n + 1] & ~1u) - a; buf.resize(size + 64); memset(&buf[size], 0, 64); if (!get(a, buf.data(), size)) return false; uint32_t p = 0; sound.clear();
        for (size_t i = 0; i < tracks.size(); ++i) { uint32_t k; if (p + 4 > size) return false; memcpy(&k, &buf[p], 4); p += 4; if (k > size - p) return false; sound.push_back({&buf[p], k}); p += k; }   // a sound packet: u32 bytes of 16-bit samples it makes, then the bits
        picture = {&buf[p], size - p}; return true;
    }
};
}
