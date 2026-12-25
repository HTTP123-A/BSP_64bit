#!/bin/bash
# shots.sh SCENEDIR NAME CLASS [look]   on big: 8 sides + close views of one exported ship -> pic/NAME_sides.jpg, pic/NAME_close.jpg
cd ~/bsp_ci/pwmodels; T=tools/postwar_units/shipyard; s=$1; n=$2; c=$3; look=${4:-game}; mkdir -p pic/raw
case $c in
1955) B="--box bridge:0,9,12,34,60,20 --box mast:0,19,8,30,120,8 --box guns:0,9,24,30,35,25 --box midship:0,8,-6,34,110,25 --box stern:0,6,-36,34,150,25 --box bow:0,5,38,30,30,12 --box top:0,8,0,110,90,80 --box deck:0,8,-18,30,240,40";;
1956) B="--box bridge:0,7,10,30,60,20 --box mast:0,14,3,26,120,8 --box guns:0,6,24,28,35,25 --box midship:0,5,-10,32,110,25 --box stern:0,4,-33,30,150,25 --box bow:0,4,34,28,30,12 --box top:0,5,0,100,90,80 --box deck:0,5,-18,28,240,40";;
1957) B="--box bridge:0,8,5,26,60,20 --box mast:0,14,2,26,120,8 --box guns:0,6,17,22,35,25 --box midship:0,6,-8,26,110,25 --box stern:0,5,-22,24,150,25 --box bow:0,4,24,22,30,12 --box top:0,5,0,70,90,80 --box deck:0,6,-12,22,240,40";;
1958) B="--box bridge:0,5,6,22,60,20 --box mast:0,11,3,24,120,8 --box guns:0,4,16,20,35,25 --box midship:0,4,-6,22,110,25 --box stern:0,3,-20,20,150,25 --box bow:0,3,22,20,30,12 --box top:0,4,0,66,90,80 --box deck:0,4,-10,20,240,40";;
esac
nice -n 19 blender -b -P $T/render.py -- $s pic/raw/$n --views sides --size 1200x560 --look $look $B 2>&1 | grep -E "^box|Error|error|Traceback|line "
python3 $T/sheet.py pic/${n}_sides.jpg 2 950 pic/raw/${n}_s[0-7]_*.jpg
python3 $T/sheet.py pic/${n}_close.jpg 2 950 $(for k in bridge mast guns midship stern bow top deck; do echo pic/raw/${n}_$k.jpg; done)
