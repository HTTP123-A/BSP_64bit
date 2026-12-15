// mmodload_core.cpp - see mmodload_core.h (claude2 b11_mmod_hook, 09/12/2026; b11_mmod_replace 09/12: floats copied
// through x87 like the exe readers, root kids kept for REPLACE, the .mmod source of mmodload_src.h at the bottom).
// CHUA THU trong game.
#ifndef _CRT_SECURE_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS
#endif
#include <windows.h>
#include "mmodload_core.h"
#include "mmodload_src.h"
#ifndef MMODLOAD_EXPECT_ONLY
#include "bspvfs.h"        // MOD\migrate\vfs\include (bsp_ultra target include path)
#include "safe_probe.h"   // ultra::t_safeProbe (MOD\native\src\shared)
#endif
#include <algorithm>
#include <cstdarg>
#include <cstdio>
#include <cstring>
#include <map>

namespace mmodload {
#ifndef MMODLOAD_EXPECT_ONLY   // logic-64 09/12: the x64 worker builds only BuildExpect (lg_mmod64.h); Compare / Source stay x86
static_assert(sizeof(void*) == 4, "mmodload reads the exe's 32-bit structures: x86 only");
#endif

namespace {
#ifndef MMODLOAD_EXPECT_ONLY
bool Safe(void* dst, uint32_t src, uint32_t n) {
    if (!n) return true;
    if (src < 0x10000) return false;
    bool ok;
    ++ultra::t_safeProbe;
    __try { memcpy(dst, reinterpret_cast<const void*>(uintptr_t(src)), n); ok = true; }
    __except (EXCEPTION_EXECUTE_HANDLER) { ok = false; }
    --ultra::t_safeProbe;
    return ok;
}
uint32_t RU(uint32_t a, bool& ok) { uint32_t v = 0; if (!Safe(&v, a, 4)) ok = false; return v; }
#endif

bool Eq(const char* a, const std::string& b) { return mmod::isStructName(b, a); }   // _stricmp like the exe (BF7FBF / 425850)

std::string Lower(std::string s) { for (char& c : s) if (c >= 'A' && c <= 'Z') c = char(c + 32); return s; }
std::string F(const char* fmt, ...) {
    char b[512];
    va_list a; va_start(a, fmt);
    _vsnprintf_s(b, sizeof b, _TRUNCATE, fmt, a);
    va_end(a);
    return b;
}
uint32_t Bits(float f) { uint32_t u; memcpy(&u, &f, 4); return u; }

// leaf payload readers with the exe's reading rule: the reader takes what it needs from the front (BE9A00 u32,
// B936E0 16 floats, B932E0 4 floats, B93310 6 floats, BEA010 string) and never looks at an unread tail.
bool LeafU32(const mmod::Chunk& c, uint32_t& v) { if (c.container || c.data.size() < 4) return false; memcpy(&v, c.data.data(), 4); return true; }
bool LeafF(const mmod::Chunk& c, float* out, size_t n) { if (c.container || c.data.size() < 4 * n) return false; X87CopyF(c.data.data(), out, n); return true; }
bool LeafStr(const mmod::Chunk& c, std::string& s) {
    if (c.container) return false;
    mmod::Reader r(c.data);
    s = r.str();
    return r.ok();
}

SRWLOCK g_vtLock = SRWLOCK_INIT;
std::map<std::string, uint32_t>& VtMap() { static std::map<std::string, uint32_t> m; return m; }
}  // namespace

#if defined(_M_X64)
// x64 (worker): fld/fstp dword keeps the bits except a signalling NaN, which comes out quiet
void X87CopyF(const void* src, float* dst, size_t n) {
    const uint8_t* s = static_cast<const uint8_t*>(src);
    for (size_t i = 0; i < n; ++i) {
        uint32_t u;
        memcpy(&u, s + 4 * i, 4);
        if ((u & 0x7F800000u) == 0x7F800000u && (u & 0x7FFFFFu)) u |= 0x400000u;
        memcpy(dst + i, &u, 4);
    }
}
// x64 (worker): one float add / sub. The exe rounds c +- r at the control word's precision, then to float: for two float
// operands that equals the float result at PC24 / 53 / 64 (double rounding is innocuous for p >= 2*24+2, a denormal sum is
// exact). RC must be nearest (the DLL checks); a NaN operand is sent back to the DLL (lg_mmod64.h needLocal).
void SphereToBox(const float s[4], float out[6], uint16_t) {
    volatile float c0 = s[0], c1 = s[1], c2 = s[2], r = s[3];
    out[3] = c0 + r; out[4] = c1 + r; out[5] = c2 + r;
    out[0] = c0 - r; out[1] = c1 - r; out[2] = c2 - r;
}
#else
void X87CopyF(const void* src, float* dst, size_t n) {
    const uint8_t* s = static_cast<const uint8_t*>(src);
    for (size_t i = 0; i < n; ++i) {
        const uint8_t* a = s + 4 * i;
        float* d = dst + i;
        __asm {
            mov eax, a
            mov edx, d
            fld dword ptr [eax]
            fstp dword ptr [edx]
        }
    }
    __asm fclex
}

// B7D160 (via B7D220): hi = c + r, lo = c - r, each fld / fadd|fsub / fstp dword under the caller's x87 control word.
void SphereToBox(const float s[4], float out[6], uint16_t cw) {
    float t[6];
    const float* src = s;
    float* dst = t;
    uint16_t old = 0;
    __asm {
        fnstcw old
        fldcw cw
        mov eax, src
        mov edx, dst
        fld dword ptr [eax]
        fadd dword ptr [eax + 12]
        fstp dword ptr [edx + 12]
        fld dword ptr [eax + 4]
        fadd dword ptr [eax + 12]
        fstp dword ptr [edx + 16]
        fld dword ptr [eax + 8]
        fadd dword ptr [eax + 12]
        fstp dword ptr [edx + 20]
        fld dword ptr [eax]
        fsub dword ptr [eax + 12]
        fstp dword ptr [edx]
        fld dword ptr [eax + 4]
        fsub dword ptr [eax + 12]
        fstp dword ptr [edx + 4]
        fld dword ptr [eax + 8]
        fsub dword ptr [eax + 12]
        fstp dword ptr [edx + 8]
        fclex
        fldcw old
    }
    memcpy(out, t, sizeof t);
}
#endif

// B7EB90 on one Item container: defaults, then every child in file order, last one wins (Resource appends).
static bool BuildItem(const mmod::Chunk& item, const Consts& c, uint16_t cw, ExpItem& it, std::string& why) {
    it = ExpItem{};
    it.sphere[0] = it.sphere[1] = it.sphere[2] = 0.0f;
    it.sphere[3] = c.hi;
    for (int k = 0; k < 3; ++k) { it.box[k] = c.lo; it.box[3 + k] = c.hi; }
    if (!item.container) { why = "Item is not a container"; return false; }
    for (const mmod::Chunk& k : item.kids) {
        bool ok = true;
        if (Eq("Parent", k.name)) { uint32_t v; ok = LeafU32(k, v); it.parent = int32_t(v); }
        else if (Eq("Resource", k.name)) { uint32_t v; ok = LeafU32(k, v); if (ok) it.res.push_back(v); }
        else if (Eq("Matrix", k.name)) { ok = LeafF(k, it.matrix, 16); it.hasMatrix = it.hasMatrix || ok; }
        else if (Eq("Name", k.name)) { ok = LeafStr(k, it.name); it.hasName = true; }
        else if (Eq("Flags", k.name)) ok = LeafU32(k, it.flags);
        else if (Eq("BoundingSphere", k.name)) { ok = LeafF(k, it.sphere, 4); if (ok) SphereToBox(it.sphere, it.box, cw); }
        else if (Eq("BoundingBox", k.name)) ok = LeafF(k, it.box, 6);
        if (!ok) { why = "short or odd Item field " + k.name; return false; }
    }
    return true;
}

// B7F430 dispatch: Resource (B7E970, one item per child), Hierarchy (B7F100, Item children), BoundingBox (6 floats
// to resource+28h); every other root child is skipped.
bool BuildExpect(const mmod::File& f, const Consts& c, uint16_t cw, Expect& e) {
    e = Expect{};
    if (!f.chunked) { e.why = "not an MMOD chunk file"; return false; }
    e.version = f.version();
    e.rootSize = f.root.payloadSize();
    e.rootName = f.root.name;
    for (const mmod::Chunk& k : f.root.kids) {
        RootKid rk;
        rk.name = k.name;
        rk.size = k.payloadSize();
        if (Eq("Resource", k.name)) rk.kind = KID_RESOURCE;
        else if (Eq("Hierarchy", k.name)) { rk.kind = KID_HIERARCHY; rk.hier = int(e.hier.size()); }
        else if (Eq("BoundingBox", k.name)) { rk.kind = KID_BOX; rk.boxOk = !k.container && k.data.size() == 24 && LeafF(k, rk.box, 6); }
        e.kids.push_back(rk);
        if (Eq("Resource", k.name)) {
            if (!k.container) { e.why = "Resource is not a container"; return false; }
            for (const mmod::Chunk& r : k.kids) {
                e.resTags.push_back(r.name);
                if (Eq("GeomMesh", r.name)) ++e.nGeom;
                else if (Eq("ConvexObject", r.name)) ++e.nConvex;
                else if (Eq("Aux", r.name)) ++e.nAux;
            }
        } else if (Eq("Hierarchy", k.name)) {
            if (!k.container) { e.why = "Hierarchy is not a container"; return false; }
            e.hier.emplace_back();
            for (const mmod::Chunk& it : k.kids) {
                if (!Eq("Item", it.name)) continue;
                ExpItem x;
                if (!BuildItem(it, c, cw, x, e.why)) return false;
                e.hier.back().push_back(std::move(x));
            }
        } else if (Eq("BoundingBox", k.name)) {
            if (!LeafF(k, e.rootBox, 6)) { e.why = "short root BoundingBox"; return false; }
            e.hasRootBox = true;
        }
    }
    e.ok = true;
    return true;
}

#ifndef MMODLOAD_EXPECT_ONLY
void Compare(uint32_t res, const Expect& e, const Layout& L, Report& rep) {
    bool ok = true;
    const uint32_t vt = RU(res, ok);
    if (!ok) { rep.Add(CAT_READ, F("resource %08X unreadable", res)); return; }
    const bool game = vt == L.vtGameRes;

    // ---- resource items (B87AA0 primary list, all tags, unknown tags = fallback item)
    const uint32_t nItems = RU(res + kResItemCount, ok), items = RU(res + kResItems, ok);
    std::vector<uint32_t> ptr;
    if (nItems != e.resTags.size()) rep.Add(CAT_RES, F("resource count exe %u lib %u", nItems, unsigned(e.resTags.size())));
    const uint32_t nr = (std::min)(nItems, uint32_t(e.resTags.size()));
    if (nr && nr < 0x100000) {
        ptr.resize(nr);
        if (!Safe(ptr.data(), items, 4 * nr)) { rep.Add(CAT_READ, "resource item array unreadable"); ptr.clear(); }
    }
    for (uint32_t i = 0; i < ptr.size(); ++i) {
        bool o2 = true;
        const uint32_t ivt = ptr[i] ? RU(ptr[i], o2) : 0;
        if (!o2) { rep.Add(CAT_READ, F("resource %u item %08X unreadable", i, ptr[i])); continue; }
        const std::string tag = Lower(e.resTags[i]);
        AcquireSRWLockExclusive(&g_vtLock);
        auto it = VtMap().find(tag);
        if (it == VtMap().end()) VtMap().emplace(tag, ivt);
        else if (it->second != ivt) { ++rep.vtConflicts; }
        ReleaseSRWLockExclusive(&g_vtLock);
    }

    // ---- classified lists of the game resource (71BB40: Aux +64, ConvexObject +54, GeomMesh +44)
    if (game && ptr.size() == e.resTags.size()) {
        struct LS { uint32_t at; const char* tag; uint32_t want; } ls[3] = {
            {kResGeomBegin, "GeomMesh", e.nGeom}, {kResConvexBegin, "ConvexObject", e.nConvex}, {kResAuxBegin, "Aux", e.nAux}};
        for (const LS& l : ls) {
            const uint32_t b = RU(res + l.at, ok), en = RU(res + l.at + 4, ok);
            const uint32_t n = (en >= b) ? (en - b) / 4 : 0xFFFFFFFFu;
            if (n != l.want) { rep.Add(CAT_CLASS, F("%s list exe %u lib %u", l.tag, n, l.want)); continue; }
            std::vector<uint32_t> got(n);
            if (n && !Safe(got.data(), b, 4 * n)) { rep.Add(CAT_READ, F("%s list unreadable", l.tag)); continue; }
            uint32_t k = 0;
            for (size_t i = 0; i < e.resTags.size() && k < n; ++i)
                if (Eq(l.tag, e.resTags[i])) {
                    if (got[k] != ptr[i]) { rep.Add(CAT_CLASS, F("%s list [%u] = %08X, resource %u = %08X", l.tag, k, got[k], unsigned(i), ptr[i])); break; }
                    ++k;
                }
        }
    }

    // ---- root bounding box (B7F51C: six words to resource+28h; constructor zeroed +10..+40)
    {
        float got[6], want[6] = {};
        if (e.hasRootBox) memcpy(want, e.rootBox, sizeof want);
        if (!Safe(got, res + kResBox, sizeof got)) rep.Add(CAT_READ, "root box unreadable");
        else if (memcmp(got, want, sizeof got) != 0)
            rep.Add(CAT_BOX, F("root box exe %08X.. lib %08X.. (%g %g %g / %g %g %g)", Bits(got[0]), Bits(want[0]), got[0], got[1], got[2], got[3], got[4], got[5]));
    }

    // ---- hierarchy records (B7EB90 -> B87AE0)
    const uint32_t nHier = RU(res + kResHierCount, ok), hier = RU(res + kResHier, ok);
    const size_t want = e.itemCount();
    if (nHier != want) rep.Add(CAT_HIER, F("hierarchy count exe %u lib %u", nHier, unsigned(want)));
    const uint32_t nh = (std::min)(nHier, uint32_t(want));
    std::vector<uint32_t> recs(nh);
    if (nh && (nh > 0x100000 || !Safe(recs.data(), hier, 4 * nh))) { rep.Add(CAT_READ, "hierarchy array unreadable"); return; }
    uint32_t i = 0;
    for (const auto& h : e.hier)
        for (const ExpItem& x : h) {
            if (i >= nh) return;
            uint8_t r[kRecSize];
            if (!Safe(r, recs[i], kRecSize)) { rep.Add(CAT_READ, F("item %u record %08X unreadable", i, recs[i])); ++i; continue; }
            auto U = [&](uint32_t o) { uint32_t v; memcpy(&v, r + o, 4); return v; };
            const char* nm = x.name.c_str();
            if (int32_t(U(kRecParent)) != x.parent) rep.Add(CAT_HIER, F("item %u '%s' parent exe %d lib %d", i, nm, int32_t(U(kRecParent)), x.parent));
            const uint32_t nl = U(kRecNameLen);
            std::string gotName;
            if (nl != x.name.size()) rep.Add(CAT_HIER, F("item %u '%s' name length exe %u lib %u", i, nm, nl, unsigned(x.name.size())));
            else if (nl) {
                gotName.resize(nl);
                if (!Safe(&gotName[0], U(kRecNameData), nl)) rep.Add(CAT_READ, F("item %u name unreadable", i));
                else if (gotName != x.name) rep.Add(CAT_HIER, F("item %u name exe '%s' lib '%s'", i, gotName.c_str(), nm));
            }
            if (x.hasMatrix && memcmp(r + kRecMatrix, x.matrix, 64) != 0) {
                int j = 0;
                while (j < 16 && memcmp(r + kRecMatrix + 4 * j, &x.matrix[j], 4) == 0) ++j;
                rep.Add(CAT_HIER, F("item %u '%s' matrix[%d] exe %08X lib %08X", i, nm, j, U(kRecMatrix + 4 * j), Bits(x.matrix[j])));
            }
            const uint32_t nres = U(kRecResCount);
            if (nres != x.res.size()) rep.Add(CAT_HIER, F("item %u '%s' resource refs exe %u lib %u", i, nm, nres, unsigned(x.res.size())));
            else if (nres) {
                std::vector<uint32_t> g(nres);
                if (!Safe(g.data(), U(kRecResData), 4 * nres)) rep.Add(CAT_READ, F("item %u refs unreadable", i));
                else if (memcmp(g.data(), x.res.data(), 4 * nres) != 0) rep.Add(CAT_HIER, F("item %u '%s' resource refs differ (exe %u lib %u first)", i, nm, g[0], x.res[0]));
            }
            if (U(kRecFlags) != x.flags) rep.Add(CAT_HIER, F("item %u '%s' flags exe %u lib %u", i, nm, U(kRecFlags), x.flags));
            if (memcmp(r + kRecSphere, x.sphere, 16) != 0) rep.Add(CAT_HIER, F("item %u '%s' sphere exe %08X lib %08X (r)", i, nm, U(kRecSphere + 12), Bits(x.sphere[3])));
            if (memcmp(r + kRecBox, x.box, 24) != 0) {
                int j = 0;
                while (j < 6 && memcmp(r + kRecBox + 4 * j, &x.box[j], 4) == 0) ++j;
                rep.Add(CAT_HIER, F("item %u '%s' box[%d] exe %08X lib %08X", i, nm, j, U(kRecBox + 4 * j), Bits(x.box[j])));
            }
            ++i;
        }
}

std::string VtableMapText() {
    std::string s;
    AcquireSRWLockShared(&g_vtLock);
    for (auto& kv : VtMap()) s += F("%s=%08X ", kv.first.c_str(), kv.second);
    ReleaseSRWLockShared(&g_vtLock);
    return s;
}


// ================================================================== .mmod source (mmodload_src.h)
namespace {
bool ExtEq(const std::string& a, const std::string& b) { return _stricmp(a.c_str(), b.c_str()) == 0; }
std::string Slash(std::string s) { for (char& ch : s) if (ch == '\\') ch = '/'; return s; }
std::wstring JoinW(const std::wstring& root, const std::string& rel) {
    std::string r = rel;
    for (char& ch : r) if (ch == '/') ch = '\\';
    while (!r.empty() && r[0] == '\\') r.erase(0, 1);
    std::wstring w(r.size() + 1, L'\0');
    const int n = MultiByteToWideChar(CP_ACP, 0, r.c_str(), int(r.size()), &w[0], int(w.size()));   // exe names are ANSI
    w.resize(n > 0 ? size_t(n) : 0);
    if (root.empty()) return w;
    return root + (root.back() == L'\\' ? L"" : L"\\") + w;
}
bool IsDir(const std::wstring& p) { const DWORD a = GetFileAttributesW(p.c_str()); return a != INVALID_FILE_ATTRIBUTES && (a & FILE_ATTRIBUTE_DIRECTORY); }
bool IsFile(const std::wstring& p) { const DWORD a = GetFileAttributesW(p.c_str()); return a != INVALID_FILE_ATTRIBUTES && !(a & FILE_ATTRIBUTE_DIRECTORY); }
std::string Ansi(const std::wstring& w) {
    const int n = WideCharToMultiByte(CP_ACP, 0, w.c_str(), int(w.size()), nullptr, 0, nullptr, nullptr);
    std::string s(size_t(n > 0 ? n : 0), '\0');
    if (n > 0) WideCharToMultiByte(CP_ACP, 0, w.c_str(), int(w.size()), &s[0], n, nullptr, nullptr);
    return s;
}
}  // namespace

void CandidateNames(const std::string& name, const SrcConfig& c, std::vector<std::string>& out) {
    out.clear();
    const std::string n = Slash(name);                         // 0xBDDCB0: '\' -> '/' in place
    auto add = [&](const std::string& s) {
        for (const std::string& o : out) if (_stricmp(o.c_str(), s.c_str()) == 0) return;   // the VFS ignores case
        out.push_back(s);
    };
    add(n);                                                    // 0xBDDCD0 BSP_VFS_ResolveInMounts(name)
    const size_t slash = n.rfind('/');                         // 0xBDDCE8 rfind("/") (0xCE7898)
    const size_t start = slash == std::string::npos ? 0 : slash + 1;
    const size_t dot = n.find('.', start);                     // 0xBDDD25 strcspn(".") from the base name
    if (n.empty() || dot == std::string::npos || dot < 1) return;
    const std::string ext = n.substr(dot + 1), path = n.substr(0, dot), base = n.substr(start, dot - start);
    if (!ExtEq(ext, c.ext)) return;                            // the prefix table is keyed by extension
    for (const std::string& p : c.prefixes) add(Slash(p) + path + "." + ext);   // 0xBDDDE8 BDDAA0(path, ext)
    if (base.empty()) return;
    for (const std::string& p : c.prefixes) add(Slash(p) + base + "." + ext);   // 0xBDE074 BDDAA0(base, ext): no group
}

Source::~Source() {
    // the DLL keeps its Source for the whole process; tests may destroy one after the mount thread finished
    if (event_) { WaitForSingleObject(event_, INFINITE); CloseHandle(event_); }
    delete static_cast<bspvfs::Vfs*>(vfs_);
}

void Source::Configure(const SrcConfig& c) { c_ = c; }

bool Source::Mount(std::string* report) {
    std::string rep;
    bool any = false;
    if (c_.mode == 1) {
        auto* v = new bspvfs::Vfs();
        const ULONGLONG t0 = GetTickCount64();
        std::string err;
        if (c_.mountDir) {
            if (v->MountDirectory(c_.root, 10, &err)) any = true;
            else rep += "dir " + Ansi(c_.root) + " failed (" + err + "); ";
        }
        const std::wstring mp = c_.root + L"\\mpak";
        size_t nMpak = 0;
        if (c_.mountMpak && IsDir(mp)) nMpak += v->MountAllMpak(mp, 0);
        if (!c_.extraMpak.empty()) {
            if (IsDir(c_.extraMpak)) nMpak += v->MountAllMpak(c_.extraMpak, -1);
            else rep += "extra pack folder " + Ansi(c_.extraMpak) + " missing; ";
        }
        if (nMpak) any = true;
        const std::wstring pk = c_.root + L"\\bsp.mpkg";
        if (c_.mountMpkg && IsFile(pk)) {
            std::vector<uint8_t> key;
            if (!bspvfs::LoadMpkgKeyFromExe(c_.exePath, key)) rep += "mpkg key not readable from the exe; ";
            else if (v->MountMpkg(pk, key, 5, &err)) any = true;
            else rep += "mpkg failed (" + err + "); ";
        }
        size_t dirN = 0, packN = 0, mpkgN = 0;
        for (auto& m : v->Mounts()) {
            if (m.kind == bspvfs::Archive::Kind::Directory) dirN += m.entries;
            else if (m.kind == bspvfs::Archive::Kind::Mpak) packN += m.entries;
            else mpkgN += m.entries;
        }
        rep = F("vfs: %u mounts (dir %u entries, mpak %u archives %u entries, mpkg %u entries) in %u ms; ", unsigned(v->Mounts().size()),
                unsigned(dirN), unsigned(nMpak), unsigned(packN), unsigned(mpkgN), unsigned(GetTickCount64() - t0)) + rep;
        vfs_ = v;
    } else {
        any = IsDir(c_.root);
        rep = "file: loose files under " + Ansi(c_.root) + "; ";
    }
    report_ = rep;
    if (report) *report = rep;
    _InterlockedExchange(&ready_, 1);
    return any;
}

unsigned long __stdcall Source::Thread(void* self) {
    Source* s = static_cast<Source*>(self);
    try { s->Mount(nullptr); } catch (...) { s->report_ = "vfs: mount threw a C++ exception"; _InterlockedExchange(&s->ready_, 1); }
    SetEvent(s->event_);
    return 0;
}

void Source::Start() {
    if (c_.mode != 1) { Mount(nullptr); return; }
    event_ = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    HANDLE th = event_ ? CreateThread(nullptr, 0, &Source::Thread, this, 0, nullptr) : nullptr;
    if (th) { CloseHandle(th); return; }
    Mount(nullptr);                                            // no thread: mount now
    if (event_) SetEvent(event_);
}

bool Source::WaitReady(uint32_t ms) const {
    if (ready_) return true;
    if (!event_) return ready_ != 0;
    WaitForSingleObject(event_, ms);
    return ready_ != 0;
}

std::string Source::MountReport() const { return ready_ ? report_ : std::string("not mounted yet"); }

SrcResult Source::Load(const char* name, uint64_t maxBytes, std::vector<uint8_t>& out) const {
    SrcResult r;
    std::vector<std::string> cands;
    CandidateNames(name, c_, cands);
    if (c_.mode == 1) {
        if (!WaitReady(c_.waitMs) || !vfs_) { r.err = SRC_NOT_READY; return r; }
        const auto* v = static_cast<const bspvfs::Vfs*>(vfs_);
        for (size_t i = 0; i < cands.size(); ++i) {
            const bspvfs::Vfs::Hit h = v->Resolve(cands[i]);   // 0xBDD6E0: every mount, priority order
            if (!h.archive) continue;
            r.resolved = cands[i];
            r.cand = int(i);
            r.kind = int(h.archive->GetKind());
            r.size = h.archive->At(size_t(h.index)).size;
            if (r.kind == int(bspvfs::Archive::Kind::Directory)) {   // the directory index keeps the scan-time size
                WIN32_FILE_ATTRIBUTE_DATA fa{};
                if (GetFileAttributesExW(JoinW(c_.root, h.archive->At(size_t(h.index)).name).c_str(), GetFileExInfoStandard, &fa))
                    r.size = (uint64_t(fa.nFileSizeHigh) << 32) | fa.nFileSizeLow;
            }
            if (r.size > maxBytes) { r.err = SRC_TOO_BIG; return r; }
            out.clear();
            if (!h.archive->ReadEntry(size_t(h.index), out) || out.size() != r.size) { r.err = SRC_READ_FAIL; return r; }
            r.err = SRC_OK;
            return r;
        }
        r.err = SRC_NOT_FOUND;
        return r;
    }
    for (size_t i = 0; i < cands.size(); ++i) {
        const std::wstring p = JoinW(c_.root, cands[i]);
        HANDLE fh = CreateFileW(p.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr, OPEN_EXISTING,
                                FILE_FLAG_SEQUENTIAL_SCAN, nullptr);
        if (fh == INVALID_HANDLE_VALUE) { r.winErr = GetLastError(); continue; }
        r.resolved = cands[i];
        r.cand = int(i);
        r.kind = -1;
        LARGE_INTEGER sz{};
        GetFileSizeEx(fh, &sz);
        r.size = uint64_t(sz.QuadPart);
        if (r.size > maxBytes) { CloseHandle(fh); r.err = SRC_TOO_BIG; return r; }
        out.assign(size_t(r.size), 0);
        DWORD got = 0;
        const BOOL ok = out.empty() ? TRUE : ReadFile(fh, out.data(), DWORD(out.size()), &got, nullptr);
        CloseHandle(fh);
        r.err = (ok && got == out.size()) ? SRC_OK : SRC_READ_FAIL;
        return r;
    }
    r.err = SRC_NOT_FOUND;
    return r;
}

#endif  // MMODLOAD_EXPECT_ONLY
}  // namespace mmodload
