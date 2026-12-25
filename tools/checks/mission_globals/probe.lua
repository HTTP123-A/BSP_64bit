-- probe.lua: put IN FRONT of a mission script for one flight: writes every global the game itself and its own scripts have made before the mission begins,
-- and once more some seconds later (names the program adds when the mission runs). Read by globals_list.py. Reads only.
MGP = { seen = { MGP = true } }
function MGPDump(when)
	local list = {}
	for name, v in pairs(_G) do
		if type(name) == "string" and not MGP.seen[name] then MGP.seen[name] = true
			local kind = type(v)
			table.insert(list, name .. "=" .. ((kind == "number" and "n" .. string.format("%.9g", v)) or (kind == "boolean" and "b" .. tostring(v)) or (kind == "string" and "s") or string.sub(kind, 1, 1) == "t" and "t" or string.sub(kind, 1, 1)))
		end
	end
	table.sort(list)
	for i = 1, table.getn(list), 10 do print("MGP " .. when .. " " .. table.concat(list, " ", i, math.min(i + 9, table.getn(list)))) end
	print("MGP " .. when .. " END " .. table.getn(list))
end
MGPDump("early")
MGP.SetThink = SetThink
function SetThink(this, name)
	if not MGP.hooked then MGP.hooked = true
		luaDelay(function() MGPDump("late") end, 5)
	end
	return MGP.SetThink(this, name)
end
