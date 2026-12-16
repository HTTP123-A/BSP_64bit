// curves.cpp - see curves.h: reading the points of a curve, making its pieces, and looking values up.
#include "curves.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../scene/pools.h"
#include "../exe/addresses.h"

namespace effects { namespace exe = ::game::exe; }   // names of src/game/exe/exe.tsv
namespace effects {
namespace {
constexpr float kWhole = 100.0f;
using CurvePool = Pool<PoolBlock<sizeof(Curve), 128>>;
CurvePool& pool() { return global<CurvePool>(exe::var::effects::curvePool); }

// the game looked for the piece without an end
template <class PIECE> const PIECE* pieceAt(const Curve& c, float share) {
    const PIECE* piece = c.piecesAs<PIECE>();
    if (!piece || c.count == 0) return nullptr;
    for (const PIECE* last = piece + c.count - 1; piece != last && piece->to < share;) ++piece;
    return piece;
}
float valueOf(const CubicPiece& p, float x) { return ((p.cubic * x + p.square) * x + p.slope) * x + p.value; }
float highestOf(const StraightPiece& p) { return std::max(p.value, p.value + p.slope * (p.to - p.from)); }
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
template <class PIECE> float highestOf(const Curve& c) {
    const PIECE* pieces = c.piecesAs<PIECE>();
    float best = pieces ? pieces[0].value : 0.0f;
    for (int i = 0; i < c.count; ++i) best = std::max(best, highestOf(pieces[i]));
    return best;
}
template <class PIECE> void appendTo(Curve& c, const PIECE& piece) {
    if (c.count >= c.room) return;
    PIECE& place = c.piecesAs<PIECE>()[c.count];
    const float area = c.count ? c.areaTo(c.piecesAs<PIECE>()[c.count - 1].to) : 0.0f;
    place = piece;
    place.area = area;
    ++c.count;
}
}  // namespace

// ---- looking up
float Curve::at(float share) const {
    if (kind == kConstant) return constant;
    if (kind == kStraight) {
        const auto* p = pieceAt<StraightPiece>(*this, share);
        return p ? (share - p->from) * p->slope + p->value : 0.0f;
    }
    const auto* p = pieceAt<CubicPiece>(*this, share);
    if (!p) return 0.0f;
    const float x = share - p->from;
    return x == 0.0f ? p->area : valueOf(*p, x);                          // sic: the wrong field at the start of a piece; the effects were made with it
}
float Curve::areaTo(float share) const {
    if (kind == kConstant) return constant * share;
    if (kind == kStraight) {
        const auto* p = pieceAt<StraightPiece>(*this, share);
        const float x = p ? share - p->from : 0.0f;
        return p ? (x * p->slope * 0.5f + p->value) * x + p->area : 0.0f;
    }
    const auto* p = pieceAt<CubicPiece>(*this, share);
    const float x = p ? share - p->from : 0.0f;
    return p ? (((p->cubic * x * 0.25f + p->square / 3.0f) * x + p->slope * 0.5f) * x + p->value) * x + p->area : 0.0f;
}
float Curve::highest() const {
    const float value = kind == kConstant ? constant : kind == kStraight ? highestOf<StraightPiece>(*this) : highestOf<CubicPiece>(*this);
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
void Curve::makeRoom(u8 wanted) {
    room = wanted;
    if (kind == kConstant) return;
    release(pieces.get());
    setRef(pieces, allocate(wanted * static_cast<u32>(kind == kStraight ? sizeof(StraightPiece) : sizeof(CubicPiece))));
}
void Curve::append(const StraightPiece& piece) { appendTo(*this, piece); }
void Curve::append(const CubicPiece& piece) { appendTo(*this, piece); }
void Curve::destroy() {
    if (kind != kStraight && kind != kCubic) return;
    release(pieces.get());
    pieces.address = 0;                                                   // as the exe: a second end must not free it again
}
Curve* newCurve() {
    auto* curve = static_cast<Curve*>(pool().take());
    curve->spread = 0.0f;
    curve->start();
    return curve;
}
void endCurve(Ref<Curve>& curve) {
    if (!curve) return;
    curve->destroy();
    pool().give(curve.get());
    curve.address = 0;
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
    kind = Curve::kConstant;                                              // the game left it open: a line it could not read gave a curve of chance
    keys.reserve(32);
}
void CurveKeys::destroy() { release(keys.items.get()); keys.items.address = 0; keys.count = keys.capacity = 0; }
s32 CurveKeys::insert(const CurveKey& key) {
    s32 at = 0;
    while (at < keys.count && keys[at].time < key.time) ++at;
    const CurveKey added = key;
    keys.append(added);
    for (s32 i = keys.count - 1; i > at; --i) keys[i] = keys[i - 1];
    keys[at] = added;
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
bool CurveKeys::readPoints(const Words& words, int at, bool smooth) {
    const s32 count = words[at + 1].whole();
    if (count < 2) return false;
    kind = smooth ? Curve::kCubic : Curve::kStraight;
    keys.count = 0;
    const int wordsEach = smooth ? 6 : 2;
    for (s32 i = 0; i < count; ++i) {
        const auto number = [&](int n) { return words[at + 2 + i * wordsEach + n].number(); };
        CurveKey key{};
        key.time = number(0);
        key.value = number(1);
        key.place = i == 0 ? CurveKey::kFirst : i == count - 1 ? CurveKey::kLast : CurveKey::kMiddle;
        if (key.place == CurveKey::kFirst && key.time != 0.0f) return false;
        if (key.place == CurveKey::kLast && key.time != kWhole) return false;
        key.in = smooth ? CurveKey::Direction{number(2), number(3)} : CurveKey::Direction{-1.0f, 0.0f};
        key.out = smooth ? CurveKey::Direction{number(4), number(5)} : CurveKey::Direction{1.0f, 0.0f};
        insert(key);
    }
    return true;
}
bool CurveKeys::read(const Words& words, int at) {
    const Word how = words[at];
    if (how.is("Hermite")) return readPoints(words, at, true);
    if (how.is("Linear")) return readPoints(words, at, false);
    if (!how.is("Const")) return false;
    kind = Curve::kConstant;
    if (!keys.isEmpty()) keys[0].value = words[at + 1].number();
    return true;
}
Curve* CurveKeys::makeCurve() {
    Curve* curve = newCurve();
    const s32 pieces = std::min(keys.count - 1, 255);
    if (kind == Curve::kConstant || pieces < 1) {                         // also a line with too few points; the game crashed
        curve->constant = first();
        return curve;
    }
    curve->kind = kind;
    curve->makeRoom(static_cast<u8>(pieces));
    for (s32 i = 0; i < pieces; ++i) {
        CurveKey &key = keys[i], &next = keys[i + 1];
        if (kind == Curve::kCubic) {
            key.findPiece(next);
            curve->append(CubicPiece{key.time, next.time, 0.0f, key.cubic, key.square, key.slope, key.start});
        } else curve->append(StraightPiece{key.time, next.time, key.value, (next.value - key.value) / (next.time - key.time), 0.0f});
    }
    return curve;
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
void* takeFrom(CurvePool* from) { return from->take(); }
void giveTo(CurvePool* to, void* place) { to->give(place); }
void trimPool(CurvePool* which) { which->trim(); }
auto* startSlots(PoolBlock<sizeof(Curve), 128>* block, u32 number) { block->start(number); return block; }
float highestValue(const Curve* curve) { return curve->highest(); }
float highestOfPiece(const CubicPiece* piece) { return highestOf(*piece); }

CurveKeys* constructKeys(CurveKeys* keys) { keys->construct(); return keys; }
void reserveKeys(CurveKeys* keys, s32 wanted) { keys->keys.reserve(std::max(wanted, 4)); }
CurveKeys* copyKeys(CurveKeys* keys, const CurveKeys* from) {
    release(keys->keys.items.get());
    keys->keys = {};
    keys->keys.reserve(std::max(from->keys.count, 4));
    for (const CurveKey& key : from->keys) keys->keys.append(key);
    return keys;
}
CurveKey* constructKey(CurveKey* key) {
    *key = {};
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
bool readKeys(CurveKeys* keys, const Ref<const char>* line) { return keys->read(Words(line->get()), 0); }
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
    {0xB003A0, "particle_curves", "trimPool", GAME_MEMBER(trimPool)},
    {0xB004A0, "particle_curves", "takeCurve", GAME_STDCALL(takeCurve)},
    {0x9236A0, "particle_curves", "startSlots", GAME_MEMBER(startSlots)},
    {0x9242F0, "particle_curves", "takeFrom", GAME_MEMBER(takeFrom)},
    {0x924420, "particle_curves", "giveTo", GAME_MEMBER(giveTo)},
};
extern "C" const x32::Fn k3a_009242F0 = GAME_MEMBER(takeFrom); extern "C" void k3_009242F0(x32::Cpu& c) { k3a_009242F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00924420 = GAME_MEMBER(giveTo); extern "C" void k3_00924420(x32::Cpu& c) { k3a_00924420(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}  // namespace effects
