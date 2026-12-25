-- BSM06: the airfield is lost in the first phase
return function()
	local t = P.t()
	if t == 40 then P.last(function() P.check(P.ends() == "lost", "airfield lost: ended " .. (P.ends() == "" and "never" or P.ends())) end); P.kill("Airfield") end
	if t == 100 then P.stop() end
end
