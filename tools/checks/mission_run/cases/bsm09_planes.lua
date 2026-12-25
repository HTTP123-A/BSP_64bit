-- BSM09: the Zuikaku is down to 5 % health, no plane was shot down by the player
return function()
	local t = P.t()
	if t == 14 then luaStartDialog("LEX") end		-- the Lexington is hit: the film ends
	if t == 60 then P.damage("Zuikaku", 0.05) end
	if t == 90 then P.check(P.ends() == "won" and P.is("hidden", 1) == "failed", "ended " .. P.ends() .. ", hidden 1 " .. P.is("hidden", 1)) end
end
