-- PRCP07: the level of difficulty is known to the script
return function() if P.t() == 5 then P.check(Mission.Difficulty == GetDifficulty(), "level " .. tostring(GetDifficulty()) .. ", in the script " .. tostring(Mission.Difficulty)); P.stop() end end
