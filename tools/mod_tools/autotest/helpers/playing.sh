# exit 0 when the owner plays (out\game or out\game64) OR it cannot be told, exit 1 only when really closed. No PowerShell: it hung on 14/12.
# One implementation: tools\build\playing.py in BSP_Source (via playing.py here). Anything but an exact 1 from it = 0 = do not proceed.
python -I "$(dirname "${BASH_SOURCE[0]}")/playing.py"
[ $? = 1 ] && exit 1
exit 0
