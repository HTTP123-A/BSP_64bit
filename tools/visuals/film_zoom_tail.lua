-- ==== film_zoom_tail.lua (tools/visuals; test runs only; 25.12 ng2_portdef): one frozen scene: film camera poses with and without zoom, the player's binoculars, a spawned plane.
-- Appended to a mission's own script with a head in front, for the judge film_zoom.py (missions used: PW02 luaP02_think, WW2SAVO luaSavo_think, LOMP07 luaMission_think):
--   PDV = { think = "luaP02_think", smoke = true, poses = { { at = 40, dist = 500, theta = 6, rho = 60 }, { at = 46, dist = 500, theta = 6, rho = 60, zoom = 3 } }, keys = { } }
-- keys = { { clock, "IC_ZOOM_PC_TRICK" }, .. } (binoculars 2x 4x 8x down; not while a film camera stands). Pictures: shot_clock=2, G64_TEST "mission=PW02;play=52;end=1;fixed=1".
-- plane = class id: a squadron for the player; live = true: the mission goes on; nostart = true: missions without this.Started.
PDV.k = 0; PDV.j = 0
local function mv(l) for i, p in ipairs(l) do
	local r = { ["postype"] = "cameraandtarget", ["target"] = PDV.unit, ["moveTime"] = p.m }
	if p.pos then r["position"] = { ["pos"] = { ["x"] = p.pos[1], ["y"] = p.pos[2], ["z"] = p.pos[3] }, ["parent"] = PDV.unit }
	else r["distance"] = p.dist; r["theta"] = p.theta; r["rho"] = p.rho end
	if p.zoom then r["zoom"] = p.zoom end; l[i] = r end; return l end
local function sel(u) pcall(SetRoleAvailable, u, EROLF_ALL, PLAYER_1); local ok, e = pcall(SetSelectedUnit, u); pcall(EnableInput, true); print("PDV select " .. tostring(u.Name) .. " " .. tostring(ok) .. " " .. tostring(e)) end
function luaPDVPlane(unit)
	local u = unit; if type(u) ~= "table" then local ok, f = pcall(FindEntity, unit); if ok then u = f end end
	if type(u) ~= "table" then print("PDV plane odd"); return end; PDV.pl = u; pcall(SetInvincible, u, 0.9); sel(u)
end
function PDVTick()
	local t = GameTime()
	if not PDV.unit then
		local u = PDV.target and FindEntity(PDV.target) or GetSelectedUnit(); if type(u) ~= "table" then return end; PDV.unit = u
		pcall(SetInvincible, u, 0.9); pcall(UnitHoldFire, u); pcall(RepairEnable, u, false)
		if PDV.smoke then print("PDV smoke " .. tostring(pcall(Effect, "GiantSmoke", { ["x"] = 0, ["y"] = 8, ["z"] = -10 }, u)) .. tostring(pcall(Effect, "BigFire", { ["x"] = 0, ["y"] = 8, ["z"] = -10 }, u))) end
		print("PDV unit " .. tostring(u.Name) .. " at " .. t)
	end
	if PDV.plane and not PDV.asked and t > 20 then
		PDV.asked = true; local s = GetPosition(PDV.unit); local pos = { x = s.x + 1500, y = PDV.alt or 1500, z = s.z - 1500 }
		print("PDV plane asked " .. tostring(pcall(PrepareClass, PDV.plane)) .. " " .. tostring(pcall(SpawnNew, { ["party"] = PARTY_ALLIED, ["groupMembers"] = { { ["Type"] = PDV.plane, ["Name"] = "PDV plane", ["Crew"] = 1, ["Race"] = USA, ["WingCount"] = 3, ["Equipment"] = 1 } },
			["area"] = { ["refPos"] = pos, ["angleRange"] = { DEG(0), DEG(360) }, ["lookAt"] = s }, ["callback"] = "luaPDVPlane",
			["excludeRadiusOverride"] = { ["ownHorizontal"] = 50, ["enemyHorizontal"] = 50, ["ownVertical"] = 5, ["enemyVertical"] = 5, ["formationHorizontal"] = 50 } })))
	end
	if PDV.pl and not PDV.pl.Dead then local ok, g = pcall(GetSelectedUnit); if not (type(g) == "table" and type(g.Name) == "string" and string.find(g.Name, "PDV plane", 1, true)) and (PDV.ns or 0) < 40 then PDV.ns = (PDV.ns or 0) + 1; sel(PDV.pl) end end
	local p = PDV.poses[PDV.k + 1]
	if p and t >= p.at then
		PDV.k = PDV.k + 1; local q = PDV.poses[PDV.k + 1]; local hold = (q and q.at or p.at + (p.hold or 8)) - p.at
		local a, b = {}, {}; for k, v in pairs(p) do a[k] = v; b[k] = v end; a.m = 0; b.m = hold
		local ok, e = pcall(luaIngameMovie, mv({ a, b }), nil, false); pcall(BlackBars, false); print("PDV pose " .. PDV.k .. " " .. tostring(ok) .. " " .. tostring(e) .. " at " .. t)
	end
	local c = PDV.keys and PDV.keys[PDV.j + 1]
	if c and t >= c[1] then
		PDV.j = PDV.j + 1; local ok, e; if c[3] then ok, e = pcall(HackPressInput, _G[c[2]], c[3], "", c[4] or 0.3) else ok, e = pcall(HackPressInput, _G[c[2]]) end
		local ok2, s = pcall(GetSelectedUnit); print("PDV key " .. c[2] .. " " .. tostring(ok) .. " " .. tostring(e) .. " at " .. t .. " selected " .. tostring(type(s) == "table" and s.Name))
	end
end
if PDV.plane then local pre = luaPrecacheUnits; function luaPrecacheUnits() PrepareClass(PDV.plane); return pre() end end
PDV.inner = _G[PDV.think]
_G[PDV.think] = function(this, msg)
	if not this.Started and not PDV.nostart then return PDV.inner(this, msg) end
	local ok, e = pcall(PDVTick); if not ok and not PDV.said then PDV.said = true; print("PDV ERROR " .. tostring(e)) end
	if PDV.live then return PDV.inner(this, msg) end
end
