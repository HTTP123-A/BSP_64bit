-- ==== HOSES flight tail (from shipproof's sp_tail.lua: burns a cruiser, a battleship, a carrier and a destroyer; camera cycles over them)
-- ==== SHIPPROOF flight tail (test package only, B20.11; D:\BSP_work\shipproof). Appended to a mission script, THINKFN = its think function.
-- 1) every 20 s from 25 s: own ships (party of the selected unit) free-attack the nearest enemy SHIP (attack-move beyond 3 km, torpedoes on),
-- 2) fire teams: from 50 s the first ship of a fire-team class of each kind (destroyer pattern + big-ship pattern, own side first) gets AddDamage
--    6 % of its class HP every 12 s until 60 % is left (section fires start, the fire pool burns),
-- 1b) at SP_PULL_T (default 90 s; peace before it): up to 3 enemy warships are put 4.5-5.5 km off the selected ship (PutRelTo) for a gun battle,
-- 3) camera every 8 s, close (30-150 m), cycling: the enemy ship nearest our fleet (shell hits / holes), the fire-team targets (hoses, spray,
--    soot), the selected unit (deck crew, AA crews, muzzle blast). One "SPC" line per camera step, "SPH" lines every 20 s. ====
SP = { pulled = false, t0 = nil, lastcmd = -99, lastcam = 0, lasth = 0, n = 0, step = 0, tg = {}, said = false }
SP_DD = SP_DD or { "hayate", "fletcher", "erben", "kidd", "pringle", "clemson", "farragut", "gearing", "fubuki", "kagero", "akizuki" }
SP_CA = { "northampton", "atlanta", "cleveland", "baltimore", "new orleans", "portland", "brooklyn", "pensacola", "mogami", "takao", "tone", "myoko", "kuma", "agano", "aoba", "furutaka" }
SP_BB = { "iowa", "south dakota", "north carolina", "new york", "colorado", "tennessee", "pennsylvania", "nevada", "nagato", "yamato", "fuso", "ise", "kongo", "king george" }
SP_CV = { "yorktown", "hornet", "essex", "lexington", "bogue", "independence", "enterprise", "akagi", "kaga", "hiryu", "soryu", "zuikaku", "zuiho", "taiho", "hakuryu", "ryujo" }
SP_BIG = SP_BIG or { "northampton", "hornet", "yorktown", "essex", "iowa", "south dakota", "new york", "texas", "atlanta", "cleveland", "bogue",
	"mogami", "takao", "tone", "kuma", "agano", "nagato", "yamato", "fuso", "kaga", "zuiho", "zuikaku", "hakuryu" }
function SPShips()
	local seen, all = {}, {}
	for _, party in pairs({ PARTY_JAPANESE, PARTY_ALLIED }) do
		local r = recon and recon[party]
		if r then for _, x in pairs(r.own) do for _, u in pairs(x) do
			if u and not u.Dead and u.Class and not seen[u] and luaGetType(u) == "ship" then seen[u] = true; all[#all + 1] = u end
		end end end
	end
	return all
end
function SPMatch(u, pats)
	local l = string.lower(tostring(u.Class.Name))
	for _, p in ipairs(pats) do if string.find(l, p, 1, true) then return true end end
	return false
end
function SPPick(all, pats, side)
	for _, u in ipairs(all) do if u.Party == side and SPMatch(u, pats) then return u end end
	for _, u in ipairs(all) do if SPMatch(u, pats) then return u end end
	return nil
end
function SPTick()
	local t = GameTime()
	if t < 25 then return end
	local sel = GetSelectedUnit()
	local side = sel and sel.Party or PARTY_ALLIED
	local all = SPShips()
	local own, foe = {}, {}
	for _, u in ipairs(all) do if u.Party == side then own[#own + 1] = u else foe[#foe + 1] = u end end
	if not SP.t0 then
		SP.t0 = t
		local names = {}
		for _, u in ipairs(all) do names[#names + 1] = tostring(u.Class.Name) .. (u.Party == side and "*" or "") end
		print("SP ships (* own) " .. table.concat(names, ","))
	end
	-- 1b pull
	if not SP.pulled and t >= (SP_PULL_T or 90) and sel and not sel.Dead then
		SP.pulled = true
		local cand = {}
		for _, f in ipairs(foe) do
			local l = string.lower(tostring(f.Class.Name))
			local okh, fh = pcall(GetHpPercentage, f)   -- v4: Truk has wrecks at 25 % (Maikaze): only whole warships
			if okh and fh and fh > 0.9 and not string.find(l, "transport", 1, true) and not string.find(l, "oiler", 1, true) and not string.find(l, "cargo", 1, true) and not string.find(l, "sub", 1, true) then cand[#cand + 1] = f end
		end
		local offs = { { 3500, 0 }, { 4000, 600 }, { 3000, -600 } }
		for i = 1, math.min(3, #cand) do
			local ok, e = pcall(PutRelTo, cand[i], sel, { ["x"] = offs[i][1], ["y"] = 0, ["z"] = offs[i][2] })
			SP.pulledU = SP.pulledU or {}; SP.pulledU[#SP.pulledU + 1] = cand[i]
			print(string.format("SP pull %s %s -> %d,%d of %s: %s %s", tostring(cand[i].Name), tostring(cand[i].Class.Name), offs[i][1], offs[i][2], tostring(sel.Name), tostring(ok), tostring(e)))
		end
		SP.lastcmd = -99
	end
	-- 1 orders
	local nearFoe, nd = nil, nil
	if t - SP.lastcmd >= 20 then
		SP.lastcmd = t
		for _, u in ipairs(own) do
			local best, bd = nil, nil
			for _, f in ipairs(foe) do local d = luaGetDistance(u, f); if not bd or d < bd then best, bd = f, d end end
			pcall(UnitFreeAttack, u); pcall(TorpedoEnable, u, true); pcall(ArtilleryEnable, u, true)
			if best and bd < 40000 then
				if IsInFormation and IsInFormation(u) then pcall(LeaveFormation, u) end
				if bd > 3000 then pcall(NavigatorAttackMove, u, best, {}) else pcall(SetFireTarget, u, best) end
			end
		end
	end
	SP.pulledU = SP.pulledU or {}
	for _, u in ipairs(own) do for _, f in ipairs(foe) do
		local okh, fh = pcall(GetHpPercentage, f)
		if okh and fh and fh > 0.3 then local d = luaGetDistance(u, f); if not nd or d < nd then nearFoe, nd = f, d end end
	end end
	-- v4: the camera's foe = a pulled ship that is hit (lowest hp, not dead), else the nearest whole one
	local hurt, hh = nil, nil
	for _, f in ipairs(SP.pulledU) do if not f.Dead then local okh, fh = pcall(GetHpPercentage, f); if okh and fh and fh < 0.99 and (not hh or fh < hh) then hurt, hh = f, fh end end end
	if hurt then nearFoe = hurt end
	-- 2 fire-team targets
	if t >= 50 and #SP.tg == 0 then
		-- hoses: one burning ship of each kind (own side first): destroyer, cruiser, battleship, carrier
		for _, pats in ipairs({ SP_CA, SP_BB, SP_CV, SP_DD }) do
			local u = SPPick(all, pats, side)
			if u then SP.tg[#SP.tg + 1] = u else print("SP no ship of " .. pats[1]) end
		end
		for _, u in ipairs(SP.tg) do print(string.format("SP firetarget %s class %s party %s HP %s", tostring(u.Name), tostring(u.Class.Name), tostring(u.Party), tostring(u.Class.HP))) end
		if #SP.tg == 0 then SP.tg = { false } end
	end
	if t >= 50 and t >= SP.step then
		SP.step = t + 12
		for _, u in ipairs(SP.tg) do
			if u and not u.Dead then
				local ok, hp = pcall(GetHpPercentage, u); local mx = u.Class.HP or 0
				if ok and hp and mx > 0 and hp > 0.6 then local ok2, e = pcall(AddDamage, u, 0.06 * mx); print(string.format("SP damage %s %.0f of %.0f (hp %.2f) %s %s", tostring(u.Name), 0.06 * mx, mx, hp, tostring(ok2), tostring(e))) end
				if not ok then print("SP hp? " .. tostring(hp)) end
			end
		end
	end
	-- 3 camera
	if t - SP.lastcam >= 8 then
		SP.lastcam = t; SP.n = SP.n + 1
		local subj, kind = nil, nil
		local k = 1                                              -- hoses: 32 s on each burning ship in turn (a team arrives 4 s after the fire is seen)
		if t < 50 then k = 2 end
		if k == 0 and nearFoe and nd and nd < 12000 then subj, kind = nearFoe, "foe"
		elseif (k == 1 or k == 3) and SP.tg[1] then
			subj = SP.tg[math.floor((t - 50) / 32) % #SP.tg + 1]; kind = "fire"
			if subj and subj.Dead then subj = nil end
		end
		if not subj then subj, kind = sel, "sel" end
		if subj and not subj.Dead then
			-- luaCamOnTargetFree(target, theta = elevation deg, rho = azimuth deg, distance m, ...) (commandhelpers.lua); v2 passed (d, ang, pitch): 10-32 m from overhead
			local d = ({ 70, 100, 130, 150, 90 })[(SP.n % 5) + 1]; local pitch = ({ 5, 8, 12, 18, 25 })[(SP.n % 5) + 1]; local ang = (SP.n * 53) % 360
			if kind == "sel" then d = ({ 35, 45, 60, 40, 50 })[(SP.n % 5) + 1]; pitch = ({ 10, 15, 22, 12, 30 })[(SP.n % 5) + 1] end
			pcall(luaCamOnTargetFree, subj, pitch, ang, d, false, "noupdate", 1); pcall(EnableInput, true)
			local ok, hp = pcall(GetHpPercentage, subj)
			print(string.format("SPC t %.0f %s %s %s dist %d ang %d pitch %d hp %s foe_near %s", t, kind, tostring(subj.Name), tostring(subj.Class and subj.Class.Name), d, ang, pitch, tostring(hp), nd and string.format("%.0f", nd) or "-"))
		end
	end
	if t - SP.lasth >= 20 then
		SP.lasth = t
		print(string.format("SPH t %.0f own %d foe %d nearest %s", t, #own, #foe, nd and string.format("%.0f", nd) or "-"))
	end
end
SP_think = THINKFN
function THINKFN(this, msg)
	local ok, e = pcall(SPTick); if not ok and not SP.said then SP.said = true; print("SP ERROR " .. tostring(e)) end
	return SP_think(this, msg)
end
