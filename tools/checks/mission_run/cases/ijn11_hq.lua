-- IJN11: the headquarters is taken by landed troops between two looks: "Neutralize the HQ!" is done
local at
return function()
	if not at and P.is("primary", 1) == "open" then at = P.t() + 20 end
	if at and P.t() == at then P.capture(Mission.HQ, 1) end
	if at and P.t() == at + 20 then P.check(P.is("primary", 1) == "completed", "headquarters Japanese, primary 1 " .. P.is("primary", 1)); P.stop() end
end
