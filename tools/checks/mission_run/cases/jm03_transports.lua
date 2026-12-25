-- JM03: one transport sunk, one away safely over the border: not "too many sunk"
P.last(function() P.check(not Mission.MissionFailed, "failed: " .. tostring(Mission.FailMsg)) end)
return function() local t = P.t()
	if t == 60 then P.kill(Mission.JapTransports[1]) end
	if t == 65 then P.leave(Mission.JapTransports[2]) end
	if t == 90 then P.stop() end
end
