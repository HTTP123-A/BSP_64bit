# the proof for B3: Lua, CRT and the online block together, 60 s of IJN11 at x2, then the way out through WinMain (END=2).   needs BOOT = a program linked with the modules, GAME_BASE = folder of the game files
cd "$(dirname "$0")/../.."; export REF=${REF:-none} PLAY=60 FIXED=0 DUMP=0 SPEED=2 END=2 LIMIT=${LIMIT:-300}
python -B clean/tests/bootrun.py mission b3_lua no_statistics no_xlive_pipe no_online_block crt_memory crt_text crt_math lua64
