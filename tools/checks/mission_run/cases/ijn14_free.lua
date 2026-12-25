-- IJN14: a win does not complete a secondary objective the player has not reached
return function()
	if P.t() == 60 then if P.is("secondary", 1) ~= "open" then luaObj_Add("secondary", 1) end Mission.TransGang = Mission.TransGang or P.alive(1); luaMissionComplete() end	-- the transports of the last phase
	if P.t() == 61 then P.check(P.is("secondary", 1) == "failed", "secondary 1 " .. tostring(P.is("secondary", 1))) end
end
