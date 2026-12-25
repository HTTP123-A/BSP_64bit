// file_posix.cpp - see file_posix.h. The first part (paths, case-blind folder lists, patterns) is plain C++20 and std::filesystem;
// the POSIX part at the end is Linux only.
#include "file_posix.h"
#include <algorithm>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <system_error>
#ifndef _WIN32
#include <cerrno>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/statvfs.h>
#include <unistd.h>
#endif

namespace fs = std::filesystem;
namespace fposix {
bool plantCase() { static const bool on = [] { const char* p = std::getenv("FILE_POSIX_PLANT"); return p && !std::strcmp(p, "case"); }(); return on; }

static wchar_t up(wchar_t ch) {
    if (ch >= L'a' && ch <= L'z') return ch - 32;
    if (ch >= 0xE0 && ch <= 0xFE && ch != 0xF7) return ch - 32;    // Latin-1 small letters
    if (ch == 0xFF) return 0x178;
    return ch;
}
std::wstring fold(const std::wstring& s) {
    if (plantCase()) return s;                                     // the plant: names compare exactly, as on a plain ext4 open
    std::wstring r(s); for (auto& ch : r) ch = up(ch); return r;
}
bool sameName(const std::wstring& a, const std::wstring& b) { return fold(a) == fold(b); }

std::string utf8(const std::wstring& w) {
    std::string o; o.reserve(w.size());
    for (size_t i = 0; i < w.size(); ++i) {
        uint32_t c = static_cast<uint32_t>(w[i]);
        if (sizeof(wchar_t) == 2 && c >= 0xD800 && c < 0xDC00 && i + 1 < w.size()) {   // UTF-16 pair (Windows wchar_t)
            const uint32_t d = static_cast<uint32_t>(w[i + 1]); if (d >= 0xDC00 && d < 0xE000) { c = 0x10000 + ((c - 0xD800) << 10) + (d - 0xDC00); ++i; }
        }
        if (c < 0x80) o += static_cast<char>(c);
        else if (c < 0x800) { o += static_cast<char>(0xC0 | (c >> 6)); o += static_cast<char>(0x80 | (c & 63)); }
        else if (c < 0x10000) { o += static_cast<char>(0xE0 | (c >> 12)); o += static_cast<char>(0x80 | ((c >> 6) & 63)); o += static_cast<char>(0x80 | (c & 63)); }
        else { o += static_cast<char>(0xF0 | (c >> 18)); o += static_cast<char>(0x80 | ((c >> 12) & 63)); o += static_cast<char>(0x80 | ((c >> 6) & 63)); o += static_cast<char>(0x80 | (c & 63)); }
    }
    return o;
}
std::wstring wide(const std::string& s) {
    std::wstring o; o.reserve(s.size());
    for (size_t i = 0; i < s.size();) {
        const unsigned char b = static_cast<unsigned char>(s[i]);
        const int n = b < 0x80 ? 1 : (b >> 5) == 6 ? 2 : (b >> 4) == 14 ? 3 : (b >> 3) == 30 ? 4 : 0;
        uint32_t c = n == 1 ? b : n == 2 ? (b & 31) : n == 3 ? (b & 15) : (b & 7);
        bool ok = n > 0 && i + n <= s.size();
        for (int k = 1; ok && k < n; ++k) { const unsigned char x = static_cast<unsigned char>(s[i + k]); ok = (x >> 6) == 2; c = (c << 6) | (x & 63); }
        if (!ok) { o += static_cast<wchar_t>(0xFFFD); ++i; continue; }
        if (sizeof(wchar_t) == 2 && c >= 0x10000) { c -= 0x10000; o += static_cast<wchar_t>(0xD800 + (c >> 10)); o += static_cast<wchar_t>(0xDC00 + (c & 1023)); }
        else o += static_cast<wchar_t>(c);
        i += n;
    }
    return o;
}

// Windows-1252, the guest's ANSI code page (the A calls): 0x80..0x9F are the only bytes that are not Latin-1
static const char16_t kCp1252[32] = {0x20AC, 0x81, 0x201A, 0x0192, 0x201E, 0x2026, 0x2020, 0x2021, 0x02C6, 0x2030, 0x0160, 0x2039, 0x0152, 0x8D, 0x017D, 0x8F,
    0x90, 0x2018, 0x2019, 0x201C, 0x201D, 0x2022, 0x2013, 0x2014, 0x02DC, 0x2122, 0x0161, 0x203A, 0x0153, 0x9D, 0x017E, 0x0178};
std::wstring fromAnsi(const char* s) {
    std::wstring w; if (!s) return w;
    for (; *s; ++s) { const unsigned char b = static_cast<unsigned char>(*s); w += static_cast<wchar_t>(b >= 0x80 && b < 0xA0 ? kCp1252[b - 0x80] : b); }
    return w;
}
std::string toAnsi(const std::wstring& w) {
    std::string a;
    for (wchar_t ch : w) {
        if (ch < 0x80 || (ch >= 0xA0 && ch < 0x100)) { a += static_cast<char>(ch); continue; }
        char o = '?'; for (int i = 0; i < 32; ++i) if (kCp1252[i] == static_cast<char16_t>(ch)) o = static_cast<char>(0x80 + i);
        a += o;
    }
    return a;
}

std::vector<std::wstring> split(const std::wstring& rel) {
    std::vector<std::wstring> v; std::wstring cur;
    for (wchar_t ch : rel) { if (ch == L'\\' || ch == L'/') { if (!cur.empty()) v.push_back(cur); cur.clear(); } else cur += ch; }
    if (!cur.empty()) v.push_back(cur);
    return v;
}

std::wstring guestFull(const std::wstring& path, const std::wstring& cwd) {
    std::wstring p(path); for (auto& ch : p) if (ch == L'/') ch = L'\\';
    if (p.empty()) return {};
    if (!p.compare(0, 4, L"\\\\.\\")) return p;                    // a device: as it is
    if (!p.compare(0, 4, L"\\\\?\\")) { p = p.substr(4); if (!p.compare(0, 4, L"UNC\\")) p = L"\\\\" + p.substr(4); if (p.empty()) return {}; }
    const bool trail = p.back() == L'\\';
    std::wstring root, rest;
    const auto drive = [](const std::wstring& s) { return s.size() >= 2 && s[1] == L':' && ((s[0] | 32) >= L'a' && (s[0] | 32) <= L'z'); };
    const std::wstring base = cwd.empty() ? std::wstring(L"C:\\") : cwd;
    if (p.size() >= 2 && p[0] == L'\\' && p[1] == L'\\') {        // \\server\share\...
        const auto v = split(p); if (v.size() < 2) return {};
        root = L"\\\\" + v[0] + L"\\" + v[1]; for (size_t i = 2; i < v.size(); ++i) rest += L"\\" + v[i];
    } else if (drive(p)) {
        root = p.substr(0, 2);
        if (p.size() > 2 && p[2] == L'\\') rest = p.substr(2);
        else if (drive(base) && (base[0] | 32) == (p[0] | 32)) { root = base.substr(0, 2); rest = base.substr(2) + L"\\" + p.substr(2); }   // drive-relative "C:x"
        else rest = L"\\" + p.substr(2);
    } else if (p[0] == L'\\') { root = drive(base) ? base.substr(0, 2) : std::wstring(L"C:"); rest = p; }
    else { if (!drive(base)) return {}; root = base.substr(0, 2); rest = base.substr(2) + L"\\" + p; }
    std::vector<std::wstring> v;
    for (auto& s : split(rest)) { if (s == L".") continue; if (s == L"..") { if (!v.empty()) v.pop_back(); continue; } v.push_back(s); }
    if (!trail && !v.empty()) {                                    // Windows drops trailing dots and spaces of the last name
        std::wstring& l = v.back(); while (!l.empty() && (l.back() == L'.' || l.back() == L' ')) l.pop_back(); if (l.empty()) v.pop_back();
    }
    std::wstring r = root; for (auto& s : v) r += L"\\" + s;
    if (v.empty() || trail) r += L"\\";
    return r;
}

static fs::path hostPath(const std::string& s) { return fs::path(std::u8string(s.begin(), s.end())); }
static std::string hostName(const fs::path& p) { const std::u8string u = p.filename().u8string(); return std::string(u.begin(), u.end()); }

Tree::Tree(std::string root, bool fixed) : root_(std::move(root)), fixed_(fixed) { while (root_.size() > 1 && root_.back() == '/') root_.pop_back(); }

std::shared_ptr<const Tree::Dir> Tree::dir(const std::string& host) const {
    uint64_t gen;
    { std::shared_lock l(mx_); if (auto i = dirs_.find(host); i != dirs_.end()) return i->second; gen = gen_; }
    std::shared_ptr<Dir> d; std::error_code ec; size_t clash = 0;
    fs::directory_iterator it(hostPath(host), ec);
    if (!ec) {
        d = std::make_shared<Dir>();
        for (; it != fs::directory_iterator(); it.increment(ec)) {
            if (ec) break;
            Entry e; e.host = hostName(it->path()); e.name = wide(e.host); std::error_code de; e.dir = it->is_directory(de);
            auto [i, fresh] = d->byFold.try_emplace(fold(e.name), e);
            if (!fresh) { ++clash; if (e.host < i->second.host) i->second = e; }   // two names that differ only in case: the smaller bytes win, always the same
        }
        for (auto& [k, e] : d->byFold) d->all.push_back(e);
        std::sort(d->all.begin(), d->all.end(), [](const Entry& a, const Entry& b) { const auto x = fold(a.name), y = fold(b.name); return x != y ? x < y : a.name < b.name; });
    }
    std::unique_lock l(mx_); clashes_ += clash; if (gen != gen_) return d;   // a change came in while listing: use it once, list again next time
    return dirs_.try_emplace(host, d).first->second;
}

Hit Tree::find(const std::wstring& rel) const {
    Hit h; const auto parts = split(rel); std::string host = root_;
    for (size_t i = 0; i < parts.size(); ++i) {
        const auto d = dir(host);
        if (!d) { h.err = kPathNotFound; return h; }
        const auto f = d->byFold.find(fold(parts[i]));
        if (f == d->byFold.end()) { h.err = i + 1 == parts.size() ? kFileNotFound : kPathNotFound; return h; }
        if (i + 1 < parts.size() && !f->second.dir) { h.err = kPathNotFound; return h; }
        host += "/" + f->second.host;
        if (i + 1 == parts.size()) h.dir = f->second.dir;
    }
    if (parts.empty()) { if (!dir(host)) { h.err = kPathNotFound; return h; } h.dir = true; }
    if (!h.dir && !rel.empty() && (rel.back() == L'\\' || rel.back() == L'/')) { h.err = kInvalidName; return h; }   // "x.txt\" names no folder
    h.err = kOk; h.host = host; return h;
}

std::string Tree::place(const std::wstring& rel, bool makeFolders, uint32_t* err) const {
    const auto parts = split(rel); std::string host = root_; bool real = true; if (err) *err = kOk;
    for (size_t i = 0; i < parts.size(); ++i) {
        const bool last = i + 1 == parts.size();
        std::shared_ptr<const Dir> d = real ? dir(host) : nullptr; const Entry* e = nullptr;
        if (d) if (auto f = d->byFold.find(fold(parts[i])); f != d->byFold.end()) e = &f->second;
        if (e && !last && !e->dir) { if (err) *err = kPathNotFound; return {}; }
        const std::string parent = host;
        host += "/" + (e ? e->host : utf8(parts[i]));
        if (!e) real = false;
        if (!e && !last && makeFolders) {
            std::error_code ec; fs::create_directory(hostPath(host), ec);
            if (ec) { if (err) *err = kPathNotFound; return {}; }
            forget(parent); real = true;
        }
    }
    return host;
}

bool wildMatch(const std::wstring& pattern, const std::wstring& name) {
    if (pattern == L"*" || pattern == L"*.*") return true;
    std::wstring p = fold(pattern); const std::wstring n = fold(name);
    if (p.size() >= 2 && !p.compare(p.size() - 2, 2, L".*") && n.find(L'.') == n.npos && wildMatch(p.substr(0, p.size() - 2), name)) return true;   // "x*.*" also takes "x1"
    if (!p.empty() && p.back() == L'.' && n.find(L'.') == n.npos) p.pop_back();                   // "x*." = names without a dot
    size_t a = 0, b = 0, star = std::wstring::npos, mark = 0;
    while (b < n.size()) {
        if (a < p.size() && (p[a] == L'?' || p[a] == n[b])) { ++a; ++b; }
        else if (a < p.size() && p[a] == L'*') { star = a++; mark = b; }
        else if (star != std::wstring::npos) { a = star + 1; b = ++mark; }
        else return false;
    }
    while (a < p.size() && p[a] == L'*') ++a;
    return a == p.size();
}

bool Tree::list(const std::wstring& relDir, const std::wstring& pattern, std::vector<Entry>& out) const {
    const Hit h = find(relDir); if (h.err || !h.dir) return false;
    const auto d = dir(h.host); if (!d) return false;
    for (const wchar_t* dot : {L".", L".."}) if (wildMatch(pattern, dot)) out.push_back({dot, h.host, true});   // a folder that is not a drive root lists . and .. first
    for (const auto& e : d->all) if (wildMatch(pattern, e.name)) out.push_back({e.name, h.host + "/" + e.host, e.dir});
    return true;
}
void Tree::forget(const std::string& hostDir) const { if (fixed_) return; std::unique_lock l(mx_); ++gen_; dirs_.erase(hostDir); }
void Tree::forgetAll() const { if (fixed_) return; std::unique_lock l(mx_); ++gen_; dirs_.clear(); }
size_t Tree::clashes() const { std::shared_lock l(mx_); return clashes_; }

std::string defaultOverlay() {
    if (const char* x = std::getenv("XDG_DATA_HOME"); x && *x) return std::string(x) + "/bsp";
    const char* h = std::getenv("HOME"); return std::string(h && *h ? h : ".") + "/.local/share/bsp";
}
static constexpr uint64_t kEpochDiff = 11644473600ull;          // seconds from 1601-01-01 to 1970-01-01
uint64_t fileTime(int64_t sec, int64_t nsec) { return static_cast<uint64_t>(sec + static_cast<int64_t>(kEpochDiff)) * 10000000ull + static_cast<uint64_t>(nsec) / 100; }
void unixTime(uint64_t ft, int64_t* sec, int64_t* nsec) { *sec = static_cast<int64_t>(ft / 10000000ull) - static_cast<int64_t>(kEpochDiff); *nsec = static_cast<int64_t>(ft % 10000000ull) * 100; }

#ifndef _WIN32
// ---- POSIX part
uint32_t winError(int e) {
    switch (e) {
    case 0: return kOk;
    case ENOENT: return kFileNotFound;
    case ENOTDIR: return kPathNotFound;
    case EACCES: case EPERM: case EROFS: case EISDIR: case ETXTBSY: return kAccessDenied;
    case EEXIST: return kFileExists;
    case EMFILE: case ENFILE: return kTooManyOpen;
    case EBADF: return kInvalidHandle;
    case EXDEV: return kNotSameDevice;
    case EINVAL: return kInvalidParameter;
    case ENOSPC: case EDQUOT: return kDiskFull;
    case ENOTEMPTY: return kDirNotEmpty;
    case ENAMETOOLONG: return kFilenameTooLong;
    default: return kGenFailure;
    }
}
static Stat fromStatx(const struct statx& x) {
    Stat s; s.ok = true; s.err = kOk; s.attr = S_ISDIR(x.stx_mode) ? kAttrDirectory : kAttrArchive;   // Windows game files read as ARCHIVE, also from a read-only install
    s.size = S_ISDIR(x.stx_mode) ? 0 : x.stx_size;
    s.write = fileTime(x.stx_mtime.tv_sec, x.stx_mtime.tv_nsec); s.access = fileTime(x.stx_atime.tv_sec, x.stx_atime.tv_nsec);
    s.create = (x.stx_mask & STATX_BTIME) ? fileTime(x.stx_btime.tv_sec, x.stx_btime.tv_nsec) : s.write;   // no birth time on this file system: the write time
    return s;
}
Stat statPath(const std::string& host) { struct statx x; if (statx(AT_FDCWD, host.c_str(), 0, STATX_BASIC_STATS | STATX_BTIME, &x)) { Stat s; s.err = winError(errno); return s; } return fromStatx(x); }
Stat statFd(int fd) { struct statx x; if (statx(fd, "", AT_EMPTY_PATH, STATX_BASIC_STATS | STATX_BTIME, &x)) { Stat s; s.err = winError(errno); return s; } return fromStatx(x); }

Open openFile(const std::string& host, uint32_t access, uint32_t disposition, uint32_t flags) {
    Open r; const bool wr = access & (0x40000000u | 0x10000000u | 0x2u | 0x4u);   // GENERIC_WRITE, GENERIC_ALL, FILE_WRITE_DATA, FILE_APPEND_DATA
    const int base = (wr || disposition == 2 ? O_RDWR : O_RDONLY) | O_CLOEXEC;   // CREATE_ALWAYS truncates also for a reader
    if (disposition < 1 || disposition > 5) { r.err = kInvalidParameter; return r; }
    if (disposition == 5 && !wr) { r.err = kInvalidParameter; return r; }
    auto open0 = [&](int extra) { int fd; do fd = ::open(host.c_str(), base | extra, 0644); while (fd < 0 && errno == EINTR); return fd; };
    switch (disposition) {
    case 1: r.fd = open0(O_CREAT | O_EXCL); break;                                 // CREATE_NEW
    case 3: r.fd = open0(0); break;                                                // OPEN_EXISTING
    case 5: r.fd = open0(O_TRUNC); break;                                          // TRUNCATE_EXISTING
    default:                                                                       // CREATE_ALWAYS, OPEN_ALWAYS: say whether it was there
        for (int k = 0; k < 4 && r.fd < 0; ++k) {
            r.fd = open0(disposition == 2 ? O_TRUNC : 0);
            if (r.fd >= 0) { r.existed = true; break; }
            if (errno != ENOENT) break;
            r.fd = open0(O_CREAT | O_EXCL); if (r.fd < 0 && errno != EEXIST) break;   // EEXIST: made by someone else just now, open it
        }
    }
    if (r.fd < 0) { r.err = winError(errno); if (r.err == kFileNotFound && disposition != 1) { /* the folder check is the caller's (Tree::find) */ } return r; }
    struct stat st; if (!::fstat(r.fd, &st) && S_ISDIR(st.st_mode)) {
        r.dir = true;
        if (!(flags & 0x02000000u)) { ::close(r.fd); r.fd = -1; r.err = kAccessDenied; return r; }   // a folder opens only with FILE_FLAG_BACKUP_SEMANTICS
    }
    return r;
}
template <class F> static bool loop(F io, uint32_t n, uint32_t* done, uint32_t* err) {   // io(offset into the buffer, bytes left) -> ssize_t
    uint32_t k = 0;
    while (k < n) { const ssize_t r = io(k, n - k); if (r < 0) { if (errno == EINTR) continue; if (done) *done = k; *err = winError(errno); return false; } if (r == 0) break; k += static_cast<uint32_t>(r); }
    if (done) *done = k; *err = kOk; return true;
}
bool readAll(int fd, void* b, uint32_t n, uint32_t* got, uint32_t* err) { return loop([&](uint32_t k, uint32_t m) { return ::read(fd, static_cast<char*>(b) + k, m); }, n, got, err); }
bool readAt(int fd, void* b, uint32_t n, uint64_t off, uint32_t* got, uint32_t* err) { return loop([&](uint32_t k, uint32_t m) { return ::pread(fd, static_cast<char*>(b) + k, m, static_cast<off_t>(off + k)); }, n, got, err); }
bool writeAll(int fd, const void* b, uint32_t n, uint32_t* put, uint32_t* err) { return loop([&](uint32_t k, uint32_t m) { const ssize_t r = ::write(fd, static_cast<const char*>(b) + k, m); if (r == 0) errno = ENOSPC; return r == 0 ? ssize_t(-1) : r; }, n, put, err); }
bool writeAt(int fd, const void* b, uint32_t n, uint64_t off, uint32_t* put, uint32_t* err) { return loop([&](uint32_t k, uint32_t m) { const ssize_t r = ::pwrite(fd, static_cast<const char*>(b) + k, m, static_cast<off_t>(off + k)); if (r == 0) errno = ENOSPC; return r == 0 ? ssize_t(-1) : r; }, n, put, err); }
bool seek(int fd, int64_t dist, uint32_t method, uint64_t* pos, uint32_t* err) {
    if (method > 2) { *err = kInvalidParameter; return false; }
    const off_t from = method == 0 ? 0 : ::lseek(fd, 0, method == 1 ? SEEK_CUR : SEEK_END);
    if (from < 0) { *err = winError(errno); return false; }
    if (static_cast<int64_t>(from) + dist < 0) { *err = kNegativeSeek; return false; }
    const off_t r = ::lseek(fd, static_cast<off_t>(from + dist), SEEK_SET); if (r < 0) { *err = winError(errno); return false; }
    if (pos) *pos = static_cast<uint64_t>(r); *err = kOk; return true;
}
bool ReadAhead::read(void* buf, uint32_t n, uint32_t* got, uint32_t* err) {
    const std::lock_guard<std::mutex> guard(lock_);
    char* const to = static_cast<char*>(buf);
    uint32_t done = 0; bool ok = true; *err = kOk;
    while (done < n) {
        if (pos_ >= from_ && pos_ - from_ < have_) {
            const uint32_t at = static_cast<uint32_t>(pos_ - from_), k = std::min(n - done, have_ - at);
            memcpy(to + done, piece_.data() + at, k); done += k; pos_ += k; continue;
        }
        uint32_t k = 0;
        if (n - done >= kMost) { ok = readAt(fd_, to + done, n - done, pos_, &k, err); done += k; pos_ += k; break; }   // a big read needs no piece
        piece_.resize(piece_.empty() ? kFirst : std::min<size_t>(piece_.size() * 4, kMost));
        ok = readAt(fd_, piece_.data(), static_cast<uint32_t>(piece_.size()), pos_, &k, err); from_ = pos_; have_ = k;
        if (!k) break;                                                           // the end of the file, or an error (one behind some bytes is met again after them)
        ok = true; *err = kOk;
    }
    if (got) *got = done; return ok;
}
bool ReadAhead::seek(int64_t dist, uint32_t method, uint64_t* pos, uint32_t* err) {
    const std::lock_guard<std::mutex> guard(lock_);
    if (method == 1 && !dist) { if (pos) *pos = pos_; *err = kOk; return true; }
    uint64_t to = 0; if (!fposix::seek(fd_, method == 1 ? static_cast<int64_t>(pos_) + dist : dist, method == 1 ? 0 : method, &to, err)) return false;
    pos_ = to; if (pos) *pos = to; return true;
}
bool setEnd(int fd, uint32_t* err) { const off_t p = ::lseek(fd, 0, SEEK_CUR); if (p < 0 || ::ftruncate(fd, p)) { *err = winError(errno); return false; } *err = kOk; return true; }
bool flush(int fd, uint32_t* err) { if (::fsync(fd)) { *err = winError(errno); return false; } *err = kOk; return true; }
bool isWriteError(int err) { return err == ENOSPC || err == EDQUOT || err == EIO; }
bool flushSave(int fd, uint32_t* err) { int r; do r = ::fsync(fd); while (r && errno == EINTR); if (r && isWriteError(errno)) { *err = winError(errno); return false; } *err = kOk; return true; }
bool setTimes(int fd, const uint64_t* access, const uint64_t* write, uint32_t* err) {
    timespec t[2]; const uint64_t* v[2] = {access, write};
    for (int i = 0; i < 2; ++i) { if (!v[i] || !*v[i] || *v[i] == ~0ull) { t[i].tv_sec = 0; t[i].tv_nsec = UTIME_OMIT; continue; } int64_t s, ns; unixTime(*v[i], &s, &ns); t[i].tv_sec = s; t[i].tv_nsec = static_cast<decltype(timespec::tv_nsec)>(ns); }   // 0 = keep; all ones = stop updating (kept here)
    if (::futimens(fd, t)) { *err = winError(errno); return false; } *err = kOk; return true;
}
bool removeFile(const std::string& host, uint32_t* err) {
    struct stat st; if (!::lstat(host.c_str(), &st) && S_ISDIR(st.st_mode)) { *err = kAccessDenied; return false; }   // DeleteFile on a folder
    if (::unlink(host.c_str())) { *err = winError(errno); return false; } *err = kOk; return true;
}
bool removeDir(const std::string& host, uint32_t* err) {
    if (::rmdir(host.c_str())) { *err = errno == ENOTEMPTY || errno == EEXIST ? kDirNotEmpty : errno == ENOTDIR ? kDirectory : winError(errno); return false; } *err = kOk; return true;
}
bool makeDir(const std::string& host, uint32_t* err) { if (::mkdir(host.c_str(), 0755)) { *err = errno == EEXIST ? kAlreadyExists : errno == ENOENT ? kPathNotFound : winError(errno); return false; } *err = kOk; return true; }
bool moveFile(const std::string& from, const std::string& to, bool replace, uint32_t* err) {
    struct stat st; if (!replace && !::lstat(to.c_str(), &st)) { *err = kAlreadyExists; return false; }
    if (::rename(from.c_str(), to.c_str())) { *err = winError(errno); return false; } *err = kOk; return true;
}
bool copyFile(const std::string& from, const std::string& to, bool failIfThere, uint32_t* err) {
    const int a = ::open(from.c_str(), O_RDONLY | O_CLOEXEC); if (a < 0) { *err = winError(errno); return false; }
    const int b = ::open(to.c_str(), O_WRONLY | O_CREAT | O_CLOEXEC | (failIfThere ? O_EXCL : O_TRUNC), 0644);
    if (b < 0) { *err = winError(errno); ::close(a); return false; }
    std::vector<char> buf(1 << 20); bool ok = true; uint32_t e = kOk;
    for (;;) {
        const ssize_t n = ::read(a, buf.data(), buf.size()); if (n < 0) { if (errno == EINTR) continue; ok = false; e = winError(errno); break; } if (!n) break;
        uint32_t put; if (!writeAll(b, buf.data(), static_cast<uint32_t>(n), &put, &e)) { ok = false; break; }
    }
    struct stat st; if (ok && !::fstat(a, &st)) { const timespec t[2] = {st.st_atim, st.st_mtim}; ::futimens(b, t); }   // CopyFile keeps the write time
    ::close(a); if (::close(b) && ok) { ok = false; e = winError(errno); }
    if (!ok) ::unlink(to.c_str());                                               // no half copy left behind
    *err = e; return ok;
}
bool freeSpace(const std::string& host, uint64_t* avail, uint64_t* total, uint64_t* freeAll, uint32_t* err) {
    struct statvfs v; if (::statvfs(host.c_str(), &v)) { *err = winError(errno); return false; }
    if (avail) *avail = static_cast<uint64_t>(v.f_bavail) * v.f_frsize; if (total) *total = static_cast<uint64_t>(v.f_blocks) * v.f_frsize; if (freeAll) *freeAll = static_cast<uint64_t>(v.f_bfree) * v.f_frsize;
    *err = kOk; return true;
}
#endif
}  // namespace fposix
