# env for the headless game on A40 (Wine/DXVK - logic only)
F=$HOME/bsp_farm
export PATH=$F/wine11/wine-11.0-amd64/bin:$PATH
export WINEPREFIX=$F/bspgame/prefix
export WINEDEBUG=${WINEDEBUG:--all}
export WINEDLLOVERRIDES="d3dcompiler_47=n;d3d11,dxgi,d3d10core=n,b;winemenubuilder.exe=d;mscoree,mshtml="   # 20/12: Microsoft's D3DCompiler_47.dll in the prefix (tools/d3dcompiler_47_ms.dll): Wine's own refuses SV_ClipDistance, the sea stayed black
export DXVK_LOG_PATH=$F/bspgame/dxvklog
export DXVK_HUD=0
export DISPLAY=:${XDISP:-77}
