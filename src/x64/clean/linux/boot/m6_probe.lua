-- ==== linux_m5 M6 probe (test only): do the mission's Lua timers (luaDelay) and its think run on Linux? ====
PROBE = { thinks = 0 }
local PROBE_think = luaJM5_think
function luaJM5_think(this, msg)
	PROBE.thinks = PROBE.thinks + 1
	if PROBE.thinks <= 3 or PROBE.thinks % 50 == 0 then print("PROBE think " .. PROBE.thinks .. " t " .. string.format("%.1f", GameTime()) .. " msg " .. tostring(msg and msg.ID or msg)) end
	return PROBE_think(this, msg)
end
local PROBE_start = luaJM5StartMsg
function luaJM5StartMsg()
	print("PROBE StartMsg t " .. string.format("%.1f", GameTime()))
	luaDelay(function() print("PROBE delay 5 fired t " .. string.format("%.1f", GameTime())) end, 5)
	return PROBE_start()
end
local PROBE_clb = luaJM5StartMsgClb
function luaJM5StartMsgClb() print("PROBE StartMsgClb t " .. string.format("%.1f", GameTime())); return PROBE_clb() end
