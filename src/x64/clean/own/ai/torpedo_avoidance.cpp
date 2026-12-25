// torpedo_avoidance.cpp - how the computer's captain gets out of the way of torpedoes: the speeds at which one would hit get a price, and it finds a way to turn.
#include "torpedo_track.h"
#include "ai_calls.h"

namespace game::ai {
namespace {
constexpr float kAlongside = 0.13962634f, kAgainst = 3.0019665f;             // 8 and 172 degrees between the two headings: below and above they run side by side
constexpr double kQuarterTurn = 1.5707963705062866;
constexpr float kLeast = -2.0f, kMost = 2.0f;                                // the ends of the throttle's prices

float toFloat(double x) { return static_cast<float>(x); }

struct Mover { float halfBeam, speed, topSpeed, acceleration; };             // the ship ?: two thirds of the beam
struct Meeting {
    float angle, steepness;                                                  // heading of the ship less that of the torpedo, and its size
    Point way;                                                               // from the ship to the torpedo
    Point side;                                                              // across the torpedo's way
    float across;                                                            // how far the torpedo is from the ship on that side
    float room, turnRoom;                                                    // metres: that the ship needs beside the torpedo's way; more while it still turns ?
    bool runsAcross() const { return steepness > kAlongside && kAgainst > steepness; }
};

// ---- the torpedoes that are over
template <class T> void endWatch(Watch<T>& watch, u32 table) {
    watch.table = table;
    if (watch.watched) unwatch(watch.watched.get(), &watch);
    destroyObserver(&watch);
}
void endTrack(TorpedoTracks& tracks, s32 place) {                            // the last one takes its place
    TorpedoTrack* track = tracks.tracks[place].get();
    endWatch(track->boat, ::game::exe::var::rdata::rdata_CF5C20);
    endWatch(track->torpedo, ::game::exe::var::rdata::rdata_D214F8);
    call(::game::exe::fn::ship::deleteSlot, 0, {track});
    const s32 last = tracks.count - 1;
    tracks.tracks[place].address = place < last ? tracks.tracks[last].address : 0;
    --tracks.count;
}
bool isOver(const TorpedoTrack& track) { return 0.0f > track.secondsLeft || track.isPassed || (!track.boat.watched && !track.torpedo.watched); }
bool isHarmless(const TorpedoTrack& track) { return track.torpedo.watched && !(track.torpedo.watched->swimTime >= track.leastSwimTime); }

// ---- how the ship and one torpedo lie to each other
float turnRoom(const Ship* ship, float angle) {
    const Arithmetic p;
    constexpr float kThrottle = 0.75f;
    const float turn = angle > 1.0f ? 0.0f : -1.0f > angle ? kPi : toFloat(std::acos(double(angle)));                     // the exe takes the angle for a cosine
    const float radius = callFloatVia(k3_00811A30, ::game::exe::fn::unit::turnCircleRadiusAtThrottle, ship, {kThrottle});
    return toFloat(p(p(1.0 - std::fabs(turn)) * radius));
}
Meeting meet(const Navigation* navigation, const TorpedoTrack& track) {
    constexpr float kSpare = 20.0f;
    const Ship* ship = navigation->ship.get();
    Meeting m;
    m.angle = angleBetween(headingOf(ship), track.heading);
    m.steepness = std::fabs(m.angle);
    m.way = track.place - navigation->place;
    m.side = {-0.0f - track.direction.y, track.direction.x};
    m.across = exactDot(m.way, m.side);
    m.turnRoom = turnRoom(ship, m.angle);
    m.room = ship->beam + kSpare;
    return m;
}

// ---- the speeds at which it is hit
// The speed that the ship must reach to run `way` metres in `seconds` when it changes its speed by `change` per second from `now` on: the smaller root of
// v^2 - 2 (change seconds + now) v + now^2 + 2 change way, or the larger one if that is below the mean speed. No root: the mean speed.
float speedToRun(float way, float seconds, float now, float change) {
    const Arithmetic p;
    const float mean = way / seconds;
    if (!(mean > 0.0f) || !(mean > now)) return mean;
    const float b = toFloat(p(p(p(double(seconds) * change) + now) * -2.0));
    const float c = toFloat(p(p(double(now) * now) + p(p(double(way) + way) * change)));
    const float square = toFloat(p(p(double(b) * b) - p(c * 4.0)));
    if (0.0f > square) return mean;
    const float root = std::sqrt(square);
    const float smaller = toFloat(p(p(-double(b) - root) * 0.5)), larger = toFloat(p(p(-double(b) + root) * 0.5));
    return smaller > mean ? smaller : larger;
}
struct HitBand { float from, to; };                                          // throttles: faster it is past before the torpedo comes, slower the torpedo passes ahead of it
HitBand bandOf(const Navigation* navigation, const TorpedoTrack& track, const Meeting& m, const Mover& mover, float aside, float distance) {
    const Arithmetic p;
    constexpr float kHullShare = 0.6f, kSpare = 10.0f;
    const float time = distance / track.speed, seconds = 1.0f > time ? 1.0f : time;
    const float sine = toFloat(std::sin(double(m.angle))), cosine = toFloat(std::cos(double(m.angle)));
    const float torpedosWay = std::fabs(aside / sine);                       // to the point where the two ways cross
    const float toCrossing = toFloat(p(exactDot(m.way, navigation->ahead) + p(double(torpedosWay) * cosine)));
    const float hull = toFloat(p(p(p(double(navigation->ship->type->length) * kHullShare) + std::fabs(track.halfWidth / sine)) + kSpare));
    return {-speedToRun(hull - toCrossing, seconds, -mover.speed, mover.acceleration) / mover.topSpeed,
        speedToRun(hull + toCrossing, seconds, mover.speed, mover.acceleration) / mover.topSpeed};
}

// ---- what it does about them
enum Turn { kNoTurn, kTurnsOnOneSide, kTurnsOnBothSides };                   // away from the torpedo's way while the ship is on this side of it, or on either side
struct Verdicts { s32 priced = 0, betterAhead = 0, betterAstern = 0; };      // how many torpedoes leave a speed that is safe; and those that hit at every speed
void addUnitPrice(Navigation* navigation, float from, float to) { callVia<u32>(k3_009D67F0, ::game::exe::fn::planes::BSP_ShipAi_MarkThrottleBandBlocked, navigation, {from, to}); }

Turn judge(Navigation* navigation, const HitBand& band, Verdicts& verdicts) {
    constexpr float kFullAhead = 1.0f, kFullAstern = -0.5f, kNearlyFull = 0.85f;
    const Arithmetic p;
    if (!(band.to > kLeast) || !(kMost > band.from)) return kNoTurn;
    const bool hitsAstern = kFullAstern > band.from;
    if (!(band.to > kFullAhead)) {
        ++verdicts.priced;
        addUnitPrice(navigation, hitsAstern ? kLeast : band.from, band.to);
        return hitsAstern && band.to > kNearlyFull ? kTurnsOnBothSides : kNoTurn;
    }
    if (!hitsAstern) {
        ++verdicts.priced;
        addUnitPrice(navigation, band.from, kMost);
        return kNoTurn;
    }
    const float beyondAhead = band.to - kFullAhead, beyondAstern = toFloat(p(p(band.from - double(kFullAstern)) * -2.0));
    if (beyondAstern > beyondAhead) {
        ++verdicts.betterAhead;
        return kTurnsOnOneSide;
    }
    ++verdicts.betterAstern;
    return kTurnsOnBothSides;
}
Turn lookAcross(Navigation* navigation, TorpedoTrack& track, const Meeting& m, const Mover& mover, Verdicts& verdicts) {
    const float aside = exactDot(m.way, navigation->right);
    if ((aside > 0.0f && m.angle > 0.0f) || (0.0f > aside && 0.0f > m.angle)) {                                            // it runs away from the ship
        track.isPassed = 1;
        return kNoTurn;
    }
    float distance = (std::fabs(aside) - mover.halfBeam) / std::fabs(toFloat(std::sin(double(m.angle)))) - track.halfLength;
    if (0.0f > distance) distance = 0.0f;
    if (!(track.reach > distance)) return kNoTurn;
    return judge(navigation, bandOf(navigation, track, m, mover, aside, distance), verdicts);
}
Turn lookAlong(const Meeting& m) {
    const Arithmetic p;
    return p(20.0 + m.room) > std::fabs(m.across) ? kTurnsOnOneSide : kNoTurn;
}

// ---- the way out
Point wayOut(const TorpedoTrack& track, const Meeting& m, Turn turn) {
    if (m.steepness > kAgainst || kAlongside > m.steepness) return m.across >= 0.0f ? Point{-m.side.x, -m.side.y} : m.side;
    const Arithmetic p;
    const float across = 0.0f > m.angle ? m.turnRoom - m.across : m.turnRoom + m.across;
    const double most = p(m.room + 30.0), least = turn == kTurnsOnBothSides ? -most : 0.0;
    if (!(least > across) && most > across) return m.side;
    return track.direction * (m.steepness > kQuarterTurn ? -2.0f : 2.0f);    // to where the torpedo comes from, or along with it
}

// Some torpedo hits at every speed: then full ahead or full astern. ? The exe goes astern sooner the more torpedoes are passed better ahead.
void fleeAtFullSpeed(Navigation* navigation, const Mover& mover, const Verdicts& verdicts) {
    constexpr s32 kDear = 10;
    ThrottlePrices* prices = &navigation->prices;
    float throttle = mover.speed / mover.topSpeed;
    bool goesAhead;
    if (verdicts.priced == 0) {
        goesAhead = throttle >= (verdicts.betterAhead - verdicts.betterAstern) * 0.25;
    } else {
        chooseThrottle(prices, &throttle, -1.0f, 1.0f);
        goesAhead = throttle >= 0.0f;
    }
    const auto add = [prices](float from, float to) { callVia<u32>(k3_009D56F0, ::game::exe::fn::planes::BSP_ShipAi_AddThrottleProfileBand, prices, {from, to, kDear}); };
    if (goesAhead) add(kLeast, 0.98f);
    else add(-0.48f, kMost);
}

void avoidTorpedoes(Navigation* navigation, float seconds) {
    const Ship* ship = navigation->ship.get();
    headingOf(ship);                                                         // the exe asks for it here, too, and forgets it
    const Mover mover{ship->beam / 1.5f, speedAhead(ship), navigation->topSpeed, ship->type->acceleration};
    navigation->escape = {0.0f, 0.0f};
    if (navigation->alertSeconds >= 0.0f) navigation->alertSeconds -= seconds;
    TorpedoTracks& tracks = tracksOf(navigation);
    Verdicts verdicts;
    for (s32 i = 0; i < tracks.count; ++i) {
        TorpedoTrack& track = *tracks.tracks[i].get();
        track.secondsLeft -= seconds;
        if (isOver(track)) {
            endTrack(tracks, i--);
            continue;
        }
        if (isHarmless(track) || !mayAvoidTorpedoes(navigation)) continue;
        callVia<bool>(k3_009DC060, ::game::exe::fn::ships::BSP_ShipAi_RefreshContactTrack_Provisional, &track);
        const Meeting m = meet(navigation, track);
        const Turn turn = m.runsAcross() ? lookAcross(navigation, track, m, mover, verdicts) : lookAlong(m);
        if (turn != kNoTurn) navigation->escape = navigation->escape + wayOut(track, m, turn);
    }
    if (verdicts.betterAhead != 0 || verdicts.betterAstern != 0) fleeAtFullSpeed(navigation, mover, verdicts);
}

extern "C" const x32::Fn k3a_009E04E0 = GAME_MEMBER(avoidTorpedoes); extern "C" void k3_009E04E0(x32::Cpu& c) { k3a_009E04E0(c); }   // K3 direct target
x32::Rep rows[] = {
    {EXE_ROW(fn::planes::BSP_ShipAi_BuildThrottleCostProfile), "ai_ships", "avoidTorpedoes", k3a_009E04E0},
};
const bool installed = install(rows);
}  // namespace
}  // namespace game::ai
