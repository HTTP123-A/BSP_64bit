-- PRCP02: the minesweeper Trever is sunk, the Zane is afloat: "Keep both minesweepers afloat!" has failed
return function()
	local t = P.t()
	if P.is("secondary", 1) == "open" and not Mission.at then Mission.at = t; P.kill("Trever") end
	if Mission.at and t == Mission.at + 5 then P.check(P.is("secondary", 1) == "failed" and not P.ended(), "Trever sunk, Zane afloat: secondary 1 " .. P.is("secondary", 1)); P.stop() end
end
