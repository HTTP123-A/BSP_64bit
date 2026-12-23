# run.py - builds and runs the offline test of the submarine rules (own/ships/sub_realism.h, MOD docs/proposals/SUBMARINE_MODEL_1222.md).
# No game, no install.
#   python -B src/x64/clean/tests/sub_realism/run.py            the test (exit 0 = all hold)
#   python -B src/x64/clean/tests/sub_realism/run.py --plant    the test, then every plant must fail (player.py runs this form)
import os, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__)); C = os.path.dirname(os.path.dirname(HERE)); REPO = os.path.dirname(os.path.dirname(os.path.dirname(C)))
sys.path.insert(0, os.path.join(REPO, 'tools', 'build')); import toolchain
OWN = 'src/x64/clean/own/'
# per item: the plants (each breaks one rule and must fail the test) and the places that run the rules (game code, not in the test: each must still call them)
ITEMS = {
    'battery': (['flat', 'nofloor', 'refill'],                             # speed ignored, no loss at a stop, a refill scaled
                [(OWN + 'ships/motion.cpp', ['const float airBefore = s->air;',
                                             's->air = sub_realism::airAfter(airBefore, s->air, sub_realism::shareOf(speed, top), s->airIsUnlimited != 0);']),
                 (OWN + 'weapons/racks/launch.cpp', ['sub_realism::takeNumber(key, numberOf(value));'])]),
    'sensors': (['deaf_off', 'blind_off', 'noise_flat', 'slick_forever', 'cap_off'],   # fast ship hears, no blind zone, speed ignored, old slick, no periscope cap
                [(OWN + 'lanec_planes/xplanes4011d0_01.cpp', ['const bool isBoat = u8(result) != 0;',
                    'const bool hunts = ::sub_realism::settings().sensors && isBoat && result2 != ::sub_realism::kBoatSurfaced && object->field_4 != 0;',
                    'const ::sub_realism::Hunt hunt = hunts ? ::sub_realism::huntOf(self, entity, result2, x4 * x4 + x5 * x5, x) : ::sub_realism::Hunt{};',
                    'const float distSq = hunts ? ::sub_realism::boatDistSq(s32(child_0->field_10), child_0->field_4, hunt, ::sub_realism::numbers()) : child_0->field_4;',
                    'if ((!hunts || distSq >= 0.0f) && !(x6 > distSq * (child_0->field_10 < 3u ? rangeSq[child_0->field_10] : 1.0f))',
                    ]),
                 (OWN + 'ships/motion.cpp', ['h.byShip = observer->is(::script::Kind::Ship) && !observer->is(::script::Kind::Submarine);',
                    'h.share = ::sub_realism::shareOf(horizontalSpeed(boat), top);',
                    'h.slick = ::sub_realism::slickIsFresh(now, ::sub_realism::boatAt(boatUnit, now).slickAt, ::sub_realism::numbers());'])]),
    'flinch': (['shake_forever', 'spread_flat', 'mg_shakes'],             # the shake never ends, speed ignored, machine-gun rounds shake
               [(OWN + 'ships/hits.cpp', ['if (sub_realism::settings().flinch && ship->is(Kind::Submarine) && !isGuest()) sub_realism::shake(ship, gameTime());',
                                          'for (const ships::UnitNode* node = ships::world()->lists[static_cast<ships::s32>(Kind::Submarine)].last.get(); node; node = node->previous.get()) {',
                                          'if (isNear(at.x - x, at.y - y, at.z - z, numbers())) shake(boat, now);']),
                (OWN + 'weapons/shots/impact.cpp', ['if (sub_realism::settings().flinch && ends && impact->cls && sub_realism::shakes(impact->cls->kind)) sub_realism::shakeNear(place.x, place.y, place.z);']),
                (OWN + 'weapons/parts/world_lists.cpp', ['sub_realism::shakeNear(place.x, place.y, place.z);',
                                                         '{0x6FD1D0, "weapon_lists", "depthChargeLeaves", entryOf<x32::CC_THISCALL, &depthChargeLeaves>()},']),
                (OWN + 'weapons/shell_fire.h', ['!sub_realism::isShaken(unit, gameTime())) return 0.0f;',
                                                'if (!scope || sub_realism::firesBySonar(classId)) return 0.0f;',
                                                'const float off = randomBetween(-most, most);', 'return off * kDegree;',
                                                'if (torpedo->heading != kNoHeading) torpedo->heading += flinchError(gun->unit);']),
                (OWN + 'weapons/gun_fire.h', ['shell_fire::spoilCourse(gun, shot);']),
                (OWN + 'weapons/torpedo_crew.h', ['launchAlong(crew, run.yaw + error + shell_fire::flinchError(gun->unit));'])]),
    'oil': (['oil_always', 'no_beat', 'surfaced_oil', 'no_bubbles'],      # any health leaks, no beat, a surfaced boat leaks, no bubbles
            [(OWN + 'ships/motion.cpp', ['if (sub_realism::settings().oil) leakOil(s);',
                                         'const bool submerged = s->place().y <= (s->depths[kSurface] + s->depths[kPeriscopeDepth]) / 3.0f;',
                                         'if (!submerged || !isAlive(s)) return;',
                                         'const sub_realism::Leak leak = sub_realism::leakNow(sub_realism::boatAt(s, now), now, health(s), true, sub_realism::numbers());',
                                         'sub_realism::changeBoat(s, now, [now](sub_realism::Boat& b) { b.slickAt = now; });',
                                         'startAbove(s, sub_realism::kOilSlickEffect);',
                                         'if (leak.bubbles) startAbove(s, sub_realism::kLeakBubblesEffect);',
                                         'thiscall<void, ::game::exe::fn::effects::effectById>(kinds, &kind, number, 0u);',
                                         'if (!kind) return;',
                                         'startInWorld(effect, kind.get(), standingAt({at.x, waterHeight(at.x, at.z), at.z}));']),
             (OWN + 'ships/sub_realism.h', ['inline constexpr int kOilSlickEffect = 950;', 'inline constexpr int kLeakBubblesEffect = 951;']),
             (OWN + 'effects/kept_effects.h', ['{"SubOilSlick", "', '{"SubLeakBubbles", "'])]),
    'ai': (['creep_off', 'scope_early', 'scope_bob', 'hunt_fast', 'lost_short'],   # no creep, up too early, no hysteresis, escort deaf, short hunt
           [(OWN + 'ai/submarine_attack.cpp', ['    setGoal(&brain->navigation, &goal, false, 1);\n    if (sub_realism::settings().ai) brain->mostThrottle = std::min(brain->mostThrottle, creepThrottle(brain, 1.0f));',
                                              '    if (sub_realism::settings().ai) helm.throttle = creepThrottle(state->task.brain.get(), helm.throttle);\n    holdHeading(&state->task, helm.bearing);',
                                              'if (!submarine || !isSubmerged(submarine)) return throttle;',
                                              'const float escort = nearestEscort(brain, submarine), crept = sub_realism::creep(throttle, escort, true);', 'return crept;',
                                              'sub_realism::changeBoat(submarine, now, [&](sub_realism::Boat& b) { b.escortNear = nearest; b.escortLookedAt = now; });',
                                              'if (!sub_realism::settings().ai) return true;',
                                              'const float toShot = sub_realism::secondsToShot(tube, error, turnRate, range, torpedoRange(state), speed);', 'const bool up = sub_realism::comesUp(toShot, submarine->depthLevel <= 1);', 'return up;',
                                              '|| !(kShootsWithin > std::fabs(error)) || !isShotNear(state, error, range)) return setDepthLevel(submarine, 2);',
                                              'chooseDepth(state, helm.error, range);']),
            (OWN + 'ai/captain_attacks.cpp', [' : 1.0f;\n    }\n    if (sub_realism::settings().ai) huntSlowly(brain, std::sqrt(square));',
                                             '        brain->mostThrottle = 0.5f;\n    }\n    if (sub_realism::settings().ai) huntSlowly(brain, lengthOf(place - mapPoint(brain->goal)));',
                                             'const float cap = sub_realism::huntThrottle(range, type->topSpeed, sub_realism::numbers().runIn);', 'brain->mostThrottle = std::min(brain->mostThrottle, cap);',
                                             'return sub_realism::settings().ai ? sub_realism::lostTime(game) : game;',
                                             'if (!(state->elapsed > lostTime())) return;',
                                             '|| state->elapsed > lostTime() + 5.0f) endOrder(director(), ::game::exe::var::attackMoveOrder);'])]),
    'shells': (['too_deep_hits', 'no_falloff'],                          # the 6 m limit gone, the damage does not fall with the depth
               [(OWN + 'weapons/shots/impact.cpp', ['if (surface == kWater && sub_realism::settings().shells)',
                    'if (const s32 below = finishBelow(damages, ends, impact, along); below != kNothing) return below;',
                    'if (!damages || !cls || !shot || !sub_realism::isGunShell(cls->kind) || sessionMode() == kGuest) return kNothing;',
                    'const float way = sub_realism::wayBelow(-above->direction.y, fx::water_rounds::shellStopMetres(cls->damageMax), sub_realism::numbers());',
                    'const Vec3 from = above->hit.place, to = from + above->direction * way;',
                    'if (sub_realism::boatBelow(&from.x, &to.x, above->shooter.get(), shot, &impact.hit) && impact.hit.entity) {',
                    'if (flight->showsImpact) showImpact(kWater, cls, flight->moves(), &from, along);',
                    'tellOwners(impact.hit.entity.get(), &news);',
                    'result = finish(flight, damages, ends, &impact, kUnitHit, along);',
                    'sub_realism::letGoHit(&impact.hit);']),
                (OWN + 'ships/hits.cpp', ['if (sub_realism::settings().shells && ship->is(Kind::Submarine) && sub_realism::isGunShell(shellKindOf(hit->shooter.get()))) {',
                    'const float share = sub_realism::shellDamageShare(hullTopDepthOf(ship), sub_realism::numbers());',
                    'if (!(share > 0.0f)) return;',
                    'hit->hullDamage *= share;',
                    'hit->splashDamage *= share;',
                    '    }\n    if (sub_realism::settings().flinch && ship->is(Kind::Submarine) && !isGuest()) sub_realism::shake(ship, gameTime());   // ours [realism] sub_flinch\n    const float armourHere',
                    'if (shot == nullptr || !shot->is(Kind::Bullet) || shot->is(Kind::Bomb)) return 0;',
                    'return kind ? sub_realism::hullTopDepth(boat->place().y, kind->height) : std::nanf("");',
                    'ships::thiscall<void, ::game::exe::fn::hit::setShot>(found, shot);',
                    'if (!ships::thiscall<bool, ::game::exe::fn::hit::meetsObject>(ships::cdecl_<void*, ::game::exe::fn::hit::space>(), &way, notThese, found)) return nullptr;',
                    'return depth > 0.0f && shellReaches(depth, numbers()) ? unit : nullptr;',
                    'ships::thiscall<void, ::game::exe::fn::hit::letGo>(found);']),
                (OWN + 'fx/water_rounds.h', ['return stop < kStopShellMost ? std::max(stop, kStopShellLeast) : kStopShellMost;'])]),
    'arc': (['sweep_off', 'hold_off', 'baffle_off', 'blind_flat', 'scan_as_qc'],   # whole arc in one ping, no hold, no baffles, no depth blind, modern as QC
            [(OWN + 'lanec_planes/xplanes4011d0_01.cpp', ['const bool sweeps = hunts && hunt.byShip && ::sonar_arc::settings().on;',
                    'const auto offTheBow = [&] { return exe::Math_SubtractWrappedAngle(float(std::atan2(double(x4), double(x5))), callVirtualFloat(self, 20)); };',
                    'look.rel = offTheBow();',   # fix23 6d: the bearing off the bow as one lambda (also the AI's own use)
                    'look.depth = -at<float>(entity, 0x100);',
                    'look.deep = result2 == ::sub_realism::kBoatUnder;',
                    'if (sweeps && child_0->field_10 == u32(::sub_realism::kSound)) {',
                    'look.arcHalf = child_0->field_18 != 0 ? child_0->field_14 : 0.0f;',
                    'heard = ::sonar_arc::hear(self, entity, look);',
                    'if (heard == ::sonar_arc::kDeaf) break;',
                    'if (child_0->field_18 != 0 && heard != ::sonar_arc::kHeld) {'])]),
}
PLANTS = [p for plants, _ in ITEMS.values() for p in plants]
SITES = [s for _, sites_ in ITEMS.values() for s in sites_]
def sites(read):
    wrong = ['%s: lost "%s"' % (f, w) for f, want in SITES for w in want if w not in (read(f) or '')]
    m = read(OWN + 'ships/motion.cpp') or ''
    if not wrong and not m.index('stepAirSupply>(s, seconds)') < m.index('sub_realism::airAfter('): wrong.append('motion.cpp: airAfter before the game air step')
    return wrong
def main():
    out = os.path.join(C, 'obj', 't', 'sub_realism'); os.makedirs(out, exist_ok=True)
    exe = os.path.join(out, 'sub_realism_test.exe')
    flags = ['/nologo', '/std:c++20', '/EHsc', '/O1', '/W4', '/WX']
    r = subprocess.run([toolchain.tool('cl.exe')] + flags + ['/Fo' + out + '\\', '/Fe' + exe, os.path.join(HERE, 'sub_realism_test.cpp')],
                       env=toolchain.env(), capture_output=True)
    if r.returncode: print(r.stdout.decode('mbcs', 'replace')[-3000:]); return 1
    read = lambda f: open(os.path.join(REPO, f), encoding='utf-8').read() if os.path.exists(os.path.join(REPO, f)) else None
    wrong = sites(read)
    if wrong: print('FAIL sub_realism sites:\n  ' + '\n  '.join(wrong)); return 1
    if '--plant' in sys.argv:                                              # every place taken out once: the site check must see it
        for file, want in SITES:
            for w in want:
                if not sites(lambda f: (read(f) or '').replace(w, '') if f == file else read(f)): print('FAIL: site plant not caught: %s "%s"' % (file, w)); return 1
    r = subprocess.run([exe], capture_output=True, text=True); print(r.stdout.strip())
    if r.returncode or '--plant' not in sys.argv: return r.returncode
    missed = []
    for p in PLANTS:
        q = subprocess.run([exe, p], capture_output=True, text=True)
        if q.returncode != 1: missed.append(p)
        print('plant %-8s -> %s' % (p, 'caught' if q.returncode == 1 else 'NOT CAUGHT (exit %d)' % q.returncode))
    if missed: print('FAIL: plants not caught: ' + ' '.join(missed)); return 1
    print('sub_realism: %d plants caught' % len(PLANTS)); return 0
if __name__ == '__main__':
    sys.exit(main())
