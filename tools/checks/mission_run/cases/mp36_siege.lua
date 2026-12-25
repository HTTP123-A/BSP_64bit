-- MP36_Siege: every battleship of both sides gets its path at the start, and the script goes on
return function()
	if P.t() == 20 then for _, n in ipairs({ "Siege - Hood_1941", "Siege - Iowa", "Siege - Fuso" }) do P.check(GetProperty(P.unit(n), "unitcommand") ~= "none", n .. ": " .. tostring(GetProperty(P.unit(n), "unitcommand"))) end end
end
