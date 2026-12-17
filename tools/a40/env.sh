# env for the headless game on A40 (Wine/DXVK - logic only)
F=$HOME/bsp_farm
export PATH=$F/wine11/wine-11.0-amd64/bin:$PATH
export WINEPREFIX=$F/bspgame/prefix
export WINEDEBUG=${WINEDEBUG:--all}
export WINEDLLOVERRIDES="d3d11,dxgi,d3d10core=n,b;winemenubuilder.exe=d;mscoree,mshtml="
export DXVK_LOG_PATH=$F/bspgame/dxvklog
export DXVK_HUD=0
export DISPLAY=:${XDISP:-77}
