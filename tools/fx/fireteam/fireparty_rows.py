"""fireparty_rows.py ZZ_FIRE_TEAM.LUA OUT.LUA - the hose rows for an overlay that can not replace a file of the package (fireparty_job.sh VIA=scoring):
the .pes under other names, and the rows hold whichever file is loaded last (the package's zz_fire_team.lua came after zzz_* on Linux: its old black
hose stood in 1170 while 1172 / 1173, which it lacks, were the new ones). Test use only: in a package the layer is simply the file."""
import re, sys
t = open(sys.argv[1], encoding='utf-8').read().replace('fireteam_hose_', 'fireteam_look_')
n = len(re.findall(r'^Effects\[\d+\] =', t, re.M)); assert n == 3, n
t = re.sub(r'^Effects\[(\d+)\] =', r'FPRows[\1] =', t, flags=re.M).replace('Effects = Effects or {}', 'Effects = Effects or {}\nlocal FPRows = {}')
t += '''
if rawget(Effects, 1170) == nil then                                                                          -- the package's file comes later (Linux): its rows become these
	local m = getmetatable(Effects) or {}
	local old = m.__newindex
	m.__newindex = function(e, k, v) if FPRows[k] then rawset(e, k, FPRows[k]) elseif type(old) == "function" then old(e, k, v) else rawset(e, k, v) end end
	setmetatable(Effects, m)
	for k, v in pairs(FPRows) do if k ~= 1170 then rawset(Effects, k, v) end end                               -- 1172 / 1173: the old file has no such rows
else                                                                                                         -- the package's file came first (Windows): all three are ours
	for k, v in pairs(FPRows) do rawset(Effects, k, v) end
end
'''
open(sys.argv[2], 'w', encoding='utf-8', newline='\n').write(t)
