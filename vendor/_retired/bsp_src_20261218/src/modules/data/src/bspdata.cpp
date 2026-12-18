// bspdata.cpp - loader cho file .bspd (xem bspdata.h, FORMAT.md). Chi dung std; build x86 (DLL) va x64.
#include "bspdata.h"

#include <algorithm>
#include <cstdio>
#include <fstream>
#include <map>

namespace bspdata {

static const char* const kReaderNames[RdCount] = {"player", "water", "weather", "sound", "map",
                                                  "sky", "terrain", "post", "cloud"};

const char* ReaderName(uint8_t r) { return r < RdCount ? kReaderNames[r] : "?"; }

int ReaderFromName(const char* name) {
    for (int i = 0; i < RdCount; ++i)
        if (!std::strcmp(kReaderNames[i], name)) return i;
    return -1;
}

const char* StatusName(Status s) {
    switch (s) {
    case Status::Ok: return "ok";
    case Status::Missing: return "missing";
    case Status::BadHeader: return "bad-header";
    case Status::Corrupt: return "corrupt";
    case Status::WrongKind: return "wrong-kind";
    case Status::WrongMode: return "wrong-gamemode";
    case Status::Stale: return "stale";
    }
    return "?";
}

SourceReader DiskReader(const std::string& gameDir) {
    return [gameDir](const std::string& rel, std::vector<uint8_t>& out) {
        std::ifstream f(gameDir + "/" + rel, std::ios::binary);
        if (!f) return false;
        out.assign(std::istreambuf_iterator<char>(f), std::istreambuf_iterator<char>());
        return true;
    };
}

// ------------------------------------------------------------------ DataFile
Status DataFile::Open(const std::string& path, FileKind kind, int gameMode, const SourceReader* reader) {
    std::ifstream f(path, std::ios::binary);
    if (!f) { detail_ = "cannot open " + path; return Status::Missing; }
    std::vector<uint8_t> b((std::istreambuf_iterator<char>(f)), std::istreambuf_iterator<char>());
    return OpenMemory(std::move(b), kind, gameMode, reader);
}

Status DataFile::OpenMemory(std::vector<uint8_t> bytes, FileKind kind, int gameMode, const SourceReader* reader) {
    buf_ = std::move(bytes);
    sec_ = nullptr; nsec_ = 0; strs_ = nullptr; blob_ = nullptr; strsSize_ = blobSize_ = 0;
    if (buf_.size() < sizeof(FileHeader)) { detail_ = "short file"; return Status::BadHeader; }
    const FileHeader& h = Header();
    if (std::memcmp(h.magic, "BSPD", 4) || h.version != kVersion || h.headerSize != sizeof(FileHeader)) {
        detail_ = "magic/version"; return Status::BadHeader;
    }
    if (h.fileSize != buf_.size()) { detail_ = "size"; return Status::Corrupt; }
    if (Fnv1a64(buf_.data() + h.headerSize, buf_.size() - h.headerSize) != h.payloadHash) {
        detail_ = "payload hash"; return Status::Corrupt;
    }
    if (h.kind != uint16_t(kind)) { detail_ = "kind"; return Status::WrongKind; }
    if (gameMode >= 0 && h.gameMode != gameMode) { detail_ = "gamemode"; return Status::WrongMode; }
    uint64_t tbl = h.headerSize, tblEnd = tbl + uint64_t(h.sectionCount) * sizeof(SectionEntry);
    if (tblEnd > buf_.size()) { detail_ = "section table"; return Status::Corrupt; }
    sec_ = reinterpret_cast<const SectionEntry*>(buf_.data() + tbl);
    nsec_ = h.sectionCount;
    for (uint32_t i = 0; i < nsec_; ++i)
        if (sec_[i].offset < tblEnd || sec_[i].offset + sec_[i].size > buf_.size() || (sec_[i].offset & 7)) {
            detail_ = "section bounds"; return Status::Corrupt;
        }
    if (const SectionEntry* s = Find("STRS")) { strs_ = reinterpret_cast<const char*>(buf_.data() + s->offset); strsSize_ = s->size; }
    if (const SectionEntry* s = Find("BLOB")) { blob_ = buf_.data() + s->offset; blobSize_ = s->size; }
    // hash nguon
    uint32_t n = 0;
    const SourceFile* src = Array<SourceFile>("SRCS", &n);
    uint64_t set = 0xCBF29CE484222325ull;
    for (uint32_t i = 0; i < n; ++i) {
        std::string p = Str(src[i].path);
        set = Fnv1a64(p.data(), p.size(), set);
        set = Fnv1a64(&src[i].size, 8, set);
        set = Fnv1a64(&src[i].hash, 8, set);
    }
    if (set != h.sourceSetHash) { detail_ = "source set hash"; return Status::Corrupt; }
    if (reader && *reader) {
        std::vector<uint8_t> d;
        for (uint32_t i = 0; i < n; ++i) {
            std::string p = Str(src[i].path);
            d.clear();
            if (!(*reader)(p, d)) {
                if (src[i].flags & 1) { detail_ = "source missing: " + p; return Status::Stale; }
                continue;
            }
            if (d.size() != src[i].size || Fnv1a64(d.data(), d.size()) != src[i].hash) {
                detail_ = "source changed: " + p; return Status::Stale;
            }
        }
    }
    detail_.clear();
    return Status::Ok;
}

const SectionEntry* DataFile::Find(const char tag[4]) const {
    for (uint32_t i = 0; i < nsec_; ++i)
        if (!std::memcmp(sec_[i].tag, tag, 4)) return &sec_[i];
    return nullptr;
}

bool DataFile::HasSource(const std::string& rel) const {
    auto low = [](std::string s) {
        for (auto& c : s) { if (c == '\\') c = '/'; if (c >= 'A' && c <= 'Z') c = char(c + 32); }
        return s;
    };
    const std::string want = low(rel);
    uint32_t n = 0;
    const SourceFile* src = Array<SourceFile>("SRCS", &n);
    for (uint32_t i = 0; i < n; ++i)
        if (low(Str(src[i].path)) == want) return true;
    return false;
}

std::string DataFile::Str(StrRef r) const {
    if (r.len == kNullLen || !strs_ || uint64_t(r.off) + r.len > strsSize_) return std::string();
    return std::string(strs_ + r.off, r.len);
}

const char* DataFile::StrPtr(StrRef r) const {
    if (r.len == kNullLen || !strs_ || uint64_t(r.off) + r.len >= strsSize_) return nullptr;
    return strs_ + r.off;
}

const uint8_t* DataFile::Blob(BlobRef r) const {
    if (!blob_ || uint64_t(r.off) + r.len > blobSize_) return nullptr;
    return blob_ + r.off;
}

// ------------------------------------------------------------------ ClassData
Status ClassData::Open(const std::string& path, int gameMode, const SourceReader* reader) {
    // mo lai that bai khong duoc de con tro cu (buffer da giai phong)
    b_ = nullptr; nb_ = 0; d_ = nullptr; nd_ = 0;
    sec2_ = nullptr; fx_ = nullptr; em_ = nullptr; db_ = nullptr; ex_ = nullptr; wa_ = nullptr;
    Status s = DataFile::Open(path, FileKind::Classes, gameMode, reader);
    if (s == Status::Ok) Index();
    return s;
}

void ClassData::Index() {
    b_ = Array<BulletRec>("BULL", &nb_);
    d_ = Array<DeviceRec>("DEVC", &nd_);
    uint32_t n;
    sec2_ = Array<DevSectionRec>("DSEC", &n);
    fx_ = Array<DevFakeExplRec>("DFXE", &n);
    em_ = Array<DevEmberRec>("DEMB", &n);
    db_ = Array<DevBulletRec>("DBUL", &n);
    ex_ = Array<ExtXRec>("BEXX", &n);
    wa_ = Array<StrRef>("WARN", &n);
}

template <class R> static const R* ById(const R* a, uint32_t n, int32_t id) {   // ban ghi sap theo id
    uint32_t lo = 0, hi = n;
    while (lo < hi) {
        uint32_t m = (lo + hi) / 2;
        if (a[m].id < id) lo = m + 1; else hi = m;
    }
    return lo < n && a[lo].id == id ? &a[lo] : nullptr;
}

const BulletRec* ClassData::Bullet(int32_t id) const { return ById(b_, nb_, id); }
const DeviceRec* ClassData::Device(int32_t id) const { return ById(d_, nd_, id); }

// ------------------------------------------------------------------ MissionData
Status MissionData::Open(const std::string& path, const SourceReader* reader) {
    s_ = nullptr; ns_ = 0;
    Status st = DataFile::Open(path, FileKind::Missions, -1, reader);
    if (st != Status::Ok) return st;
    s_ = Array<SceneRec>("SCEN", &ns_);
    return st;
}

Status MissionData::OpenSlice(std::vector<uint8_t> bytes) {   // b10_b13_bit64
    s_ = nullptr; ns_ = 0;
    Status st = DataFile::OpenMemory(std::move(bytes), FileKind::Missions, -1, nullptr);
    if (st != Status::Ok) return st;
    s_ = Array<SceneRec>("SCEN", &ns_);
    return st;
}

const SceneRec* MissionData::FindSceneHash(uint64_t hash, uint32_t size) const {   // SCEN sap theo (hash, size)
    uint32_t lo = 0, hi = ns_;
    while (lo < hi) {
        uint32_t m = (lo + hi) / 2;
        if (s_[m].contentHash < hash || (s_[m].contentHash == hash && s_[m].size < size)) lo = m + 1; else hi = m;
    }
    return lo < ns_ && s_[lo].contentHash == hash && s_[lo].size == size ? &s_[lo] : nullptr;
}

const SceneRec* MissionData::FindScene(const void* buf, size_t size) const {
    return FindSceneHash(Fnv1a64(buf, size), uint32_t(size));
}

const SceneRec* MissionData::FindScenePath(const std::string& rel) const {
    auto low = [](std::string s) {
        for (auto& c : s) { if (c == '\\') c = '/'; if (c >= 'A' && c <= 'Z') c = char(c + 32); }
        return s;
    };
    std::string want = low(rel);
    for (uint32_t i = 0; i < ns_; ++i)
        if (low(Str(s_[i].relPath)) == want) return &s_[i];
    return nullptr;
}

const ReaderRec* MissionData::Reader(const SceneRec& s, int reader, bool linearize, uint16_t fpcw) const {
    uint32_t n = 0;
    const ReaderRec* r = Array<ReaderRec>("RDRS", &n);
    for (uint32_t i = s.readers.first; i < s.readers.first + s.readers.count && i < n; ++i)
        if (r[i].reader == reader && (r[i].linearize != 0) == linearize && (r[i].fpcw & 0xF00) == (fpcw & 0xF00))
            return &r[i];
    return nullptr;
}

const OpRec* MissionData::Ops(const ReaderRec& r, uint32_t* n) const {
    uint32_t all = 0;
    const OpRec* o = Array<OpRec>("OPS ", &all);
    if (!o || r.ops.first + r.ops.count > all) { *n = 0; return nullptr; }
    *n = r.ops.count;
    return o + r.ops.first;
}

const PreRec* MissionData::Pre(const ReaderRec& r, uint32_t* n) const {
    uint32_t all = 0;
    const PreRec* p = Array<PreRec>("PRE ", &all);
    if (!p || r.pre.first + r.pre.count > all) { *n = 0; return nullptr; }
    *n = r.pre.count;
    return p + r.pre.first;
}

// 0x469840 BSP_NativeString_Substring (giong reader_terrain.cpp)
static bool Substring(const std::string& src, int32_t start, int32_t count, std::string* out) {
    uint32_t len = uint32_t(src.size());
    uint32_t st, cnt = uint32_t(count);
    if (start < 0) { cnt += uint32_t(start); st = 0; }
    else { st = uint32_t(start); if (st > len) st = len; }
    out->clear();
    if (len == 0 || st >= len) return true;
    if (st + cnt > len) cnt = len - st;
    if (cnt > len - st) return false;
    *out = src.substr(st, cnt);
    return true;
}

bool TerrainLutName(const std::string& missionName, std::string* out) {
    out->clear();
    std::string name = missionName;
    if (name.empty()) return true;
    int32_t len = int32_t(name.size());
    size_t p = name.rfind('/');
    if (p == std::string::npos) p = name.rfind('\\');
    std::string t;
    if (p != std::string::npos) {
        if (!Substring(name, int32_t(p) + 1, len - int32_t(p) - 5, &t)) return false;
        name = t;
    }
    if (name.size() > 0x14) { if (!Substring(name, 0, 0x14, &t)) return false; }
    else { if (!Substring(name, 0, int32_t(name.size()), &t)) return false; }
    *out = "LUT_" + t + ".tga";
    return true;
}

bool CheckPre(const MissionData& d, const ReaderRec& r,
              const std::function<void(uint32_t, uint32_t, uint8_t*)>& readRec,
              const std::function<void(uint32_t, uint32_t, uint8_t*)>& readGlob,
              const std::function<bool(uint32_t)>& strEmpty) {
    uint32_t n = 0;
    const PreRec* p = d.Pre(r, &n);
    std::vector<uint8_t> tmp;
    for (uint32_t i = 0; i < n; ++i) {
        uint32_t off = 0;   // dieu kien truoc tren struct hat/tia: readRec khong doc duoc -> dung exe
        if (p[i].kind != 'g' && MapRecordAddr(p[i].addr, &off) != OpTarget::Record) return false;
        if (p[i].kind == 's') { if (!strEmpty(p[i].addr)) return false; continue; }
        const uint8_t* e = d.Blob(p[i].expect);
        if (!e) return false;
        tmp.resize(p[i].expect.len);
        if (p[i].kind == 'r') readRec(p[i].addr, p[i].expect.len, tmp.data());
        else readGlob(p[i].addr, p[i].expect.len, tmp.data());
        if (std::memcmp(tmp.data(), e, tmp.size())) return false;
    }
    return true;
}

std::string DumpReader(const MissionData& d, const ReaderRec& r, const std::string& missionName) {
    std::map<uint32_t, uint8_t> recW, globW;
    std::map<uint32_t, std::string> strs;
    std::vector<std::string> calls;
    int errors = r.errors;
    uint32_t n = 0;
    const OpRec* o = d.Ops(r, &n);
    for (uint32_t i = 0; i < n; ++i) {
        const uint8_t* b = d.Blob(o[i].data);
        std::string s(reinterpret_cast<const char*>(b), b ? o[i].data.len : 0);
        switch (o[i].kind) {
        case 'R':
            for (uint32_t k = 0; k < s.size(); ++k)
                if (o[i].addr + k < 0x2000) recW[o[i].addr + k] = uint8_t(s[k]);
            break;
        case 'G':
            for (uint32_t k = 0; k < s.size(); ++k) globW[o[i].addr + k] = uint8_t(s[k]);
            break;
        case 'S': strs[o[i].addr] = s; break;
        case 'C': calls.push_back(s); break;
        default: break;
        }
    }
    if ((r.flags & RdNeedsMissionLut) && !missionName.empty()) {
        std::string lut;
        if (TerrainLutName(missionName, &lut)) { if (!lut.empty()) calls.push_back("GSTR E18990 \"" + lut + "\""); }
        else ++errors;
    }
    // giong SceneMem::Dump (readers_common.cpp)
    std::string out;
    auto inStr = [&](uint32_t a) {
        for (auto& kv : strs)
            if (a >= kv.first && a < kv.first + 8) return true;
        return false;
    };
    auto runs = [&](const std::map<uint32_t, uint8_t>& w, const char* tag, bool rec) {
        uint32_t start = 0, prev = 0;
        std::string hex;
        bool open = false;
        char b[16];
        auto flush = [&] {
            std::snprintf(b, sizeof b, rec ? "%04X" : "%08X", start);
            out += std::string(tag) + " " + b + " " + hex + "\n";
        };
        for (auto& kv : w) {
            if (rec && inStr(kv.first)) continue;
            if (open && kv.first == prev + 1) {
                std::snprintf(b, sizeof b, "%02X", kv.second); hex += b; prev = kv.first; continue;
            }
            if (open) flush();
            open = true; start = prev = kv.first; hex.clear();
            std::snprintf(b, sizeof b, "%02X", kv.second); hex += b;
        }
        if (open) flush();
    };
    runs(recW, "R", true);
    runs(globW, "G", false);
    char b[16];
    for (auto& kv : strs) { std::snprintf(b, sizeof b, "%04X", kv.first); out += std::string("S ") + b + " \"" + kv.second + "\"\n"; }
    for (auto& c : calls) out += "C " + c + "\n";
    out += "E " + std::to_string(errors) + "\n";
    return out;
}

}  // namespace bspdata
