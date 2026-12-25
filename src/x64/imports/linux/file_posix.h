// file_posix.h - the guest's files on Linux (plan L3): Windows paths of the guest -> files of an ext4 game folder, case-blind.
//   guestFull   GetFullPathNameW's rules on a guest path: "\\?\" and "/" accepted, "." and ".." folded, drive-relative and relative names
//               completed from the guest's current folder. The guest only ever sees these Windows-style paths.
//   Tree        one host folder (the game folder, or the overlay that takes all writes) looked up case-blind: each folder is listed
//               once and kept (name folded -> real name), so a lookup costs no question to the disk. The game folder is never written,
//               its lists stay; the overlay's lists are dropped by forget() after each change this process makes there.
//   list        FindFirstFile: names of one folder that match a pattern (* ?), case-blind, sorted as NTFS lists them (by folded name).
//   POSIX part  open / read / pread / write / seek / size / times / attributes / delete / rename / mkdir / rmdir / free space, with
//               the Win32 error codes the guest expects (errno -> ERROR_*). Not built on Windows: there runtime/paths.cpp and
//               imports/imp_kernel32_file.cpp call Win32 itself; Windows compiles only the first part, for path_test.
// The game imports no file mapping (CreateFileMapping / MapViewOfFile are not in imports/IMPORTS.tsv), so nothing here maps files.
// Share modes are not enforced (Linux has no mandatory locks); the saves are safe anyway: they are written to NAME.g64new and renamed.
// FILE_POSIX_PLANT=case: a fault put in on purpose, the lookup compares names exactly (as a plain ext4 open does); path_test must FAIL.
#pragma once
#include <cstdint>
#include <map>
#include <memory>
#include <mutex>
#include <shared_mutex>
#include <string>
#include <unordered_map>
#include <vector>

namespace fposix {
// Win32 numbers the guest sees (the same values as winerror.h / winnt.h; this file needs no Windows header)
enum : uint32_t {
    kOk = 0, kFileNotFound = 2, kPathNotFound = 3, kTooManyOpen = 4, kAccessDenied = 5, kInvalidHandle = 6, kNotSameDevice = 17,
    kNoMoreFiles = 18, kGenFailure = 31, kHandleEof = 38, kFileExists = 80, kInvalidParameter = 87, kDiskFull = 112, kNegativeSeek = 131,
    kInvalidName = 123, kDirNotEmpty = 145, kAlreadyExists = 183, kFilenameTooLong = 206, kDirectory = 267,
};
enum : uint32_t { kAttrReadOnly = 0x1, kAttrDirectory = 0x10, kAttrArchive = 0x20, kAttrNormal = 0x80, kInvalidAttr = 0xFFFFFFFFu };

bool plantCase();                                        // FILE_POSIX_PLANT=case
// the case fold Windows uses for names (its upcase table): ASCII and Latin-1 letters here, other characters stay as they are
std::wstring fold(const std::wstring& s);
bool sameName(const std::wstring& a, const std::wstring& b);   // case-blind, or exact under the plant
std::string utf8(const std::wstring& w);
std::wstring wide(const std::string& s);                 // UTF-8 -> wide (bad bytes -> U+FFFD)
std::wstring fromAnsi(const char* s);                    // the guest's ANSI strings (code page 1252) -> wide
std::string toAnsi(const std::wstring& w);               // wide -> code page 1252, '?' where it has no byte

// a guest path made full (GetFullPathNameW): cwd is the guest's current folder ("C:\game"), "" if none. Keeps a trailing backslash as
// Windows does. Returns "" for an empty or unusable path.
std::wstring guestFull(const std::wstring& path, const std::wstring& cwd);
std::vector<std::wstring> split(const std::wstring& rel);     // "a\b\\c\" -> {a, b, c}

struct Entry { std::wstring name; std::string host; bool dir; };   // name as on the disk; host: its UTF-8 bytes (in list(): the whole host path)
struct Hit {
    uint32_t err = kPathNotFound;                        // 0 found; kFileNotFound: the folder is there, the name not; kPathNotFound: a folder above is missing
    bool dir = false;
    std::string host;                                    // found: the real path; not found: "" (see Tree::place for writing)
};

class Tree {
public:
    Tree(std::string root, bool fixed);                  // root: an existing host folder; fixed: never changes while we run (the game folder)
    const std::string& root() const { return root_; }
    Hit find(const std::wstring& rel) const;             // rel: guest spelling below the root, backslashes; "" = the root itself
    // the host path to create rel at: folders and the name that exist keep their real case, the rest is spelled as the guest spells it.
    // makeFolders: the folders above are created (not rel itself). err: 0, or the error when a part above is a file / cannot be made
    std::string place(const std::wstring& rel, bool makeFolders, uint32_t* err) const;
    // FindFirstFile on folder relDir of this tree: entries that match pattern, NTFS order. false when relDir is not a folder here
    bool list(const std::wstring& relDir, const std::wstring& pattern, std::vector<Entry>& out) const;
    void forget(const std::string& hostDir) const;       // a change in this host folder (made by us): list it again when asked
    void forgetAll() const;
    size_t clashes() const;                              // names met so far that differ only in case inside one folder (cannot be on NTFS)
private:
    struct Dir { std::unordered_map<std::wstring, Entry> byFold; std::vector<Entry> all; };
    std::shared_ptr<const Dir> dir(const std::string& host) const;   // null: not a folder
    std::string root_;
    bool fixed_;
    mutable std::shared_mutex mx_;
    mutable std::unordered_map<std::string, std::shared_ptr<const Dir>> dirs_;
    mutable size_t clashes_ = 0;
    mutable uint64_t gen_ = 0;                           // counts forget()s: a list read while one happened is not kept
};

// matches name against a FindFirstFile pattern: * any run, ? one character, "*.*" and "*." as Windows reads them; case-blind
bool wildMatch(const std::wstring& pattern, const std::wstring& name);
// where all writes go when no overlay folder is given: $XDG_DATA_HOME/bsp, else $HOME/.local/share/bsp
std::string defaultOverlay();
uint64_t fileTime(int64_t sec, int64_t nsec);            // Unix time -> FILETIME (100 ns since 1601-01-01)
void unixTime(uint64_t ft, int64_t* sec, int64_t* nsec);

#ifndef _WIN32
// ---- POSIX part (Linux only)
uint32_t winError(int err);                              // errno -> ERROR_*
struct Stat { bool ok = false; uint32_t err = kFileNotFound, attr = kInvalidAttr; uint64_t size = 0, create = 0, access = 0, write = 0; };
Stat statPath(const std::string& host);                  // GetFileAttributesEx
Stat statFd(int fd);
// CreateFile on a host path. access: GENERIC_* / FILE_*_DATA bits; disposition 1..5 (CREATE_NEW .. TRUNCATE_EXISTING); flags: FILE_FLAG_*
// existed: the file was there before (CREATE_ALWAYS / OPEN_ALWAYS then set ERROR_ALREADY_EXISTS). fd -1 = failed, err says why
struct Open { int fd = -1; uint32_t err = 0; bool existed = false; bool dir = false; };
Open openFile(const std::string& host, uint32_t access, uint32_t disposition, uint32_t flags);
bool readAll(int fd, void* buf, uint32_t n, uint32_t* got, uint32_t* err);             // ReadFile at the file position
bool readAt(int fd, void* buf, uint32_t n, uint64_t off, uint32_t* got, uint32_t* err);  // an OVERLAPPED read: pread, position unchanged
bool writeAll(int fd, const void* buf, uint32_t n, uint32_t* put, uint32_t* err);
bool writeAt(int fd, const void* buf, uint32_t n, uint64_t off, uint32_t* put, uint32_t* err);
bool seek(int fd, int64_t dist, uint32_t method, uint64_t* pos, uint32_t* err);        // method 0/1/2 = FILE_BEGIN/CURRENT/END
// A file of the game folder that is only read. The game reads its models number by number (4 bytes a ReadFile), and a system call for each was half the time of a class
// load (24.12); small reads are now answered from a piece read ahead. It has its own file position, the one of fd is not used.
// Only for files nobody writes while they are open. Any thread may call: one lock for the whole call, as the kernel does for the position of one handle.
class ReadAhead {
public:
    explicit ReadAhead(int fd) : fd_(fd) {}
    bool read(void* buf, uint32_t n, uint32_t* got, uint32_t* err);                    // as readAll
    bool seek(int64_t dist, uint32_t method, uint64_t* pos, uint32_t* err);            // as seek
private:
    static constexpr uint32_t kFirst = 4096, kMost = 65536;                            // bytes of a piece: the first one is small (many files are asked for a few numbers only)
    std::mutex lock_; const int fd_; uint64_t pos_ = 0, from_ = 0; uint32_t have_ = 0; std::vector<char> piece_;   // piece_ holds have_ bytes of the file from from_ on
};
bool setEnd(int fd, uint32_t* err);                      // SetEndOfFile at the current position
bool flush(int fd, uint32_t* err);
bool isWriteError(int err);                             // errno: the disk could not take the bytes; false for all that only says "not offered here"
bool flushSave(int fd, uint32_t* err);                  // as flush, but a file system without fsync (network, FUSE) is no failure: false = the bytes are not on the disk
bool setTimes(int fd, const uint64_t* access, const uint64_t* write, uint32_t* err);  // null = keep; the creation time cannot be set on Linux
bool removeFile(const std::string& host, uint32_t* err);
bool removeDir(const std::string& host, uint32_t* err);
bool makeDir(const std::string& host, uint32_t* err);
bool moveFile(const std::string& from, const std::string& to, bool replace, uint32_t* err);   // replace false: MoveFile (fails if to exists)
bool copyFile(const std::string& from, const std::string& to, bool failIfThere, uint32_t* err);
bool freeSpace(const std::string& host, uint64_t* availToUs, uint64_t* total, uint64_t* freeAll, uint32_t* err);
#endif
}  // namespace fposix
