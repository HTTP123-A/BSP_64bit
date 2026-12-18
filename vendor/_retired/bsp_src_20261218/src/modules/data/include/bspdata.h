// bspdata.h - dinh dang du lieu nhi phan sinh truoc (B10 class + B13 man) va loader, C++17, x86 + x64.
// claude2 b10_b13_replace_data 09/12/2026. Mo ta day du: MOD\migrate\data\FORMAT.md.
//
// File ".bspd": header 64 byte, bang section (24 byte moi muc), roi cac section. Moi so little-endian, moi
// struct POD co kich thuoc co dinh (static_assert ben duoi) nen x86 DLL va x64 tool doc cung mot file.
// Chuoi: StrRef {off, len} vao section STRS (len = kNullLen: chuoi NULL). Byte tho: BlobRef vao BLOB.
//
// Loader chi dung std (khong Lua, khong bspmission): DLL 32-bit nap duoc. Kiem tra khi mo:
//   magic/version/kind, kich thuoc, FNV-1a 64 cua phan payload (hong file), GameMode, va HASH NGUON: moi file
//   nguon (Lua class / thu vien .enums .props) doc lai qua callback roi so size + FNV-1a 64. Lech -> Stale:
//   noi goi (hook) phai quay ve exe. Man (.scn) tra theo hash noi dung buffer, nen man sua roi chi la "khong co".
#pragma once
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <functional>
#include <string>
#include <vector>

namespace bspdata {

constexpr uint32_t kVersion = 2;   // 2: BulletRec them id effect tho; bo dieu kien truoc vo hieu (review 09/12)
constexpr uint32_t kNullLen = 0xFFFFFFFFu;
constexpr uint32_t kNone = 0xFFFFFFFFu;

enum class FileKind : uint16_t { Classes = 1, Missions = 2 };

// ------------------------------------------------------------------ hash (FNV-1a 64, phat hien thay doi, khong bao mat)
inline uint64_t Fnv1a64(const void* p, size_t n, uint64_t h = 0xCBF29CE484222325ull) {
    const uint8_t* s = static_cast<const uint8_t*>(p);
    for (size_t i = 0; i < n; ++i) { h ^= s[i]; h *= 0x100000001B3ull; }
    return h;
}

// ------------------------------------------------------------------ khung file
#pragma pack(push, 1)
struct FileHeader {               // 64 byte
    char magic[4];                // "BSPD"
    uint16_t version;             // kVersion
    uint16_t kind;                // FileKind
    uint32_t headerSize;          // 64
    uint32_t sectionCount;
    uint64_t fileSize;
    uint64_t payloadHash;         // FNV-1a 64 cua byte [headerSize, fileSize)
    int32_t gameMode;             // classes: 0 arcade / 1 realistic ; missions: -1
    uint32_t flags;
    uint64_t sourceSetHash;       // FNV cua (path, size, hash) moi file nguon theo thu tu SRCS
    char generator[16];           // "bd_gen1"
};
struct SectionEntry {             // 24 byte
    char tag[4];
    uint32_t count;               // so phan tu (section mang struct) hoac 0
    uint64_t offset;
    uint64_t size;
};
struct StrRef { uint32_t off, len; };     // len == kNullLen: NULL
struct BlobRef { uint32_t off, len; };
struct Range { uint32_t first, count; };  // chi so vao mot section mang

struct SourceFile {               // SRCS, 32 byte
    StrRef path;                  // tuong doi thu muc game, '/' , chu thuong
    uint64_t size;
    uint64_t hash;                // Fnv1a64(noi dung)
    uint32_t flags;               // 1 = bat buoc (thieu -> Stale)
    uint32_t pad;
};

// ---------- classes ----------
// Lenh goi host (handle) ma reader exe goi; loader goi lai DUNG THU TU exe (Materialize, bspdata_b10.h).
enum class HostOp : uint8_t {
    Null = 0,          // H::Null()
    Effect = 1,        // 00870CD0 Effect(arg, flag)
    EffectByName = 2,  // 00871BA0 EffectByName(str, flag)
    Mesh = 3,          // 007188A0 Mesh(str)
    BulletClass = 4,   // 006EA910 BulletClass(arg)
    Soldier = 5,       // 004B1400 Soldier(str)
    EffectOrName = 6,  // Effect(arg, flag); null -> EffectByName(str, flag)   (Damage.Sections[].FireEfx)
};
struct HostRef {                  // 16 byte
    uint8_t op;                   // HostOp
    uint8_t flag;
    uint16_t pad;
    int32_t arg;
    StrRef str;
};

enum RowStatus : uint8_t { RowOk = 0, RowNull = 1, RowCrash = 2, RowNotTable = 3 };
enum RowFlags : uint32_t {
    RowHasMetatable = 1,          // bang co metatable / gia tri ham: van tinh fingerprint nhung khuyen quay ve exe
    RowUnhashable = 2,            // co function/userdata/thread trong cay
    RowOddTypes = 4,              // dan: field sai kieu ma bo doc C++ khong giong exe (hoac exe sap) -> dung exe
};

struct BulletRec {                // BULL (006E8770 + nhanh): gia tri reader exe ghi, chua qua host
    int32_t id;                   // khoa so cua Bullets
    uint8_t status;               // RowStatus (Null: Type khong ten lop nao)
    uint8_t kind;                 // b10::Kind + 1 (0 = Unknown)
    uint8_t explWaterHit, noGravity, hasBlast, hasDecals, antiAir, pad0;
    uint32_t rowFlags;
    uint64_t fingerprint;         // FNV cua hang Lua (thu tu next), xem FORMAT.md
    StrRef type, name, comment, mesh, smallPayloadIcon, bigPayloadIcon, decalLandscape, decalOther;
    int32_t explWater, explGround, explAir, explArmor, explLightArmor, travel, travel2, waterTravel;
    int32_t explUnderWaterArmor, explDeepUnderWaterArmor, timeOutEfx, waterSplashEfx, minRange;
    float flyTime, damageMin, damageMax, waterDamage, fireDamage, fireChance, mass, v0, range;
    float blastRange, blastDamageMin, blastDamageMax;
    float maxWaterHitVel, maxFall, waterTravelSpeed, headingTurn, homingHorzTurnSpeed, homingVertTurnSpeed;
    float v0RandomFactor, diveSpeed, diveMinDepth, diveMaxDepth, vMax, acceleration, ignitionDelay;
    // BulletClassExt (khoa MOI, exe goc khong doc)
    StrRef extShellType;
    double extArmorPen, extFuseDelay, extHEFill;
    int32_t extHEEfx;
    Range extX;                   // -> BEXX
    Range extWarn;                // -> WARN (StrRef)
    // gia tri Lua THO cua 3 effect ma exe dien thay theo HANDLE (MaterializeBullet); explLightArmor... o tren la luat
    // theo id cua b10_classes.h (giu de so voi b10_dump)
    int32_t rawExplLightArmor, rawExplUnderWaterArmor, rawExplDeepUnderWaterArmor;
};
struct ExtXRec {                  // BEXX: khoa X_*
    StrRef key;
    uint8_t type;                 // 0 number, 1 string, 2 boolean
    uint8_t b;
    uint16_t pad;
    uint32_t pad2;
    double n;
    StrRef s;
};

struct DeviceRec {                // DEVC: ket qua 00443090 (ResolveFromLua) cho DeviceClass[id]
    int32_t id;
    uint8_t status;               // RowOk / RowNull (Type la) / RowCrash (exe sap: quay ve exe)
    uint8_t typeIndex;            // b10vd::kDeviceTypes (0..6)
    uint8_t hasName, unique;
    uint32_t rowFlags;
    uint64_t fingerprint;
    StrRef name, mesh, comment;
    float hp, armour;
    int32_t explosionType;
    int32_t refcount;             // sau ResolveFromLua (luon 1)
    HostRef explosionEfx, loadedBulletMesh;
    uint8_t hasFunction, shadowCastEnable, reflectionEnable, aimFeedback, addsSpeed, hideAmmo;
    uint8_t hasBackSpeedStart, hasBackSpeedFact, hasFrontSpeedStart, pad[3];
    int32_t function;
    float horzRotSpeed, vertRotSpeed, slowRotLimit, backSpeedStart, backSpeedFact, frontSpeedStart, distMax;
    int32_t oneTimeBulletAmount;
    float multiBulletConeAngle, heatUpRate, coolDownRate;
    float launchSpeed, repeatTime;
    float vertRotAngle, catapultE0, planeStartPosZ, planeStartPosY;
    uint32_t platformWords[41];
    Range sections, fakeExplosions, emberkek, bullets;   // -> DSEC DFXE DEMB DBUL
    StrRef crashWhy;
};
struct DevSectionRec {            // DSEC (thu tu next cua Damage.Sections)
    int32_t mshCategory, index;
    HostRef fireEfx;              // op EffectOrName (str "BigFire")
    float failureChance, failureDamageThreshold;
};
struct DevFakeExplRec {           // DFXE
    float f0;
    int32_t i4, i8;
    HostRef efx;
};
struct DevEmberRec {              // DEMB (thu tu next; trung khoa: cai sau ghi de, giu nhu exe)
    int32_t key;
    HostRef soldier;
};
struct DevBulletRec {             // DBUL (thu tu next cua Bullet)
    float throw_, wind;
    HostRef fireEfx, contFireEfx, fireRumble, contFireRumble, bullet;
    float playerCameraShake;
    int32_t ammo, tracerRatio;
    float reloadTime0, reloadTime1, barrelDelayTime;
};

// SNAP: anh chup bang Lua (dau vao cho reader chay tren SnapLua, va cho bo doc vehicle khi port xong)
enum SnapType : uint8_t { SnNil = 0, SnBool = 1, SnNumber = 3, SnString = 4, SnTable = 5, SnOther = 9 };
struct SnapValue {                // 16 byte
    uint8_t type;                 // SnapType
    uint8_t b;
    uint16_t pad;
    uint32_t u;                   // string: STRS off ; table: chi so SNTB ; other: ma kieu Lua
    uint64_t bits;                // number: bit double ; string: do dai
    double Num() const { double d; std::memcpy(&d, &bits, 8); return d; }
};
struct SnapTable {                // SNTB
    Range pairs;                  // -> SNKV (thu tu next cua Lua 5.1.5)
    uint32_t flags;               // 1 = co metatable (khong chup)
};
struct SnapPair { SnapValue k, v; };   // SNKV
struct SnapRoot {                 // SNRT: bang toan cuc da chup
    StrRef name;                  // "Bullets" / "DeviceClass" / "VehicleClass"
    uint32_t table;               // chi so SNTB
    uint32_t pad;
};

// ---------- missions ----------
struct SceneRec {                 // SCEN
    uint64_t contentHash;         // Fnv1a64(buffer .scn)
    uint32_t size;
    uint32_t pad;
    StrRef relPath;               // chi de bao cao / tra theo ten
    uint8_t hdrOk, precache, hasUid, pad1;
    int32_t uid, nextUid, hdrErrors;
    uint32_t rootBag;             // BAGS, kNone khi khong co
    Range readers;                // -> RDRS
};
struct BagRec { Range recs; int32_t nextOrdinal; };   // BAGS
struct PropRec {                  // PREC (thu tu chen cua bag)
    StrRef key;
    int32_t type;
    uint32_t v0, v1, v2;
    StrRef str;                   // kieu 2 (len kNullLen = con tro NULL) / kieu 5 ten
    int32_t refKind;
    uint32_t bag;                 // kieu 6: BAGS
    BlobRef arr;
    uint32_t elemCount;
    int32_t ordinal;
    StrRef declName;
};
enum ReaderId : uint8_t { RdPlayer, RdWater, RdWeather, RdSound, RdMap, RdSky, RdTerrain, RdPost, RdCloud, RdCount };
enum ReaderFlags : uint32_t {
    RdHasErrors = 1,              // C++ dem cho exe se sap (E>0): KHONG thay, quay ve exe
    RdNeedsMissionLut = 2,        // terrain: them GSTR "LUT_<ten>.tga" theo ten nhiem vu luc chay (TerrainLutName)
    RdNoBag = 4,                  // header khong co bag con: exe khong goi reader
};
struct ReaderRec {                // RDRS: 1 bien the (linearize, fpcw)
    uint8_t reader;               // ReaderId
    uint8_t linearize;
    uint16_t fpcw;                // 0x7F PC24 / 0x27F PC53
    uint32_t flags;
    int32_t errors;
    Range ops;                    // -> OPS
    Range pre;                    // -> PRE (dieu kien truoc: byte/chuoi doc truoc khi ghi)
};
struct OpRec {                    // OPS: theo dung thu tu exe
    uint8_t kind;                 // 'R' ghi record, 'G' ghi toan cuc (VA), 'S' gan NativeString record+addr, 'C' loi goi
    uint8_t pad[3];
    uint32_t addr;
    BlobRef data;                 // byte (R/G), chuoi (S), dong loi goi dang harness (C)
};
struct PreRec {                   // PRE
    uint8_t kind;                 // 'r' record, 'g' toan cuc, 's' NativeString phai rong
    uint8_t pad[3];
    uint32_t addr;
    BlobRef expect;               // byte mong doi (r/g), rong voi 's'
};
#pragma pack(pop)

static_assert(sizeof(FileHeader) == 64, "FileHeader");
static_assert(sizeof(SectionEntry) == 24, "SectionEntry");
static_assert(sizeof(SourceFile) == 32, "SourceFile");
static_assert(sizeof(HostRef) == 16, "HostRef");
static_assert(sizeof(SnapValue) == 16, "SnapValue");
static_assert(sizeof(BulletRec) == 304, "BulletRec");

// water 0x4EB180 / 0x4EB5A0 ghi hai struct 0x60 byte NGOAI record, qua con tro [rec+0xC18] (WaterParticle) va
// [rec+0xC1C] (Beam). Trong du lieu, op cua chung mang dia chi GIA 0x1E00 / 0x1F00 (anh cua bspmission): KHONG duoc
// ghi vao record+addr.
constexpr uint32_t kParticleImg = 0x1E00, kBeamImg = 0x1F00, kParticleSize = 0x60;
constexpr uint32_t kRecParticlePtr = 0xC18, kRecBeamPtr = 0xC1C;
enum class OpTarget : uint8_t { Record, WaterParticle, WaterBeam };
inline OpTarget MapRecordAddr(uint32_t addr, uint32_t* off) {
    if (addr >= kParticleImg && addr < kParticleImg + kParticleSize) { *off = addr - kParticleImg; return OpTarget::WaterParticle; }
    if (addr >= kBeamImg && addr < kBeamImg + kParticleSize) { *off = addr - kBeamImg; return OpTarget::WaterBeam; }
    *off = addr;
    return OpTarget::Record;
}

const char* ReaderName(uint8_t r);            // "player" ... "cloud" (ten harness T4)
int ReaderFromName(const char* name);         // -1 neu khong co

// ------------------------------------------------------------------ loader
enum class Status { Ok, Missing, BadHeader, Corrupt, WrongKind, WrongMode, Stale };
const char* StatusName(Status s);

// Doc file nguon (duong dan tuong doi thu muc game, '/'): tra false neu khong doc duoc. DLL truyen ham doc qua VFS.
using SourceReader = std::function<bool(const std::string& rel, std::vector<uint8_t>& out)>;
SourceReader DiskReader(const std::string& gameDir);

class DataFile {
public:
    // Mo + kiem: kind, gameMode (-1 bo qua), hash payload; reader != nullptr thi kiem hash moi file nguon.
    Status Open(const std::string& path, FileKind kind, int gameMode, const SourceReader* reader);
    Status OpenMemory(std::vector<uint8_t> bytes, FileKind kind, int gameMode, const SourceReader* reader);
    const std::string& Detail() const { return detail_; }   // ly do (file nguon nao lech ...)

    const FileHeader& Header() const { return *reinterpret_cast<const FileHeader*>(buf_.data()); }
    template <class T> const T* Array(const char tag[4], uint32_t* count) const {
        const SectionEntry* s = Find(tag);
        if (!s) { *count = 0; return nullptr; }
        *count = uint32_t(s->size / sizeof(T));
        return reinterpret_cast<const T*>(buf_.data() + s->offset);
    }
    std::string Str(StrRef r) const;          // NULL -> ""
    bool IsNull(StrRef r) const { return r.len == kNullLen; }
    const char* StrPtr(StrRef r) const;       // con tro vao STRS (luon co NUL cuoi), NULL khi r la NULL
    const uint8_t* Blob(BlobRef r) const;
    const SectionEntry* Find(const char tag[4]) const;
    // rel (khong phan biet hoa thuong, '/' hay '\\') co trong SRCS khong. Hook dung de phat hien file nguon MOI ma
    // exe nap (vd .props them sau khi sinh): hash nguon chi bat file sua / xoa.
    bool HasSource(const std::string& rel) const;

protected:
    std::vector<uint8_t> buf_;
    std::string detail_;
    const SectionEntry* sec_ = nullptr;
    uint32_t nsec_ = 0;
    const char* strs_ = nullptr; uint64_t strsSize_ = 0;
    const uint8_t* blob_ = nullptr; uint64_t blobSize_ = 0;
};

// Class B10: tra theo id. Moi ham tra nullptr khi khong co -> noi goi dung exe.
class ClassData : public DataFile {
public:
    Status Open(const std::string& path, int gameMode, const SourceReader* reader);
    const BulletRec* Bullet(int32_t id) const;
    const DeviceRec* Device(int32_t id) const;
    uint32_t BulletCount() const { return nb_; }
    uint32_t DeviceCount() const { return nd_; }
    const BulletRec* Bullets() const { return b_; }
    const DeviceRec* Devices() const { return d_; }
    const DevSectionRec* Sections() const { return sec2_; }
    const DevFakeExplRec* FakeExpls() const { return fx_; }
    const DevEmberRec* Embers() const { return em_; }
    const DevBulletRec* DevBullets() const { return db_; }
    const ExtXRec* ExtX() const { return ex_; }
    const StrRef* Warnings() const { return wa_; }
    // anh chup
    const SnapTable* SnapTables(uint32_t* n) const { return Array<SnapTable>("SNTB", n); }
    const SnapPair* SnapPairs(uint32_t* n) const { return Array<SnapPair>("SNKV", n); }
    const SnapRoot* SnapRoots(uint32_t* n) const { return Array<SnapRoot>("SNRT", n); }
private:
    void Index();
    const BulletRec* b_ = nullptr; uint32_t nb_ = 0;
    const DeviceRec* d_ = nullptr; uint32_t nd_ = 0;
    const DevSectionRec* sec2_ = nullptr; const DevFakeExplRec* fx_ = nullptr; const DevEmberRec* em_ = nullptr;
    const DevBulletRec* db_ = nullptr; const ExtXRec* ex_ = nullptr; const StrRef* wa_ = nullptr;
    std::vector<int32_t> bIdx_, dIdx_;        // id -> chi so (id 0..max), -1 khong co
};

// Man B13: tra theo hash noi dung buffer .scn.
class MissionData : public DataFile {
public:
    Status Open(const std::string& path, const SourceReader* reader);
    // b10_b13_bit64 (claude2 09/12): mo mot "lat" .bspd trong bo nho (worker x64 cat tu file day du, lg_dt64.h).
    // Khong kiem file nguon (worker da kiem luc mo file day du).
    Status OpenSlice(std::vector<uint8_t> bytes);
    const SceneRec* FindScene(const void* buf, size_t size) const;   // hash buffer roi tra
    const SceneRec* FindSceneHash(uint64_t hash, uint32_t size) const;
    const SceneRec* FindScenePath(const std::string& rel) const;     // khong phan biet hoa thuong
    const SceneRec* Scenes(uint32_t* n) const { *n = ns_; return s_; }
    // bien the cua reader cho (linearize, fpcw PC24/PC53); nullptr: khong co bien the -> exe
    const ReaderRec* Reader(const SceneRec& s, int reader, bool linearize, uint16_t fpcw) const;
    const OpRec* Ops(const ReaderRec& r, uint32_t* n) const;
    const PreRec* Pre(const ReaderRec& r, uint32_t* n) const;
    const BagRec* Bags(uint32_t* n) const { return Array<BagRec>("BAGS", n); }
    const PropRec* Props(uint32_t* n) const { return Array<PropRec>("PREC", n); }
private:
    const SceneRec* s_ = nullptr; uint32_t ns_ = 0;
    std::vector<uint32_t> order_;             // chi so sap theo (hash, size)
};

// 0x4EFAFA..0x4EFEB6: "LUT_<ten>.tga" tu ten nhiem vu [[0xE188A8]+0x5FC]+0x90C. false: exe se sap (Substring am)
// -> quay ve exe; true + out rong: exe khong ghi (ten rong).
bool TerrainLutName(const std::string& missionName, std::string* out);

// Kiem dieu kien truoc cua mot bien the reader tren record/toan cuc that. readRec(off,n,dst), readGlob(va,n,dst),
// strEmpty(off) do hook cung cap. false -> quay ve exe.
bool CheckPre(const MissionData& d, const ReaderRec& r,
              const std::function<void(uint32_t, uint32_t, uint8_t*)>& readRec,
              const std::function<void(uint32_t, uint32_t, uint8_t*)>& readGlob,
              const std::function<bool(uint32_t)>& strEmpty);

// Phat lai cac op cua mot bien the vao bo nho that, DUNG THU TU. H cung cap:
//   void Write(OpTarget t, uint32_t off, const uint8_t* p, uint32_t n);     // memcpy vao record / struct hat / struct tia
//   void Global(uint32_t va, const uint8_t* p, uint32_t n);                 // memcpy vao bien toan cuc
//   void SetString(OpTarget t, uint32_t off, const char* s, uint32_t n);    // NativeString nhu 0x41DD40
//   void Call(const std::string& line);                                     // loi goi ngoai (HOOK_NOTES)
// false: du lieu hong (KHONG ghi gi). Noi goi kiem RdHasErrors, CheckPre va con tro [rec+C18h/C1Ch] TRUOC.
template <class H> bool Replay(const MissionData& d, const ReaderRec& r, H& h) {
    uint32_t n = 0;
    const OpRec* o = d.Ops(r, &n);
    if (n != r.ops.count) return false;
    for (uint32_t i = 0; i < n; ++i)
        if (!d.Blob(o[i].data)) return false;
    for (uint32_t i = 0; i < n; ++i) {
        const uint8_t* b = d.Blob(o[i].data);
        const uint32_t len = o[i].data.len;
        uint32_t off = 0;
        switch (o[i].kind) {
        case 'R': { OpTarget t = MapRecordAddr(o[i].addr, &off); h.Write(t, off, b, len); break; }
        case 'G': h.Global(o[i].addr, b, len); break;
        case 'S': { OpTarget t = MapRecordAddr(o[i].addr, &off); h.SetString(t, off, reinterpret_cast<const char*>(b), len); break; }
        case 'C': h.Call(std::string(reinterpret_cast<const char*>(b), len)); break;
        default: break;
        }
    }
    return true;
}

// Phat lai cac op thanh van ban giong SceneMem::Dump (R/G/S/C/E) de so voi harness T4.
// missionName: ten nhiem vu cho LUT terrain ("" = khong).
std::string DumpReader(const MissionData& d, const ReaderRec& r, const std::string& missionName);

}  // namespace bspdata
