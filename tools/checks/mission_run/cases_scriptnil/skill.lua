-- JM02 JM13 USN07 USN20: on the middle difficulty the units have the skill of that name, not "nothing"
local seen
P.last(function() P.check(seen == SKILL_SPNORMAL, "Mission.SkillLevel " .. tostring(seen) .. " of difficulty " .. tostring(GetDifficulty())) end)
return function() if Mission and Mission.SkillLevel ~= nil then seen = Mission.SkillLevel; P.stop() end end
