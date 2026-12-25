"""missions.py - how the auto-play (autoplay.lua) flies each mission: script, scene, game seconds, Lua config BAL. Used by fly.py."""
NOSEL = 'nosel = (function() SetSelectedUnit = function() end end)(), '
M = {
    'CHG06': dict(script='scripts/missions/chg/chg_6_forcez.lua', play=3600, bal='''slots = true, tick = function(t)
  local s, trg, low = "", nil, 9                              -- squadrons with their load all go for the battleship that is hurt most
  for _, b in pairs(Mission.AlliedBBs) do if not b.Dead then local hp = GetHpPercentage(b); if hp < low - 0.05 then trg, low = b, hp end end end
  for _, p in pairs(luaGetOwnUnits("plane", PARTY_JAPANESE)) do if not p.Dead then
    local a, d = GetProperty(p, "ammoType"), trg and luaGetDistance(p, trg) or -1
    if trg and a and a ~= 0 and d > 2500 and p.balgoal ~= trg.ID then p.balgoal = trg.ID; PilotSetTarget(p, trg) end
    s = s .. string.format(" %s:%s:%.1f", tostring(p.ClassID or p.Class.ID), tostring(a), d / 1000) end end
  print("BALX t " .. math.floor(t) .. s)
end'''),
    'CHG08': dict(script='scripts/missions/chg/chg_8_periscope.lua', play=4500, bal='''stand = 0, dive = 4500, tick = function(t)
  local s = ""; local foes = BALUnits(PARTY_ALLIED)
  for _, u in pairs(luaGetOwnUnits(nil, PARTY_JAPANESE)) do if not u.Dead and u.Class.Type == "Submarine" then
    local trg, d = BALNearest(u, foes)
    local crew = trg and d < 5000 and PLAYER_AI or PLAYER_ANY -- the selected boat fires only when the player aims: here its crew does
    if u.balcrew ~= crew then u.balcrew = crew; SetRoleAvailable(u, EROLF_ALL, crew) end
    local ok, hp = pcall(GetHpPercentage, u); s = s .. string.format(" %s %.0f%% stock %s y %.0f d %.0f", tostring(u.Name), ok and hp * 100 or -1, tostring(GetProperty(u, "TorpedoStock")), GetPosition(u).y, d or -1) end end
  print("BALX t " .. math.floor(t) .. s)
end'''),
    'CHG09': dict(script='scripts/missions/chg/chg_9_coup.lua', play=5400, bal='''own = {}, tick = function(t)
  -- the boats go for Denver first, who comes by at 31 knots, then for Enterprise: fast on the surface while no destroyer is near (guns free: PT boats), else at periscope depth
  local e, dn = Mission.Enterprise, Mission.Denver; if not BALUp(e) then return end
  local ep = GetPosition(e); local s = string.format(" | Enterprise %.0f%% v%.1f %.0f,%.0f", GetHpPercentage(e) * 100, GetShipSpeed(e), ep.x, ep.z)
  for n, u in ipairs(Mission.PlayerUnits) do if not u.Dead then
    if not u.balcrew then u.balcrew = true; SetRoleAvailable(u, EROLF_ALL, PLAYER_AI) end      -- the crew fires, also on the selected boat
    local p, trg, d, what = GetPosition(u), e, luaGetDistance(u, e), nil; local _, esc = BALNearest(u, { Mission.Clark, dn }); esc = esc or 99999
    if BALUp(dn) and GetPosition(dn).z < p.z + 3000 then trg, d = dn, luaGetDistance(u, dn) end
    if trg == dn then what = "denver"; UnitFreeAttack(u); TorpedoEnable(u, true); NavigatorAttackMove(u, trg, {}); SetFireTarget(u, trg)
    elseif u.balchase or GetHpPercentage(e) < 0.95 and d > 1000 and u.balwas and d > u.balwas + 20 and GetHpPercentage(u) > 0.6 then      -- she limps away at 12 knots, faster than a dived boat: after her on the surface to 800 m
      what = "chase"; u.balchase = d > 800 and GetHpPercentage(u) > 0.4
      UnitFreeFire(u); TorpedoEnable(u, true); SetSubmarineDepthLevel(u, u.balchase and 0 or 1); NavigatorMoveToRange(u, e); SetFireTarget(u, e)
    elseif d < 2500 then what = "attack"; UnitFreeFire(u); TorpedoEnable(u, true); SetSubmarineDepthLevel(u, 1); NavigatorMoveToRange(u, e); SetFireTarget(u, e)
    else
      local up = esc > 3000 and d > 3000; what = up and "surface" or "dived"
      if up then UnitFreeFire(u) else UnitHoldFire(u) end TorpedoEnable(u, false); SetSubmarineDepthLevel(u, up and 0 or 1); NavigatorMoveToRange(u, e)
    end
    u.balwas = trg == e and d or nil
    s = s .. string.format(" | %s %.0f%% stock %s y %.0f v%.1f %.0f,%.0f %s %.0f esc %.0f", u.Name, GetHpPercentage(u) * 100, tostring(GetProperty(u, "TorpedoStock")), p.y, GetShipSpeed(u), p.x, p.z, what, d, esc) end end
  print("BALX t " .. math.floor(t) .. s)
end'''),
    'JM06': dict(script='scripts/missions/cotp-ijn/prcpijn/jm06.lua', play=7500, bal=NOSEL + '''stand = 1500, own = {"Yamato"},
  -- with skipTitle there is no profile: Save/LoadCheckpoint stop the script with a Lua error (flight only, not in the game)
  ckpt = (function() for _, n in ipairs({ "LoadCheckpoint", "SaveCheckpoint" }) do local f = _G[n]; _G[n] = function(...) local ok, r = pcall(f, ...); return ok and r or nil end end return true end)(),
  -- the script gives the player one submarine only (the first living one), later Yamato
  tick = function(t)
    local u, ph = Mission.PlayerUnit, Mission.MissionPhase; if not BALUp(u) then return end
    if BAL.crew ~= u.ID then BAL.crew = u.ID; SetRoleAvailable(u, EROLF_ALL, PLAYER_AI) end      -- the script keeps the tubes for the player's own hand; here the crew fires them
    BAL.own = { "Yamato" }; local foes = BALUnits(PARTY_ALLIED); local p, y = GetPosition(u), GetPosition(u).y
    local near, nd = BALNearest(u, foes); local dd, dist = BALNearest(u, luaSumTablesIndex(Mission.CargoEscort, Mission.Escorts)); local trg, d
    if ph == 1 then trg, d = BALNearest(u, Mission.CargoTargets); if not trg or dist and dist < 1500 and dist < d then trg, d = near, nd end
    elseif ph == 2 then if dist and dist < 2500 then trg, d = dd, dist end
    elseif ph == 3 then trg, d = Mission.Lex, luaGetDistance(u, Mission.Lex)
    else trg, d = near, nd end
    print(string.format("BALSUB %.0f %s %.0f,%.0f y%.0f v%.1f hp %.0f%% stock %s near %s %.0f target %s %.0f phase %d", t, u.Name, p.x, p.z, y, GetShipSpeed(u), GetHpPercentage(u) * 100, tostring(GetProperty(u, "TorpedoStock")),
      near and near.Name or "-", nd or -1, trg and trg.Name or "-", d or -1, ph))
    if ph == 2 and not trg then SetSubmarineDepthLevel(u, 0); NavigatorStop(u); return end      -- the radio message: 24 s on the surface
    if not trg then return end
    UnitFreeAttack(u); TorpedoEnable(u, true)
    if dist and ph ~= 3 and trg.Class.Type == "Destroyer" then if y < -16 then SetSubmarineDepthLevel(u, 1) end NavigatorAttackMove(u, trg, {}); return end      -- duel with an escort
    -- lead: a boat under water is as slow as its target, so it lies down in front of it: the first point of the target's course which the boat reaches earlier
    local function far(a, b) return math.sqrt((a.x - b.x) ^ 2 + (a.z - b.z) ^ 2) end
    local tp, up = GetPosition(trg), d > 2500 and (not dist or dist > 2500); local v, s, to = up and 10 or 4.5, {}, nil
    BAL.old = BAL.old or {}; local old = BAL.old[trg.ID]; BAL.old[trg.ID] = { x = tp.x, z = tp.z, t = t }; local sp = old and t > old.t and far(old, tp) / (t - old.t) or 0
    if ph == 3 then                                      -- the carrier keeps to her path
      local pts, k0, kd = FillPathPoints(FindEntity("CarrierFleetPath")), 1, nil
      for i = 1, table.getn(pts) - 1 do for k = 0, 19 do s[#s + 1] = { x = pts[i].x + (pts[i + 1].x - pts[i].x) * k / 20, z = pts[i].z + (pts[i + 1].z - pts[i].z) * k / 20 } end end
      for i, q in ipairs(s) do if not kd or far(q, tp) < kd then k0, kd = i, far(q, tp) end end
      for i = 1, k0 do table.remove(s, 1) end
    elseif sp > 0.5 then for k = 1, 60 do s[k] = { x = tp.x + (tp.x - old.x) / (t - old.t) * k * 25, z = tp.z + (tp.z - old.z) / (t - old.t) * k * 25 } end end
    local run, last = 0, tp
    for _, q in ipairs(s) do run = run + far(last, q); last = q; if far(p, q) / v + 60 < run / math.max(sp, 1) then to = q; break end end
    if d > 1800 and to then
      if far(p, to) > 300 then SetSubmarineDepthLevel(u, up and 0 or 1); NavigatorMoveToRange(u, { x = to.x, y = 0, z = to.z }) else SetSubmarineDepthLevel(u, 1); NavigatorStop(u) end
    elseif d > 1800 then SetSubmarineDepthLevel(u, up and 0 or 1); NavigatorMoveToRange(u, trg)
    else SetSubmarineDepthLevel(u, 1); if d > 700 then NavigatorMoveToRange(u, trg) else NavigatorStop(u) end SetFireTarget(u, trg) end      -- bow on, at periscope depth
  end'''),
    'IJN11': dict(script='scripts/missions/ijn/ijn_11_operation_to.lua', play=9000, bal=NOSEL + '''stand = 4000, keep = {"SupplyCargo", "Zuiho"}, fighters = {150}, bombers = {162}, tick = function(t)
    local ships, planes = BALUnits(PARTY_JAPANESE); local foes, raid = BALUnits(PARTY_ALLIED); local cargo, lead, ph = Mission.Cargo, luaRemoveDeadsFromTable(Mission.ZaoGang)[1], Mission.MissionPhase
    if not BAL.hits then BAL.hits = 0                      -- log: who hits the supply ship
      BALHit = function(...) BAL.hits = BAL.hits + 1; if BAL.hits < 40 then local s = "BALHIT"; for _, v in ipairs(arg) do s = s .. " " .. tostring(type(v) == "table" and (v.Name or v.ID) or v) end print(s) end end
      AddListener("hit", "balhit", { callback = "BALHit", target = { cargo }, targetDevice = {}, attacker = {}, attackType = {}, attackerPlayerIndex = {}, damageCaused = {}, fireCaused = {}, leakCaused = {} })
    end
    if lead then for _, p in ipairs(planes) do if p.Class.Type == "Fighter" then      -- fighters over the squadron
      local e = BALNearest(lead, raid, 15000)
      if e then PilotSetTarget(p, e) elseif luaGetDistance(p, lead) > 5000 then PilotMoveToRange(p, lead) end
    end end end
    local war = {}; for _, f in ipairs(foes) do if f.Class.Type ~= "TorpedoBoat" then war[#war + 1] = f end end
    local close = { BattleShip = 9000, Cruiser = 7000, Destroyer = 6000 }              -- nearer than that a ship turns its broadside and keeps the distance
    local focus, worst; if ph == 3 and lead then for _, f in ipairs(war) do local v = GetHpPercentage(f) + luaGetDistance(lead, f) / 10000; if not worst or v < worst then focus, worst = f, v end end end
    for k, u in ipairs(ships) do if not BALHas(BAL.keep, u.Name) then
      local trg, d = BALNearest(u, foes, 4000); if not trg then trg, d = BALNearest(u, war, 14000) end        -- warships in reach first,
      local foe = trg
      if ph == 1 and not (d and d < (u.Class.Type == "BattleShip" and 7000 or 14000)) then      -- then all shell the radar (the hint on the screen: it calls the enemy battleships), the battleships the airfield too, then the objective
        for i, b in ipairs({ Mission.RadarStation, Mission.Airfield }) do if BALUp(b) and (i == 1 or u.Class.Type == "BattleShip") then trg = b; d = luaGetDistance(u, b); break end end
      elseif ph == 3 and focus and d and d < 14000 then trg = focus; d = luaGetDistance(u, trg) end        -- all guns on one ship: the others repair what they get
      if ph == 1 and BALUp(cargo) and luaGetDistance(u, cargo) < 12000 then            -- "Do not sink the anchored cruiser and cargo!": hold the torpedoes while she lies less than 30 degrees off the target
        local a, c, f = GetPosition(u), GetPosition(cargo), trg and GetPosition(trg); local cd = luaGetDistance(u, cargo)
        TorpedoEnable(u, f ~= nil and d > 1 and ((f.x - a.x) * (c.x - a.x) + (f.z - a.z) * (c.z - a.z)) / (d * cd) < 0.87)
      end
      local shell = ph == 1 and trg and d < 25000 and (trg == Mission.RadarStation or trg == Mission.Airfield)
      if shell then                                       -- from the south: seen from the west the supply ship lies in the line of fire, so no shell at the shore while she is less than 6 degrees off it
        NavigatorMoveToRange(u, { x = 1500, y = 0, z = -6000 - k * 400 }); local a, c, f = GetPosition(u), GetPosition(cargo), GetPosition(trg)
        if ((f.x - a.x) * (c.x - a.x) + (f.z - a.z) * (c.z - a.z)) / (d * luaGetDistance(u, cargo)) < 0.9945 then SetFireTarget(u, trg)
        elseif foe then SetFireTarget(u, foe) else ArtilleryEnable(u, false) end
      elseif not trg and ph == 2 and BALUp(cargo) and luaGetDistance(u, cargo) > 1500 then NavigatorMoveToRange(u, cargo)
      elseif trg and d > (close[u.Class.Type] or 4000) then NavigatorAttackMove(u, trg, {})
      elseif trg then
        local a, b = GetPosition(u), GetPosition(trg); local rx, rz, side = (a.x - b.x) / d, (a.z - b.z) / d, math.mod(k, 2) * 2 - 1; local out = (close[u.Class.Type] or 4000) - d
        NavigatorMoveToRange(u, { x = a.x + rz * side * 3000 + rx * out, y = 0, z = a.z - rx * side * 3000 + rz * out }); SetFireTarget(u, trg)
      end
    end end
    if ph == 2 and BALUp(cargo) then NavigatorMoveToRange(cargo, Mission.Escape) end
  end'''),
    'IJN37': dict(script='scripts/missions/cotp-ijn/shogo_two.lua', play=5400, bal=NOSEL + '''stand = 4000, tick = function(t)
  -- the fleet waits south of the strait while the script's groups come at it one after the other (PT boats, destroyers, Lexington groups), then goes through the row at the exit
  local foes, others = (BALUnits(PARTY_ALLIED)), 0
  for _, u in ipairs(foes) do if not string.find(u.Name, "^BB%d") and not string.find(u.Name, "^CA%d") then others = others + 1 end end
  BAL.go = BAL.go or others == 0 or #foes - others <= 5 or t > 3000
  for _, u in ipairs((BALUnits(PARTY_JAPANESE))) do
    local big = u.Class.Type == "BattleShip"; local p, foe, d = GetPosition(u), BALNearest(u, foes); local line = big and -5500 or -4000
    if IsInFormation(u) then LeaveFormation(u) end
    UnitFreeFire(u); ArtilleryEnable(u, true); TorpedoEnable(u, true)
    if BAL.go then NavigatorMoveToPos(u, GetPosition(Mission.EscapePoint))
    elseif p.z > line + 1500 then NavigatorMoveToPos(u, { x = p.x, y = 0, z = line })
    elseif p.z > line then NavigatorStop(u)
    else NavigatorMoveToPos(u, { x = p.x, y = 0, z = line + 800 }) end
    if foe and d < 16000 then SetFireTarget(u, foe) end
  end
end'''),
    'ESMP07': dict(script='scripts/missions/ijn/esmp/07_surigao.lua', play=4500, bal=NOSEL + '''stand = 4000, keep = {"Fuso", "Yamashiro"}, tick = function(t)
  -- the battleships wait out of reach of the battle line (13 km) until most of it is gone, the others stay in front of them; then all go through
  local foes, big = BALUnits(PARTY_ALLIED), 0
  for _, u in ipairs(foes) do if u.Class.Type == "BattleShip" or u.Class.Type == "Cruiser" then big = big + 1 end end
  local go = big <= 5 or t > 2100
  for _, u in ipairs((BALUnits(PARTY_JAPANESE))) do
    local heavy = u.Name == "Fuso" or u.Name == "Yamashiro"; local p, foe, d = GetPosition(u), BALNearest(u, foes)
    if IsInFormation(u) then LeaveFormation(u) end
    UnitFreeFire(u); ArtilleryEnable(u, true); TorpedoEnable(u, true)
    if go then NavigatorMoveToPos(u, GetPosition(Mission.Endpoint))
    elseif heavy and p.z > -6500 or not heavy and p.z > -4500 and d and d > 6000 then NavigatorStop(u)
    elseif heavy or p.z > -4500 then NavigatorMoveToRange(u, { x = 1000, y = 0, z = -5500 }) end
    if foe and d < 16000 then SetFireTarget(u, foe) end
  end
end'''),
    'ESMP08': dict(script='scripts/missions/ijn/esmp/08_engano.lua', play=5400, bal='''stand = 6000, fighters = {150}, bombers = {163, 159, 162}, keep = {"Zuikaku", "Chiyoda", "Zuiho", "Chitose"}, tick = function(t)
  -- the carriers go away to the north-east while their planes strike, the gun ships make a line 3.5-5 km in front of them and fight what comes
  local foes, lead = (BALUnits(PARTY_ALLIED)), nil; local ships = BALUnits(PARTY_JAPANESE)
  for _, u in ipairs(ships) do if u.Class.Type == "MotherShip" and not lead then lead = u end end
  if not lead or #foes == 0 then return end
  local c = { x = 18000, z = 21500 }; local f = GetPosition((BALNearest(lead, foes))); local dx, dz = f.x - c.x, f.z - c.z; local n = math.max(1, math.sqrt(dx * dx + dz * dz))
  if n > 22000 or not BAL.line then BAL.line = { x = dx / n, z = dz / n } end    -- the line is laid once and kept in the gun battle: ships that turn all the time hit nothing
  for i, u in ipairs(ships) do
    local foe, d = BALNearest(u, foes)
    if IsInFormation(u) then LeaveFormation(u) end
    if u.Class.Type == "MotherShip" then NavigatorMoveToPos(u, { x = 20000 - (i % 3) * 900, y = 0, z = 29000 - (i % 4) * 900 })
    elseif d then
      BAL.spot = BAL.spot or {}; BAL.spot[u.ID] = BAL.spot[u.ID] or i
      local k, p = BAL.spot[u.ID], GetPosition(u); local out, side = u.Class.Type == "BattleShip" and 3500 or 5000, (k % 7 - 3) * 1000
      local s = { x = c.x + BAL.line.x * out - BAL.line.z * side, y = 0, z = c.z + BAL.line.z * out + BAL.line.x * side }; local far = math.sqrt((p.x - s.x) ^ 2 + (p.z - s.z) ^ 2)
      UnitFreeFire(u); ArtilleryEnable(u, true); TorpedoEnable(u, true)
      if far < 700 and d < 20000 then NavigatorStop(u) else NavigatorMoveToPos(u, s) end
      if d < 20000 then SetFireTarget(u, foe) end
    end
  end
end'''),
    'WW2TASS': dict(script='scripts/missions/newmis/ww2_tassafaronga.lua', play=2200, bal=NOSEL + 'stand = 5000'),
    'WW2DMST': dict(script='scripts/missions/newmis/ww2_denmark_strait.lua', play=1900, bal=NOSEL + 'stand = 7000'),
    # NOSEL: a unit chosen by SetSelectedUnit has its main guns in the player's hands, and nobody fires them in a hidden flight (WW2RPLS dbg1-3: Exeter 100 % / hit)
    'WW2RPLS': dict(script='scripts/missions/newmis/ww2_river_plate_spee.lua', play=2800, bal=NOSEL + '''own = {"GrafSpee"}, stand = 5000, tick = function(t)
  local s = Mission.Spee
  if not Mission.ExeterOut or s.Dead then return end
  BAL.own = {}; UnitFreeFire(s)                        -- Exeter is beaten: north at full speed, firing on the way (free attack steers after the target)
  local f = BALNearest(s, Mission.Lights, 11000); if f then SetFireTarget(s, f) end
  NavigatorMoveToPos(s, Mission.Sea)
end'''),
    # American missions with heavy gun battles, flown for the Japanese guns (layer jpguns): they must stay winnable
    'USN02': dict(script='scripts/missions/usn/usn_2_java.lua', play=3600, bal=NOSEL + 'us = true, stand = 5000'),
    'USN08': dict(script='scripts/missions/usn/usn_8_cape.lua', play=3600, bal=NOSEL + 'us = true, stand = 4000'),
    'LOMP07': dict(script='scripts/missions/usn/lomp/07_komandorski.lua', play=3600, bal=NOSEL + 'us = true, stand = 5000'),
    'USN15': dict(script='scripts/missions/cotp-usn/prcpus/usn_15_battle_of_surigao_strait.lua', play=3600, bal=NOSEL + 'us = true, stand = 6000'),
}
import waitfor_flights; M.update(waitfor_flights.M)       # USN01@other ..: one mission flown in several ways
