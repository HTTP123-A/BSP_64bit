// b13_core.h - B13 mission load REPLACE: decision + replay + check, host independent (claude2 b13_mission_replace,
// 09/12/2026). CHUA THU trong game.
//
// Used by missionreplace.cpp (bsp_ultra.dll, x86, live game memory) and by the offline tests (b13_golden.cpp x64 on
// the in-game captures, b13_selftest_x86.cpp on synthetic exe pages). Only std + bspdata.h (MOD\migrate\data).
//
// What is replaced: the 9 scene readers that ApplyHeaderProperties 0x4F1D70 calls. Each reader call (from its one
// call site in 0x4F1D70) is answered by replaying the pre-generated, bit-exact operations of MOD\migrate\data
// (missions_game.bspd: record / global writes, NativeString assigns, external calls, in the exe's order) instead of
// running the exe reader on the property bag. The body of 0x4F1D70 (StageScript strings, MultiPlay ints,
// IdleCamera 0x551440, AffterEffects 0x4F1B60, default weather, GroundCollision...) and the header 0x469BF0 stay exe.
//
// Every decision is taken BEFORE the first write (Decide); Replay never writes when the data is broken. A reader the
// core cannot answer is left to the exe (fallback), never half done.
#pragma once
#include <cstdint>
#include <cstring>
#include <map>
#include <string>
#include <utility>
#include <vector>

#include "bspdata.h"

namespace b13 {

using bspdata::MissionData;
using bspdata::OpTarget;
using bspdata::ReaderRec;
using bspdata::SceneRec;

constexpr int kReaders = bspdata::RdCount;   // player water weather sound map sky terrain post cloud
// exe addresses (BattlestationsPacific.exe 1.0 Steam, tools\scan_sites.txt)
constexpr uint32_t kReaderVA[kReaders] = {0x4E82F0, 0x4EB9B0, 0x4ECA30, 0x4ED690, 0x4E6C00, 0x4EE450, 0x4EE9E0, 0x4E8510, 0x4E7220};
// return address of the one call site in 0x4F1D70 (call + 5). Cloud 0x4E7220 is also called by sky (0x4EE481): that
// call is part of the sky data and is never replaced on its own.
constexpr uint32_t kReaderRet[kReaders] = {0x4F21DD, 0x4F220A, 0x4F223C, 0x4F22C5, 0x4F22E4, 0x4F2310, 0x4F232F, 0x4F234E, 0x4F236D};
constexpr uint32_t kReaderPop[kReaders] = {4, 0, 0, 0, 0, 0, 0, 0, 0};   // player: ret 4 ([esp+4] = record)
constexpr uint32_t kRecSize = 0x2000;
constexpr uint32_t kLutString = 0xE18990;       // NativeString "LUT_<mission>.tga" written at the end of terrain

enum class Why : uint8_t {
    Replaced = 0,
    Off,            // replace switched off (ini readers=, CHECK DIFF, data not open)
    NoScene,        // .scn buffer hash not in the data (scene edited / new): exe
    Caller,         // reader not called from its 0x4F1D70 site / record differs from the 469BF0 call
    Cw,             // x87 control word: not PC24/PC53, rounding not nearest or an exception unmasked
    NoVariant,      // no (linearize, PC) variant in the data
    NoBag,          // data says the exe does not call this reader (RdNoBag) but it was called
    Errors,         // RdHasErrors: the exe would crash / not modelled (SoundEffect)
    Pre,            // precondition on the live record / globals / strings failed
    WaterPtr,       // water: [rec+C18h] or [rec+C1Ch] is NULL or not writable
    Lut,            // terrain: TerrainLutName false (exe Substring would fail)
    Overlap,        // data writes raw bytes over a NativeString slot: refused (would write foreign pointers)
    BadData,        // op blob missing / unknown op kind / unknown external call line
    Memory,         // record or a global range not writable
    Count
};
inline const char* WhyName(Why w) {
    static const char* n[] = {"replaced", "off", "noscene", "caller", "cw", "novariant", "nobag", "errors",
                              "pre", "waterptr", "lut", "overlap", "baddata", "memory"};
    return unsigned(w) < unsigned(Why::Count) ? n[unsigned(w)] : "?";
}

// x87 CW the data covers: PC24 (0x007F) or PC53 (0x027F) with every exception masked and rounding to nearest.
inline bool CwOk(uint16_t cw) {
    const unsigned pc = (cw >> 8) & 3, rc = (cw >> 10) & 3;
    return (cw & 0x3F) == 0x3F && rc == 0 && (pc == 0 || pc == 2);
}

// ------------------------------------------------------------------ external calls (data 'C' lines)
// Parsed once per call; the hook turns them into exe calls (HOOK_NOTES.md table).
enum class Ext : uint8_t { ApplyMapBounds, SetBorderZoneSide, SetBushDiffuseFactor, SetBushTextureName, SetBushNormalAllowed,
                           DialogSetSlot, ScatterClouds, SetHdrParams, SetMotionBlurParams, SetUnderwaterWaveParams, Count };
struct ExtCall {
    Ext kind = Ext::Count;
    uint32_t u[3] = {0, 0, 0};      // dword args (stack order); DialogSetSlot: u[0] = record offset of the slot NativeString
    std::string s;                  // SetBushTextureName
    uint8_t mem[0x2C] = {};         // post structs (SetHdrParams 0x2C, the two others 0x20)
    uint32_t memSize = 0;
};
inline uint32_t Hex(const std::string& t, bool* ok) {
    if (t.empty() || t.size() > 8) { *ok = false; return 0; }
    uint32_t v = 0;
    for (char c : t) {
        v <<= 4;
        if (c >= '0' && c <= '9') v |= uint32_t(c - '0');
        else if (c >= 'A' && c <= 'F') v |= uint32_t(c - 'A' + 10);
        else if (c >= 'a' && c <= 'f') v |= uint32_t(c - 'a' + 10);
        else { *ok = false; return 0; }
    }
    return v;
}
// Line formats: MOD\migrate\mission\src\reader_*.cpp (m.Call) = harness t4ext/*.py (stack order, struct "mem:" fields).
inline bool ParseExt(const std::string& line, ExtCall* c) {
    std::vector<std::string> t;
    std::string q;
    size_t i = 0;
    while (i < line.size()) {
        if (line[i] == ' ') { ++i; continue; }
        if (line[i] == '"') {                       // quoted string: up to the LAST quote (texture names have no quotes)
            const size_t e = line.rfind('"');
            if (e <= i) return false;
            q = line.substr(i + 1, e - i - 1);
            t.push_back("\"");
            i = e + 1;
            continue;
        }
        const size_t e = line.find(' ', i);
        t.push_back(line.substr(i, e == std::string::npos ? std::string::npos : e - i));
        i = e == std::string::npos ? line.size() : e;
    }
    if (t.empty()) return false;
    bool ok = true;
    const std::string& k = t[0];
    auto words = [&](size_t n) { if (t.size() != n + 1) return false; for (size_t j = 0; j < n; ++j) c->u[j] = Hex(t[j + 1], &ok); return ok; };
    if (k == "ApplyMapBounds") { c->kind = Ext::ApplyMapBounds; return t.size() == 1; }
    if (k == "ScatterClouds") { c->kind = Ext::ScatterClouds; return t.size() == 1; }
    if (k == "SetBorderZoneSide") { c->kind = Ext::SetBorderZoneSide; return words(3); }
    if (k == "SetBushDiffuseFactor") { c->kind = Ext::SetBushDiffuseFactor; return words(1); }
    if (k == "SetBushNormalAllowed") { c->kind = Ext::SetBushNormalAllowed; return words(1); }
    if (k == "SetBushTextureName") {
        c->kind = Ext::SetBushTextureName;
        if (t.size() != 3 || t[2] != "\"") return false;
        c->u[0] = Hex(t[1], &ok);
        c->s = q;
        return ok && c->u[0] == c->s.size();
    }
    if (k == "DialogSetSlot") {
        c->kind = Ext::DialogSetSlot;
        if (t.size() != 4 || t[1].rfind("rec+", 0) != 0) return false;
        c->u[0] = Hex(t[1].substr(4), &ok);
        c->u[1] = Hex(t[2], &ok);
        c->u[2] = Hex(t[3], &ok);
        return ok && c->u[0] + 8 <= kRecSize;
    }
    // post: "w" = dword at the next 4-aligned offset, "b" = byte (layout of the exe stack struct, reader_post.cpp)
    const char* fmt = nullptr;
    if (k == "SetHdrParams") { c->kind = Ext::SetHdrParams; fmt = "wwwwwwwwwbw"; }
    else if (k == "SetMotionBlurParams") { c->kind = Ext::SetMotionBlurParams; fmt = "wwwwwwww"; }
    else if (k == "SetUnderwaterWaveParams") { c->kind = Ext::SetUnderwaterWaveParams; fmt = "wwwwwwww"; }
    else return false;
    if (t.size() != strlen(fmt) + 1) return false;
    uint32_t off = 0;
    for (size_t j = 0; fmt[j]; ++j) {
        const uint32_t v = Hex(t[j + 1], &ok);
        if (fmt[j] == 'w') { off = (off + 3) & ~3u; memcpy(c->mem + off, &v, 4); off += 4; }
        else { if (v > 0xFF) return false; c->mem[off] = uint8_t(v); off += 1; }
    }
    c->memSize = (off + 3) & ~3u;
    return ok && c->memSize <= sizeof c->mem;
}

// ------------------------------------------------------------------ decision
// M (memory of the host) provides:
//   bool ReadRec(uint32_t off, uint32_t n, uint8_t* dst);      record of the current call
//   bool ReadGlob(uint32_t va, uint32_t n, uint8_t* dst);
//   bool StrEmpty(uint32_t off);                               NativeString at record+off has len 0
//   uint32_t RecWord(uint32_t off);                            dword of the record (water struct pointers)
//   bool WritableTarget(OpTarget t, uint32_t off, uint32_t n); record / water struct range writable
//   bool WritableGlob(uint32_t va, uint32_t n);
struct Plan {
    const ReaderRec* rr = nullptr;
    bool lut = false;               // terrain: assign kLutString = lutName at the end
    std::string lutName;
    std::vector<ExtCall> calls;     // parsed 'C' ops, in op order
};

template <class M> Why Decide(const MissionData& d, const SceneRec& s, int reader, bool linearize, uint16_t cw,
                              const std::string& missionName, M& m, Plan* p) {
    if (!CwOk(cw)) return Why::Cw;
    const ReaderRec* rr = d.Reader(s, reader, linearize, cw);
    if (!rr) return Why::NoVariant;
    if (rr->flags & bspdata::RdNoBag) return Why::NoBag;
    if (rr->flags & bspdata::RdHasErrors || rr->errors) return Why::Errors;
    uint32_t n = 0;
    const bspdata::OpRec* o = d.Ops(*rr, &n);
    if (n != rr->ops.count || (n && !o)) return Why::BadData;
    // shape of every op + writability, before anything is written
    std::vector<std::pair<OpTarget, uint32_t>> strs;
    for (uint32_t i = 0; i < n; ++i)
        if (o[i].kind == 'S') { uint32_t off; const OpTarget t = bspdata::MapRecordAddr(o[i].addr, &off); strs.emplace_back(t, off); }
    bool water = false;
    p->calls.clear();
    for (uint32_t i = 0; i < n; ++i) {
        const uint8_t* b = d.Blob(o[i].data);
        const uint32_t len = o[i].data.len;
        if (!b && len) return Why::BadData;
        uint32_t off = 0;
        switch (o[i].kind) {
        case 'R': case 'S': {
            const OpTarget t = bspdata::MapRecordAddr(o[i].addr, &off);
            water |= t != OpTarget::Record;
            const uint32_t w = o[i].kind == 'R' ? len : 8;
            const uint32_t lim = t == OpTarget::Record ? kRecSize : bspdata::kParticleSize;
            if (off + w > lim || off + w < off) return Why::BadData;
            if (o[i].kind == 'R')
                for (const auto& st : strs)   // raw bytes over a {len, char*} slot: never (foreign pointer values)
                    if (st.first == t && off < st.second + 8 && st.second < off + len) return Why::Overlap;
            break;
        }
        case 'G': break;
        case 'C': {
            ExtCall c;
            if (!ParseExt(std::string(reinterpret_cast<const char*>(b), len), &c)) return Why::BadData;
            p->calls.push_back(std::move(c));
            break;
        }
        default: return Why::BadData;
        }
    }
    if (water) {
        for (uint32_t ptrOff : {bspdata::kRecParticlePtr, bspdata::kRecBeamPtr})
            if (m.RecWord(ptrOff) < 0x10000) return Why::WaterPtr;
    }
    // writability of every target range
    for (uint32_t i = 0; i < n; ++i) {
        uint32_t off = 0;
        const uint32_t len = o[i].data.len;
        if (o[i].kind == 'R' || o[i].kind == 'S') {
            const OpTarget t = bspdata::MapRecordAddr(o[i].addr, &off);
            if (!m.WritableTarget(t, off, o[i].kind == 'R' ? len : 8)) return Why::Memory;
        } else if (o[i].kind == 'G') {
            if (!m.WritableGlob(o[i].addr, len)) return Why::Memory;
        }
    }
    // preconditions (none in the current data, kept for new mod scenes)
    std::vector<uint8_t> tmp;
    bool readOk = true;
    const bool pre = bspdata::CheckPre(
        d, *rr,
        [&](uint32_t off, uint32_t len, uint8_t* dst) { if (!m.ReadRec(off, len, dst)) { readOk = false; memset(dst, 0xCD, len); } },
        [&](uint32_t va, uint32_t len, uint8_t* dst) { if (!m.ReadGlob(va, len, dst)) { readOk = false; memset(dst, 0xCD, len); } },
        [&](uint32_t off) { return m.StrEmpty(off); });
    if (!pre || !readOk) return Why::Pre;
    p->lut = false;
    p->lutName.clear();
    if (rr->flags & bspdata::RdNeedsMissionLut) {
        if (!bspdata::TerrainLutName(missionName, &p->lutName)) return Why::Lut;
        p->lut = !p->lutName.empty();
        if (p->lut && !m.WritableGlob(kLutString, 8)) return Why::Memory;
    }
    p->rr = rr;
    return Why::Replaced;
}

// ------------------------------------------------------------------ replay
// H provides Write(OpTarget, off, p, n), Global(va, p, n), SetString(OpTarget, off, s, n), Ext(const ExtCall&),
// GlobalString(va, s, n). The 'C' ops are dispatched through the pre-parsed Plan::calls (same order).
template <class H> struct PlanHost {
    H& h;
    const Plan& p;
    size_t next = 0;
    bool bad = false;
    void Write(OpTarget t, uint32_t off, const uint8_t* b, uint32_t n) { h.Write(t, off, b, n); }
    void Global(uint32_t va, const uint8_t* b, uint32_t n) { h.Global(va, b, n); }
    void SetString(OpTarget t, uint32_t off, const char* s, uint32_t n) { h.SetString(t, off, s, n); }
    void Call(const std::string&) { if (next < p.calls.size()) h.Ext(p.calls[next++]); else bad = true; }
};
template <class H> bool Apply(const MissionData& d, const Plan& p, H& h) {
    PlanHost<H> ph{h, p};
    if (!bspdata::Replay(d, *p.rr, ph)) return false;   // checks every blob before the first write
    if (p.lut) h.GlobalString(kLutString, p.lutName.data(), uint32_t(p.lutName.size()));
    return !ph.bad && ph.next == p.calls.size();
}

// ------------------------------------------------------------------ check (exe ran; compare its result with the data)
// Expected final state of one reader call: last write per byte / per string slot (raw bytes inside a string slot
// are skipped like DumpReader). External calls cannot be compared (counted).
struct Expect {
    std::map<std::pair<int, uint32_t>, uint8_t> bytes;        // (target, off) -> byte
    std::map<uint32_t, uint8_t> glob;
    std::map<std::pair<int, uint32_t>, std::string> strs;     // (target, off) -> content
    bool lut = false;
    std::string lutName;
    uint32_t calls = 0;
};
inline void BuildExpect(const MissionData& d, const Plan& p, Expect* e) {
    *e = Expect{};
    uint32_t n = 0;
    const bspdata::OpRec* o = d.Ops(*p.rr, &n);
    for (uint32_t i = 0; i < n; ++i) {
        const uint8_t* b = d.Blob(o[i].data);
        const uint32_t len = o[i].data.len;
        uint32_t off = 0;
        if (o[i].kind == 'R') {
            const OpTarget t = bspdata::MapRecordAddr(o[i].addr, &off);
            for (uint32_t k = 0; k < len; ++k) e->bytes[{int(t), off + k}] = b[k];
        } else if (o[i].kind == 'G') {
            for (uint32_t k = 0; k < len; ++k) e->glob[o[i].addr + k] = b[k];
        } else if (o[i].kind == 'S') {
            const OpTarget t = bspdata::MapRecordAddr(o[i].addr, &off);
            e->strs[{int(t), off}] = std::string(reinterpret_cast<const char*>(b), len);
        } else if (o[i].kind == 'C') {
            ++e->calls;
        }
    }
    for (const auto& s : e->strs)
        for (uint32_t k = 0; k < 8; ++k) e->bytes.erase({s.first.first, s.first.second + k});
    e->lut = p.lut;
    e->lutName = p.lutName;
}
// R (read live state): bool ReadTarget(OpTarget, off, n, dst), bool ReadGlob(va, n, dst),
// bool ReadString(OpTarget, off, std::string*), bool ReadGlobString(va, std::string*). Returns "" or the first diff.
template <class R> std::string Compare(const Expect& e, R& r) {
    char t[192];
    for (const auto& kv : e.bytes) {
        uint8_t v = 0;
        if (!r.ReadTarget(OpTarget(kv.first.first), kv.first.second, 1, &v)) { snprintf(t, sizeof t, "target %d +%04X unreadable", kv.first.first, kv.first.second); return t; }
        if (v != kv.second) { snprintf(t, sizeof t, "%s +%04X exe %02X data %02X", kv.first.first == 0 ? "record" : kv.first.first == 1 ? "particle" : "beam", kv.first.second, v, kv.second); return t; }
    }
    for (const auto& kv : e.glob) {
        uint8_t v = 0;
        if (!r.ReadGlob(kv.first, 1, &v)) { snprintf(t, sizeof t, "global %08X unreadable", kv.first); return t; }
        if (v != kv.second) { snprintf(t, sizeof t, "global %08X exe %02X data %02X", kv.first, v, kv.second); return t; }
    }
    for (const auto& kv : e.strs) {
        std::string s;
        if (!r.ReadString(OpTarget(kv.first.first), kv.first.second, &s)) { snprintf(t, sizeof t, "string %d +%04X unreadable", kv.first.first, kv.first.second); return t; }
        if (s != kv.second) { snprintf(t, sizeof t, "string %d +%04X exe \"%.60s\" data \"%.60s\"", kv.first.first, kv.first.second, s.c_str(), kv.second.c_str()); return t; }
    }
    if (e.lut) {
        std::string s;
        if (!r.ReadGlobString(kLutString, &s) || s != e.lutName) { snprintf(t, sizeof t, "LUT string exe \"%.60s\" data \"%.60s\"", s.c_str(), e.lutName.c_str()); return t; }
    }
    return std::string();
}

}  // namespace b13
