r"""sweep_edits.py - the edits of layer "sweepdata" (sweep_layer.py): faults of the mission scripts, each found by the A40 script sweep or by
tools/checks/mission_faults.py. {file: [(function, old text, new text, how often)]}: the old text must be there exactly so often INSIDE that function
(None: in the file). Line ends are the file's own. Every group says what the player saw. (commandhelpers.lua, SAFE ORDERS,
already skips the move orders with a nil or a dead unit; PilotSetTarget, Kill, GetFormationLeader, luaGetDistance and the others still stop the function.) No new text of the player: only ids the game already has."""
M, IJN, USN, PI, PU = 'scripts/missions/', 'scripts/missions/cotp-ijn/', 'scripts/missions/cotp-usn/', 'scripts/missions/cotp-ijn/prcpijn/', 'scripts/missions/cotp-usn/prcpus/'
ESMP, LOMP, HELP = M + 'ijn/esmp/', M + 'usn/lomp/', 'scripts/global/commandhelpers.lua'
EDITS = {}


def edit(rel, fn, old, new, n=1): EDITS.setdefault(rel, []).append((fn, old, new, n))
def callback(rel, name, pause=False):
    """a dialogue step that calls a function nobody wrote"""
    p = '\t\t\t\t{\n\t\t\t\t\t["type"] = "pause",\n\t\t\t\t\t["time"] = 2,\n\t\t\t\t},\n' if pause else ''
    edit(rel, None, p + '\t\t\t\t{\n\t\t\t\t\t["type"] = "callback",\n\t\t\t\t\t["callback"] = "%s"%s\n\t\t\t\t},\n' % (name, '' if name == 'luaUS08AddFirstObjs' else ','), '')


# ---- 1. A mission that is lost or won does not end
# LOMP07 Komandorski (patches 0001 + 0010): the end of a lost mission stopped at FE.rewards_missionfailed"" (FE is no table). The trigger gives the ship that
# got away; the old search by class missed the Sanko Maru.
f = LOMP + '07_komandorski.lua'
edit(f, 'luaConvoyEscaped', 'function luaConvoyEscaped()\n\tMission.FailedCond = "cargo"\n', 'function luaConvoyEscaped(ship)\n\tMission.FailedCond = "cargo"\n\tMission.EscapedShip = ship\n')
edit(f, 'luaEndFailure', '''		local ships = luaGetShipsAroundCoordinate(Mission.Navpoint, 500, PARTY_JAPANESE, "own")
		local transport = {}
		for idx,unit in pairs(ships) do
			if unit.ClassID == 86 or unit.ClassID == 87 then
				table.insert(transport, unit)
			end
		end
		local camera = luaPickRnd(transport)
		luaMissionFailedNew(camera, FE.rewards_missionfailed"")
''', '''		luaMissionFailedNew(Mission.EscapedShip, "FE.rewards_missionfailed")
''')
OVER = 'if Mission.MissionStatus ~= nil then\n\t\treturn	-- the mission is over\n\telseif '
# The base is lost and nothing happens: "not a == b" is "(not a) == b" and never true. LOMP10 did not even start the check.
edit(PU + 'prcp_04_defend.lua', 'CheckHQ', 'if not Mission.HQ.Party == PARTY_ALLIED then', OVER + 'Mission.HQ.Party ~= PARTY_ALLIED then')
edit(IJN + 'jm16.lua', 'CheckHQ', 'if not Mission.HQ.Party == PARTY_JAPANESE then', OVER + 'Mission.HQ.Party ~= PARTY_JAPANESE then')
f = LOMP + '10_san_jose.lua'
edit(f, 'CheckHQ', 'if not Mission.HQ.Party == PARTY_ALLIED then', OVER + 'Mission.HQ.Party ~= PARTY_ALLIED then')
edit(f, None, '\tMonitorHQ()\n', '\tMonitorHQ()\n\tCheckHQ()\n')
edit(PI + 'prcpjm13.lua', 'CheckForces', 'if not luaObj_GetSuccess("primary",5) and table.getn(luaRemoveDeadsFromTable(Mission.ShipForces)) == 0 and table.getn(luaRemoveDeadsFromTable(Mission.Forces)) == 0 or not Mission.CB.Party == 1 then',
     'if luaObj_GetSuccess("primary",5) then\n\t\treturn\n\telseif (table.getn(luaRemoveDeadsFromTable(Mission.ShipForces)) == 0 and table.getn(luaRemoveDeadsFromTable(Mission.Forces)) == 0) or Mission.CB.Party ~= PARTY_JAPANESE then')
edit(PU + 'usn_16_endgame_at_kure.lua', 'CheckHidden', 'if not Mission.HQ[1].Party == PARTY_JAPANESE and not Mission.HQ[2].Party == PARTY_JAPANESE and not Mission.HQ[3].Party == PARTY_JAPANESE and',
     'if Mission.HQ[1].Party ~= PARTY_JAPANESE and Mission.HQ[2].Party ~= PARTY_JAPANESE and Mission.HQ[3].Party ~= PARTY_JAPANESE and')
edit(PU + 'prcp_14_okinawa.lua', 'CheckShips', 'not table.getn(luaRemoveDeadsFromTable(Mission.Escorts)) <= 4', 'table.getn(luaRemoveDeadsFromTable(Mission.Escorts)) > 4')
# ESMP07 Surigao (found by the night simulator): the listener for the first destroyer in sight named two squadrons as ["entity"] = A, B; B is no part of it, so
# the lookout's words stayed away when one of the six ships of DesRon 24 came first. No other script has this (rule F10).
edit(ESMP + '07_surigao.lua', 'luaStartMission', '["entity"] = Mission.DesRon56, Mission.DesRon24,', '["entity"] = luaSumTablesIndex(Mission.DesRon56, Mission.DesRon24),')
# ESMP10 San Jose: a lost mission was counted as won.
edit(ESMP + '10_san_jose.lua', 'luaFailure', 'luaMissionCompletedNew(', 'luaMissionFailedNew(')
# PRCP08 Philippine Sea: "At least one of your carriers have to survive!" had no end when all are sunk; the sold script (usn_08) fails with this text.
f = PU + 'prcp_08_philsea.lua'
edit(f, 'luaIngameMovieEnd', '\tCheckPrim1()\n', '\tCheckPrim1()\n\tCheckUSNCarriers()\n')
edit(f, None, 'function CheckPrim1()\n', '''function CheckUSNCarriers()
	if Mission.MissionStatus ~= nil then
		return
	elseif table.getn(luaRemoveDeadsFromTable(Mission.USNCarriers)) == 0 then
		luaObj_Failed("primary",2)
		luaMissionFailedNew(Mission.USNCarriers[1], "usn08.obj_nomorecarriers")
	else
		luaDelay(CheckUSNCarriers,1)
	end
end

function CheckPrim1()
''')
# ESMP03 Santa Cruz: "Don't lose more than 1 aircraft carrier" was never looked at; luaMissionFailed and its FailedShip are in the script, without a caller.
f = ESMP + '03_south_pacific.lua'
edit(f, 'luaIntroMovieEnd', '\tluaObj_Add("primary",2,Mission.IJNCVs)\n', '\tluaObj_Add("primary",2,Mission.IJNCVs)\n\tluaCheckIJNCVs()\n')
edit(f, 'luaScuttleBlackout', '\tBlackout(true, "", 2)\n', '\tMission.Scuttling = true	-- from here on the script itself clears the map\n\tBlackout(true, "", 2)\n')
edit(f, None, 'function luaMissionFailed()\n', '''function luaCheckIJNCVs()
	if Mission.Scuttling or Mission.MissionStatus ~= nil then
		return
	end
	local sunk = 0
	for idx, unit in pairs(Mission.IJNCVs) do
		if unit.Dead then
			sunk = sunk + 1
			Mission.FailedShip = unit
		end
	end
	if sunk > 1 then
		luaMissionFailed()
	else
		luaDelay(luaCheckIJNCVs, 2)
	end
end

function luaMissionFailed()
''')
# usn_sibuyan: with both submarines sunk in phase 1 the player has no unit, the mission went on for ever and a new Jake came every 3 s.
edit(M + 'usn/usn_sibuyan.lua', 'luaCheckObjectives', 'if Mission.MissionPhase == 1 then', 'if Mission.MissionPhase == 1 and table.getn(luaRemoveDeadsFromTable(Mission.Subs)) == 0 then\n\n\t\t\tluaMissionFailed()\n\t\t\treturn\n\n\t\telseif Mission.MissionPhase == 1 then')
# PRCPJM12: the hidden objective "Sink the enemy destroyer escorts!" could not be reached (it counted the templates, then added the convoy objective again).
f = PI + 'prcpjm12.lua'
edit(f, 'CheckHiddenObjective', 'luaRemoveDeadsFromTable(Mission.ConEscorts)', 'luaRemoveDeadsFromTable(Mission.Escorts)')
edit(f, 'CheckHiddenObjective', 'luaObj_Add("primary",4)', 'luaObj_Completed("hidden",1)')

# ---- 2. The mission stands still: a one-shot step or the think stops at an error
# USN04 (patch 0018): the Shoho sinks before the first think of phase 2, there is no manager yet, phase 3 never came.
f = M + 'usn/usn_19_coralus.lua'
edit(f, 'luaShohoDeadMovie', 'DeleteScript(Mission.ShohoManager)', 'if Mission.ShohoManager then	-- made by the first think of phase 2: not there when she sinks at once\n\t\t\tDeleteScript(Mission.ShohoManager)\n\t\tend')
edit(f, 'luaShohoDeadMovie', 'Effect("ExplosionBigShip", GetPosition(Mission.Shoho))', 'local shohopos = GetPosition(Mission.Shoho) or Mission.Shoho.LastPosition\n\t\tif shohopos then\n\t\t\tEffect("ExplosionBigShip", shohopos)\n\t\tend')
edit(f, 'luaKillAllPlanes', 'pairs(jpplanes)', 'pairs(jpplanes or {})')
edit(f, 'luaKillAllPlanes', 'pairs(usplanes)', 'pairs(usplanes or {})')
# luaGet...Around... gives nil, not {}, when it finds nothing.
f = ESMP + '03_south_pacific.lua'
for v in ('jpplanes', 'jpships', 'usplanes'): edit(f, 'luaClearMap', 'pairs(%s)' % v, 'pairs(%s or {})' % v)
edit(ESMP + '09_samar.lua', 'luaCommenceKamikazeStage', 'pairs(ijnships)', 'pairs(ijnships or {})')
edit(LOMP + '08_lightning_strike.lua', 'luaCargoMovieEnd', 'pairs(jpplanes)', 'pairs(jpplanes or {})')
edit(ESMP + '04_solomon_sea.lua', 'luaCheckVictory', 'luaRemoveDeadsFromTable(usships)', 'luaRemoveDeadsFromTable(usships or {})')
edit(PI + 'prcpjm04.lua', 'SpawnTFs', 'pairs(IJNPlanes)', 'pairs(IJNPlanes or {})')
edit(PI + 'prcpjm13.lua', 'Cleanup', 'pairs(IJNPlanes)', 'pairs(IJNPlanes or {})')
edit(M + 'ijn/ijn_1_pearl.lua', 'luaCheckObjectives', 'in pairs(planes) do', 'in pairs(planes or {}) do	-- nil: no Japanese plane is in the air, then the second wave has to come')
f = M + 'ijn/ijn_26_phil_sea.lua'
edit(f, 'luaMoveToPh2', 'local extraFun = luaGetPlanesAroundCoordinate(ship, 14000, PARTY_JAPANESE, "own")', 'local extraFun = ship and luaGetPlanesAroundCoordinate(ship, 14000, PARTY_JAPANESE, "own") or {}')
edit(ESMP + '01_coral_sea.lua', 'luaIncomingBombers', '\tlocal movietarget = planes[2]\n', '\tlocal movietarget = planes and (planes[2] or planes[1]) or Mission.Shoho\n')
# The game's own helper says it gives a table, and gave nothing for an empty list: 60 places read [1] of it, most of them in the think of a mission.
for fn in ('luaSortByDistance', 'luaSortByDistance2'):
    edit(HELP, fn, '\tif next(targetList) == nil then\n-- RELEASE_LOGOFF  \t\tluaHelperLog("--> targettable is empty!")\n\t\treturn\n',
         '\tif next(targetList) == nil then\n-- RELEASE_LOGOFF  \t\tluaHelperLog("--> targettable is empty!")\n\t\tif nearest == nil then return {} end	-- [SWEEP] the caller asked for the sorted table\n\t\treturn\n')
# The first hint of a mission read "nil S : Speed": the hints name the player's keys through IC_SHIP_THRUST .. (Inputs.lua), which a script loads itself; 16
# scripts (CHG 1, 2, 4, 5, 6, 9 and the ten new missions) do not. The helpers that write the hints load it now (flown 25.12: 147 names, no Lua error).
edit(HELP, None, '--[[AutoDoc\nusage: luaSetNarrativeParam(inputID [,paramExtension] [,secondAxis])\n', 'if IC_SHIP_THRUST == nil then DoFile("scripts/datatables/Inputs.lua") end	-- [SWEEP]\n--[[AutoDoc\nusage: luaSetNarrativeParam(inputID [,paramExtension] [,secondAxis])\n')
# "local next" hides next(): the attacker never went back to the convoy and the think stopped there.
for f in (LOMP + '06_crucial_cargo.lua', M + 'chg/chg_7_cargo.lua'):
    edit(f, 'SubC1Attack', 'local next = luaSortByDistance(', 'local nearest = luaSortByDistance(')
    edit(f, 'SubC1Attack', 'if IsInFormation(next) then', 'if nearest and IsInFormation(nearest) then')
    edit(f, 'SubC1Attack', 'JoinFormation(Mission.Attacker, next)', 'JoinFormation(Mission.Attacker, nearest)')
# No unit is selected (it has just been sunk): the monitor of the meeting stopped for good
edit(LOMP + '04_hunt_for_cruiser.lua', 'luaRVMonitor', 'if luaGetDistance(playerunit, Mission.Catalina) < 1000 then', 'if playerunit and luaGetDistance(playerunit, Mission.Catalina) < 1000 then')

# ---- 3. A wrong or missing name
for f, name, p in ((PU + 'prcp_08_philsea.lua', 'luaUS08AddFirstObjs', False), (ESMP + '08_engano.lua', 'luaBBDialogue', False), (LOMP + '03_defending_midway.lua', 'luaSpawnSF1', True),      # patch 0003: the objectives and the boats
                   (LOMP + '09_samar.lua', 'luaFirstObjectives', False), (LOMP + '09_samar.lua', 'luaKamikazeObjectives', False)): callback(f, name, p)                              # are made at other places of the scripts
f = ESMP + '02_mi.lua'                                                                                                                   # patch 0008
edit(f, 'luaManageCVWave', 'PilotSetTarget(v,', 'PilotSetTarget(unit,', 2)
f = M + 'bsm/bsm_09_battle_of_the_coral_sea.lua'                                                                                          # patch 0009: all escorts get one target
edit(f, 'lua_Think', 'if luaGetDistance(cv, closest) >= 9000 or (luaGetScriptTarget(unit) == nil or luaGetScriptTarget(unit).Dead) then',
     'local escort = luaRemoveDeadsFromTable(Mission.JapEscorts)[1]\n\t\t\t\t\t\t\tif luaGetDistance(cv, closest) >= 9000 or (luaGetScriptTarget(escort) == nil or luaGetScriptTarget(escort).Dead) then')
edit(PI + 'jm05.lua', 'luaJM5CheckEvent', 'SetForcedReconLevel(unit, 0, PARTY_JAPANESE)', 'SetForcedReconLevel(enemysub, 0, PARTY_JAPANESE)')
edit(PI + 'jm06.lua', 'luaJM6CheckCarrier', 'luaJM6IsInRecon(unit)', 'luaJM6IsInRecon(luaGetScriptTarget(Mission.AttackingDD))')
# USNRM01: the trigger comes once, at the drop, and the planes are near the ships then: look again until they are away
edit(M + 'usn/usnrm/usn_1_pearl.lua', 'luaOklahomaKillersRetreat', '''	if luaGetDistance(Mission.OklahomaKillers, Mission.WestVirginia) > 2000 then
				
		Kill(unit,true)
				
	end
''', '''	luaOklahomaKillersAway()
''')
edit(M + 'usn/usnrm/usn_1_pearl.lua', None, 'function luaOklahomaKillersRetreat()\n', '''function luaOklahomaKillersAway()

	if Mission.OklahomaKillers.Dead then

		return

	elseif luaGetDistance(Mission.OklahomaKillers, Mission.WestVirginia) > 2000 then

		Kill(Mission.OklahomaKillers,true)

	else

		luaDelay(luaOklahomaKillersAway, 5)

	end

end

function luaOklahomaKillersRetreat()
''')
edit(M + 'multi/competitive07.lua', None, 'PilotMove(unit, Mission.USEscapePoint)', 'PilotMoveToRange(unit, Mission.USEscapePoint)', 2)
for n in ('12', '14'): edit(M + 'multi/competitive%s.lua' % n, None, 'PilotMoveToRange(corsair, pos, 100)', 'PilotMoveToRange(unit, pos, 100)')
edit(M + 'multi/siege13.lua', 'luaQAS13USSpawned', 'NavigatorAttackMove(unit, Mission.HQs[', 'NavigatorAttackMove(arg[1], Mission.HQs[', 2)      # the American reinforcements got no order
edit(M + 'ijn/ijn_19_coral_two.lua', None, 'luaSumTablesIndex(Mission.KagaGang, bruh)', 'luaSumTablesIndex(Mission.KagaGang, bruhOne)')
edit(ESMP + '10_san_jose.lua', 'luaMonitorWaves', 'PilotSetTarget(PilotSetTarget(unit, luaPickRnd(luaRemoveDeadsFromTable(Mission.SanJoseForce))))', 'PilotSetTarget(unit, luaPickRnd(luaRemoveDeadsFromTable(Mission.SanJoseForce)))')
edit(USN + 'usn_12_indochina.lua', 'luaUS12CheckConditions', 'if not GetSelectedUnit() == nil then', 'if GetSelectedUnit() ~= nil then')           # the hint of the refinery never came
# patch 0015: arg has the count n behind the units
for f, fns in ((PU + 'prcp_14_okinawa.lua', '123'), (PU + 'usn_14_battle_of_okinawa.lua', '123'), (PU + 'usn_13_battle_of_iwo_jima.lua', '123'), (USN + 'prcp_13_iwojima.lua', '123'),
               (USN + 'usn_13_battle_of_iwo_jima.lua', '123'), (ESMP + '10_san_jose.lua', '1')):
    for n in fns: edit(f, 'luaShipyard%sSpawned' % n, 'in pairs(arg) do', 'in ipairs(arg) do')

# ---- 4. There is no target (any more): the timer came back every 3 s with the same error, units behind it in the list got no order
f = ESMP + '08_engano.lua'                                                                                                               # patch 0011
edit(f, 'luaControlUSFleet', 'local leader = GetFormationLeader(aliveships[1])', 'local leader = aliveships[1] and GetFormationLeader(aliveships[1])')
edit(f, 'luaGetClosestShip', 'in pairs (fleet) do', 'in pairs (fleet or {}) do')
edit(LOMP + '09_samar.lua', 'luaMonitorCenterForce', '\t\t\t\t\tlocal dist = luaGetDistance(unit, luaGetNearestEnemy(unit))\n', '\t\t\t\t\tlocal enemy = luaGetNearestEnemy(unit)\n\t\t\t\t\tlocal dist = enemy and luaGetDistance(unit, enemy) or closest\n')
edit(LOMP + '04_hunt_for_cruiser.lua', 'luaJapaneseTargeting', 'if fleet ~= nil and usfleet ~= nil then', 'if fleet ~= nil and usfleet[1] ~= nil then')      # patch 0019
edit(LOMP + '11_onslaught.lua', 'luaKamikazeTargeting', 'if planes ~= nil then', 'if planes ~= nil and table.getn(luaRemoveDeadsFromTable(Mission.USShips)) > 0 then')      # patch 0016
edit(PI + 'prcpjm02.lua', 'SquadronsRemaining', 'luaRemoveDeadsFromTable(Mission.Bombers)', 'luaRemoveDeadsFromTable(Mission.Bombers or {})')      # patch 0012: the think runs from the start, PreparePhase2 makes the list
f = M + 'multi/escort903.lua'
edit(f, 'luaJetcontroller', '\t\t\t\tPilotSetTarget(unit, newTarget)\n', '\t\t\t\tif newTarget then PilotSetTarget(unit, newTarget) end\n', 2)
f = M + 'multi/escort501.lua'                                                                                                            # the loop's name is plane; the Japanese landed on the American carriers
edit(f, None, 'PilotRetreat(unit)\n', 'PilotRetreat(plane)\n')
for us, ships in ((0, 'IJNShips'), (0, 'IJNCVs'), (1, 'USShips'), (0, 'USCVs')):                                                         # "elseif trg.Dead or trg == nil" read trg.Dead of nil and then asked the same empty list again
    say = '' if us else '\t\t\t\t\t\t\n\t\t\t\t\t\t--MissionNarrative("e")\n\t\t\t\t\t\t\n'
    edit(f, None, '\t\t\t\t\telseif trg.Dead or trg == nil then\n' + (say or '\t\t\t\t\t\n') + '\t\t\t\t\t\tlocal trgnew = luaPickRnd(luaRemoveDeadsFromTable(Mission.%s))\n\t\t\t\t\t\tluaSetScriptTarget(plane, trgnew)\n\t\t\t\t\t\tPilotSetTarget(plane, trgnew)\n\t\t\t\t\t\n' % ships, '')
for cv in ('US', 'IJN'):
    edit(f, None, '--local cv = luaPickRnd(luaRemoveDeadsFromTable(Mission.%sCVs))\n\t\t\t\t\tPilotLand(unit, luaPickRnd(luaRemoveDeadsFromTable(Mission.USCVs)))' % cv,
         'local cv = luaPickRnd(luaRemoveDeadsFromTable(Mission.%sCVs))\n\t\t\t\t\tif cv then PilotLand(plane, cv) else PilotRetreat(plane) end' % cv)
f = USN + 'usn_12_indochina.lua'
edit(f, None, 'if Mission.PlayerPlane.Dead or Mission.PlayerPlane == nil then', 'if Mission.PlayerPlane == nil or Mission.PlayerPlane.Dead then', 3)
# siege160: the winner with no ship left at that moment: the match did not end
for v in ('japships', 'usships'): edit(M + 'multi/siege160.lua', 'luaScene160MissionEnd', 'luaMissionCompletedNew(%s[1],' % v, 'luaMissionCompletedNew((%s or {})[1],' % v)
