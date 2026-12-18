// files.cpp - whole files: read and rebuild the content, read from disk, safe write.
#include "save_files.h"
#include "save_common.h"
#include <windows.h>

namespace save {

namespace fs = std::filesystem;

const wchar_t* FileName(FileKind k) {
    switch (k) {
    case FileKind::Quick: return L"quick";
    case FileKind::Player: return L"player";
    case FileKind::Game: return L"game";
    case FileKind::Options: return L"options.txt";
    }
    return L"";
}

bool Rebuild(FileKind k, const void* data, size_t size, Rebuilt& out, std::string& err) {
    err.clear();
    if (!data && size) return Fail(err, "no data");
    try {
        out = {};
        Rebuilt r;
        if (k == FileKind::Options) {
            if (size) r.text.assign(static_cast<const char*>(data), size <= kMaxFileBytes ? size : kMaxFileBytes);
            OptionsTxt o;
            if (!ParseOptionsTxt(r.text, o, err)) return false;
            const std::string again = WriteOptionsTxt(o);
            r.file.assign(again.begin(), again.end());
        } else {
            if (size == 0) return Fail(err, "empty file");   // the exe cannot read it either (0xBD3EFA)
            ArchiveInfo info;
            LuaText doc;
            if (!DecodeArchive(data, size, r.text, err, &info) || !ParseLua(r.text, doc, err)) return false;
            if (!EncodeArchive(WriteLua(doc), r.file, err)) return false;
            r.blocks = info.blocks;
        }
        // only names without a value, or the writer had no memory: nobody may take that for a file
        if (r.file.empty()) return Fail(err, "nothing to write");
        r.same = r.file.size() == size && memcmp(r.file.data(), data, size) == 0;
        out = std::move(r);
        return true;
    } catch (...) {
        return Fail(err, "out of memory");
    }
}

// ---- disk -------------------------------------------------------------------------------------------------------------------------
namespace {

constexpr DWORD kRetryMs = 1000;   // virus scanners and OneDrive hold a file for a moment
constexpr DWORD kRetryStepMs = 20;

// Waits a little and says whether to try again. One Retry serves a whole write, so all waits together stay near one second.
class Retry {
public:
    bool Again(DWORD error) {
        if (error != ERROR_SHARING_VIOLATION && error != ERROR_LOCK_VIOLATION && error != ERROR_ACCESS_DENIED) return false;
        if (GetTickCount64() - start_ >= kRetryMs) return false;
        Sleep(kRetryStepMs);
        return true;
    }
private:
    ULONGLONG start_ = GetTickCount64();
};

struct File {
    HANDLE h = INVALID_HANDLE_VALUE;
    ~File() { Close(); }
    bool Close() {
        const bool ok = h == INVALID_HANDLE_VALUE || CloseHandle(h);
        h = INVALID_HANDLE_VALUE;
        return ok;
    }
};

bool Failed(std::string& err, const char* what, const fs::path& p, DWORD error) {
    err = std::string(what) + " " + p.u8string() + " (error " + std::to_string(error) + ")";
    return false;
}

ReadResult ReadFileOnce(const fs::path& p, std::vector<uint8_t>& out, std::string& err, DWORD& error) {
    out.clear();
    File f;
    f.h = CreateFileW(p.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr, OPEN_EXISTING,
                      FILE_FLAG_SEQUENTIAL_SCAN, nullptr);
    if (f.h == INVALID_HANDLE_VALUE) {
        error = GetLastError();
        Failed(err, "cannot open", p, error);
        return error == ERROR_FILE_NOT_FOUND || error == ERROR_PATH_NOT_FOUND ? ReadResult::Missing : ReadResult::Failed;
    }
    LARGE_INTEGER size{};
    if (GetFileType(f.h) != FILE_TYPE_DISK || !GetFileSizeEx(f.h, &size)) {
        Fail(err, "not a normal file");
        return ReadResult::Failed;
    }
    if (size.QuadPart > LONGLONG(kMaxFileBytes)) {
        Fail(err, "file too big");
        return ReadResult::Failed;
    }
    out.resize(size_t(size.QuadPart));
    DWORD got = 0;
    if (!out.empty() && (!ReadFile(f.h, out.data(), DWORD(out.size()), &got, nullptr) || got != out.size())) {
        error = GetLastError();
        out.clear();
        Failed(err, "cannot read", p, error);
        return ReadResult::Failed;
    }
    return ReadResult::Ok;
}

ReadResult ReadWithRetry(const fs::path& p, std::vector<uint8_t>& out, std::string& err, Retry& retry) {
    for (;;) {
        DWORD error = 0;
        const ReadResult r = ReadFileOnce(p, out, err, error);
        if (r != ReadResult::Failed || !retry.Again(error)) {
            if (r == ReadResult::Ok) err.clear();
            return r;
        }
    }
}

// A new file beside the real one. It is deleted again unless it took the place of the real one.
class TempFile {
public:
    explicit TempFile(const fs::path& target) : target_(target), path_(target) { path_ += L".new"; }
    ~TempFile() { if (made_) DeleteFileW(path_.c_str()); }
    TempFile(const TempFile&) = delete;
    TempFile& operator=(const TempFile&) = delete;

    // Writes the content and waits until it is on the disk
    bool Write(const void* data, size_t size, std::string& err, Retry& retry) {
        File f;
        for (;;) {
            f.h = CreateFileW(path_.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
            if (f.h != INVALID_HANDLE_VALUE) break;
            const DWORD error = GetLastError();
            if (!retry.Again(error)) return Failed(err, "cannot create", path_, error);
        }
        made_ = true;
        DWORD wrote = 0;
        if ((size && !WriteFile(f.h, data, DWORD(size), &wrote, nullptr)) || wrote != size || !FlushFileBuffers(f.h))
            return Failed(err, "cannot write", path_, GetLastError());
        return f.Close() || Failed(err, "cannot close", path_, GetLastError());
    }
    // One rename over the real file: there is no moment without a whole file
    bool Replace(std::string& err, Retry& retry) {
        while (!MoveFileExW(path_.c_str(), target_.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)) {
            const DWORD error = GetLastError();
            if (!retry.Again(error)) return Failed(err, "cannot replace", target_, error);
        }
        made_ = false;
        return true;
    }
private:
    fs::path target_, path_;
    bool made_ = false;
};

// One file under two spellings: other case, '/', "." and "..", relative
bool SamePath(const fs::path& a, const fs::path& b) {
    return CompareStringOrdinal(fs::absolute(a).c_str(), -1, fs::absolute(b).c_str(), -1, TRUE) == CSTR_EQUAL;
}

// Copies the file as it is now to `previous`. A missing or damaged file leaves `previous` alone.
bool KeepPrevious(const fs::path& p, const fs::path& previous, WholeCheck keepIf, std::string& err, Retry& retry) {
    std::vector<uint8_t> now;
    const ReadResult r = ReadWithRetry(p, now, err, retry);
    if (r == ReadResult::Failed) return false;
    err.clear();   // a missing file is no error here
    if (r == ReadResult::Missing || (keepIf && !keepIf(now.data(), now.size()))) return true;
    if (previous.has_parent_path()) {
        std::error_code ignored;   // a folder that cannot be made shows up in Write()
        fs::create_directories(previous.parent_path(), ignored);
    }
    TempFile copy(previous);
    return copy.Write(now.data(), now.size(), err, retry) && copy.Replace(err, retry);
}

}  // namespace

ReadResult ReadWholeFile(const fs::path& p, std::vector<uint8_t>& out, std::string& err) {
    try {
        Retry retry;
        return ReadWithRetry(p, out, err, retry);
    } catch (...) {
        out.clear();
        Fail(err, "out of memory");
        return ReadResult::Failed;
    }
}

// Order: the new content is on the disk, then the copy of the old one, then the rename. Whatever stops it in between, p is whole.
bool WriteFileSafe(const fs::path& p, const void* data, size_t size, const fs::path& previous, WholeCheck keepIf, std::string& err) {
    err.clear();
    if (size > kMaxFileBytes || (size && !data)) return Fail(err, "content missing or too big");
    try {
        fs::path fresh = p;
        fresh += L".new";
        fs::path copy = previous;
        copy += L".new";
        if (!p.has_filename()) return Fail(err, "no file name");
        if (!previous.empty() && (SamePath(previous, p) || SamePath(previous, fresh) || SamePath(copy, p)))
            return Fail(err, "the previous copy needs a name of its own");
        // a rename over these can only fail: say so before the previous copy changes
        const DWORD attributes = GetFileAttributesW(p.c_str());
        if (attributes != INVALID_FILE_ATTRIBUTES && (attributes & (FILE_ATTRIBUTE_READONLY | FILE_ATTRIBUTE_DIRECTORY)))
            return Fail(err, attributes & FILE_ATTRIBUTE_DIRECTORY ? "the target is a folder" : "the target is read-only");

        Retry retry;
        TempFile file(p);
        if (!file.Write(data, size, err, retry)) return false;
        if (!previous.empty() && !KeepPrevious(p, previous, keepIf, err, retry)) return false;
        return file.Replace(err, retry);
    } catch (...) {
        return Fail(err, "out of memory");
    }
}

}  // namespace save
