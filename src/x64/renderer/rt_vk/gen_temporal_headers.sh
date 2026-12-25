#!/bin/bash
# gen_temporal_headers.sh (rt_vk phase 3, Windows, Git Bash): the taa branch's fxc headers next to their sources, so the Linux lane build
# (m2_stage.sh + m2_build.sh R4_OWN=1, which stages from the working tree) finds them: host_dx11/temporal/g_tmp*.h and temporal/fsr2/*.h.
# Generated, not committed (renderer/build.py makes the same files under obj/renderer/gen for the Windows build).
set -e
R="$(cd "$(dirname "$0")/.." && pwd)"; H="$R/src/host_dx11/temporal"; th="$H/temporal.hlsl"
F="${FXC:-/c/Program Files (x86)/Windows Kits/10/bin/10.0.26100.0/x64/fxc.exe}"
g() { "$F" //nologo //T $2 //O3 //E $1 //Vn $3 $4 //Fh "$(cygpath -w "$H/$3.h")" "$(cygpath -w "$th")" > /dev/null; }
g VS_Full vs_5_0 g_tmpVsFull; g PS_CameraMV ps_5_0 g_tmpPsCameraMv; g VS_ObjVel vs_5_0 g_tmpVsObjF; g VS_ObjVel vs_5_0 g_tmpVsObjI "//D OBJ_INT=1"
g VS_ObjVel vs_5_0 g_tmpVsObjU "//D OBJ_INT=2"; g PS_ObjVel ps_5_0 g_tmpPsObjVel; g PS_SeaMask ps_5_0 g_tmpPsSeaMask; g PS_RigidVel ps_5_0 g_tmpPsRigidVel; g PS_Reactive ps_5_0 g_tmpPsReactive; g PS_TAA ps_5_0 g_tmpPsTaa
python -B "$H/fsr2_gen.py" "$(cygpath -w "$F")" "$R/src/fsr2/shaders" "$H/fsr2"
echo "temporal headers: $(ls "$H"/g_tmp*.h | wc -l) + fsr2 $(ls "$H"/fsr2/*.h | wc -l)"
