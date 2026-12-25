-- ==== CARRIERPROOF AG flight (test package only): JM07 (prcpijn_midway.lua), the camera close over the decks of the player's four carriers in turn (every 5 s from 32 s),
-- so the presets / launch all / rearm of airgroup.cpp's TEST actions (guest log "airgroup:") have pictures of the decks. One line per move.
AGC = { last = 0, n = 0, said = false }
-- 24.12 (carrier4 C4): from 150 s the deck camera stops, the test carrier (Akagi) is selected, the game's own camera comes back, and the Support Manager is opened
-- by the stock binding ShowHideSupportManager (jm04.lua), so the F5-F8 panel is in the pictures; 156 s open, 215 s closed, 221 s open again. Nothing in it is changed by the script.
AGC.step = 0
function AGCPanel(t)
	local at = ({ [0] = 150, [1] = 156, [2] = 215, [3] = 221 })[AGC.step]
	if not at or t < at then return end
	AGC.step = AGC.step + 1
	local u = FindEntity("Akagi-class 02")
	if AGC.step == 1 or AGC.step == 3 then
		if AGC.step == 3 then local ok, e = pcall(ShowHideSupportManager); print("AGC sm toggle t " .. string.format("%.0f", t) .. " " .. tostring(ok) .. " " .. tostring(e)) end
		if not u or u.Dead then print("AGC sm no Akagi"); return end
		pcall(BlackBars, false); pcall(PermitSupportmanager)
		local a, b = pcall(SetSelectedUnit, u)
		local c, d = pcall(MovCamNew_AddPosition, { ["postype"] = "cameraandtarget", ["position"] = { ["parent"] = u, ["modifier"] = { ["name"] = "gamecamera" } }, ["starttime"] = 0, ["blendtime"] = 1, ["transformtype"] = "keepy", ["wanderer"] = true })
		pcall(EnableInput, true)
		print("AGC sm select t " .. string.format("%.0f", t) .. " " .. tostring(a) .. " " .. tostring(b) .. " camera " .. tostring(c) .. " " .. tostring(d))
	else
		pcall(EnableInput, true)
		local ok, e = pcall(ShowHideSupportManager)
		print("AGC sm toggle t " .. string.format("%.0f", t) .. " " .. tostring(ok) .. " " .. tostring(e))
	end
end
function AGCTick()
	local t = GameTime()
	if t >= 150 then return AGCPanel(t) end
	if t < 32 or t - AGC.last < 5 then return end
	AGC.last = t; AGC.n = AGC.n + 1
	local names = { "Hiryu", "Kaga", "Akagi", "Soryu" }
	local k = AGC.n
	local name = names[(math.floor((k - 1) / 2) % 4) + 1]
	local u = FindEntity(({ Hiryu = "Hiryu-class 01", Kaga = "Kaga-class 01", Akagi = "Akagi-class 02", Soryu = "Soryu-class 01" })[name])
	if not u or u.Dead then print("AGC t " .. string.format("%.0f", t) .. " no " .. name); return end
	local d = ({ 170, 120 })[(k % 2) + 1]; local pitch = ({ 24, 14 })[(k % 2) + 1]; local ang = ({ 140, 220 })[(k % 2) + 1]
	pcall(luaCamOnTargetFree, u, pitch, ang, d, false, "noupdate", 1); pcall(EnableInput, true)   -- (target, theta = elevation, rho = azimuth, distance)
	print(string.format("AGC t %.0f %s dist %d ang %d pitch %d", t, name, d, ang, pitch))
end
AGC_old_think = lua_Think
function lua_Think(this, msg)
	local ok, e = pcall(AGCTick); if not ok and not AGC.said then AGC.said = true; print("AGC ERROR " .. tostring(e)) end
	return AGC_old_think(this, msg)
end
