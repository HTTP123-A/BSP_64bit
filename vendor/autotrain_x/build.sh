# rebuild of the prototype (about 4 min translate + 15 min compile on a busy PC). Git Bash, from this folder. Nothing here touches the game.
set -e
cmd //c "proto\\env.cmd 64"
(cd lifter; PER=150 python -B gen_all.py ../gen; python -B fixups.py; python -B gen_more.py)
python -B proto/cc.py 64 obj -Od -GS- -EHsc -std:c++20 -Iproto -w -- gen/g_152.cpp gen/g_220.cpp     # two 120-150 KB functions: the optimizer needs > 10 min
python -B proto/cc.py 64 obj -O1 -GS- -EHsc -std:c++20 -Iproto -w -- 'gen/g_[0-9]*.cpp' proto/host.cpp proto/main.cpp
python -B proto/cc.py 64 obj -O2 -GS- -EHsc -std:c++20 -Iproto -Isrc_clone/src/modules/lua_lift/include -Isrc_clone/src/modules/app_core/include -w -- proto/repo_ll.cpp proto/repo_ui.cpp
python -B tools/ref_unicorn.py; python -B tools/ref_ctors.py                                          # reference: the exe's own bytes
python -B proto/link.py obj guest64.exe; bash run.sh; ./guest64.exe ctors 0 .
