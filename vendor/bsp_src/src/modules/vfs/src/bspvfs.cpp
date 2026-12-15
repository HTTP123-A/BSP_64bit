// bspvfs.cpp - MPAK / MPKG / thu muc + cache khoi + Vfs (tuong duong VfsManager cua exe).
#include "bspvfs.h"

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>

#include <algorithm>
#include <cstring>

namespace bspvfs {

// ================================================================ tien ich
std::string NormalizeName(std::string_view name) {
    std::string s(name);
    for (auto& c : s) {
        if (c == '\\') c = '/';
        else if (c >= 'A' && c <= 'Z') c = (char)(c - 'A' + 'a');
    }
    while (!s.empty() && s.back() == ' ') s.pop_back();       // 0xBEE690 cat khoang trang hai dau (chi ' ')
    s.erase(0, s.find_first_not_of(' ') == std::string::npos ? s.size() : s.find_first_not_of(' '));
    size_t i = 0;
    while (true) {
        if (s.compare(i, 2, "./") == 0) i += 2;
        else if (i < s.size() && s[i] == '/') i += 1;
        else break;
    }
    return s.substr(i);
}

uint32_t Crc32(const uint8_t* p, size_t n, uint32_t crc) {
    static uint32_t T[256];
    static std::once_flag once;
    std::call_once(once, [] {
        for (uint32_t i = 0; i < 256; ++i) {
            uint32_t c = i;
            for (int k = 0; k < 8; ++k) c = (c & 1) ? 0xEDB88320u ^ (c >> 1) : c >> 1;
            T[i] = c;
        }
    });
    crc = ~crc;
    for (size_t i = 0; i < n; ++i) crc = T[(crc ^ p[i]) & 0xFF] ^ (crc >> 8);
    return ~crc;
}

static std::wstring Widen(const std::string& s) {
    if (s.empty()) return {};
    int n = MultiByteToWideChar(CP_ACP, 0, s.data(), (int)s.size(), nullptr, 0);
    std::wstring w(n, L'\0');
    MultiByteToWideChar(CP_ACP, 0, s.data(), (int)s.size(), &w[0], n);
    return w;
}
static std::string Narrow(const std::wstring& w) {
    if (w.empty()) return {};
    int n = WideCharToMultiByte(CP_ACP, 0, w.data(), (int)w.size(), nullptr, 0, nullptr, nullptr);
    std::string s(n, '\0');
    WideCharToMultiByte(CP_ACP, 0, w.data(), (int)w.size(), &s[0], n, nullptr, nullptr);
    return s;
}
static inline uint16_t U16(const uint8_t* p) { return (uint16_t)(p[0] | (p[1] << 8)); }
static inline uint32_t U32(const uint8_t* p) { return (uint32_t)p[0] | ((uint32_t)p[1] << 8) | ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24); }

bool LoadMpkgKeyFromExe(const std::wstring& exePath, std::vector<uint8_t>& key, uint32_t va) {
    auto f = BlockFile::Open(exePath, 4096, 4);
    if (!f) return false;
    uint8_t h[0x400];
    if (f->ReadDirect(0, h, sizeof(h)) != sizeof(h) || h[0] != 'M' || h[1] != 'Z') return false;
    uint32_t pe = U32(h + 0x3C);
    if (pe + 0x200 > sizeof(h) || std::memcmp(h + pe, "PE\0\0", 4) != 0) return false;
    uint16_t nsec = U16(h + pe + 6), opt = U16(h + pe + 20);
    uint32_t base = U32(h + pe + 24 + 28);
    uint32_t rva = va - base;
    for (uint16_t i = 0; i < nsec; ++i) {
        const uint8_t* s = h + pe + 24 + opt + 40 * i;
        if ((size_t)(s - h) + 40 > sizeof(h)) return false;
        uint32_t vs = U32(s + 8), sva = U32(s + 12), rs = U32(s + 16), ro = U32(s + 20);
        if (rva >= sva && rva + 537 <= sva + std::max(vs, rs)) {
            key.resize(537);
            return f->ReadDirect(ro + (rva - sva), key.data(), 537) == 537;
        }
    }
    return false;
}

// ================================================================ BlockFile
std::shared_ptr<BlockFile> BlockFile::Open(const std::wstring& path, uint32_t blockSize, uint32_t maxBlocks) {
    HANDLE h = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING,
                           FILE_ATTRIBUTE_NORMAL | FILE_FLAG_RANDOM_ACCESS, nullptr);
    if (h == INVALID_HANDLE_VALUE) return nullptr;
    LARGE_INTEGER sz;
    if (!GetFileSizeEx(h, &sz)) { CloseHandle(h); return nullptr; }
    std::shared_ptr<BlockFile> f(new BlockFile());
    f->handle_ = h;
    f->path_ = path;
    f->size_ = (uint64_t)sz.QuadPart;
    f->blockSize_ = blockSize ? blockSize : 65536;
    f->maxBlocks_ = maxBlocks ? maxBlocks : 1;
    return f;
}
std::shared_ptr<BlockFile> BlockFile::Adopt(void* handle, uint32_t blockSize, uint32_t maxBlocks) {
    LARGE_INTEGER sz;
    if (!handle || handle == INVALID_HANDLE_VALUE || !GetFileSizeEx((HANDLE)handle, &sz)) return nullptr;
    std::shared_ptr<BlockFile> f(new BlockFile());
    f->handle_ = handle;
    f->size_ = (uint64_t)sz.QuadPart;
    f->blockSize_ = blockSize ? blockSize : 65536;
    f->maxBlocks_ = maxBlocks ? maxBlocks : 1;
    return f;
}
std::shared_ptr<BlockFile> BlockFile::Wrap(void* handle, uint32_t blockSize, uint32_t maxBlocks) {
    auto f = Adopt(handle, blockSize, maxBlocks);
    if (f) f->owns_ = false;
    return f;
}
BlockFile::~BlockFile() { if (handle_ && owns_) CloseHandle((HANDLE)handle_); }

size_t BlockFile::ReadDirect(uint64_t offset, void* dst, size_t n) {
    size_t done = 0;
    while (done < n && offset + done < size_) {
        OVERLAPPED ov{};
        uint64_t at = offset + done;
        ov.Offset = (DWORD)at;
        ov.OffsetHigh = (DWORD)(at >> 32);
        DWORD want = (DWORD)std::min<size_t>(n - done, 1u << 30), got = 0;
        if (!ReadFile((HANDLE)handle_, (uint8_t*)dst + done, want, &got, &ov) || got == 0) break;
        done += got;
    }
    std::lock_guard<std::mutex> g(mu_);
    stats_.directReads++;
    stats_.bytesFromDisk += done;
    return done;
}

size_t BlockFile::Read(uint64_t offset, void* dst, size_t n) {
    if (offset >= size_) return 0;
    if (n > size_ - offset) n = (size_t)(size_ - offset);
    // Doan lon (>= 2 khoi): doc thang, khong lam ban cache.
    if (n >= (size_t)blockSize_ * 2) return ReadDirect(offset, dst, n);
    uint8_t* out = (uint8_t*)dst;
    size_t done = 0;
    std::lock_guard<std::mutex> g(mu_);   // giu khoa ca luc doc dia: don gian, dung; tranh chap thap
    while (done < n) {
        const uint64_t at = offset + done;
        const uint64_t bi = at / blockSize_;
        const uint32_t bo = (uint32_t)(at % blockSize_);
        Block* b;
        auto it = map_.end();
        if (last_ < blocks_.size() && blocks_[last_].index == bi) {   // cung khoi voi lan truoc
            b = &blocks_[last_];
            stats_.hits++;
        } else if ((it = map_.find(bi)) != map_.end()) {
            b = &blocks_[it->second];
            last_ = it->second;
            stats_.hits++;
        } else {
            stats_.misses++;
            size_t slot;
            if (blocks_.size() < maxBlocks_) {
                blocks_.push_back(Block{});
                slot = blocks_.size() - 1;
                blocks_[slot].data.resize(blockSize_);
            } else {
                slot = 0;
                for (size_t k = 1; k < blocks_.size(); ++k)
                    if (blocks_[k].stamp < blocks_[slot].stamp) slot = k;
                map_.erase(blocks_[slot].index);
            }
            b = &blocks_[slot];
            OVERLAPPED ov{};
            const uint64_t pos = bi * blockSize_;
            ov.Offset = (DWORD)pos;
            ov.OffsetHigh = (DWORD)(pos >> 32);
            DWORD got = 0;
            if (!ReadFile((HANDLE)handle_, b->data.data(), blockSize_, &got, &ov)) {
                b->index = ~0ull;   // loi I/O (co the nhat thoi): KHONG nho khoi rong, lan sau doc lai; o nay bi thay truoc
                b->len = 0;
                b->stamp = 0;
                break;
            }
            stats_.bytesFromDisk += got;
            b->index = bi;
            b->len = got;
            map_[bi] = slot;
            last_ = slot;
        }
        b->stamp = ++clock_;
        if (bo >= b->len) break;
        const size_t take = std::min<size_t>(b->len - bo, n - done);
        std::memcpy(out + done, b->data.data() + bo, take);
        done += take;
    }
    return done;
}

BlockFile::Stats BlockFile::GetStats() const {
    std::lock_guard<std::mutex> g(mu_);
    return stats_;
}

// ================================================================ stream
static bool SeekCalc(uint64_t& pos, uint64_t size, int64_t off, int origin) {
    int64_t base = origin == 0 ? 0 : origin == 1 ? (int64_t)pos : (int64_t)size;
    int64_t np = base + off;
    if (np < 0 || (uint64_t)np > size) return false;
    pos = (uint64_t)np;
    return true;
}
size_t MemoryStream::Read(void* dst, size_t n) {
    size_t take = (size_t)std::min<uint64_t>(n, d_->size() - pos_);
    if (take) std::memcpy(dst, d_->data() + pos_, take);
    pos_ += take;
    return take;
}
bool MemoryStream::Seek(int64_t off, int origin) { return SeekCalc(pos_, d_->size(), off, origin); }
size_t RangeStream::Read(void* dst, size_t n) {
    size_t take = (size_t)std::min<uint64_t>(n, len_ - pos_);
    size_t got = take ? f_->Read(base_ + pos_, dst, take) : 0;
    pos_ += got;
    return got;
}
bool RangeStream::Seek(int64_t off, int origin) { return SeekCalc(pos_, len_, off, origin); }

// ================================================================ Archive chung
void Archive::Index() {
    index_.clear();
    index_.reserve(entries_.size() * 2);
    for (size_t i = 0; i < entries_.size(); ++i)
        index_.emplace(NormalizeName(entries_[i].name), (int)i);   // trung ten: giu cai dau (nhu FindFileIndex 0xBB4A60)
}
int Archive::Find(std::string_view name) const {
    auto it = index_.find(NormalizeName(name));
    return it == index_.end() ? -1 : it->second;
}
void Archive::Enumerate(std::string_view dir, std::string_view ext, bool recursive, std::vector<std::string>& out) const {
    if (GetKind() == Kind::Mpak) {   // dung 0xBEE340: so tho, phan biet hoa thuong
        for (auto& en : entries_) {
            const std::string_view n = en.name;
            if (n.empty() || n.compare(0, dir.size(), dir) != 0) continue;
            if (!recursive) {
                const size_t slash = n.rfind('/');
                if (slash == std::string_view::npos || slash > dir.size()) continue;
            }
            if (n.size() < ext.size() || n.compare(n.size() - ext.size(), ext.size(), ext) != 0) continue;
            out.push_back(en.name);
        }
        return;
    }
    std::string d = NormalizeName(dir), e = NormalizeName(ext);
    if (!d.empty() && d.back() != '/') d += '/';
    for (auto& en : entries_) {
        std::string n = NormalizeName(en.name);
        if (n.compare(0, d.size(), d) != 0) continue;
        if (!recursive && n.find('/', d.size()) != std::string::npos) continue;
        if (n.size() < e.size() || n.compare(n.size() - e.size(), e.size(), e) != 0) continue;
        out.push_back(en.name);
    }
}
bool Archive::CacheGet(size_t i, std::vector<uint8_t>& out) {
    if (!cacheBudget_) return false;
    std::lock_guard<std::mutex> g(cacheMu_);
    auto it = cache_.find(i);
    if (it == cache_.end()) return false;
    it->second.stamp = ++cacheClock_;
    out = *it->second.d;
    return true;
}
void Archive::CachePut(size_t i, const std::vector<uint8_t>& d) {
    if (!cacheBudget_ || d.size() > cacheBudget_ / 4) return;
    std::lock_guard<std::mutex> g(cacheMu_);
    if (cache_.count(i)) return;
    while (cacheBytes_ + d.size() > cacheBudget_ && !cache_.empty()) {
        auto old = cache_.begin();
        for (auto it = cache_.begin(); it != cache_.end(); ++it)
            if (it->second.stamp < old->second.stamp) old = it;
        cacheBytes_ -= old->second.d->size();
        cache_.erase(old);
    }
    cache_[i] = CacheItem{std::make_shared<const std::vector<uint8_t>>(d), ++cacheClock_};
    cacheBytes_ += d.size();
}
std::unique_ptr<Stream> Archive::OpenEntry(size_t i) {
    if (i >= entries_.size()) return nullptr;
    if (!entries_[i].compressed) {
        auto s = OpenStored(i);
        if (s) return s;
    }
    auto d = std::make_shared<std::vector<uint8_t>>();
    if (!ReadEntry(i, *d)) return nullptr;
    return std::make_unique<MemoryStream>(std::move(d));
}

// ================================================================ MPAK
std::unique_ptr<MpakArchive> MpakArchive::Open(const std::wstring& path, std::string* err, uint32_t blockSize, uint32_t maxBlocks) {
    auto fail = [&](const char* m) { if (err) *err = m; return std::unique_ptr<MpakArchive>(); };
    auto f = BlockFile::Open(path, blockSize, maxBlocks);
    if (!f) return fail("khong mo duoc file");
    uint8_t h[16];
    if (f->ReadDirect(0, h, 16) != 16 || std::memcmp(h, "MPAK", 4) != 0) return fail("thieu 'MPAK'");
    std::unique_ptr<MpakArchive> a(new MpakArchive());
    a->path_ = path;
    a->file_ = f;
    a->hdr_.s1 = U32(h + 4);
    a->hdr_.s2 = U32(h + 8);
    a->hdr_.files = U16(h + 12);
    a->hdr_.dirs = U16(h + 14);
    const uint64_t dbytes = (uint64_t)a->hdr_.s1 + a->hdr_.s2;
    a->hdr_.dataBase = dbytes + 16;   // offset trong TOC + (s1+s2+0x10), nhu LoadDirectory 0xBB7C50
    if (dbytes + 20 > f->Size()) return fail("TOC vuot qua file");
    std::vector<uint8_t> toc((size_t)dbytes + 4);
    if (f->ReadDirect(16, toc.data(), toc.size()) != toc.size()) return fail("doc TOC loi");
    if (std::memcmp(toc.data(), "TOC\0", 4) != 0) return fail("thieu 'TOC'");
    size_t c = 4;
    const size_t n = toc.size();
    auto need = [&](size_t k) { return c + k <= n; };
    a->entries_.reserve(a->hdr_.files);
    for (uint32_t i = 0; i < a->hdr_.files; ++i) {
        if (!need(12)) return fail("ban ghi file bi cat");
        // u16 = do dai phan dau ban ghi (exe bo qua), u32 packed, u32 size, u8 nen, u8 len ten
        Entry e;
        e.packedSize = U32(&toc[c + 2]);
        e.size = U32(&toc[c + 6]);
        e.compressed = toc[c + 10] != 0;
        uint8_t nl = toc[c + 11];
        c += 12;
        if (!need((size_t)nl + 1 + 2)) return fail("ten file bi cat");
        e.name.assign((const char*)&toc[c], nl);
        c += (size_t)nl + 1;
        uint16_t noff = U16(&toc[c]);
        c += 2;
        if (!need((size_t)noff * 4)) return fail("bang offset bi cat");
        for (uint16_t k = 0; k < noff; ++k) e.copies.push_back(U32(&toc[c + 4 * k]) + a->hdr_.dataBase);
        c += (size_t)noff * 4;
        if (e.copies.empty()) return fail("muc khong co offset");
        e.offset = e.copies[0];
        if (!e.compressed) e.packedSize = e.size;   // muc luu thang: exe chep 'size' byte
        for (auto o : e.copies)
            if (o + e.packedSize > f->Size()) return fail("du lieu vuot qua file");
        a->entries_.push_back(std::move(e));
    }
    if (!need(4) || std::memcmp(&toc[c], "STOC", 4) != 0) return fail("thieu 'STOC'");
    c += 4;
    for (uint32_t i = 0; i < a->hdr_.dirs; ++i) {
        Group g;
        if (!need(1)) return fail("STOC bi cat");
        uint8_t nl = toc[c];
        if (!need((size_t)nl + 4)) return fail("STOC bi cat");
        g.name.assign((const char*)&toc[c + 1], nl);
        c += (size_t)nl + 2;
        uint16_t m = U16(&toc[c]);
        c += 2;
        for (uint16_t k = 0; k < m; ++k) {
            if (!need(1)) return fail("STOC bi cat");
            uint8_t l2 = toc[c];
            if (!need((size_t)l2 + 2)) return fail("STOC bi cat");
            g.members.emplace_back((const char*)&toc[c + 1], l2);
            c += (size_t)l2 + 2;
        }
        a->groups_.push_back(std::move(g));
    }
    if (!need(4) || std::memcmp(&toc[c], "RAWD", 4) != 0) return fail("thieu 'RAWD'");
    a->Index();
    return a;
}

const MpakArchive::Group* MpakArchive::FindGroupByMember(std::string_view member) const {
    std::string m = NormalizeName(member);
    for (auto& g : groups_)
        for (auto& x : g.members)
            if (NormalizeName(x) == m) return &g;
    return nullptr;
}

bool MpakArchive::ReadEntryCopy(size_t i, size_t copy, std::vector<uint8_t>& out) {
    if (i >= entries_.size()) return false;
    const Entry& e = entries_[i];
    if (copy >= e.copies.size()) return false;
    uint64_t at = e.copies[copy];
    if (!e.compressed) {
        out.resize(e.size);
        return file_->Read(at, out.data(), e.size) == e.size;
    }
    std::vector<uint8_t> src(e.packedSize);
    if (file_->Read(at, src.data(), src.size()) != src.size()) return false;
    out.resize(e.size);
    return InflateRaw(src.data(), src.size(), out.data(), out.size());
}

bool MpakArchive::ReadEntry(size_t i, std::vector<uint8_t>& out) {
    if (i >= entries_.size()) return false;
    if (CacheGet(i, out)) return true;
    if (!ReadEntryCopy(i, 0, out)) return false;
    CachePut(i, out);
    return true;
}

std::unique_ptr<Stream> MpakArchive::OpenStored(size_t i) {
    const Entry& e = entries_[i];
    return std::make_unique<RangeStream>(file_, e.offset, e.size);
}

// ================================================================ MPKG
void MpkgArchive::Decode(const uint8_t* enc, size_t n, const std::vector<uint8_t>& key, uint8_t* out) {
    // BSP_MPKG_OpenDecodedArchive 0xBB9920: dao tung khoi 753 byte, khoi cuoi dai n%753; XOR khoa[src%537].
    const size_t B = 753, K = key.size();
    const size_t finalBlock = n / B;
    for (size_t blk = 0; blk * B < n; ++blk) {
        size_t bl = blk == finalBlock ? n % B : B;
        size_t start = blk * B;
        for (size_t j = 0; j < bl; ++j) {
            size_t idx = start + j;
            size_t src = start + bl - 1 - (idx % bl);   // exe dung chi so toan cuc % bl, ca o khoi cuoi
            out[idx] = enc[src] ^ key[src % K];
        }
    }
}

std::unique_ptr<MpkgArchive> MpkgArchive::Open(const std::wstring& path, const std::vector<uint8_t>& key, std::string* err) {
    auto fail = [&](const char* m) { if (err) *err = m; return std::unique_ptr<MpkgArchive>(); };
    if (key.size() != 537) return fail("khoa phai 537 byte");
    auto f = BlockFile::Open(path, 65536, 2);
    if (!f) return fail("khong mo duoc file");
    if (f->Size() == 0 || f->Size() > 0x7FFFFFFF) return fail("kich thuoc sai");
    std::vector<uint8_t> enc((size_t)f->Size());
    if (f->ReadDirect(0, enc.data(), enc.size()) != enc.size()) return fail("doc loi");
    std::unique_ptr<MpkgArchive> a(new MpkgArchive());
    a->path_ = path;
    a->decoded_ = std::make_shared<std::vector<uint8_t>>(enc.size());
    Decode(enc.data(), enc.size(), key, a->decoded_->data());
    const uint8_t* b = a->decoded_->data();
    const size_t len = enc.size();
    // BSP_MPKG_FindEndOfCentralDirectory 0xBB87A0
    size_t end = (size_t)-1;
    for (size_t dist = 4; dist < std::min<size_t>(len, 0xFFFF); ++dist) {
        size_t o = len - dist;
        if (b[o] == 'P' && b[o + 1] == 'K' && b[o + 2] == 5 && b[o + 3] == 6) { end = o; break; }
    }
    if (end == (size_t)-1 || end + 22 > len) return fail("khong thay EOCD");
    uint16_t cnt = U16(b + end + 10);
    uint32_t dsz = U32(b + end + 12), doff = U32(b + end + 16);
    if ((uint64_t)doff + dsz > end) return fail("central directory sai");
    uint32_t prefix = (uint32_t)(end - doff - dsz);
    size_t c = doff;
    for (uint32_t i = 0; i < cnt; ++i) {
        if (c + 46 > len || U32(b + c) != 0x02014B50) return fail("ban ghi central sai");
        Entry e;
        uint16_t method = U16(b + c + 10);
        e.crc = U32(b + c + 16);
        e.packedSize = U32(b + c + 20);
        e.size = U32(b + c + 24);
        uint16_t nl = U16(b + c + 28), el = U16(b + c + 30), cl = U16(b + c + 32);
        uint32_t lo = prefix + U32(b + c + 42);
        if (c + 46 + nl + el + cl > len) return fail("ten vuot qua file");
        e.name.assign((const char*)b + c + 46, nl);
        c += 46 + (size_t)nl + el + cl;
        if ((uint64_t)lo + 30 > len) return fail("local header vuot qua file");
        e.offset = (uint64_t)lo + 30 + U16(b + lo + 26) + U16(b + lo + 28);   // ResolveEntryDataOffset 0xBB8A90
        e.compressed = method != 0;
        if (method != 0 && method != 8) return fail("phuong thuc nen la");
        uint32_t span = e.compressed ? e.packedSize : e.size;
        if (e.offset + span > len) return fail("du lieu vuot qua file");
        e.copies.push_back(e.offset);
        a->entries_.push_back(std::move(e));
    }
    a->Index();
    return a;
}

bool MpkgArchive::ReadEntry(size_t i, std::vector<uint8_t>& out) {
    if (i >= entries_.size()) return false;
    const Entry& e = entries_[i];
    const uint8_t* src = decoded_->data() + e.offset;
    out.resize(e.size);
    if (!e.compressed) {
        // Ghi chu: exe voi muc luu thang > 0x40000 mo lai file GOC (chua giai ma) - bsp.mpkg khong co muc nao nhu vay.
        if (e.size) std::memcpy(out.data(), src, e.size);
        return true;
    }
    return InflateRaw(src, e.packedSize, out.data(), out.size());
}

std::unique_ptr<Stream> MpkgArchive::OpenStored(size_t i) {
    const Entry& e = entries_[i];
    auto d = std::make_shared<std::vector<uint8_t>>(decoded_->begin() + (size_t)e.offset,
                                                    decoded_->begin() + (size_t)e.offset + e.size);
    return std::make_unique<MemoryStream>(std::move(d));
}

// ================================================================ thu muc
static void ScanDir(const std::wstring& root, const std::wstring& rel, std::vector<Entry>& out) {
    WIN32_FIND_DATAW fd;
    const std::wstring base = root + (!root.empty() && root.back() == L'\\' ? L"" : L"\\");
    std::wstring pat = base + (rel.empty() ? L"" : rel + L"\\") + L"*";
    HANDLE h = FindFirstFileW(pat.c_str(), &fd);
    if (h == INVALID_HANDLE_VALUE) return;
    do {
        std::wstring n = fd.cFileName;
        if (n == L"." || n == L"..") continue;
        std::wstring r = rel.empty() ? n : rel + L"\\" + n;
        if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
            if (!(fd.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT)) ScanDir(root, r, out);
        } else {
            Entry e;
            std::string s = Narrow(r);
            for (auto& ch : s) if (ch == '\\') ch = '/';
            e.name = s;
            uint64_t sz = ((uint64_t)fd.nFileSizeHigh << 32) | fd.nFileSizeLow;
            e.size = e.packedSize = sz > 0xFFFFFFFFull ? 0xFFFFFFFFu : (uint32_t)sz;
            out.push_back(std::move(e));
        }
    } while (FindNextFileW(h, &fd));
    FindClose(h);
}

std::unique_ptr<DirectoryArchive> DirectoryArchive::Open(const std::wstring& root, std::string* err) {
    DWORD at = GetFileAttributesW(root.c_str());
    if (at == INVALID_FILE_ATTRIBUTES || !(at & FILE_ATTRIBUTE_DIRECTORY)) {
        if (err) *err = "khong phai thu muc";
        return nullptr;
    }
    std::unique_ptr<DirectoryArchive> a(new DirectoryArchive());
    a->root_ = root;
    a->path_ = root;
    ScanDir(root, L"", a->entries_);
    a->Index();
    return a;
}

// Ten muc dung '/'; doi thanh '\\' vi voi goc dang "\\?\" Windows khong tu doi (moi file duoi goc khong mo duoc).
static std::wstring JoinEntry(const std::wstring& root, const std::string& name) {
    std::wstring rel = Widen(name);
    for (auto& ch : rel) if (ch == L'/') ch = L'\\';
    return root + (!root.empty() && root.back() == L'\\' ? L"" : L"\\") + rel;
}

bool DirectoryArchive::ReadEntry(size_t i, std::vector<uint8_t>& out) {
    if (i >= entries_.size()) return false;
    auto f = BlockFile::Open(JoinEntry(root_, entries_[i].name), 65536, 1);
    if (!f) return false;
    out.resize((size_t)f->Size());
    return f->ReadDirect(0, out.data(), out.size()) == out.size();
}

std::unique_ptr<Stream> DirectoryArchive::OpenStored(size_t i) {
    auto f = BlockFile::Open(JoinEntry(root_, entries_[i].name), 65536, 4);
    if (!f) return nullptr;
    uint64_t sz = f->Size();
    return std::make_unique<RangeStream>(std::move(f), 0, sz);
}

// ================================================================ Vfs
// 0xBE1740: duong dan ao cua mount, bo '/' cuoi; "." = goc.
static std::string MountPrefix(std::string_view prefix) {
    std::string p = NormalizeName(prefix);
    while (!p.empty() && p.back() == '/') p.pop_back();
    return p == "." ? std::string() : p;
}
void Vfs::Insert(std::unique_ptr<Archive> a, int priority, std::string_view prefix) {
    std::lock_guard<std::mutex> g(mu_);
    if (cacheBudget_) a->SetEntryCacheBudget(cacheBudget_);
    Mount m{std::move(a), priority, ++seq_, MountPrefix(prefix)};
    // 0xBE1330: re trai chi khi uu tien moi LON HON -> cung uu tien thi mount truoc dung truoc.
    auto pos = std::find_if(mounts_.begin(), mounts_.end(), [&](const Mount& x) { return x.priority < priority; });
    mounts_.insert(pos, std::move(m));
    indexDirty_ = true;
}
bool Vfs::MountMpak(const std::wstring& path, int priority, std::string* err, std::string_view prefix) {
    auto a = MpakArchive::Open(path, err);
    if (!a) return false;
    Insert(std::move(a), priority, prefix);
    return true;
}
bool Vfs::MountMpkg(const std::wstring& path, const std::vector<uint8_t>& key, int priority, std::string* err,
                    std::string_view prefix) {
    auto a = MpkgArchive::Open(path, key, err);
    if (!a) return false;
    Insert(std::move(a), priority, prefix);
    return true;
}
bool Vfs::MountDirectory(const std::wstring& path, int priority, std::string* err, std::string_view prefix) {
    auto a = DirectoryArchive::Open(path, err);
    if (!a) return false;
    Insert(std::move(a), priority, prefix);
    return true;
}
size_t Vfs::MountAllMpak(const std::wstring& dir, int priority) {
    size_t n = 0;
    std::vector<Entry> files;
    ScanDir(dir, L"", files);
    std::sort(files.begin(), files.end(), [](const Entry& a, const Entry& b) { return a.name < b.name; });
    for (auto& f : files) {
        std::string ln = NormalizeName(f.name);
        if (ln.size() > 5 && ln.compare(ln.size() - 5, 5, ".mpak") == 0) {
            std::wstring p = dir + L"\\" + Widen(f.name);
            for (auto& ch : p) if (ch == L'/') ch = L'\\';
            if (MountMpak(p, priority)) ++n;
        }
    }
    return n;
}
bool Vfs::Unmount(const std::wstring& path) {
    std::lock_guard<std::mutex> g(mu_);
    for (auto it = mounts_.begin(); it != mounts_.end(); ++it)
        if (_wcsicmp(it->a->Path().c_str(), path.c_str()) == 0) { mounts_.erase(it); indexDirty_ = true; return true; }
    return false;
}
std::vector<Vfs::MountInfo> Vfs::Mounts() const {
    std::lock_guard<std::mutex> g(mu_);
    std::vector<MountInfo> r;
    for (auto& m : mounts_) r.push_back({m.a->Path(), m.priority, m.a->GetKind(), m.a->Count(), m.prefix});
    return r;
}
void Vfs::AddAlias(std::string_view from, std::string_view to) {
    std::lock_guard<std::mutex> g(mu_);
    aliases_.emplace_back(NormalizeName(from), NormalizeName(to));
}
void Vfs::ClearAliases() {
    std::lock_guard<std::mutex> g(mu_);
    aliases_.clear();
}
std::string Vfs::ApplyAlias(std::string name) const {
    for (auto& a : aliases_)
        if (a.first == name) return a.second;   // 0xBDCA80: cung do dai + _stricmp, dung o alias dau tien
    return name;
}
void Vfs::RebuildIndex() const {
    nameIndex_.clear();
    size_t total = 0;
    for (auto& m : mounts_) total += m.a->Count();
    nameIndex_.reserve(total);
    for (size_t k = 0; k < mounts_.size(); ++k) {   // thu tu uu tien: emplace giu ban ghi dau tien = mount thang
        const Mount& m = mounts_[k];
        for (auto& kv : m.a->index_)
            nameIndex_.emplace(m.prefix.empty() ? kv.first : m.prefix + '/' + kv.first, Ref{(uint32_t)k, kv.second});
    }
    indexDirty_ = false;
}
Vfs::Hit Vfs::Lookup(std::string_view name, bool useAlias) const {
    std::string n = NormalizeName(name);
    std::lock_guard<std::mutex> g(mu_);
    if (indexDirty_) RebuildIndex();
    if (useAlias) n = ApplyAlias(std::move(n));
    auto it = nameIndex_.find(n);
    if (it == nameIndex_.end()) return Hit{};
    const std::shared_ptr<Archive>& a = mounts_[it->second.mount].a;
    return Hit{a.get(), it->second.index, a};
}
Vfs::Hit Vfs::Resolve(std::string_view name) const { return Lookup(name, false); }
int64_t Vfs::FileSize(std::string_view name) const {
    Hit h = Resolve(name);
    return h.archive ? (int64_t)h.archive->At(h.index).size : -1;
}
std::unique_ptr<Stream> Vfs::Open(std::string_view name) const {
    Hit h = Lookup(name, true);
    return h.archive ? h.archive->OpenEntry((size_t)h.index) : nullptr;
}
bool Vfs::LoadWholeFile(std::string_view name, std::vector<uint8_t>& out) const {
    Hit h = Lookup(name, true);
    return h.archive && h.archive->ReadEntry((size_t)h.index, out);
}
std::vector<std::string> Vfs::Enumerate(std::string_view dir, std::string_view ext, bool recursive) const {
    std::lock_guard<std::mutex> g(mu_);
    std::vector<std::string> all, r;
    std::unordered_map<std::string, bool> seen;
    for (auto& m : mounts_) {
        std::string_view sub = dir;
        if (!m.prefix.empty()) {   // 0xBDD0A0: chi mount co "prefix/" dung truoc dir, provider nhan phan con lai
            const size_t k = m.prefix.size();
            if (dir.size() <= k || NormalizeName(dir.substr(0, k)) != m.prefix || (dir[k] != '/' && dir[k] != '\\')) continue;
            sub = dir.substr(k + 1);
        }
        all.clear();
        m.a->Enumerate(sub, ext, recursive, all);
        for (auto& s : all)
            if (seen.emplace(NormalizeName(s), true).second) r.push_back(s);
    }
    return r;
}
void Vfs::SetEntryCacheBudget(size_t bytes) {
    std::lock_guard<std::mutex> g(mu_);
    cacheBudget_ = bytes;
    for (auto& m : mounts_) m.a->SetEntryCacheBudget(bytes);
}

}  // namespace bspvfs
