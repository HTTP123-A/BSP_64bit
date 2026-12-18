// mmodload_core.h - B11 [mmodload]: what the exe's .mmod parse must produce, built with mmodlib, and the compare
// against the exe's native resource (claude2 b11_mmod_hook, 09/12/2026; b11_mmod_replace 09/12: root kids for the
// root-level REPLACE, x87 float copies). CHUA THU trong game.
//
// No hooks here (mmodload.cpp owns them). x86 only: reads the exe's 32-bit structures through caphook::SafeCopy.
// Evidence for every offset: HOOK_NOTES.md section 2 (disassembly of the installed exe, same bytes as Steam bsp.exe).
#pragma once
#include <cstdint>
#include <string>
#include <vector>
#include "mmod.h"

namespace mmodload {

// ------------------------------------------------------------------ native layout (exe 0x400000, no ASLR)
struct Layout {
    // resource object (0x44 base B88260, 0x74 game resource 71B810)
    uint32_t vtGameRes = 0xCFD8CC, vtDefaultRes = 0xD63228, vtFallbackItem = 0xD631C0;
    // default floats of a new hierarchy record (B7EBC2 / B7EBF1): box lo = [0xCE4ADC] (-1e10), sphere r / box hi = [0xCE4970] (+1e10)
    uint32_t cLoAddr = 0xCE4ADC, cHiAddr = 0xCE4970;
};
constexpr uint32_t kResItems = 0x10, kResItemCount = 0x14, kResHier = 0x1C, kResHierCount = 0x20, kResBox = 0x28;
constexpr uint32_t kResGeomBegin = 0x48, kResConvexBegin = 0x58, kResAuxBegin = 0x68;   // 16-byte headers at 44/54/64: begin +4, end +8
constexpr uint32_t kRecSize = 0x84;    // hierarchy record payload (pool slot 0x88)
constexpr uint32_t kRecParent = 0x00, kRecNameLen = 0x04, kRecNameData = 0x08, kRecMatrix = 0x0C, kRecResData = 0x4C,
                   kRecResCount = 0x50, kRecResCap = 0x54, kRecFlags = 0x58, kRecSphere = 0x5C, kRecBox = 0x6C;
constexpr uint32_t kMgrFactory = 0x20, kMgrResource = 0x24;

// ------------------------------------------------------------------ expectation (exe semantics on mmodlib's tree)
struct ExpItem {
    int32_t parent = -1;
    std::string name;
    bool hasName = false;                    // a Name chunk was read (the exe resizes the name even for length 0)
    bool hasMatrix = false;                  // no Matrix chunk: the exe leaves the 64 bytes uninitialised (not compared)
    float matrix[16] = {};
    std::vector<uint32_t> res;
    uint32_t flags = 0;
    float sphere[4] = {};
    float box[6] = {};
};
// one child of the MMOD root in file order (B7F430 walks exactly these): the REPLACE loop checks every exe node
// against it (tag bytes + payload size) before it uses mmodlib's data for that node
enum KidKind { KID_OTHER = 0, KID_RESOURCE, KID_HIERARCHY, KID_BOX };
struct RootKid {
    std::string name;
    uint64_t size = 0;                       // payload size field (mmodlib re-serialises every game file byte-exact)
    int kind = KID_OTHER;
    int hier = -1;                           // KID_HIERARCHY: index into Expect::hier
    bool boxOk = false;                      // KID_BOX: payload is exactly 6 floats
    float box[6] = {};                       // KID_BOX: the 6 floats after the exe's fld/fstp (B93310)
};
struct Expect {
    bool ok = false;
    std::string why;                         // !ok: reason (not an MMOD chunk file, short payload ...)
    uint32_t version = 0;
    std::vector<std::string> resTags;        // every child of every root "Resource" container, file order
    std::vector<std::vector<ExpItem>> hier;  // one list per root "Hierarchy" container (B7F100 call order)
    size_t itemCount() const { size_t n = 0; for (auto& h : hier) n += h.size(); return n; }
    bool hasRootBox = false;
    float rootBox[6] = {};
    uint32_t nGeom = 0, nConvex = 0, nAux = 0;
    uint64_t rootSize = 0;                   // payload size of the MMOD chunk (version word + children)
    std::string rootName;                    // tag of the first chunk ("MMOD")
    std::vector<RootKid> kids;
};
struct Consts { float lo = -1e10f, hi = 1e10f; };

// BE99D0 + fstp dword (B93310 / B932E0 / B936E0): each float goes through fld/fstp, so the stored bits equal the
// file bits except a signalling NaN, which comes out quiet (invalid is masked in every game control word)
void X87CopyF(const void* src, float* dst, size_t n);
// cw = x87 control word of the thread at the exe call: the exe computes the sphere box with x87 (B7D160).
void SphereToBox(const float s[4], float out[6], uint16_t cw);
bool BuildExpect(const mmod::File& f, const Consts& c, uint16_t cw, Expect& e);

// ------------------------------------------------------------------ compare with the exe's resource
enum Cat { CAT_RES, CAT_HIER, CAT_BOX, CAT_CLASS, CAT_READ, CAT_N };
struct Report {
    uint32_t diffs[CAT_N] = {};
    uint32_t total() const { uint32_t n = 0; for (uint32_t d : diffs) n += d; return n; }
    std::vector<std::string> lines;          // first maxLines details
    size_t maxLines = 8;
    uint32_t vtConflicts = 0;
    void Add(Cat c, const std::string& s) { ++diffs[c]; if (lines.size() < maxLines) lines.push_back(s); }
};
// Reads [res] (the exe's resource object) and fills rep. Thread-safe (the tag -> item vtable map is locked).
void Compare(uint32_t res, const Expect& e, const Layout& L, Report& rep);
// tag -> item vtable map learnt from the exe (one line per tag, for the log / HOOK_NOTES)
std::string VtableMapText();

}  // namespace mmodload
