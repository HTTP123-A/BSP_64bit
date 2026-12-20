cd "/c/BSP/Battlestation Pacifics/MOD/tools/autotest"; R=../../analysis/campaign_matrix
p(){ grep -aE "CRASH AV|ERROR|HITCH summary|BSPCHECK (planes|world_motion_vel|world_owner|ai64_mirror2)|PLANES:" $R/$1/cases/bsp_ultra.log | tail -n 8 | cut -c1-520; }
for i in $(seq 1 200); do [ -f a115l.json ] && break; sleep 5; done
bash after.sh a115l a116l a116l_p1; p a116l_p1
if grep -aE "BSPCHECK planes mode" $R/a116l_p1/cases/bsp_ultra.log | tail -1 | grep -q "planes_bad=0" && grep -aE "BSPCHECK planes_batch" $R/a116l_p1/cases/bsp_ultra.log | tail -1 | grep -q "planes_host_bad=0"; then bash after.sh a116l a116m a116m_p2; p a116m_p2; bash fpshow.sh a116m_p2; else echo "P2 not flown: compare not clean"; fi
