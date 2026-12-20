// curves.cpp - see curves.h: reading the points of a curve, making its pieces, and looking values up.
#include "curves.h"
#include "curve_pool.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "own/shared/retired_watch.h"
#include "../scene/pools.h"
#include "../exe/addresses.h"

namespace effects { namespace exe = ::game::exe; }   // names of src/game/exe/exe.tsv
namespace effects { std::uint32_t curvePoolShell() { return exe::var::effects::curvePool; } }   // where the exe's retired pool object lay (curve_pool.h)
namespace effects {
namespace {
constexpr float kWhole = 100.0f;
using Pool128x16 = Pool<PoolBlock<sizeof(Curve), 128>>;
using Slab = PoolBlock<sizeof(Curve), 128>;
static_assert(sizeof(Slab) == CurvePool::kSlabBytes && sizeof(Pool128x16) == 0x38);
// F8D344, the curves' pool, is the owner's now (curve_pool.h): the exe's object there is retired. A test build (BSP_WATCH_RETIRED, shared/retired_watch.h) stops at the first touch.
const bool retiredCurvePool = retire(curvePoolShell(), sizeof(Pool128x16), "effects::curvePool");
CurvePool& pool() { return effectsOwner().curves; }

// the piece that holds the share: the game walks on while the share lies behind a piece's end, without a last one (AFFA70 / AFFAE0);
// the last piece ends at 100, CurveKeys::readPoints sees to that
template <class PIECE> const PIECE& pieceAt(const Curve& c, float share) {
    const PIECE* piece = c.piecesAs<PIECE>();
    while (share > piece->to) ++piece;
    return *piece;
}
float valueOf(const CubicPiece& p, float x) { return ((p.cubic * x + p.square) * x + p.slope) * x + p.value; }
float highestOf(const StraightPiece& p) { return p.slope > 0.0f ? (p.to - p.from) * p.slope + p.value : p.value; }
float highestOf(const CubicPiece& p) {
    const float length = p.to - p.from;
    float best = std::max(p.value, valueOf(p, length));
    const auto turnsAt = [&](float x) { if (x > 0.0f && x < length) best = std::max(best, valueOf(p, x)); };
    const float a = 3.0f * p.cubic, b = 2.0f * p.square, rest = b * b - 4.0f * a * p.slope;
    if (a == 0.0f) {
        if (b != 0.0f) turnsAt(-p.slope / b);
    } else if (rest >= 0.0f) {
        turnsAt((-b + std::sqrt(rest)) / (2.0f * a));
        turnsAt((-b - std::sqrt(rest)) / (2.0f * a));
    }
    return best;
}
// B001A0: from a field of the first piece (straight: its value; cubic: sic, its cubic factor), over the pieces until one reaches 100
template <class PIECE> float highestOf(const Curve& c, float best) {
    for (const PIECE* p = c.piecesAs<PIECE>();; ++p) {
        const float high = highestOf(*p);
        if (!(best > high)) best = high;
        if (p->to >= kWhole) return best;
    }
}
// the sum of a curve from 0 to share: the piece's sum before it, and the part in it
float areaIn(const StraightPiece& p, float share) {
    const float x = share - p.from;
    return (x * p.slope * 0.5f + p.value) * x + p.area;
}
float areaIn(const CubicPiece& p, float share) {
    const float x = share - p.from;
    return (((p.cubic * x * 0.25f + p.square / 3.0f) * x + p.slope * 0.5f) * x + p.value) * x + p.area;
}
template <class PIECE> float areaTo(const Curve& c, float share) { return areaIn(pieceAt<PIECE>(c, share), share); }
// B00120 / B000A0: no test for room; the sum so far is worked out as a curve of this kind of piece, whatever the curve's kind
template <class PIECE> void appendTo(Curve& c, const PIECE& piece) {
    const float area = c.count ? areaTo<PIECE>(c, c.piecesAs<PIECE>()[c.count - 1].to) : 0.0f;
    PIECE& place = c.piecesAs<PIECE>()[c.count];
    place = piece;
    place.area = area;
    ++c.count;
}
}  // namespace

// ---- looking up
float Curve::at(float share) const {                                   // 0xAFFA70 / 0xAFFAE0: no count or null check, the last piece ends at 100
    if (kind == kConstant) return constant;
    if (kind == kStraight) {
        const auto& p = pieceAt<StraightPiece>(*this, share);
        return share == p.from ? p.value : (share - p.from) * p.slope + p.value;
    }
    const auto& p = pieceAt<CubicPiece>(*this, share);
    return share == p.from ? p.area : valueOf(p, share - p.from);         // sic: the wrong field at the start of a piece; the effects were made with it
}
float Curve::areaTo(float share) const {
    if (kind == kConstant) return constant * share;
    return kind == kStraight ? effects::areaTo<StraightPiece>(*this, share) : effects::areaTo<CubicPiece>(*this, share);
}
float Curve::highest() const {
    float value;
    switch (kind) {
    case kConstant: value = constant; break;
    case kStraight: value = highestOf<StraightPiece>(*this, piecesAs<StraightPiece>()->value); break;
    case kCubic: value = highestOf<CubicPiece>(*this, piecesAs<CubicPiece>()->cubic); break;
    default: return 0.0f;
    }
    return (spread / kWhole + 1.0f) * value;
}
float randomFactor(const Curve* curve) {
    constexpr float kOneStep = 4.656613e-10f;                             // 1 / 2^31; the random number has a sign, so this is -1 ... 1
    if (!curve || curve->spread == 0.0f) return 1.0f;
    return static_cast<float>(call<s32>(exe::fn::random::bits, 0)) * curve->spread * kOneStep + 1.0f;
}

// ---- making
void Curve::start() {
    pieces.address = 0;
    count = room = 0;
    kind = kConstant;
}
void Curve::makeRoom(u8 wanted) {                                        // AFFD70: only curves of pieces have a block
    room = wanted;
    if (kind != kStraight && kind != kCubic) return;
    destroy();                                                            // the old block goes back
    setRef(pieces, allocate(wanted * static_cast<u32>(kind == kStraight ? sizeof(StraightPiece) : sizeof(CubicPiece))));
}
void Curve::append(const StraightPiece& piece) { appendTo(*this, piece); }
void Curve::append(const CubicPiece& piece) { appendTo(*this, piece); }
void Curve::destroy() {
    if (kind != kStraight && kind != kCubic) return;
    release(pieces.get());
    pieces.address = 0;                                                   // as the exe: a second end must not free it again
}
Curve* newCurve() {                                                       // AFF9B0 on a place of the pool
    auto* curve = static_cast<Curve*>(pool().take());
    curve->spread = 0.0f;                                                 // the game left it to the pool's old memory; its callers set it
    curve->start();
    return curve;
}
void endCurve(Ref<Curve>& curve) {
    if (!curve) return;
    curve->destroy();
    pool().give(curve.get());
    curve.address = 0;
}
void giveBackCurve(const Ref<Curve>& curve) {
    if (!curve) return;
    curve->destroy();
    pool().give(curve.get());
}

// ---- points
void CurveKey::findPiece(const CurveKey& next) {                         // 0xAFB3A0, in the exe's order and roundings
    constexpr double kThird = 0.3333333432674408;                         // the float 1/3, kept as a double by the exe
    constexpr float kSteep = 5729578.0f;                                  // a tangent of nearly 90 degrees
    const auto F = [](double x) { return static_cast<float>(x); };
    // the handles as points: the one that leaves this key, the one that reaches the next. A last key has no leaving handle and a first one
    // no reaching handle (they do not occur in files): the handle is the origin then, so the slope aims at it
    const bool leaves = place != kLast, reaches = next.place != kFirst;
    const float outX = leaves ? F(out.x * kThird + time) : 0.0f, outY = leaves ? F(out.y * kThird + value) : 0.0f;
    const float inX = reaches ? F(next.time - next.in.x * kThird) : 0.0f, inY = reaches ? F(next.value - next.in.y * kThird) : 0.0f;
    const float dt = F(static_cast<double>(next.time) - time), dv = F(static_cast<double>(next.value) - value);
    const float leaveRun = F(static_cast<double>(outX) - time), reachRun = F(static_cast<double>(next.time) - inX);
    const float leave = leaveRun != 0.0f ? F((static_cast<double>(outY) - value) / leaveRun) : kSteep;
    const float reach = reachRun != 0.0f ? F((static_cast<double>(next.value) - inY) / reachRun) : kSteep;
    slope = leave;
    start = value;
    const float perSquare = F(1.0 / (static_cast<double>(dt) * dt));
    const float leaveRise = F(static_cast<double>(leave) * dt), reachRise = F(static_cast<double>(reach) * dt);
    cubic = F((static_cast<double>(leaveRise) + reachRise - dv - dv) * perSquare / dt);
    square = F((static_cast<double>(dv) + 2.0 * dv - leaveRise - leaveRise - reachRise) * perSquare);
}
void CurveKeys::construct() {
    keys.items.address = 0;
    keys.count = keys.capacity = 0;
    kind = Curve::kConstant;                                              // on purpose (docs/BEHAVIOUR_CHANGES.md): the game left it unset and crashed on a line it could not read
    unused0E = 0;                                                         // the game's kind is a whole word; makeCurve reads all of it (B10.71/72: stack junk here = no curve)
    reserve(32);
}
void CurveKeys::reserve(s32 wanted) {                                     // AFBDB0: at least 4
    keys.reserve(std::max(wanted, 4));
}
void CurveKeys::destroy() { release(keys.items.get()); keys.items.address = 0; keys.count = keys.capacity = 0; }
s32 CurveKeys::insert(const CurveKey& key) {                              // AFC260: behind the points that come before it in time
    s32 at = 0;
    while (at < keys.count && key.time > keys[at].time) ++at;
    if (keys.count == keys.capacity) reserve(2 * keys.capacity);
    keys[keys.count++] = key;
    for (s32 i = keys.count - 1; i > at; --i) keys[i] = keys[i - 1];
    if (at < keys.count - 1) keys[at] = key;
    return at;
}
void CurveKeys::startFlat(float first, float last) {
    const auto directionOf = [](float x, float y) { const float l = std::sqrt(x * x + y * y); return CurveKey::Direction{x / l, y / l}; };
    CurveKey key{};
    key.value = first;
    key.place = CurveKey::kFirst;
    key.out = directionOf(kWhole, last - first);
    insert(key);
    key = {};
    key.time = kWhole;
    key.value = last;
    key.place = CurveKey::kLast;
    key.in = directionOf(-kWhole, first - last);
    insert(key);
}
// AFC470: every number is a word of its own, asked for when it is needed (a new text of the pool each time, as in the game)
bool CurveKeys::readPoints(const char* line, bool smooth) {
    const s32 count = wordOf(line, 1).whole();
    if (count < 2) return false;
    kind = smooth ? Curve::kCubic : Curve::kStraight;
    unused0E = 0;                                                         // AFC566 / AFC9A3: the game writes the kind as a whole word
    destroy();                                                            // the old points go back; the first insert takes a new block
    // a direction is two words; the game asks for the second one first and gives the first one back first
    const auto direction = [line](int at) {
        PoolText y = wordOf(line, at + 1), x = wordOf(line, at);
        const CurveKey::Direction read{x.number(), y.number()};
        x.clear();
        y.clear();
        return read;
    };
    const int wordsEach = smooth ? 6 : 2;
    // guard: the exe leaves a bad line here with the points read so far. Its curve then has no piece, or none that ends at 100, and every look at it
    // walks behind the block. The last value goes on to 100; a first point that is not at 0 gives its value everywhere
    const auto closed = [this](float value) {
        if (keys.count == 0) insert({0.0f, value, {}, {1.0f, 0.0f}, CurveKey::kFirst});
        insert({kWhole, value, {-1.0f, 0.0f}, {}, CurveKey::kLast});
        return false;
    };
    constexpr s32 kMostPieces = 255;                                      // guard: AFBF60 keeps the room of the pieces in a byte and writes behind a smaller block
    for (s32 i = 0; i < count; ++i) {
        if (i == kMostPieces && count > kMostPieces + 1) return closed(keys[i - 1].value);
        const int at = 2 + i * wordsEach;
        CurveKey key{};                                                   // the piece fields are the game's stack junk; findPiece sets them
        key.time = wordOf(line, at).number();
        key.value = wordOf(line, at + 1).number();
        key.place = i == 0 ? CurveKey::kFirst : i == count - 1 ? CurveKey::kLast : CurveKey::kMiddle;
        if (key.place == CurveKey::kFirst && key.time != 0.0f) return closed(key.value);
        if (key.place == CurveKey::kLast && key.time != kWhole) return closed(keys[i - 1].value);
        key.in = smooth ? direction(at + 2) : CurveKey::Direction{-1.0f, 0.0f};
        key.out = smooth ? direction(at + 4) : CurveKey::Direction{1.0f, 0.0f};
        insert(key);
    }
    return true;
}
bool CurveKeys::read(const char* line) {
    const PoolText how = wordOf(line, 0);                                 // kept to the end, as in the game
    if (how.is("Hermite")) return readPoints(line, true);
    if (how.is("Linear")) return readPoints(line, false);
    if (!how.is("Const")) return false;
    kind = Curve::kConstant;
    unused0E = 0;
    const float value = wordOf(line, 1).number();
    if (keys.items) keys.items.get()[0].value = value;                    // sic: the first point, counted or not (the readers start every curve flat)
    return true;
}
Curve* CurveKeys::makeCurve() {
    // AFBF60: a piece between each two points (the room is the number of pieces as a byte); a constant takes the first point
    // without a test; a line of another kind gives no curve (the taken place stays lost, as in the game)
    Curve* curve = newCurve();
    const s32 pieces = keys.count - 1;
    switch (static_cast<u32>(kind) | static_cast<u32>(unused0E) << 16) {  // the game reads the kind with the two bytes after it
    case Curve::kConstant:
        curve->kind = kind;
        curve->constant = keys[0].value;
        return curve;
    case Curve::kStraight:
        curve->kind = kind;
        curve->makeRoom(static_cast<u8>(pieces));
        for (s32 i = 0; i < pieces; ++i) {
            const CurveKey &key = keys[i], &next = keys[i + 1];
            curve->append(StraightPiece{key.time, next.time, key.value, (next.value - key.value) / (next.time - key.time), 0.0f});
        }
        return curve;
    case Curve::kCubic:
        curve->kind = kind;
        for (s32 i = 0; i < pieces; ++i) keys[i].findPiece(keys[i + 1]);
        curve->makeRoom(static_cast<u8>(pieces));
        for (s32 i = 0; i < pieces; ++i) {
            const CurveKey &key = keys[i], &next = keys[i + 1];
            curve->append(CubicPiece{key.time, next.time, 0.0f, key.cubic, key.square, key.slope, key.start});
        }
        return curve;
    default:
        return nullptr;
    }
}

// ---- the functions of the game
namespace {
Curve* constructCurve(Curve* curve) { curve->start(); return curve; }
void destroyCurve(Curve* curve) { curve->destroy(); }
void makeRoom(Curve* curve, u32 wanted) { curve->makeRoom(static_cast<u8>(wanted)); }
void appendCubic(Curve* curve, const CubicPiece* piece) { curve->append(*piece); }
void appendStraight(Curve* curve, const StraightPiece* piece) { curve->append(*piece); }
void giveCurve(Curve* curve) { pool().give(curve); }
void* takeCurve() { return pool().take(); }
// CD78B0: the game builds the pool when the program starts (a guest object, linked into its list of pools; B004B0) and registers CE0BE0 to end it at exit. The owner makes its pool here,
// nothing is built or linked in the exe's fixed data, and nothing is registered: CE0BE0 (B002C0 on that object) has no caller left (tools/checks/retired_ranges.tsv)
s32 startCurvePool() { effectsOwner(); return 0; }
float highestValue(const Curve* curve) { return curve->highest(); }
float highestOfPiece(const CubicPiece* piece) { return highestOf(*piece); }

CurveKeys* constructKeys(CurveKeys* keys) { keys->construct(); return keys; }
void reserveKeys(CurveKeys* keys, s32 wanted) { keys->reserve(wanted); }
CurveKeys* copyKeys(CurveKeys* keys, const CurveKeys* from) {
    keys->destroy();
    keys->reserve(from->keys.count);                                      // AFC1D0: the points only, not the kind
    for (s32 i = 0; i < from->keys.count; ++i) {
        if (keys->keys.count == keys->keys.capacity) keys->reserve(2 * keys->keys.capacity);
        keys->keys[keys->keys.count++] = from->keys[i];
    }
    return keys;
}
CurveKey* constructKey(CurveKey* key) {                                   // AFB670: the piece fields are left as they were
    key->time = key->value = 0.0f;
    key->in = key->out = {};                                              // the game copies two words of its stack here (no meaning)
    key->place = CurveKey::kMiddle;
    return key;
}
void findPieces(CurveKeys* keys) { for (s32 i = 0; i + 1 < keys->keys.count; ++i) keys->keys[i].findPiece(keys->keys[i + 1]); }
void findPiece(CurveKey* key, const CurveKey* next) { key->findPiece(*next); }
void setDirection(CurveKey::Direction* d, float x, float y) {
    const float l = std::sqrt(x * x + y * y);
    *d = {x / l, y / l};
}
void setIncoming(CurveKey::Direction* d, float x, float y) { setDirection(d, std::min(x, -0.1f), y); }                                                              // never straight up, never back
void setOutgoing(CurveKey::Direction* d, float x, float y) { setDirection(d, std::max(x, 0.1f), y); }
s32 insertKey(CurveKeys* keys, const CurveKey* key) { return keys->insert(*key); }
void startFlat(CurveKeys* keys, float first, float last) { keys->startFlat(first, last); }
bool readKeys(CurveKeys* keys, const Ref<const char>* line) { return keys->read(line->get()); }
Curve* makeCurve(CurveKeys* keys) { return keys->makeCurve(); }
float firstValue(const CurveKeys* keys) { return keys->first(); }
s32 firstWhole(const CurveKeys* keys) { return static_cast<s32>(keys->first()); }
void destroyKeys(CurveKeys* keys) { keys->destroy(); }

x32::Rep rows[] = {
    {0xAF4060, "particle_curves", "destroyKeys", GAME_MEMBER(destroyKeys)},
    {0xAFB3A0, "particle_curves", "findPiece", GAME_MEMBER(findPiece)},
    {0xAFB670, "particle_curves", "constructKey", GAME_MEMBER(constructKey)},
    {0xAFBC90, "particle_curves", "setIncoming", GAME_MEMBER(setIncoming)},
    {0xAFBD10, "particle_curves", "setOutgoing", GAME_MEMBER(setOutgoing)},
    {0xAFBDB0, "particle_curves", "reserveKeys", GAME_MEMBER(reserveKeys)},
    {0xAFBED0, "particle_curves", "constructKeys", GAME_MEMBER(constructKeys)},
    {0xAFBF20, "particle_curves", "findPieces", GAME_MEMBER(findPieces)},
    {0xAFBF60, "particle_curves", "makeCurve", GAME_MEMBER(makeCurve)},
    {0xAFC1B0, "particle_curves", "firstValue", GAME_MEMBER(firstValue)},
    {0xAFC1C0, "particle_curves", "firstWhole", GAME_MEMBER(firstWhole)},
    {0xAFC1D0, "particle_curves", "copyKeys", GAME_MEMBER(copyKeys)},
    {0xAFC260, "particle_curves", "insertKey", GAME_MEMBER(insertKey)},
    {0xAFC360, "particle_curves", "startFlat", GAME_MEMBER(startFlat)},
    {0xAFC470, "particle_curves", "readKeys", GAME_MEMBER(readKeys)},
    {0xAFF9B0, "particle_curves", "constructCurve", GAME_MEMBER(constructCurve)},
    {0xAFFD70, "particle_curves", "makeRoom", GAME_MEMBER(makeRoom)},
    {0xAFFDF0, "particle_curves", "destroyCurve", GAME_MEMBER(destroyCurve)},
    {0xAFFE90, "particle_curves", "highestOfPiece", GAME_MEMBER(highestOfPiece)},
    {0xB00090, "particle_curves", "giveCurve", GAME_MEMBER(giveCurve)},
    {0xB000A0, "particle_curves", "appendCubic", GAME_MEMBER(appendCubic)},
    {0xB00120, "particle_curves", "appendStraight", GAME_MEMBER(appendStraight)},
    {0xB001A0, "particle_curves", "highestValue", GAME_MEMBER(highestValue)},
    {0xB004A0, "particle_curves", "takeCurve", GAME_STDCALL(takeCurve)},
    {0xCD78B0, "particle_curves", "startCurvePool", GAME_STDCALL(startCurvePool)},
};
const bool installed = install(rows);
}  // namespace

namespace bridge {                                                        // what the owner's pool asks of the 32-bit game (curve_pool.h)
void* makeSlab() { return Pool128x16::makeBlock(); }
void numberSlab(void* slab, u32 number) { for (auto& place : static_cast<Slab*>(slab)->places) place.block = number; }
u32 blockNumberOf(const void* place) { return static_cast<const Slab::Place*>(place)->block; }
}  // namespace bridge
}  // namespace effects
