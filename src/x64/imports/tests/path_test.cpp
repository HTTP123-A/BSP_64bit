// path_test.cpp - unit test of imports/linux/file_posix (plan L3: files, paths, saves).
//   path_test <game folder> <path_list.tsv> [--expect-fail]      last line: PATH_TEST PASS | PATH_TEST FAIL: <reasons> (| CAUGHT with --expect-fail)
//   FILE_POSIX_PLANT=case path_test ... --expect-fail             (the lookup compares names exactly: must be CAUGHT)
// Linux (big, ext4 copy of the game folder): imports/tests/path_test.sh builds and runs both. Windows: the same source with MSVC (the first
// part of file_posix only), against the game folder itself; there NTFS would forgive a case slip, so every row also checks that the lookup
// returned the real name, byte for byte, which no file system does for us.
// Cases:
//   full     GetFullPathNameW's rules: \\?\, forward slashes, . and .., drive-relative, rooted, relative to the guest's folder, trailing dots
//   list     every row of path_list.tsv (the game data's own spellings + scrambled case): found, the real name, size and SHA-1 = Windows
//   miss     a missing name says "file not found", a missing folder or a file used as a folder "path not found", "file\" an invalid name
//   save     a profile written into the overlay under one spelling, found and read back under another, byte-equal; a second write in
//            another case goes to the same file (one entry, not two)
//   order    FindFirstFile lists in NTFS order (folded names), with . and .. first; patterns *.*, x*.*, ?, *.sav
//   posix    (Linux) CreateFile dispositions, overlapped reads at an offset (pread), reads past the end, seeks, times, rename, folders
#ifdef _WIN32
#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#endif
#include "../linux/file_posix.h"
#include <algorithm>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#ifndef _WIN32
#include <unistd.h>
#endif

namespace fs = std::filesystem;
namespace {
std::string bad; int fails = 0;
void fail(const std::string& why) { ++fails; if (fails <= 12) { bad += (bad.empty() ? "" : "; ") + why; std::printf("  FAIL %s\n", why.c_str()); } }
fs::path hp(const std::string& s) { return fs::path(std::u8string(s.begin(), s.end())); }

// ---- SHA-1 (FIPS 180-4), for the hashes path_list.py wrote with hashlib
struct Sha1 {
    uint32_t h[5] = {0x67452301, 0xEFCDAB89, 0x98BADCFE, 0x10325476, 0xC3D2E1F0}; uint64_t len = 0; unsigned char blk[64]; size_t n = 0;
    static uint32_t rol(uint32_t x, int k) { return (x << k) | (x >> (32 - k)); }
    void block(const unsigned char* p) {
        uint32_t w[80]; for (int i = 0; i < 16; ++i) w[i] = uint32_t(p[4 * i]) << 24 | uint32_t(p[4 * i + 1]) << 16 | uint32_t(p[4 * i + 2]) << 8 | p[4 * i + 3];
        for (int i = 16; i < 80; ++i) w[i] = rol(w[i - 3] ^ w[i - 8] ^ w[i - 14] ^ w[i - 16], 1);
        uint32_t a = h[0], b = h[1], c = h[2], d = h[3], e = h[4];
        for (int i = 0; i < 80; ++i) {
            const uint32_t f = i < 20 ? (b & c) | (~b & d) : i < 40 ? b ^ c ^ d : i < 60 ? (b & c) | (b & d) | (c & d) : b ^ c ^ d;
            const uint32_t k = i < 20 ? 0x5A827999 : i < 40 ? 0x6ED9EBA1 : i < 60 ? 0x8F1BBCDC : 0xCA62C1D6;
            const uint32_t t = rol(a, 5) + f + e + k + w[i]; e = d; d = c; c = rol(b, 30); b = a; a = t;
        }
        h[0] += a; h[1] += b; h[2] += c; h[3] += d; h[4] += e;
    }
    void add(const void* v, size_t m) { const auto* p = static_cast<const unsigned char*>(v); len += m; while (m) { const size_t k = std::min(m, 64 - n); std::memcpy(blk + n, p, k); n += k; p += k; m -= k; if (n == 64) { block(blk); n = 0; } } }
    std::string hex() {
        const uint64_t bits = len * 8; const unsigned char one = 0x80, zero = 0; add(&one, 1); while (n != 56) add(&zero, 1);
        unsigned char l[8]; for (int i = 0; i < 8; ++i) l[i] = static_cast<unsigned char>(bits >> (56 - 8 * i)); add(l, 8);
        char s[41]; for (int i = 0; i < 5; ++i) std::snprintf(s + 8 * i, 9, "%08x", h[i]); return s;
    }
};
bool hashFile(const std::string& host, uint64_t* size, std::string* hex) {
    std::ifstream f(hp(host), std::ios::binary); if (!f) return false;
    Sha1 s; std::vector<char> b(1 << 20); uint64_t n = 0;
    while (f) { f.read(b.data(), b.size()); const auto k = f.gcount(); if (k <= 0) break; s.add(b.data(), static_cast<size_t>(k)); n += static_cast<uint64_t>(k); }
    *size = n; *hex = s.hex(); return true;
}
std::string narrow(const std::wstring& w) { return fposix::utf8(w); }

void fullCase() {
    struct { const wchar_t *in, *cwd, *out; } const T[] = {
        {L"scripts\\fundamentals.lua", L"C:\\Game", L"C:\\Game\\scripts\\fundamentals.lua"},
        {L"scripts/datatables/../fundamentals.lua", L"C:\\Game", L"C:\\Game\\scripts\\fundamentals.lua"},
        {L".\\a\\.\\b\\", L"C:\\Game", L"C:\\Game\\a\\b\\"},
        {L"\\\\?\\C:\\Game\\Models\\x.mmod", L"D:\\x", L"C:\\Game\\Models\\x.mmod"},
        {L"\\Other\\y.txt", L"C:\\Game", L"C:\\Other\\y.txt"},
        {L"C:sub\\z.txt", L"C:\\Game", L"C:\\Game\\sub\\z.txt"},
        {L"D:sub\\z.txt", L"C:\\Game", L"D:\\sub\\z.txt"},
        {L"C:\\Game\\..\\..\\..\\w", L"C:\\Game", L"C:\\w"},
        {L"C:\\Game\\name. . ", L"", L"C:\\Game\\name"},
        {L"C:\\", L"", L"C:\\"},
        {L"\\\\.\\pipe\\x", L"C:\\Game", L"\\\\.\\pipe\\x"},
        {L"", L"C:\\Game", L""},
        {L"\\\\?\\", L"C:\\Game", L""},
    };
    for (const auto& t : T) { const std::wstring r = fposix::guestFull(t.in, t.cwd); if (r != t.out) fail("full '" + narrow(t.in) + "' -> '" + narrow(r) + "', want '" + narrow(t.out) + "'"); }
}

int listCase(const fposix::Tree& game, const std::string& listFile, int* other) {
    std::ifstream f(hp(listFile)); if (!f) { fail("cannot read " + listFile); return 0; }
    std::string line; int rows = 0; *other = 0;
    while (std::getline(f, line)) {
        if (line.empty() || line[0] == '#') continue;
        std::vector<std::string> c; std::stringstream ss(line); std::string x; while (std::getline(ss, x, '\t')) c.push_back(x);
        if (c.size() != 4) { fail("bad row: " + line); continue; }
        ++rows; if (c[0] != c[1]) ++*other;
        const fposix::Hit h = game.find(fposix::wide(c[0]));
        if (h.err) { fail("list " + c[0] + ": not found (" + std::to_string(h.err) + ")"); continue; }
        std::string rel = h.host.substr(game.root().size() + 1); for (auto& ch : rel) if (ch == '/') ch = '\\';
        if (rel != c[1]) { fail("list " + c[0] + ": found " + rel + ", Windows opens " + c[1]); continue; }
        uint64_t size = 0; std::string sha;
        if (!hashFile(h.host, &size, &sha)) { fail("list " + c[0] + ": cannot read " + h.host); continue; }
        if (std::to_string(size) != c[2] || sha != c[3]) fail("list " + c[0] + ": size/hash " + std::to_string(size) + " " + sha + ", Windows " + c[2] + " " + c[3]);
    }
    if (game.clashes()) fail("list: " + std::to_string(game.clashes()) + " names differ only in case inside one folder");
    return rows;
}

void missCase(const fposix::Tree& game, const std::string& listFile) {
    std::ifstream f(hp(listFile)); std::string line, file;
    while (std::getline(f, line)) if (!line.empty() && line[0] != '#') { file = line.substr(0, line.find('\t')); break; }
    if (file.empty()) { fail("miss: no row"); return; }
    const std::wstring w = fposix::wide(file), folder = w.substr(0, w.rfind(L'\\'));
    struct { std::wstring rel; uint32_t err; } const T[] = {
        {folder + L"\\no_such_file.dds", fposix::kFileNotFound}, {L"no_such_folder\\x.dds", fposix::kPathNotFound}, {w + L"\\x", fposix::kPathNotFound}, {w + L"\\", fposix::kInvalidName}};
    for (const auto& t : T) { const auto h = game.find(t.rel); if (h.err != t.err) fail("miss " + narrow(t.rel) + ": error " + std::to_string(h.err) + ", want " + std::to_string(t.err)); }
}

std::string slurp(const std::string& host) { std::ifstream f(hp(host), std::ios::binary); std::ostringstream o; o << f.rdbuf(); return o.str(); }
void put(const std::string& host, const std::string& bytes) { std::ofstream f(hp(host), std::ios::binary | std::ios::trunc); f.write(bytes.data(), static_cast<std::streamsize>(bytes.size())); }

void saveCase(const std::string& overlay) {
    fposix::Tree over(overlay, false);
    std::string bytes; for (int i = 0; i < 70000; ++i) bytes += static_cast<char>((i * 7919 + (i >> 8)) & 0xFF);   // all byte values, also 0 and 0x1A
    uint32_t e = 1; const std::string a = over.place(L"user_folders\\csidl_5\\Battlestations-Pacific\\save\\Profile.sav", true, &e);
    if (e || a.empty()) { fail("save: cannot place the profile (" + std::to_string(e) + ")"); return; }
    put(a, bytes); over.forget(a.substr(0, a.rfind('/')));
    const auto h = over.find(L"USER_FOLDERS\\Csidl_5\\battlestations-pacific\\SAVE\\profile.SAV");
    if (h.err) { fail("save: written profile not found in another case (" + std::to_string(h.err) + ")"); return; }
    if (slurp(h.host) != bytes) fail("save: read back differs");
    const std::string b = over.place(L"User_Folders\\CSIDL_5\\BATTLESTATIONS-PACIFIC\\Save\\PROFILE.sav", true, &e);   // the game writes it again, other case
    if (b != a) fail("save: second write goes to " + b + ", not to " + a);
    std::vector<fposix::Entry> v; over.list(L"user_folders\\csidl_5\\battlestations-pacific\\save", L"*.sav", v);
    if (v.size() != 1) fail("save: " + std::to_string(v.size()) + " profiles listed, want 1");
}

void orderCase(const std::string& overlay) {
    fposix::Tree over(overlay, false); uint32_t e;
    for (const char* n : {"b.txt", "A.txt", "a_.txt", "C", "save1", "save2.sav", "x.sav2"}) put(over.place(fposix::wide(std::string("order\\") + n), true, &e), n);
    over.forgetAll();
    std::vector<fposix::Entry> v; if (!over.list(L"order", L"*", v)) { fail("order: no folder"); return; }
    std::string got; for (auto& x : v) got += narrow(x.name) + " ";
    if (got != ". .. A.txt a_.txt b.txt C save1 save2.sav x.sav2 ") fail("order: " + got);
    struct { const wchar_t *pat, *name; bool want; } const W[] = {
        {L"*.*", L"save1", true}, {L"SAVE*.*", L"save1", true}, {L"*.sav", L"x.sav2", false}, {L"*.SAV", L"save2.sav", true},
        {L"?.txt", L"b.txt", true}, {L"?.txt", L"a_.txt", false}, {L"*.", L"save1", true}, {L"*.", L"b.txt", false}};
    for (const auto& w : W) if (fposix::wildMatch(w.pat, w.name) != w.want) fail("pattern " + narrow(w.pat) + " on " + narrow(w.name));
}

#ifndef _WIN32
void posixCase(const std::string& overlay) {
    using namespace fposix; const std::string d = overlay + "/posix"; uint32_t e;
    makeDir(d, &e); if (!makeDir(d, &e) && e != kAlreadyExists) fail("posix: mkdir twice -> " + std::to_string(e));
    const std::string f = d + "/f.bin";
    Open o = openFile(f, 0xC0000000u, 1, 0); if (o.fd < 0) { fail("posix: CREATE_NEW"); return; }
    std::string bytes(10000, 0); for (size_t i = 0; i < bytes.size(); ++i) bytes[i] = static_cast<char>(i * 31);
    uint32_t n; if (!writeAll(o.fd, bytes.data(), static_cast<uint32_t>(bytes.size()), &n, &e) || n != bytes.size()) fail("posix: write");
    char b[100]; if (!readAt(o.fd, b, 100, 4000, &n, &e) || n != 100 || std::memcmp(b, bytes.data() + 4000, 100)) fail("posix: pread at 4000");
    uint64_t pos; if (!seek(o.fd, 0, 1, &pos, &e) || pos != bytes.size()) fail("posix: pread moved the position");
    if (!readAt(o.fd, b, 100, 20000, &n, &e) || n != 0) fail("posix: read past the end gave bytes");
    if (seek(o.fd, -1, 0, &pos, &e) || e != kNegativeSeek) fail("posix: negative seek -> " + std::to_string(e));
    const uint64_t t = fileTime(1700000000, 123456700); if (!setTimes(o.fd, nullptr, &t, &e) || statFd(o.fd).write != t) fail("posix: SetFileTime/GetFileTime");
    if (!seek(o.fd, 5000, 0, &pos, &e) || !setEnd(o.fd, &e) || statFd(o.fd).size != 5000) fail("posix: SetEndOfFile");
    ::close(o.fd);
    if (openFile(f, 0xC0000000u, 1, 0).err != kFileExists) fail("posix: CREATE_NEW on a file -> not 80");
    o = openFile(f, 0x80000000u, 4, 0); if (o.fd < 0 || !o.existed) fail("posix: OPEN_ALWAYS on a file -> not existed"); else ::close(o.fd);
    if (openFile(d + "/none", 0x80000000u, 3, 0).err != kFileNotFound) fail("posix: OPEN_EXISTING missing -> not 2");
    if (openFile(d, 0x80000000u, 3, 0).err != kAccessDenied) fail("posix: a folder without BACKUP_SEMANTICS -> not 5");
    if (!copyFile(f, d + "/g.bin", true, &e) || copyFile(f, d + "/g.bin", true, &e) || slurp(d + "/g.bin") != bytes.substr(0, 5000)) fail("posix: CopyFile");
    if (moveFile(f, d + "/g.bin", false, &e) || e != kAlreadyExists) fail("posix: MoveFile onto a file -> " + std::to_string(e));
    if (!moveFile(f, d + "/h.bin", false, &e)) fail("posix: MoveFile");
    if (removeDir(d, &e) || e != kDirNotEmpty) fail("posix: RemoveDirectory of a full folder -> " + std::to_string(e));
    if (removeFile(d, &e) || e != kAccessDenied) fail("posix: DeleteFile of a folder -> " + std::to_string(e));
    const Stat s = statPath(d + "/h.bin"); if (!s.ok || s.attr != kAttrArchive || s.size != 5000) fail("posix: attributes of a file");
    if (statPath(d).attr != kAttrDirectory) fail("posix: attributes of a folder");
    uint64_t avail = 0, total = 0; if (!freeSpace(d, &avail, &total, nullptr, &e) || !total) fail("posix: free space");
}
#endif
}  // namespace

int main(int argc, char** argv) {
#ifdef _WIN32
    SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);   // no error window on a shared PC
#endif
    bool expectFail = false; std::vector<std::string> a;
    for (int i = 1; i < argc; ++i) { if (!std::strcmp(argv[i], "--expect-fail")) expectFail = true; else a.push_back(argv[i]); }
    if (a.size() != 2) { std::printf("usage: path_test <game folder> <path_list.tsv> [--expect-fail]\n"); return 2; }
    std::error_code ec; const fs::path tmp = fs::temp_directory_path(ec) / ("path_test_" + std::to_string(static_cast<unsigned long>(
#ifdef _WIN32
        GetCurrentProcessId()
#else
        getpid()
#endif
        )));
    fs::remove_all(tmp, ec); fs::create_directories(tmp, ec);
    const std::u8string u = tmp.u8string(); const std::string overlay(u.begin(), u.end());
    std::printf("path_test%s\n", fposix::plantCase() ? " (PLANT: case-sensitive lookup)" : "");
    fullCase(); std::printf("  full   done\n");
    const fposix::Tree game(a[0], true); int other = 0;
    const int rows = listCase(game, a[1], &other); std::printf("  list   %d rows (%d spelled other than on the disk), %d failed\n", rows, other, fails);
    missCase(game, a[1]); saveCase(overlay); orderCase(overlay);
#ifndef _WIN32
    posixCase(overlay); std::printf("  posix  done\n");
#else
    std::printf("  posix  not on Windows (Linux part of file_posix)\n");
#endif
    fs::remove_all(tmp, ec);
    if (rows < 100) fail("list: only " + std::to_string(rows) + " rows");
    if (fails) std::printf("PATH_TEST FAIL: %d: %s%s\n", fails, bad.c_str(), expectFail ? " | CAUGHT" : "");
    else std::printf("PATH_TEST PASS%s\n", expectFail ? " | NOT CAUGHT (a plant was expected to fail)" : "");
    return expectFail ? (fails ? 0 : 1) : (fails ? 1 : 0);
}
