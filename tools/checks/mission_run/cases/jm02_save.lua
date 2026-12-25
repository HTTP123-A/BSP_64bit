-- JM02: a save during the film of the Nells: when it ends, the second objective is watched; and when all bombers are lost the mission is lost
local begun, told
return function()
	local t = P.t()
	if t == 60 then begun = true; PreparePhase2(); P.save() end
	if t == 120 then P.check(P.is("primary", 2) == "open", "primary 2 " .. tostring(P.is("primary", 2))); P.sink(Mission.Bombers) end
	if t == 180 then P.check(P.ended() == "lost", "all Nells lost: the mission ended " .. tostring(P.ended())) end
end
