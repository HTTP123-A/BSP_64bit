// bspvfs.h - doc archive cua Battlestations Pacific (MPAK, MPKG) va thu muc that,
// voi API tuong duong VfsManager cua exe (0xBDxxxx..0xBExxxx) va cache khoi.
// Build duoc x86 (DLL trong game) va x64 (cong cu, worker 64-bit). Chi dung Win32 + C++17.
//
// Dinh dang (giai tu exe, xem MOD\migrate\vfs\FORMAT.md):
//   MPAK: "MPAK" u32 s1 u32 s2 u16 nFiles u16 nDirs | "TOC\0" ban ghi file | "STOC" nhom ten | "RAWD" du lieu.
//         Muc nen = raw deflate (inflateInit2 -15). Mot muc co the co nhieu ban sao (offset) giong nhau.
//   MPKG: ca file XOR khoa 537 byte (exe VA 0xE144F0) + dao nguoc tung khoi 753 byte, ben trong la ZIP.
#pragma once
#include <cstdint>
#include <memory>
#include <mutex>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

namespace bspvfs {

// ---------------------------------------------------------------- tien ich
// Nhu 0xBEE690 (thuong hoa A-Z, '\\' -> '/', cat khoang trang hai dau); them: bo "./" va '/' dau.
std::string NormalizeName(std::string_view name);
bool InflateRaw(const uint8_t* src, size_t srcLen, uint8_t* dst, size_t dstLen,
                size_t* produced = nullptr, size_t* consumed = nullptr);   // raw deflate, true neu dung dstLen byte
uint32_t Crc32(const uint8_t* p, size_t n, uint32_t crc = 0);
// Khoa MPKG (537 byte) doc tu exe cua game (bsp.exe / battlestationspacific.exe da giai), VA mac dinh 0xE144F0.
bool LoadMpkgKeyFromExe(const std::wstring& exePath, std::vector<uint8_t>& key, uint32_t va = 0xE144F0);

// ---------------------------------------------------------------- file vat ly + cache khoi
// Doc theo offset (ReadFile + OVERLAPPED), an toan nhieu luong. Cache LRU cac khoi blockSize byte.
class BlockFile {
public:
    static std::shared_ptr<BlockFile> Open(const std::wstring& path, uint32_t blockSize = 64 * 1024,
                                           uint32_t maxBlocks = 64);
    // Nhan handle da mo san (vd ReOpenFile tu handle cua game, VFSHOOK replace 09/12): BlockFile so huu va dong no.
    // nullptr neu handle loi/khong lay duoc kich thuoc (khi do handle KHONG bi dong, nguoi goi tu dong).
    static std::shared_ptr<BlockFile> Adopt(void* handle, uint32_t blockSize = 64 * 1024, uint32_t maxBlocks = 64);
    // Nhu Adopt nhung KHONG so huu: khong dong handle (vd doc thang tren handle cua game; ReadFile theo offset se doi
    // con tro file cua handle do, nguoi goi tu lo - VFSHOOK replace dong bo lai truoc moi lan exe dung handle).
    static std::shared_ptr<BlockFile> Wrap(void* handle, uint32_t blockSize = 64 * 1024, uint32_t maxBlocks = 64);
    ~BlockFile();
    uint64_t Size() const { return size_; }
    const std::wstring& Path() const { return path_; }
    // Doc qua cache; tra ve so byte doc duoc.
    size_t Read(uint64_t offset, void* dst, size_t n);
    // Doc thang (khong qua cache) - dung cho doan lon, tranh day cache.
    size_t ReadDirect(uint64_t offset, void* dst, size_t n);
    struct Stats { uint64_t hits = 0, misses = 0, directReads = 0, bytesFromDisk = 0; };
    Stats GetStats() const;
private:
    BlockFile() = default;
    struct Block { uint64_t index; std::vector<uint8_t> data; uint32_t len; uint64_t stamp; };
    void* handle_ = nullptr;
    bool owns_ = true;
    std::wstring path_;
    uint64_t size_ = 0;
    uint32_t blockSize_ = 0, maxBlocks_ = 0;
    mutable std::mutex mu_;
    std::vector<Block> blocks_;
    std::unordered_map<uint64_t, size_t> map_;
    uint64_t clock_ = 0;
    size_t last_ = 0;   // khoi vua dung (doc tung dword lien tiep: khong can tra map)
    Stats stats_;
};

// ---------------------------------------------------------------- stream (giong vtable stream cua exe: Read/Seek/Tell/Size)
class Stream {
public:
    virtual ~Stream() = default;
    virtual size_t Read(void* dst, size_t n) = 0;
    virtual bool Seek(int64_t off, int origin) = 0;    // origin 0 = dau, 1 = hien tai, 2 = cuoi
    virtual uint64_t Tell() const = 0;
    virtual uint64_t Size() const = 0;
    // Con tro du lieu lien tuc neu stream nam trong bo nho (nhu BSP_MemoryStream_GetData), nguoc lai nullptr.
    virtual const uint8_t* Data() const { return nullptr; }
};
class MemoryStream : public Stream {
public:
    explicit MemoryStream(std::shared_ptr<const std::vector<uint8_t>> d) : d_(std::move(d)) {}
    size_t Read(void* dst, size_t n) override;
    bool Seek(int64_t off, int origin) override;
    uint64_t Tell() const override { return pos_; }
    uint64_t Size() const override { return d_->size(); }
    const uint8_t* Data() const override { return d_->data(); }
private:
    std::shared_ptr<const std::vector<uint8_t>> d_;
    uint64_t pos_ = 0;
};
// Mot doan [base, base+len) cua BlockFile, doc qua cache khoi (thay cho doc tung dword bang ReadFile).
class RangeStream : public Stream {
public:
    RangeStream(std::shared_ptr<BlockFile> f, uint64_t base, uint64_t len) : f_(std::move(f)), base_(base), len_(len) {}
    size_t Read(void* dst, size_t n) override;
    bool Seek(int64_t off, int origin) override;
    uint64_t Tell() const override { return pos_; }
    uint64_t Size() const override { return len_; }
private:
    std::shared_ptr<BlockFile> f_;
    uint64_t base_, len_, pos_ = 0;
};

// ---------------------------------------------------------------- archive
struct Entry {
    std::string name;                 // ten goc trong archive (giu hoa thuong)
    uint64_t offset = 0;              // offset du lieu (MPAK: ban sao dau tien)
    uint32_t packedSize = 0;          // so byte tren dia
    uint32_t size = 0;                // so byte sau giai nen
    bool compressed = false;
    uint32_t crc = 0;                 // chi MPKG (ZIP) co
    std::vector<uint64_t> copies;     // MPAK: moi offset (ban sao) theo thu tu trong TOC
};

class Archive {
public:
    enum class Kind { Mpak, Mpkg, Directory };
    virtual ~Archive() = default;
    virtual Kind GetKind() const = 0;
    const std::wstring& Path() const { return path_; }
    size_t Count() const { return entries_.size(); }
    const Entry& At(size_t i) const { return entries_[i]; }
    int Find(std::string_view name) const;                  // -1 neu khong co (khong phan biet hoa thuong)
    // Doc nguyen muc vao bo nho (giai nen neu can). Co cache theo byte (xem SetEntryCacheBudget).
    virtual bool ReadEntry(size_t i, std::vector<uint8_t>& out) = 0;
    std::unique_ptr<Stream> OpenEntry(size_t i);             // stream: muc nen -> bo nho; muc luu thang -> RangeStream
    // dir = tien to, ext = hau to, recursive = flags&0xFF. Voi MPAK theo dung 0xBEE340 (BSP_MpakProvider_AppendFilteredNames):
    // so PHAN BIET hoa thuong voi ten goc, dir la tien to chuoi (khong tu them '/'), khong de quy thi ten phai co '/' va
    // '/' cuoi nam khong qua vi tri dir.size(). MPKG / thu muc: khong phan biet hoa thuong, dir la thu muc (chua doi chieu exe).
    void Enumerate(std::string_view dir, std::string_view ext, bool recursive, std::vector<std::string>& out) const;
    void SetEntryCacheBudget(size_t bytes) { cacheBudget_ = bytes; }
protected:
    void Index();
    virtual std::unique_ptr<Stream> OpenStored(size_t i) = 0;
    bool CacheGet(size_t i, std::vector<uint8_t>& out);
    void CachePut(size_t i, const std::vector<uint8_t>& d);
    std::wstring path_;
    std::vector<Entry> entries_;
    std::unordered_map<std::string, int> index_;
    std::mutex cacheMu_;
    size_t cacheBudget_ = 0, cacheBytes_ = 0;
    uint64_t cacheClock_ = 0;
    struct CacheItem { std::shared_ptr<const std::vector<uint8_t>> d; uint64_t stamp; };
    std::unordered_map<size_t, CacheItem> cache_;
    friend class Vfs;
};

class MpakArchive : public Archive {
public:
    static std::unique_ptr<MpakArchive> Open(const std::wstring& path, std::string* err = nullptr,
                                             uint32_t blockSize = 64 * 1024, uint32_t maxBlocks = 64);
    Kind GetKind() const override { return Kind::Mpak; }
    bool ReadEntry(size_t i, std::vector<uint8_t>& out) override;
    bool ReadEntryCopy(size_t i, size_t copy, std::vector<uint8_t>& out);   // doc ban sao thu 'copy'
    // Nhom STOC: ten -> danh sach ten thanh vien (ten ngan / ten day du). BSP_MpakProvider_SelectMemberDirectory.
    struct Group { std::string name; std::vector<std::string> members; };
    const std::vector<Group>& Groups() const { return groups_; }
    const Group* FindGroupByMember(std::string_view member) const;
    BlockFile& File() { return *file_; }
    struct Header { uint32_t s1, s2; uint16_t files, dirs; uint64_t dataBase; };
    const Header& GetHeader() const { return hdr_; }
protected:
    std::unique_ptr<Stream> OpenStored(size_t i) override;
private:
    std::shared_ptr<BlockFile> file_;
    std::vector<Group> groups_;
    Header hdr_{};
};

class MpkgArchive : public Archive {
public:
    static std::unique_ptr<MpkgArchive> Open(const std::wstring& path, const std::vector<uint8_t>& key,
                                             std::string* err = nullptr);
    Kind GetKind() const override { return Kind::Mpkg; }
    bool ReadEntry(size_t i, std::vector<uint8_t>& out) override;
    const std::vector<uint8_t>& Decoded() const { return *decoded_; }
    static void Decode(const uint8_t* enc, size_t n, const std::vector<uint8_t>& key, uint8_t* out);
protected:
    std::unique_ptr<Stream> OpenStored(size_t i) override;
private:
    std::shared_ptr<std::vector<uint8_t>> decoded_;
};

// Thu muc that tren dia (BSP_VFS_MountSystemPath). Quet de liet ke; mo bang RangeStream co cache.
class DirectoryArchive : public Archive {
public:
    static std::unique_ptr<DirectoryArchive> Open(const std::wstring& root, std::string* err = nullptr);
    Kind GetKind() const override { return Kind::Directory; }
    bool ReadEntry(size_t i, std::vector<uint8_t>& out) override;
protected:
    std::unique_ptr<Stream> OpenStored(size_t i) override;
private:
    std::wstring root_;
};

// ---------------------------------------------------------------- VfsManager tuong duong
// Mount theo do uu tien giam dan (BSP_VFS_InsertMountDescendingPriority): cung ten thi mount uu tien cao hon thang,
// cung uu tien thi mount truoc thang. Ten khong phan biet hoa thuong.
class Vfs {
public:
    struct MountInfo { std::wstring path; int priority; Archive::Kind kind; size_t entries; std::string prefix; };
    // BSP_VFS_RegisterPrioritizedMount 0xBE1740 / BSP_VFS_MountSystemPath 0xBE1890 / MpakProviderFactory_Create 0xBB83A0
    // prefix = duong dan ao cua mount (0xBE1740; exe: "persistent_data"). Rong hoac "." = goc. Ten "prefix/x" moi toi mount nay.
    bool MountMpak(const std::wstring& path, int priority, std::string* err = nullptr, std::string_view prefix = {});
    bool MountMpkg(const std::wstring& path, const std::vector<uint8_t>& key, int priority, std::string* err = nullptr,
                   std::string_view prefix = {});
    bool MountDirectory(const std::wstring& path, int priority, std::string* err = nullptr, std::string_view prefix = {});
    size_t MountAllMpak(const std::wstring& dir, int priority);   // moi *.mpak trong cay thu muc
    bool Unmount(const std::wstring& path);                        // BSP_UnmountNativeVfsName 0xBE0750
    std::vector<MountInfo> Mounts() const;
    // BSP_VFS_AddAlias 0xBDF590 / ApplyFirstAlias 0xBDCA80: alias dau tien TRUNG CA TEN (sau chuan hoa) thay ten bang dich,
    // mot lan (khong noi chuoi). Exe chi ap khi MO (0xBDF310): Open / LoadWholeFile; Exists / Resolve / FileSize thi khong.
    void AddAlias(std::string_view from, std::string_view to);
    void ClearAliases();                                           // BSP_VFS_ClearAliases 0xBDF940

    // keep giu archive song khi luong khac Unmount trong luc dang dung Hit.
    struct Hit { Archive* archive = nullptr; int index = -1; std::shared_ptr<Archive> keep; };
    Hit Resolve(std::string_view name) const;                      // BSP_VFS_ResolveInMounts 0xBDD6E0
    bool Exists(std::string_view name) const { return Resolve(name).archive != nullptr; }   // 0xBDD440
    int64_t FileSize(std::string_view name) const;
    std::unique_ptr<Stream> Open(std::string_view name) const;    // BSP_VFS_OpenResource 0xBDF310
    bool LoadWholeFile(std::string_view name, std::vector<uint8_t>& out) const;   // 0xBDC8B0
    // BSP_VFS_EnumerateResources 0xBDD990: hop cac mount, ten khong trung (AppendUniqueName 0xBE0FC0).
    std::vector<std::string> Enumerate(std::string_view dir, std::string_view ext, bool recursive) const;
    void SetEntryCacheBudget(size_t bytes);
private:
    std::string ApplyAlias(std::string name) const;              // goi khi dang giu mu_
    Hit Lookup(std::string_view name, bool useAlias) const;
    struct Mount { std::shared_ptr<Archive> a; int priority; uint64_t seq; std::string prefix; };
    void Insert(std::unique_ptr<Archive> a, int priority, std::string_view prefix);
    mutable std::mutex mu_;
    std::vector<Mount> mounts_;          // da sap xep: priority giam, seq tang
    void RebuildIndex() const;           // ten chuan -> (mount, chi so) cua mount thang; dung lai khi doi mount
    struct Ref { uint32_t mount; int index; };
    mutable std::unordered_map<std::string, Ref> nameIndex_;
    mutable bool indexDirty_ = true;
    std::vector<std::pair<std::string, std::string>> aliases_;
    uint64_t seq_ = 0;
    size_t cacheBudget_ = 0;
};

}  // namespace bspvfs
