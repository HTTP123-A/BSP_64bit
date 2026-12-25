-- MP35_Competitive: the Akagi is sunk and no Japanese plane is in the air: the match ends all the same
P.last(function() P.check(P.ends() ~= "", "Akagi sunk, end: " .. P.ends()) end)
return function()
	if P.t() == 60 then for _, u in ipairs(P.alive(1)) do if u ~= Mission.Akagi then P.kill(u) end end; P.kill(Mission.Akagi) end
	if P.t() == 120 then P.stop() end
end
