-- ==== BATTLE HITS (test flights only, tools/tactics/battle_hits.sh): appended after tools/battle/battle.lua. Gives no order; only prints:
--   BH t <s> <victim> hit by <attacker> <type> own|foe     every torpedo hit, and the shells on a ship of the attacker's own side
--   BP t <s> <name> <x> <z> <v> <hp> <target>              every ship of both sides, each BT_POS seconds between BT_FROM and BT_TO
BHT = { n = {}, next = 0, on = false }
local function nm(u) return u and string.gsub(tostring(u.Name or "?"), "%s", "_") or "?" end
function BHhit(...)
	local ok, e = pcall(function(a)
		local v, by, kind = a[1], a[3], tostring(a[4])
		local own = v and by and v.Party == by.Party
		if kind ~= "TORPEDO" and not own then return end
		BTsay(string.format("BH t %.0f %s hit by %s %s %s", GameTime() - (BTL.t0 or 0), nm(v), nm(by), kind, own and "own" or "foe"))
	end, arg)
	if not ok and not BHT.said then BHT.said = true; BTsay("ERROR hits " .. tostring(e)) end
end
BH_innerThink = BTthink
function BTthink(this, msg)
	BH_innerThink(this, msg)
	if msg ~= nil or BTL.over or not BTL.t0 then return end
	local t = GameTime() - BTL.t0
	if not BHT.on and t > 5 then
		BHT.on = true
		local ok, e = pcall(AddListener, "hit", "BHhit", { ["callback"] = "BHhit", ["target"] = {}, ["targetDevice"] = {}, ["attacker"] = {}, ["attackType"] = {}, ["attackerPlayerIndex"] = {}, ["damageCaused"] = {}, ["fireCaused"] = {}, ["leakCaused"] = {} })
		if not ok then BTsay("ERROR listener " .. tostring(e)) end
	end
	if t < (BT_FROM or 1e9) or t > (BT_TO or 0) or t < BHT.next then return end
	BHT.next = t + (BT_POS or 5)
	for _, r in pairs(BTL.units) do
		if r.ship and not r.over and not r.u.Dead then
			pcall(function()
				local p, g = GetPosition(r.u), UnitGetAttackTarget(r.u)
				BTsay(string.format("BP t %.0f %s %s %.0f %.0f %.1f %.2f %s", t, r.side, nm(r.u), p.x, p.z, GetEntitySpeed(r.u), GetHpPercentage(r.u), g and nm(g) or "none"))
			end)
		end
	end
end
