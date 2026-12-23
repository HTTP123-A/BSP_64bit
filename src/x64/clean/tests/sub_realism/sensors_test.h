// sensors_test.h - [realism] sub_sensors: finding a boat (part of sub_realism_test.cpp).
//   S1 a surface ship above SonarMaxShipKn (18 kn) hears nothing; a listening boat is not deaf
//   S2 active sonar loses a submerged boat nearer than SonarBlind (60 m true); a boat's hydrophones do not
//   S3 sonar range x (0.7 + 0.5 x share of the submerged top speed): creeping 2 kn, half and full speed (Gato 8.75 kn)
//   S4 a raised periscope is seen by eye at most at PeriscopeSeen (620 m true), a class that sees less keeps its range
//   S5 sight x OilSlickSpot (1.5) while the slick is younger than OilSlickFresh (30 s), after the cap; never on sonar
//   S6 a surfaced boat and radar entries are the game's
// The contact is decided as the game does (8048A0): x6 = distance^2 / factors, seen while x6 <= Dist^2 of the entry.
#pragma once

namespace sensors_test {
constexpr float kGatoSig = 0.651f;                                          // ReconModifier of a WWII boat (zz_realism_x_recon.lua RcSet)
constexpr float kGatoKn = 8.75f;                                            // its submerged top speed
// a contact of one entry: table Dist (as written in Lua), true distance, the boat; factors = signature (other multipliers 1)
inline bool contact(int raw, float tableDist, float metres, sub_realism::Hunt h, const sub_realism::Numbers& n, float sig = kGatoSig) {
    h.signature = sig * sig;                                                // squared at load (VehicleClass +B8h)
    h.metresSq = metres * metres;
    const float x6 = metres * metres / h.signature;
    const float distSq = sub_realism::boatDistSq(raw, tableDist * tableDist, h, n);
    return distSq >= 0.0f && !(x6 > distSq);
}
inline sub_realism::Hunt escort(float kn, float boatKn, int state = sub_realism::kBoatUnder) {
    sub_realism::Hunt h;
    h.state = state;
    h.byShip = true;
    h.observerSpeed = kn * sub_realism::kKnot;
    h.share = sub_realism::shareOf(boatKn * sub_realism::kKnot, kGatoKn * sub_realism::kKnot);
    return h;
}
}  // namespace sensors_test

static void testSensors() {
    using namespace sensors_test;
    using namespace sub_realism;
    if (!settings().sensors) fail("S the [realism] sub_sensors key is read", "");
    Numbers n;                                                              // the defaults = ShipGlobals.RealismSub of the staged data
    if (planted("deaf_off")) n.sonarMostKn = 1e9f;
    if (planted("blind_off")) n.sonarBlind = 0.0f;
    if (planted("noise_flat")) n.noiseLeast = 1.0f, n.noiseBySpeed = 0.0f;
    if (planted("slick_forever")) n.oilFresh = 1e9f;
    if (planted("cap_off")) n.periscopeSeen = 1e9f;
    // the escort's rows, true metres against the boat: arc ahead 2500 m, all round 1200 m; the table holds them divided by the signature
    const float arc = 2500.0f / kGatoSig, round = 1200.0f / kGatoSig;
    // S1 deaf: 12 kn hears a half-speed boat at 2,000 m in the arc, 20 kn not even at 500 m; a boat listening at 20 kn still hears
    if (!contact(kSound, arc, 2000.0f, escort(12, 4.375f), n)) fail("S1 12 kn hears a boat at 2000 m in the arc", "");
    if (contact(kSound, arc, 500.0f, escort(20, 4.375f), n)) fail("S1 20 kn is deaf (500 m in the arc)", "");
    if (contact(kSound, round, 300.0f, escort(18.5f, 8.75f), n)) fail("S1 18.5 kn is deaf (300 m all round)", "");
    Hunt boat = escort(20, 4.375f);
    boat.byShip = false;
    if (!contact(kSound, round, 500.0f, boat, n)) fail("S1 a boat's hydrophones are not deaf at 20 kn", "");
    // S2 blind: 59 m lost, 61 m held (true horizontal metres, not divided by the signature)
    if (contact(kSound, round, 59.0f, escort(12, 2), n)) fail("S2 59 m: under the keel", "");
    if (!contact(kSound, round, 61.0f, escort(12, 2), n)) fail("S2 61 m: held", "");
    boat = escort(12, 2);
    boat.byShip = false;
    if (!contact(kSound, round, 40.0f, boat, n)) fail("S2 a listening boat is not blind at 40 m", "");
    // S3 noise: the all-round row of 1200 m against 2 kn (share 0.23: x0.81 = 977 m), half (x0.95 = 1140 m), full (x1.2 = 1440 m)
    struct Row { float kn, held, lost; };
    const Row rows[] = {{2.0f, 950.0f, 1000.0f}, {4.375f, 1120.0f, 1160.0f}, {8.75f, 1420.0f, 1460.0f}, {12.0f, 1420.0f, 1460.0f}};   // 12 kn: clamped at 1
    for (const Row& r : rows) {
        const std::string row = fmt("boat %.2f kn: held at %.0f m, lost at %.0f m", r.kn, r.held, r.lost);
        std::printf("  sensors %s\n", row.c_str());
        if (!contact(kSound, round, r.held, escort(12, r.kn), n)) fail("S3 sonar x (0.7 + 0.5 share): held", row);
        if (contact(kSound, round, r.lost, escort(12, r.kn), n)) fail("S3 sonar x (0.7 + 0.5 share): lost", row);
    }
    if (!contact(kSound, arc, 2000.0f, escort(12, 2), n) || contact(kSound, arc, 2080.0f, escort(12, 2), n)) fail("S3 the arc 2500 m vs a creeping boat: ~2036 m", "");
    // S4 periscope: stock class 1 (NormalShip 4000 x 0.3 = 1200, x0.651 = 781 m) and overlay 40-107 (952 x 0.651 = 620 m) see it at 600, not at 640
    const Hunt up = escort(12, 2, kScopeUp);
    for (const float table : {1200.0f, 952.0f}) {
        const std::string row = fmt("periscope, table %.0f (%.0f m true)", table, table * kGatoSig);
        if (!contact(kEyes, table, 600.0f, up, n)) fail("S4 a raised periscope is seen at 600 m", row);
        if (contact(kEyes, table, 640.0f, up, n)) fail("S4 a raised periscope is not seen at 640 m", row);
    }
    if (contact(kEyes, 952.0f, 550.0f, up, n, 0.521f)) fail("S4 never longer: XXI (952 x 0.521 = 496 m) not seen at 550 m", "");
    if (!contact(kEyes, 952.0f, 480.0f, up, n, 0.521f)) fail("S4 XXI seen at 480 m", "");
    // S5 slick: 10 s old: the periscope at 900 m (620 x 1.5 = 930), 40 s old: not; sonar does not gain from it
    Hunt oily = up;
    oily.slick = slickIsFresh(100.0f, 90.0f, n);
    if (!contact(kEyes, 1200.0f, 900.0f, oily, n)) fail("S5 a slick 10 s old: the periscope seen at 900 m", "");
    if (contact(kEyes, 1200.0f, 960.0f, oily, n)) fail("S5 the slick after the cap: not at 960 m", "");
    oily.slick = slickIsFresh(100.0f, 60.0f, n);
    if (contact(kEyes, 1200.0f, 900.0f, oily, n)) fail("S5 a slick 40 s old: not at 900 m", "");
    if (slickIsFresh(100.0f, -1e9f, n)) fail("S5 no slick yet", "");
    Hunt oilyDown = escort(12, 2);
    oilyDown.slick = true;
    if (contact(kSound, round, 1000.0f, oilyDown, n)) fail("S5 the slick never lengthens sonar", "");
    // S6 a surfaced boat and radar: the game's (an entry of 4650 vs a surfaced boat, the observer at 20 kn)
    const Hunt surfaced = escort(20, 2, kBoatSurfaced);
    for (const int raw : {kEyes, kRadio, kSound})
        if (boatDistSq(raw, 4650.0f * 4650.0f, surfaced, n) != 4650.0f * 4650.0f) fail("S6 a surfaced boat is the game's", fmt("raw %.0f", raw));
    if (boatDistSq(kRadio, 4650.0f * 4650.0f, up, n) != 4650.0f * 4650.0f) fail("S6 radar is the game's", "");
}
