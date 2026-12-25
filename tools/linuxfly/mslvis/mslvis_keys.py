"""msl_keys.py IN Inputs.lua OUT - the ship's fire action on the left mouse button from the start (test packages on Linux: the mission is started without a
player's profile, and it is the profile that binds the PC controls; Inputs.lua itself has only the pad)."""
import re, sys
t = open(sys.argv[1], encoding='latin-1', newline='').read()
t, n = re.subn(r'(\[IC_GUN_FIRE\] =\s*\{\s*\["comment"\] = "IC_GUN_FIRE",\s*\["groups"\] = \{ IG_GUNCONTROL \},\s*\["inputs"\] = PlatformCompatibility\(\s*\{)', r'\1 { ["press"] = { IDT_MOUSE, MC_BUTTON_LEFT }, },', t)
if n != 1: sys.exit('msl_keys: IC_GUN_FIRE not found')
open(sys.argv[2], 'w', encoding='latin-1', newline='').write(t); print('msl_keys: left button fires')
