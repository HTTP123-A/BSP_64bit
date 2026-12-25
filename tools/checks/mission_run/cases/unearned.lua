-- BSM08 BSM09 USN08 ALT01 IJN31 IJN36 IJN37 IJN38 USNSY USNMD USNCH: the mission is won, the objective "sink / shoot down ..." was not reached: the win must not mark it done
local level = "secondary"
for _, n in ipairs({ "bsm_08_strike_on_tulagi.lua", "bsm_09_battle_of_the_coral_sea.lua", "hawaii.lua" }) do if string.find(string.lower(W.script), n, 1, true) then level = "hidden" end end
return function()
	if P.t() == 60 then if P.is(level, 1) ~= "open" then luaObj_Add(level, 1) end
		for _, n in ipairs({ "LSTGang", "USCV" }) do Mission[n] = Mission[n] or P.alive(0) end	-- the ships of a later phase, one of them is in the last picture
		luaMissionComplete()
	end
	if P.t() == 61 then P.check(P.is(level, 1) == "failed", level .. " 1 " .. tostring(P.is(level, 1))) end
end
