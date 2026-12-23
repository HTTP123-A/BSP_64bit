-- ==== linux_m5 M6 (copy of tools/win4060/flights/checkpoint_tail.lua of the Windows CHECKPOINT flight, unchanged below): save checkpoint 1 at mission clock 45 s, read it back; a later boot with resume=1 loads it ====
-- ==== CHECKPOINT flight (test package only): save checkpoint 1 at mission clock 45 s with planes in the air; the flight then restarts the mission so it loads ====
CKPT = { done = false, t0 = nil }
function CKPTPlanes(tag)
	local ok, err = pcall(function()
		local n, s = 0, ""
		for _, party in pairs({ PARTY_JAPANESE, PARTY_ALLIED }) do
			for _, x in pairs(recon[party].own) do
				for _, u in pairs(x) do
					if u and not u.Dead and luaGetType(u) == "plane" then
						local p = GetPosition(u)
						n = n + 1
						if n <= 6 then s = s .. string.format(" [%s %.0f %.0f %.0f]", tostring(u.Name), p.x, p.y, p.z) end
					end
				end
			end
		end
		print("CKPT " .. tag .. " t " .. string.format("%.1f", GameTime()) .. " planes " .. n .. s)
	end)
	if not ok then print("CKPT " .. tag .. " planes ERROR " .. tostring(err)) end
end
local CKPT_think = luaJM5_think
function luaJM5_think(this, msg)
	if not CKPT.done and GameTime() >= 45 then
		CKPT.done = true
		CKPTPlanes("before save")
		local ok, err = pcall(luaCheckpoint, 1, nil)
		print("CKPT saved " .. tostring(ok) .. " " .. tostring(err))
		local okr, er = pcall(CKPTRead); if not okr then print("CKPT read back ERROR " .. tostring(er)) end
	end
	return CKPT_think(this, msg)
end
CKPT_origLoad = CKPT_origLoad or luaLoadCheckpoint
function luaLoadCheckpoint()
	print("CKPT load start t " .. string.format("%.1f", GameTime()))
	local ok, err = pcall(CKPT_origLoad)
	print("CKPT load done " .. tostring(ok) .. " " .. tostring(err))
	CKPT.done = true
	luaDelay(CKPTAfter, 10)
end
function CKPTAfter() CKPTPlanes("after load +10s") end
function CKPTRead()
	local ok, c = pcall(LoadCheckpoint)
	if ok and type(c) == "table" then
		local function count(t) local n = 0; for _ in pairs(t or {}) do n = n + 1 end; return n end
		local num = c.CheckPoint and c.CheckPoint.Num and c.CheckPoint.Num[1]
		local u = c.Units or {}
		local m = (Mission.Checkpoint and Mission.Checkpoint.Units) or {}
		local same = (count(u.JapUnits and u.JapUnits[1]) == count(m.JapUnits and m.JapUnits[1])) and (count(u.USUnits and u.USUnits[1]) == count(m.USUnits and m.USUnits[1])) and count(u.JapUnits and u.JapUnits[1]) > 0
		print("CKPT read back type " .. type(c) .. " num " .. tostring(num) .. " categories " .. count(c) .. " jap " .. count(u.JapUnits and u.JapUnits[1]) .. " us " .. count(u.USUnits and u.USUnits[1]) .. " same as saved " .. tostring(same))
	else
		print("CKPT read back FAILED " .. tostring(c))
	end
	CKPTPlanes("after read")
end
