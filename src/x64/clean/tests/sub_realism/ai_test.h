// ai_test.h - [realism] sub_ai: computer boats and escorts (part of sub_realism_test.cpp).
//   A1 creep: a submerged boat within CreepRange of an escort runs at most CreepShare (either sign), a lower throttle and a surfaced boat stay
//   A2 periscope: up only for the last ScopeSeconds before the shot, 20 s hysteresis, and every case in which the game came up still comes up
//   A3 hunt: an escort that holds a contact closes at HuntKn at most farther than RunInMetres, then at full speed (a time run from 2000 m)
//   A4 lost: a lost boat is hunted LostSeconds, a longer time of the game stays
// plants: creep_off, scope_early, scope_bob, hunt_fast, lost_short
#pragma once

static void testAi() {
    using namespace sub_realism;
    Numbers& n = numbers();
    const Numbers kept = n;
    if (planted("creep_off")) n.creepRange = 0.0f;
    if (planted("scope_early")) n.scopeSeconds = 120.0f;
    if (planted("hunt_fast")) n.huntKn = 40.0f;
    if (planted("lost_short")) n.lostSeconds = 5.0f;
    const auto up = [](float seconds, bool isUp) { return comesUp(seconds, planted("scope_bob") ? false : isUp); };
    if (!settings().ai) fail("A the [realism] sub_ai key is read", "");

    // A1: Gato, 8.75 kn submerged
    const float gatoKn = 8.75f;
    const float inside = creep(1.0f, 1100.0f, true), outside = creep(1.0f, 1300.0f, true);
    std::printf("  creep Gato: escort at 1100 m %.2f (%.1f kn), at 1300 m %.2f (%.1f kn)\n", inside, inside * gatoKn, outside, outside * gatoKn);
    if (std::fabs(inside - 1.0f / 3.0f) > 1e-4f) fail("A1 full throttle within 1.2 km: 1/3", fmt("%.3f", inside));
    if (outside != 1.0f) fail("A1 beyond 1.2 km: the game's throttle", fmt("%.3f", outside));
    if (std::fabs(creep(-0.5f, 1100.0f, true) + 1.0f / 3.0f) > 1e-4f) fail("A1 astern keeps its sign", fmt("%.3f", creep(-0.5f, 1100.0f, true)));
    if (creep(0.25f, 1100.0f, true) != 0.25f || creep(-0.25f, 100.0f, true) != -0.25f) fail("A1 a lower throttle stays", "");
    if (creep(1.0f, 500.0f, false) != 1.0f) fail("A1 a surfaced boat runs", "");
    if (creep(0.8f, std::nanf(""), true) != 0.8f) fail("A1 no distance: the game's", "");

    // A2: the seconds to the shot of a creeping Gato, torpedo reach 700 m (SubAttack.MaxTorpedoRange 800 x 0.8-1.0), turn radius 250 m
    const float creepSpeed = gatoKn * kKnot / 3.0f, rate = creepSpeed / 250.0f;
    const float s59 = secondsToShot(59.0f, 0.1f, rate, 600.0f, 700.0f, creepSpeed), s61 = secondsToShot(61.0f, 0.1f, rate, 600.0f, 700.0f, creepSpeed);
    const float outOfReach = secondsToShot(0.0f, 0.0f, rate, 1200.0f, 700.0f, creepSpeed);
    std::printf("  scope: tube in 59 s -> %.0f s %s, in 61 s -> %.0f s %s", s59, up(s59, false) ? "up" : "deep", s61, up(s61, false) ? "up" : "deep");
    std::printf("; 1200 m from a 700 m reach at %.1f m/s -> %.0f s\n", creepSpeed, outOfReach);
    if (!up(s59, false)) fail("A2 59 s before the shot: up", fmt("%.1f", s59));
    if (up(s61, false)) fail("A2 61 s before the shot: deep", fmt("%.1f", s61));
    if (!up(75.0f, true) || up(81.0f, true)) fail("A2 up: stays up 20 s longer, not more", "");
    if (up(outOfReach, false)) fail("A2 far out of reach: deep", fmt("%.0f", outOfReach));
    if (!up(std::nanf(""), false)) fail("A2 no number: up as the game", "");
    for (float error = 0.0f; error < 1.2f; error += 0.01f)                   // where the game came up (a tube within 10 s, error < 1.2 rad) ours does too
        for (const float r : {0.0f, 0.001f, rate, 0.5f})
            if (!up(secondsToShot(0.0f, error, r, 650.0f, 700.0f, creepSpeed), false)) { fail("A2 the game's window always comes up", fmt("error %.2f rate %.4f", error, r)); break; }
    {   // in time: the tube is ready in 100 s, the boat comes from 760 m; the estimate wobbles by 8 s from step to step
        bool isUp = false;
        int changes = 0;
        float upFor = 0.0f, range = 760.0f;
        for (int t = 0; t <= 100; ++t) {
            const float wobble = t % 2 ? 8.0f : -8.0f;
            const float s = secondsToShot(100.0f - t, 0.3f, rate, range, 700.0f, creepSpeed) + wobble;
            const bool wants = up(s, isUp);
            changes += wants != isUp;
            isUp = wants;
            if (isUp) upFor += 1.0f;
            range = std::max(range - creepSpeed, 650.0f);
        }
        std::printf("  scope in time: up %.0f s before the shot, %d change(s)\n", upFor, changes);
        if (!isUp) fail("A2 up at the shot", "");
        if (changes != 1) fail("A2 no bobbing", fmt("%.0f changes", changes));
        if (upFor > 61.0f + kScopeHold || upFor < 40.0f) fail("A2 up about the last 60 s", fmt("%.0f s", upFor));
    }

    // A3: the throttle cap of an escort; Fletcher 36 kn, a corvette 16 kn
    struct Escort { const char* name; float kn; };
    for (const Escort e : {Escort{"Fletcher", 36.0f}, Escort{"Corvette", 16.0f}}) {
        const float top = e.kn * kKnot, cap = huntThrottle(2000.0f, top, n.runIn), run = huntThrottle(400.0f, top, n.runIn);
        std::printf("  hunt %s %.0f kn: at 2000 m %.3f (%.1f kn), at 400 m %.2f\n", e.name, e.kn, cap, cap * e.kn, run);
        if (cap * e.kn > n.sonarMostKn) fail("A3 closes below the deaf speed", e.name);
        if (e.kn > 18.0f && std::fabs(cap * e.kn - 17.0f) > 0.05f) fail("A3 closes at 17 kn", e.name);
        if (e.kn < 17.0f && cap != 1.0f) fail("A3 a slower ship: no cap", e.name);
        if (run != 1.0f) fail("A3 the run-in at full speed", e.name);
    }
    if (huntThrottle(2000.0f, 0.0f, n.runIn) != 1.0f || huntThrottle(std::nanf(""), 18.0f, n.runIn) != 1.0f) fail("A3 no speed or distance: the game's", "");
    {   // a Fletcher from 2000 m at 12 kn on a boat that creeps away at 3 kn; 0.15 m/s2 either way; the contact goes at SonarBlind
        const float top = 36.0f * kKnot, accel = 0.15f, dt = 0.25f;
        float x = 0.0f, boat = 2000.0f, speed = 12.0f * kKnot, mostBefore = 0.0f, t = 0.0f, lostAt = -1.0f, lastKnown = 0.0f, atRunIn = 0.0f;
        while (t < 400.0f && lostAt < 0.0f) {
            const float range = boat - x;
            const float wanted = huntThrottle(range, top, n.runIn) * top;
            speed = speed < wanted ? std::min(speed + accel * dt, wanted) : std::max(speed - accel * dt, wanted);
            x += speed * dt;
            boat += 3.0f * kKnot * dt;
            t += dt;
            if (range > n.runIn) mostBefore = std::max(mostBefore, speed / kKnot), atRunIn = speed / kKnot;
            if (boat - x < n.sonarBlind) lostAt = t, lastKnown = boat;
        }
        const float overPlace = std::fabs(lastKnown - x);                   // the search starts here: charges at once nearer than 200 m (enterSearch)
        const float hunted = lostTime(30.0f);
        std::printf("  Fletcher from 2000 m: at most %.1f kn before the run-in, %.1f kn over the boat", mostBefore, speed / kKnot);
        std::printf(", lost after %.0f s %.0f m from the last place, hunted %.0f s more\n", lostAt, overPlace, hunted);
        if (mostBefore > 18.0f) fail("A3 not deaf before the run-in", fmt("%.1f kn", mostBefore));
        if (lostAt < 0.0f) fail("A3 it reaches the boat", "");
        if (!(speed / kKnot > atRunIn + 3.0f)) fail("A3 speeds up in the run-in", fmt("%.1f kn", speed / kKnot));
        if (overPlace > 200.0f) fail("A3 the charges fall on the last place", fmt("%.0f m", overPlace));
        if (hunted < 60.0f) fail("A4 the hunt goes on after the run-in", fmt("%.0f s", hunted));
    }

    // A4
    std::printf("  lost: game 30 s -> %.0f s, game 90 s -> %.0f s\n", lostTime(30.0f), lostTime(90.0f));
    if (lostTime(30.0f) != 60.0f) fail("A4 a lost boat is hunted 60 s", fmt("%.0f", lostTime(30.0f)));
    if (lostTime(90.0f) != 90.0f) fail("A4 a longer game time stays", "");
    n = kept;
}
