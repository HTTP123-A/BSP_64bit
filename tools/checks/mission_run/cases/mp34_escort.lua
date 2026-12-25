-- MP34_Escort: the carrier Akagi is sunk: the match has to end
local told
return function()
	if P.t() == 60 then P.kill("Escort - Akagi") end
	if not told and (P.ended() or P.t() == 90) then told = true; P.check(P.ended() == "won", "ended: " .. tostring(P.ended())) end
end
