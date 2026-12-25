-- JM06: a shell hits the hospital ship: her radio call comes, as with a torpedo
local at
P.last(function() P.check(at ~= nil and Mission.Dialogues.NmiRadio1.printed == true and not IsListenerActive("hit", "hshit"), "the call of the hospital ship: " .. tostring(Mission.Dialogues.NmiRadio1.printed)) end)
return function()
	local t = P.t()
	if not at and IsListenerActive("hit", "hshit") then at = t; P.damage(Mission.Hospital, 0.8, "LIGHTARTILLERY") end
	if at and t == at + 5 then P.stop() end
end
