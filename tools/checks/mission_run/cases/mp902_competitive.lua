-- MP902_Competitive: with no plane in the air the other commanders of the script still get their turn (luaCheckListeners is the last one)
return function()
	if P.t() == 12 then P.check(Mission.ListenerTimerSet == true, "the last step ran: " .. tostring(Mission.ListenerTimerSet)) end
end
