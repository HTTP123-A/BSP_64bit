-- BSM09: the Shokaku goes from full health to the bottom between two checks
return function()
	local t = P.t()
	if t == 14 then luaStartDialog("LEX") end		-- the Lexington is hit: the film ends
	if t == 60 then P.kill("Shokaku") end
	if t == 90 then P.check(P.ends() == "won", "Shokaku sunk: ended " .. (P.ends() == "" and "never" or P.ends())) end
end
