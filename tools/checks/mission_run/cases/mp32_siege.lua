-- MP32_Siege: the attacker's battleship belongs to the fleet the script commands
return function()
	if P.t() == 30 then local n = 0; for _, u in pairs(Mission.USShips) do if u.Name == "Siege - Hood_1941" then n = n + 1 end end; P.check(n == 1, "Hood in the fleet: " .. n) end
end
