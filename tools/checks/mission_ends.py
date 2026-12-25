r"""mission_ends.py - the steps of the missions that the script sweep mended, run in the game's Lua VM (24.12, task f6): a lost mission ends, once and as lost;
a step that stopped at a nil goes on. The script's own functions are real, the engine is a mock (mission_ends.lua). Not a flight: no movement, no guns.
  python -B tools/checks/mission_ends.py OVERLAY .. GAME [--selftest]     the first folder wins; --selftest = the fault put back must be caught
Exit 0 ok, 1 fault, 2 no Lua VM. Lua VM: BSP_LUA, D:/BSP_work/missionkit/lua/lua_vm64.exe, lua5.1 or luajit on the PATH."""
import os, re, sys, tempfile
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path[:0] = [HERE, os.path.join(os.path.dirname(HERE), 'missionkit')]
import subprocess
import class_refs as R, mk_mock
from strike_targets import vm

M = 'scripts/missions/'; IJN, USN, E, L = 'cotp-ijn/', 'cotp-usn/prcpus/', 'ijn/esmp/', 'usn/lomp/'
def base(own, extra=''):                                    # a check of the base: alive = no end, bombed out / taken = lost, after the end quiet
    return '''
Mission.HQ = U("HQ", "CommandBuilding", %d); OBJ = { primary1 = "active", primary2 = "active" }
%s
CheckHQ(); ticks(3); want("the base stands", ended(), "not ended")
Mission.HQ.Party = 2; ticks(3); want("the base is out of action", ended(), "lost"); want("the picture", endunit(), Mission.HQ)
''' % (own, extra)
# name: (script, case, (text of the mended script, the fault))
CASES = {
    'LOMP07 a transport escapes': (L + '07_komandorski.lua', '''
        Mission.Cruisers = { U("Salt Lake City", "Cruiser", 0) }; Mission.AsakaGroup = { U("Asaka Maru", "Cargo", 1) }; OBJ = { primary1 = "active", primary2 = "active" }
        local ship = U("Sanko Maru", "Cargo", 1); luaConvoyEscaped(ship); luaMonitorProgress(); luaEndFailure(); want("the convoy is away", ended(), "lost"); want("the picture", endunit(), ship)''',
        ('luaMissionFailedNew(Mission.EscapedShip, "FE.rewards_missionfailed")', 'luaMissionFailedNew(nil, FE.rewards_missionfailed"")')),
    'LOMP07 the cruisers are sunk': (L + '07_komandorski.lua', 'Mission.FailedCond = "cruisers"; Mission.FailedShip = U("Richmond"); luaEndFailure(); want("no cruiser", ended(), "lost")', None),
    'PRCP04 Henderson Field is lost': (USN + 'prcp_04_defend.lua', base(0), ('Mission.HQ.Party ~= PARTY_ALLIED', 'not Mission.HQ.Party == PARTY_ALLIED')),
    'PRCP04 won, then the base falls': (USN + 'prcp_04_defend.lua', 'Mission.HQ = U("HQ", "CommandBuilding", 0); CheckHQ(); luaMissionCompletedNew(nil, ""); Mission.HQ.Party = 1; ticks(3); want("a won mission", ended(), "won"); want("the check rests", waiting(), 0)', None),
    'LOMP10 the base is lost': (L + '10_san_jose.lua', base(0), ('Mission.HQ.Party ~= PARTY_ALLIED', 'not Mission.HQ.Party == PARTY_ALLIED')),
    'JM16 the base is lost': (IJN + 'jm16.lua', base(1), ('Mission.HQ.Party ~= PARTY_JAPANESE', 'not Mission.HQ.Party == PARTY_JAPANESE')),
    'PRCPJM13 the base is lost': (IJN + 'prcpijn/prcpjm13.lua', '''
        Mission.CB = U("CB", "CommandBuilding", 1); Mission.ShipForces = { U("ship") }; Mission.Forces = { U("tank") }; OBJ = { primary5 = "active" }
        CheckForces(); Mission.Forces[1].Dead = true; ticks(2); want("ships are left", ended(), "not ended"); Mission.CB.Party = 0; ticks(2); want("the base is taken", ended(), "lost")''', ('Mission.CB.Party ~= PARTY_JAPANESE', 'not Mission.CB.Party == 1')),
    'PRCPJM13 held to the end': (IJN + 'prcpijn/prcpjm13.lua', '''
        Mission.CB = U("CB", "CommandBuilding", 1); Mission.ShipForces = {}; Mission.Forces = {}; OBJ = { primary5 = "won" }; CheckForces(); want("the objective is won", ended(), "not ended"); want("the check rests", waiting(), 0)''', None),
    'PRCP08 all carriers sunk': (USN + 'prcp_08_philsea.lua', '''
        Mission.USNCarriers = { U("Essex", "MotherShip", 0), U("Hornet", "MotherShip", 0) }; OBJ = { primary2 = "active" }; CheckUSNCarriers(); Mission.USNCarriers[1].Dead = true; ticks(2); want("one is left", ended(), "not ended")
        Mission.USNCarriers[2].Dead = true; ticks(2); want("none is left", ended(), "lost"); want("the objective", OBJ.primary2, "lost")''', ('luaMissionFailedNew(Mission.USNCarriers[1], "usn08.obj_nomorecarriers")', '')),
    'ESMP03 two carriers sunk': (E + '03_south_pacific.lua', '''
        Mission.IJNCVs = { U("Zuikaku"), U("Shokaku"), U("Zuiho"), U("Junyo") }; luaCheckIJNCVs(); Mission.IJNCVs[1].Dead = true; ticks(2); want("one is sunk", ended(), "not ended")
        Mission.IJNCVs[3].Dead = true; ticks(2); want("two are sunk", ended(), "lost"); want("the picture", endunit(), Mission.IJNCVs[3])''', ('if sunk > 1 then', 'if sunk > 9 then')),
    'ESMP03 the script clears the map': (E + '03_south_pacific.lua', '''
        Mission.IJNCVs = { U("Zuikaku"), U("Shokaku") }; Mission.HornetFleetEscorts, Mission.EnterpriseFleet, Mission.SoDakFleet = {}, {}, {}; luaFinalStageVideo = luaClearMap; luaCheckIJNCVs(); luaScuttleBlackout(); Mission.IJNCVs[1].Dead = true; Mission.IJNCVs[2].Dead = true; ticks(1); want("the last movie", ended(), "not ended")''', ('Mission.Scuttling = true', 'Mission.Scuttling = nil')),
    'ESMP10 the base is lost': (E + '10_san_jose.lua', 'Mission.SanJoseForce = {}; luaFailure(); want("luaFailure", ended(), "lost")', ('luaMissionFailedNew(', 'luaMissionCompletedNew(')),
    'SIBUYAN both submarines sunk': ('usn/usn_sibuyan.lua', '''
        Mission.MissionPhase = 1; Mission.Subs = { U("Darter"), U("Dace") }; Mission.PhOneTrgs = { U("Takao") }; OBJ = { primary1 = "active" }; luaCheckObjectives(); Mission.Subs[1].Dead = true; ticks(2); want("one is left", ended(), "not ended")
        Mission.Subs[2].Dead = true; ticks(2); want("none is left", ended(), "lost"); want("the check rests", waiting(), 0)''', ('luaMissionFailed()\r\n\t\t\treturn', 'luaObj_IsActive("primary", 1)')),
    'PRCPJM12 the escorts are sunk': (IJN + 'prcpijn/prcpjm12.lua', '''
        Mission.Escorts = { U("DE1"), U("DE2") }; Mission.ConEscorts = { U("template") }; OBJ = { hidden1 = "active", primary4 = "active" }; CheckHiddenObjective(); Mission.Escorts[1].Dead = true; ticks(1); want("one is left", OBJ.hidden1, "active")
        Mission.Escorts[2].Dead = true; ticks(1); want("none is left", OBJ.hidden1, "won")''', ('luaRemoveDeadsFromTable(Mission.Escorts)) == 0 and', 'luaRemoveDeadsFromTable(Mission.ConEscorts)) == 0 and')),
    'USN04 the Shoho sinks at once': ('usn/usn_19_coralus.lua', '''
        Mission.MissionPhase = 2; Mission.Shoho = U("Shoho"); Mission.Shoho.gone = true; luaShohoDeadMovie(); want("the movie before phase 3", done("movie", 1, luaMoveToPh3), 1)''', ('if Mission.ShohoManager then', 'if true then')),
    'USN04 no plane in the air': ('usn/usn_19_coralus.lua', 'luaKillAllPlanes(); want("killed", done("Kill"), 0)', ('pairs(jpplanes or {})', 'pairs(jpplanes)')),
    'ESMP02 the carrier wave': (E + '02_mi.lua', '''
        local d, t = U("Dauntless", "DiveBomber"), U("Devastator", "TorpedoBomber"); Mission.CVWave = { d, t }; Mission.Carriers = { U("Akagi") }; luaManageCVWave(); want("orders", done("PilotSetTarget", 1, d) + done("PilotSetTarget", 1, t), 2)''', ('PilotSetTarget(unit,', 'PilotSetTarget(v,')),
    'ESMP08 no carrier near the fleet': (E + '08_engano.lua', '''
        Mission.USNFleet = { U("Iowa", "BattleShip", 0) }; luaControlUSFleet(); want("goes on", waiting(), 1); near_ships = { U("Zuikaku", "MotherShip", 1) }; ticks(1); want("attacks", done("NavigatorAttackMove", 2, near_ships[1]), 1)
        Mission.USNFleet[1].Dead = true; ticks(1); want("goes on", waiting(), 1)''', ('pairs (fleet or {})', 'pairs (fleet)')),
    'IJN26 no plane near the ship': ('ijn/ijn_26_phil_sea.lua', '''
        Mission.IntroGrp = { U("Essex1") }; local n = 0; luaSpawnAndJoinGroup = function() n = n + 1; if n == 4 then error("phase 2 is being made", 0) end end
        local ok, e = pcall(luaMoveToPh2); want("phase 2", e, "phase 2 is being made")''', ('PARTY_JAPANESE, "own") or {}', 'PARTY_JAPANESE, "own")')),
    'IJN1 no plane in the air': ('ijn/ijn_1_pearl.lua', '''
        Mission.MissionPhase = 2; Mission.BackCheck = true; Mission.BmbTrgs = {}; local n = 0; luaSpawnBackups = function() n = n + 1; error("spawned", 0) end; local ok, e = pcall(luaCheckObjectives); want("the second wave", e, "spawned")''', ('pairs(planes or {})', 'pairs(planes)')),
    'LOMP08 no plane in the air': (L + '08_lightning_strike.lua', 'Mission.KillerFlight = U("P-38"); Mission.BackupFlight = U("P-38"); Mission.PlayerBomber = U("B-25"); luaCargoMovieEnd(); want("the next movie", done("movie", 1, luaBomberMovieEnd), 1)', ('pairs(jpplanes or {})', 'pairs(jpplanes)')),
    'PRCP14 the shipyard': (USN + 'prcp_14_okinawa.lua', 'Mission.TaskForce3 = { U("Yamato") }; luaShipyard1Spawned(U("PT1"), U("PT2")); want("orders", done("NavigatorAttackMove"), 2); want("the next boats", waiting(), 2)', ('in ipairs(arg)', 'in pairs(arg)')),
    'SIEGE13 the American ships': ('multi/siege13.lua', 'Mission.USAIShips = {}; Mission.Fortresses = {}; Mission.HQs = { U("a"), U("b") }; local a = U("DD1"); luaQAS13USSpawned(a, U("DD2")); want("orders to the leader", done("NavigatorAttackMove", 1, a), 2)', ('NavigatorAttackMove(arg[1], Mission.HQs[2])', 'NavigatorAttackMove(unit, Mission.HQs[2])')),
    'SIEGE160 the winner has no ship': ('multi/siege160.lua', 'Mission.ResourceUSPool, Mission.ResourceJapPool = 0, 5; luaScene160MissionEnd(); want("the match", ended(), "won")', ('(japships or {})[1]', 'japships[1]')),
    'USNRM01 the killers fly away': ('usn/usnrm/usn_1_pearl.lua', '''
        Mission.OklahomaKillers, Mission.WestVirginia, Mission.JapRetreat = U("Kates"), U("West Virginia"), U("retreat"); luaOklahomaKillersRetreat(); ticks(2); want("near", done("Kill"), 0); far = 3000; ticks(1); want("away", done("Kill", 1, Mission.OklahomaKillers), 1)
        want("the check rests", waiting(), 0)''', ('luaDelay(luaOklahomaKillersAway, 5)', '')),
    'LOMP06 the attacker goes back': (L + '06_crucial_cargo.lua', '''
        formed = true; near_ships = { U("Cargo1") }; Mission.Attacker = U("DD1"); Mission.Escorts = { Mission.Attacker }; Mission.PlayerUnit = U("Sub"); Mission.PlayerUnit.reconlevel = { [0] = 0, [1] = 0 }; Mission.Cargos = {}
        Mission.CrucialCargo1, Mission.CrucialCargo2, Mission.Warships, Mission.Crucials = U("c1"), U("c2"), { U("w") }, {}; local a = Mission.Attacker; pcall(luaSubC1CheckObjectives); Mission.Attacker = a; SubC1Attack(); want("joins", done("JoinFormation", 1, a), 1)''', ('local nearest = luaSortByDistance', 'local next = luaSortByDistance')),
    'helpers: sorting nothing': (E + '02_mi.lua', 'want("a table", type(luaSortByDistance(U("a"), {})), "table"); want("a table", type(luaSortByDistance2(U("a"), {})), "table"); want("the nearest", luaSortByDistance(U("a"), {}, true), nil)', 'HELPERS'),
}
HELP = 'scripts/global/commandhelpers.lua'


def run(d, data, natives, name, script, helpers):
    """(exit code, output) of one case"""
    d = d.replace('\\', '/')
    for n, t in (('m.lua', script), ('h.lua', helpers)): open(d + '/' + n, 'w', encoding='latin-1', newline='').write(t)
    case = CASES[name][1]; q = '[=[' + case + ']=]'
    open(d + '/run.lua', 'w', encoding='latin-1').write('T = {helpers="%s/h.lua",names="%s/n.lua",script="%s/m.lua",natives={%s},case=%s}\nassert(loadfile("%s"))()\n' % (d, d, d, natives, q, HERE.replace('\\', '/') + '/mission_ends.lua'))
    r = subprocess.run([vm(), d + '/run.lua'], capture_output=True, text=True, encoding='latin-1', timeout=60); return r.returncode, (r.stdout + r.stderr).strip()


def check(dirs, game, selftest=False):
    if not vm(): print('mission ends: no Lua VM (BSP_LUA)'); return 2
    data = R.Data(dirs, game); helpers = data.text(HELP); natives = ','.join('"%s"' % n for n in mk_mock.natives()); bad = missed = 0
    with tempfile.TemporaryDirectory(prefix='ends_') as d:
        open(d + '/n.lua', 'w', encoding='latin-1', newline='').write(data.text('shipnames.lua'))
        for name, (rel, _, plant) in CASES.items():
            text = data.text(M + rel).replace('\r\n', '\n'); c, o = run(d, data, natives, name, text, helpers)
            if c: print('FAIL %s: %s' % (name, o[:300])); bad += 1; continue
            if not selftest or not plant: continue
            old, new = ('if nearest == nil then return {} end', '') if plant == 'HELPERS' else (plant[0].replace('\r\n', '\n'), plant[1]); src = helpers if plant == 'HELPERS' else text
            if old not in src: print('  plant %-34s the text is not there' % name); missed += 1; continue
            new = src.replace(old, new); c, o = run(d, data, natives, name, *((text, new) if plant == 'HELPERS' else (new, helpers))); missed += c != 1
            print('  plant %-34s %s' % (name, 'caught: ' + o.splitlines()[0][-110:] if c == 1 else 'NOT CAUGHT (exit %d) %s' % (c, o[:200])))
    print('mission ends: %s (%d cases, %d faults)' % ('FAIL' if bad else 'PASS', len(CASES), bad)); return 1 if bad or missed else 0


if __name__ == '__main__':
    a = [x for x in sys.argv[1:] if not x.startswith('--')]
    if not a: sys.exit(__doc__)
    sys.exit(check(a[:-1], a[-1], '--selftest' in sys.argv))
