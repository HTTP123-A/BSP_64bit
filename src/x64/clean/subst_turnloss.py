# subst_turnloss.py : speed loss in turns ([turnloss] enabled=0 by default; only with [shipphys] mode=replace). Code: x64\turnloss.inc,
# rule: x64\turnloss_rule.h, offline numbers: tests\turnloss_test.cpp. Design: BSP_Source docs\proposals\turn_speed_loss.md.
SUBST += [
 ('physics\\hook\\shipphys.cpp',r'#include <float\.h>\n','#include <float.h>\n#include <cmath>\n#include "x64/turnloss_rule.h"\n'),
 ('physics\\hook\\shipphys.cpp',r'\nvoid __fastcall AxialHook\(','\n#include "x64/turnloss.inc"\n\nvoid __fastcall AxialHook('),
 ('physics\\hook\\shipphys.cpp',r'in\.dt = dt; in\.target = target;','in.dt = dt; in.target = g_tlOn && g_replace ? TurnLoss(ctrl, unit, body, mot, cls, target, dt) : target;'),
 ('physics\\hook\\shipphys.cpp',r'\n    HeelIni\(\);\n','\n    HeelIni();\n    TurnLossIni();\n'),
]
