// archive.cpp - the container of quick / player / game: 64 KB blocks of zlib data with masked headers.
#include "save_files.h"
#include "save_common.h"
#include <zlib.h>   // compiled with Z_PREFIX
#include <algorithm>
#include <cstring>

namespace save {
namespace {

// The exe XORs the first 6 bytes of every block (length + zlib header) with these: write 0xBD4A70, read 0xBD3FBB
constexpr uint8_t kMask[6] = {0xC7, 0x04, 0x0F, 0x48, 0xFE, 0x4C};
constexpr size_t kMinFile = 6;            // 0xBD3EFA: a shorter file is an error for the exe
constexpr uint32_t kMaxBlocks = 0x10000;  // the exe fills every block but the last, so a real file has at most 1024

uint32_t Get32(const uint8_t* p) { return uint32_t(p[0]) | uint32_t(p[1]) << 8 | uint32_t(p[2]) << 16 | uint32_t(p[3]) << 24; }
void Put32(uint8_t* p, uint32_t v) { for (int i = 0; i < 4; ++i) p[i] = uint8_t(v >> (8 * i)); }

// 0xBD3F42..0xBD3F98: the first 4 characters decide between plain text and blocks
bool LooksPlain(const uint8_t* p) {
    for (const char* word : {"opti", "play", "bsp_", "save"}) {
        bool same = true;
        for (int i = 0; i < 4; ++i) {
            const uint8_t c = p[i] >= 'A' && p[i] <= 'Z' ? uint8_t(p[i] + 32) : p[i];
            same = same && c == uint8_t(word[i]);
        }
        if (same) return true;
    }
    return false;
}

bool DecodeBlocks(const uint8_t* p, size_t size, std::string& text, std::string& err, uint32_t& blocks) {
    std::vector<uint8_t> packed, plain(kBlockBytes);
    size_t pos = 0;
    while (pos < size) {
        if (size - pos < 6) return Fail(err, "cut inside a block header");
        uint8_t head[6];
        for (int i = 0; i < 6; ++i) head[i] = uint8_t(p[pos + i] ^ kMask[i]);
        const uint32_t length = Get32(head);
        pos += 4;
        if (length < 2 || length > size - pos) return Fail(err, "block length does not fit the file");
        if (++blocks > kMaxBlocks) return Fail(err, "too many blocks");
        packed.assign(p + pos, p + pos + length);
        packed[0] = head[4];
        packed[1] = head[5];
        pos += length;
        uLongf got = uLongf(plain.size());
        const int r = uncompress(plain.data(), &got, packed.data(), uLong(packed.size()));
        if (r == Z_MEM_ERROR) return Fail(err, "out of memory");
        if (r == Z_BUF_ERROR) return Fail(err, "a block is cut or holds more than 64 KB");
        if (r != Z_OK) return Fail(err, "damaged block");
        if (got > kMaxTextBytes - text.size()) return Fail(err, "text too big");
        text.append(reinterpret_cast<const char*>(plain.data()), got);
    }
    return true;
}

}  // namespace

bool DecodeArchive(const void* data, size_t size, std::string& text, std::string& err, ArchiveInfo* info) {
    text.clear();
    err.clear();
    if (info) *info = {};
    if (!data || size < kMinFile) return Fail(err, "shorter than 6 bytes");
    const auto* p = static_cast<const uint8_t*>(data);
    try {
        if (LooksPlain(p)) {
            if (size > kMaxTextBytes) return Fail(err, "text too big");
            text.assign(reinterpret_cast<const char*>(p), size);
            if (info) info->plain = true;
            return true;
        }
        uint32_t blocks = 0;
        if (DecodeBlocks(p, size, text, err, blocks)) {
            if (info) info->blocks = blocks;
            return true;
        }
    } catch (...) {
        Fail(err, "out of memory");
    }
    text.clear();
    return false;
}

bool EncodeArchive(std::string_view text, std::vector<uint8_t>& file, std::string& err) {
    file.clear();
    err.clear();
    if (text.size() > kMaxTextBytes) return Fail(err, "text too big");
    try {
        file.reserve(text.size() / 8 + 64);
        // an empty text gives an empty file, as in the exe, which does not read that again either
        for (size_t pos = 0; pos < text.size(); pos += kBlockBytes) {
            const size_t part = std::min(kBlockBytes, text.size() - pos);
            const size_t at = file.size();
            uLongf packed = compressBound(uLong(part));
            file.resize(at + 4 + packed);
            if (compress(&file[at + 4], &packed, reinterpret_cast<const Bytef*>(text.data() + pos), uLong(part)) != Z_OK) {
                file.clear();
                return Fail(err, "zlib could not compress a block");
            }
            file.resize(at + 4 + packed);
            Put32(&file[at], uint32_t(packed));
            for (int i = 0; i < 6; ++i) file[at + i] ^= kMask[i];
        }
        return true;
    } catch (...) {
        file.clear();
        return Fail(err, "out of memory");
    }
}

}  // namespace save
