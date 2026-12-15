// lg_vfs64.h - VFS64 (B12 bit64, ocean-64, 09/12/2026): MPAK entry read + raw inflate in the 64-bit worker.
// CHUA THU trong game.
//
// The DLL hooks 0xBB5080 BSP_MpakProvider_MaterializeEntry (vfs64_hook.cpp). For a supported entry it posts one
// OP_VFS_REQ (archive path + chosen copy offset + sizes); the worker opens the archive itself (read only, shared), reads the
// range and, for a compressed entry, raw-inflates it (migrate\vfs\src\inflate.cpp, checked against zlib / the exe over the
// whole pack). Only the entry bytes come back (OP_VFS_RES); the DLL builds the exe's own memory stream from them.
//
// Ops (block 0x390..0x39F, lg_ipc.h):
//   OP_VFS_REQ 0x390  adapter -> worker, count 1: VfsReq + pathLen UTF-16 code units (archive path, no NUL)
//   OP_VFS_RES 0x391  worker -> adapter, count 1: VfsRes + `size` entry bytes (status VF_OK), else VfsRes only
// Rules of lg_ipc.h: fixed-width types, packed, same size x86 / x64, no pointers.
// Worker side: #define LG_VFS64_WORKER before including (needs <windows.h> and bspvfs::InflateRaw).
#pragma once
#include <cstddef>
#include <cstdint>
#include <cstring>
#include "lg_ipc.h"

namespace lg {

enum : uint16_t { OP_VFS_REQ = 0x390, OP_VFS_RES = 0x391 };
enum VfsStatus : uint32_t { VF_OK = 0, VF_BADREQ = 1, VF_OPEN = 2, VF_READ = 3, VF_INFLATE = 4, VF_TOOBIG = 5, VF_EXCEPTION = 6 };

#pragma pack(push, 1)
struct VfsReq {
    uint32_t seq;
    uint32_t flag;        // bit0: raw deflate (record+10h != 0); bit1: keep the file open (MPAK archive; a loose file is closed again)
    uint64_t offset;      // absolute file offset of the chosen copy (as 0xBB5080 seeks)
    uint32_t packed;      // record+0Ch: bytes on disk (compressed)
    uint32_t size;        // record+08h: decoded bytes (stored: bytes read)
    uint32_t pathLen;     // UTF-16 code units that follow
    uint32_t _pad;
};
static_assert(offsetof(VfsReq, seq) == 0, "VfsReq.seq");
static_assert(offsetof(VfsReq, flag) == 4, "VfsReq.flag");
static_assert(offsetof(VfsReq, offset) == 8, "VfsReq.offset");
static_assert(offsetof(VfsReq, packed) == 16, "VfsReq.packed");
static_assert(offsetof(VfsReq, size) == 20, "VfsReq.size");
static_assert(offsetof(VfsReq, pathLen) == 24, "VfsReq.pathLen");
static_assert(offsetof(VfsReq, _pad) == 28, "VfsReq._pad");
struct VfsRes {
    uint32_t seq, status, size;
    uint32_t consumed;    // compressed bytes the inflater used (stored: size)
    uint32_t us;          // worker time
    uint32_t _pad;
};
static_assert(offsetof(VfsRes, seq) == 0, "VfsRes.seq");
static_assert(offsetof(VfsRes, status) == 4, "VfsRes.status");
static_assert(offsetof(VfsRes, size) == 8, "VfsRes.size");
static_assert(offsetof(VfsRes, consumed) == 12, "VfsRes.consumed");
static_assert(offsetof(VfsRes, us) == 16, "VfsRes.us");
static_assert(offsetof(VfsRes, _pad) == 20, "VfsRes._pad");
#pragma pack(pop)
static_assert(sizeof(VfsReq) == 32 && sizeof(VfsRes) == 24, "VFS64 layout");

}  // namespace lg

#ifdef LG_VFS64_WORKER
#include <memory>
#include <mutex>
#include <string>
#include <unordered_map>
#include <vector>
#include "lg_worker.h"
#include "bspvfs.h"

namespace lg {

struct VfsModule {
    std::unordered_map<std::wstring, HANDLE> files;   // archive path -> read handle (kept open, at most 2048)
    std::vector<uint8_t> packed;                      // compressed bytes scratch
    uint64_t requests = 0, ok = 0, bytes = 0, fails = 0;
    ~VfsModule() { for (auto& f : files) CloseHandle(f.second); }
    HANDLE Open(const std::wstring& p) {
        auto it = files.find(p);
        if (it != files.end()) return it->second;
        if (files.size() >= 2048) { for (auto& f : files) CloseHandle(f.second); files.clear(); }
        HANDLE h = CreateFileW(p.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr,
                               OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL | FILE_FLAG_RANDOM_ACCESS, nullptr);
        if (h == INVALID_HANDLE_VALUE) return nullptr;
        files.emplace(p, h);
        return h;
    }
    static bool ReadAt(HANDLE h, uint64_t off, uint8_t* dst, uint32_t n) {
        while (n) {
            OVERLAPPED ov{};
            ov.Offset = DWORD(off); ov.OffsetHigh = DWORD(off >> 32);
            DWORD got = 0;
            const DWORD want = n > (1u << 30) ? (1u << 30) : n;
            if (!ReadFile(h, dst, want, &got, &ov) || got == 0) return false;
            off += got; dst += got; n -= got;
        }
        return true;
    }
};

inline void RegisterVfs(Worker& w, VfsModule& m) {
    w.RegisterOp(OP_VFS_REQ, [](void* p, const LgRec* r, RingW& out) {
        auto& m = *static_cast<VfsModule*>(p);
        LARGE_INTEGER f, t0, t1;
        QueryPerformanceFrequency(&f);
        QueryPerformanceCounter(&t0);
        ++m.requests;
        VfsRes res{};
        const uint64_t have = r->size - sizeof(LgRec);
        VfsReq q{};
        if (r->count != 1 || have < sizeof(VfsReq)) res.status = VF_BADREQ;
        else {
            std::memcpy(&q, Payload<VfsReq>(r), sizeof q);
            res.seq = q.seq;
            if (uint64_t(q.pathLen) * 2 > have - sizeof(VfsReq) || q.pathLen == 0 || q.pathLen > 4096) res.status = VF_BADREQ;
            else if (uint64_t(q.size) + sizeof(VfsRes) + 2 * sizeof(LgRec) + 64 > out.bytes / 2) res.status = VF_TOOBIG;
        }
        LgRec* o = nullptr;
        if (res.status == VF_OK) {
            std::wstring path(q.pathLen, L'\0');
            std::memcpy(&path[0], reinterpret_cast<const uint8_t*>(Payload<VfsReq>(r) + 1), size_t(q.pathLen) * 2);
            try {
                const bool keep = (q.flag & 2) != 0;
                HANDLE h = keep ? m.Open(path) : CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                                                              nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL | FILE_FLAG_SEQUENTIAL_SCAN, nullptr);
                if (h == INVALID_HANDLE_VALUE) h = nullptr;
                struct Closer { HANDLE h; ~Closer() { if (h) CloseHandle(h); } } closer{keep ? nullptr : h};
                if (!h) res.status = VF_OPEN;
                else {
                    o = out.Reserve(OP_VFS_RES, uint32_t(sizeof(VfsRes) + uint64_t(q.size)), r->tick, 1);
                    if (!o) res.status = VF_TOOBIG;
                    else {
                        uint8_t* dst = reinterpret_cast<uint8_t*>(Payload<VfsRes>(o) + 1);
                        if (!(q.flag & 1)) {
                            if (!VfsModule::ReadAt(h, q.offset, dst, q.size)) res.status = VF_READ;
                            res.consumed = q.size;
                        } else {
                            m.packed.resize(q.packed ? q.packed : 1);
                            size_t produced = 0, consumed = 0;
                            if (!VfsModule::ReadAt(h, q.offset, m.packed.data(), q.packed)) res.status = VF_READ;
                            else if (!bspvfs::InflateRaw(m.packed.data(), q.packed, dst, q.size, &produced, &consumed))
                                res.status = VF_INFLATE;
                            res.consumed = uint32_t(consumed);
                        }
                    }
                }
            } catch (...) { res.status = VF_EXCEPTION; }
        }
        QueryPerformanceCounter(&t1);
        res.us = uint32_t((t1.QuadPart - t0.QuadPart) * 1000000 / f.QuadPart);
        if (res.status == VF_OK) {
            res.size = q.size;
            std::memcpy(Payload<VfsRes>(o), &res, sizeof res);
            ++m.ok; m.bytes += q.size;
            return;
        }
        ++m.fails;
        if (o) {   // shrink is not possible: turn the reserved record into an error answer (bytes are ignored)
            std::memcpy(Payload<VfsRes>(o), &res, sizeof res);
            return;
        }
        if (LgRec* e = out.Reserve(OP_VFS_RES, sizeof(VfsRes), r->tick, 1)) std::memcpy(Payload<VfsRes>(e), &res, sizeof res);
    }, &m);
}

}  // namespace lg
#endif
