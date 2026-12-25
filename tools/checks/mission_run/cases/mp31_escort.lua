-- MP31_Escort: the scene of MP31_Duel. The reinforcement of step 75 comes, and the script counts on to the waves after it
local told
return function()
	if told then return end
	if (Mission.StepCounter or 0) > 90 then told = true; P.check(true, "step " .. Mission.StepCounter)
	elseif P.ended() or P.t() == 300 then told = true; P.check(false, "stopped at step " .. tostring(Mission.StepCounter)) end
end
