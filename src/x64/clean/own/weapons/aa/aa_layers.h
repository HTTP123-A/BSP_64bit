// aa_layers.h - heavy anti-aircraft guns by layers: how far one reaches against a plane at this height, and how strong its burst is out there.
// Pure rules, no game types (offline test: tests/aa_layers/run.py --plant). Machine metres (the altimeter shows twice as much).
//   Below kLowHeight everything is the game's: the shell reaches lowReach (V0 x FlyTime of the tables) and bursts with all its strength.
//   Above, the reach grows smoothly to the ceiling of the gun, which it has from kHighHeight on. Over the last half of what it gains
//   (kFadeFrom) its bursts weaken smoothly to nothing, so that no plane meets an edge. Not over all of it: the crew's error already makes far shots rare hits, for every gun alike;
//   a fade from lowReach on took the shorter Type 89 a second time and made US : Japan 2.2 at 2250 m (flights of 25.12).
// The crew (gun.h, gunners.h), the list of targets (aa_layers.cpp) and the shell's life (shells.h) all ask reachAgainst. The shell asks with its OWN
// height: right only while reachAgainst grows slower than the way to the plane does (outlivesItsWay below; the test tries every gun and height).
#pragma once

namespace aa_layers {
inline constexpr float kLowHeight = 1200.0f, kHighHeight = 2000.0f;
inline constexpr float kFadeFrom = 0.5f;                                      // share of the way from lowReach to the ceiling
inline constexpr float smooth(float share) {                                  // 0 .. 1, level at both ends
    const float s = share < 0.0f ? 0.0f : share > 1.0f ? 1.0f : share;
    return s * s * (3.0f - 2.0f * s);
}
inline constexpr float reachAgainst(float lowReach, float ceilingReach, float targetHeight) {
    if (!(ceilingReach > lowReach) || !(targetHeight > kLowHeight)) return lowReach;
    return lowReach + (ceilingReach - lowReach) * smooth((targetHeight - kLowHeight) / (kHighHeight - kLowHeight));
}
inline constexpr float strengthAt(float distance, float lowReach, float ceilingReach) {
    if (!(distance > lowReach)) return 1.0f;
    const float whole = lowReach + (ceilingReach - lowReach) * kFadeFrom;
    return ceilingReach > lowReach ? 1.0f - smooth((distance - whole) / (ceilingReach - whole)) : 0.0f;
}
// The fuze. Every flak shell of the game bursts by itself where it meets a plane (shells.h lookForPlanes): a proximity (VT) fuze for everybody, always.
// The US Navy had it from January 1943 and nearly everywhere by the end of that year, Japan never; a time fuze is the worse the longer the shell
// flies. So a US shell of a mission before 1943 is worth kTimeFuze of today's against high planes (what makes US : Japan about 1.1 there, flights in
// tools/aa/raid_sim.py), through 1943 it grows to kVtFuze. Not to 1: with faster guns that also reach farther US : Japan was 1.47 +- 0.08 at
// 1300-2250 m; the owner (25.12) wants the US a little stronger, about 1.2-1.3, less in 1942 and more in 1944. No date (training, skirmish) lies
// between. Low planes: the game's, as everything here.
inline constexpr float kTimeFuze = 0.83f, kNoDateFuze = 0.90f, kVtFuze = 0.94f;   // of the 35 a burst does, the armour of a bomber takes 11
inline constexpr float fuzeOfDay(int date) {                                  // YYYYMMDD, 0 = no date
    if (date <= 0) return kNoDateFuze;
    if (date >= 19440101) return kVtFuze;
    if (date < 19430101) return kTimeFuze;
    const int month = date / 100 % 100, day = date % 100;
    return kTimeFuze + (kVtFuze - kTimeFuze) * (static_cast<float>(month - 1) + static_cast<float>(day - 1) / 31.0f) / 12.0f;
}
inline constexpr float fuzeAgainst(float ofDay, float height) { return 1.0f - (1.0f - ofDay) * smooth((height - kLowHeight) / (kHighHeight - kLowHeight)); }
// a shell on its straight way to a plane at `height` at the limit of the reach: does it live at every point of that way?
inline constexpr bool outlivesItsWay(float lowReach, float ceilingReach, float height) {
    const float whole = reachAgainst(lowReach, ceilingReach, height);
    for (int i = 1; i < 200; ++i) {
        const float part = static_cast<float>(i) / 200.0f;
        if (whole * part > reachAgainst(lowReach, ceilingReach, height * part)) return false;
    }
    return true;
}
}  // namespace aa_layers
